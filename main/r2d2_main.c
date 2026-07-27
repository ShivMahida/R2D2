#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

#include "r2d2_audio.h"

#include "driver/ledc.h"

#include <string.h>

#include "nvs_flash.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "esp_http_server.h"
#include <sys/param.h>

//Global constant string with mobile web layout
static const char *index_html = 
"<!DOCTYPE html><html><head>"
"<meta name=\"viewport\" content=\"width=device-width, initial-scale=1, maximum-scale=1, user-scalable=no\">"
"<title>R2-D2 Dashboard</title>"
"<style>"
"body{font-family:Arial;text-align:center;background:#222;color:white;padding:10px;}"
".dpad{display:grid;grid-template-columns:repeat(3,1fr);gap:10px;max-width:300px;margin:10px auto;}"
"button{padding:15px;font-size:18px;border-radius:10px;border:none;background:#0066cc;color:white;touch-action:manipulation;}"
"button:active{background:#004c99;}"
".slider-container{margin:15px 0; background:#333; padding:15px; border-radius:10px;}"
"input[type=range]{width:90%; margin-top:10px; margin-bottom:10px;}"
".sound-grid{display:grid;grid-template-columns:repeat(4,1fr);gap:10px; margin-top:15px;}"
"</style>"
"<script>"
"function sendCmd(command){fetch('/cmd?c='+encodeURIComponent(command));}"
"function playTrack(folder,track){let vol=document.getElementById('volSlider').value;sendCmd('play '+folder+' '+track+' '+vol);}"
"function drive(l_dir,r_dir){let speed=document.getElementById('driveSlider').value;sendCmd('drive '+(l_dir*speed)+' '+(r_dir*speed));}"
"function moveDome(){let angle=document.getElementById('domeAngle').value;let speed=document.getElementById('domeSpeed').value;sendCmd('dome '+angle+' '+speed);}"
"</script>"
"</head><body>"
"<h2>R2-D2 Control</h2>"

""
"<div class=\"slider-container\">"
"<label>Drive Speed: <span id=\"driveVal\">70</span></label><br>"
"<input type=\"range\" id=\"driveSlider\" min=\"70\" max=\"255\" value=\"70\" oninput=\"document.getElementById('driveVal').innerText=this.value\">"
"<div class=\"dpad\">"
"<div></div><button ontouchstart=\"drive(1,1)\" ontouchend=\"sendCmd('stop')\">FWD</button><div></div>"
"<button ontouchstart=\"drive(-1,1)\" ontouchend=\"sendCmd('stop')\">LEFT</button>"
"<button ontouchstart=\"sendCmd('stop')\">STOP</button>"
"<button ontouchstart=\"drive(1,-1)\" ontouchend=\"sendCmd('stop')\">RIGHT</button>"
"<div></div><button ontouchstart=\"drive(-1,-1)\" ontouchend=\"sendCmd('stop')\">REV</button><div></div>"
"</div></div>"

""
"<div class=\"slider-container\">"
"<label>Dome Angle: <span id=\"domeVal\">90</span>&deg;</label><br>"
"<input type=\"range\" id=\"domeAngle\" min=\"0\" max=\"180\" value=\"90\" oninput=\"document.getElementById('domeVal').innerText=this.value\" onchange=\"moveDome()\"><br>"
"<label>Dome Speed: <span id=\"domeSpdVal\">5.0</span></label><br>"
"<input type=\"range\" id=\"domeSpeed\" min=\"0.5\" max=\"10.0\" step=\"0.5\" value=\"5.0\" oninput=\"document.getElementById('domeSpdVal').innerText=this.value\" onchange=\"moveDome()\">"
"</div>"

""
"<div class=\"slider-container\">"
"<label>Volume: <span id=\"volVal\">10</span></label><br>"
"<input type=\"range\" id=\"volSlider\" min=\"0\" max=\"30\" value=\"10\" oninput=\"document.getElementById('volVal').innerText=this.value\">"
"<div class=\"sound-grid\">"
"<button onclick=\"playTrack(1,1)\">1</button><button onclick=\"playTrack(1,2)\">2</button><button onclick=\"playTrack(1,3)\">3</button><button onclick=\"playTrack(1,4)\">4</button>"
"<button onclick=\"playTrack(1,5)\">5</button><button onclick=\"playTrack(1,6)\">6</button><button onclick=\"playTrack(1,7)\">7</button><button onclick=\"playTrack(1,8)\">8</button>"
"</div></div>"

"</body></html>";

//logging tag identifier for main module
static const char* TAG = "R2D2_MAIN";


#define SERVO_GOTO_PIN 8                          //dome servo
#define SERVO_LEDC_TIMER LEDC_TIMER_1
#define SERVO_LEDC_MODE LEDC_LOW_SPEED_MODE
#define SERVO_LEDC_DUTY_RES LEDC_TIMER_11_BIT
#define SERVO_LEDC_FREQ 50
#define SERVO_CHANNEL LEDC_CHANNEL_4

//min max duty cycle for 0-180 degrees
#define SERVO_MIN_DUTY 51
#define SERVO_MAX_DUTY 256

//motor driver pwm
#define WHEELS_LEDC_MODE       LEDC_LOW_SPEED_MODE//
#define WHEELS_LEDC_DUTY_RES   LEDC_TIMER_8_BIT   // 0 to 255 speed steps
#define WHEELS_LEDC_FREQ       5000               // 5kHz PWM frequency 

// Left Motor Pin Allocations
#define GPIO_LEFT_INT1         1
#define GPIO_LEFT_INT2         2
#define LEDC_CHAN_LEFT_INT1    LEDC_CHANNEL_0
#define LEDC_CHAN_LEFT_INT2    LEDC_CHANNEL_1

// Right Motor Pin Allocations
#define GPIO_RIGHT_INT3        3
#define GPIO_RIGHT_INT4        9
#define LEDC_CHAN_RIGHT_INT3   LEDC_CHANNEL_2
#define LEDC_CHAN_RIGHT_INT4   LEDC_CHANNEL_3

static float g_current_angle = 90.0f; // Starts in middle
static float g_target_angle = 90.0f; 
static float g_degrees_per_step = 1.5f; // speed controller --> Higher = Faster, Lower = Slower
static uint32_t g_step_delay_ms = 20;  // Time between steps in ms



void init_servo(void) {
    // Configure 50Hz Servo Timer
    ledc_timer_config_t servo_timer = {
        .speed_mode       = SERVO_LEDC_MODE,
        .timer_num        = SERVO_LEDC_TIMER,
        .duty_resolution  = SERVO_LEDC_DUTY_RES,
        .freq_hz          = SERVO_LEDC_FREQ,
        .clk_cfg          = LEDC_AUTO_CLK
    };
    ESP_ERROR_CHECK(ledc_timer_config(&servo_timer));

    //Config PWM Channel on GPIO 8
    ledc_channel_config_t servo_channel = {
        .speed_mode     = SERVO_LEDC_MODE,
        .channel        = SERVO_CHANNEL,
        .timer_sel      = SERVO_LEDC_TIMER,
        .intr_type      = LEDC_INTR_DISABLE,
        .gpio_num       = SERVO_GOTO_PIN,
        .duty           = 153, // Default boot position to center (~90 degrees)
        .hpoint         = 0
    };
    ESP_ERROR_CHECK(ledc_channel_config(&servo_channel));
    ESP_ERROR_CHECK(ledc_update_duty(SERVO_LEDC_MODE, SERVO_CHANNEL));

    ESP_LOGI(TAG, "Dome servo tracking initialization complete.");
}

void init_wheels(void) {
    // 1. Configure the shared High-Frequency Timer
    ledc_timer_config_t wheels_timer = {
        .speed_mode       = WHEELS_LEDC_MODE,
        .timer_num        = LEDC_TIMER_0, // Using Timer 0 for wheels (Dome uses Timer 1)
        .duty_resolution  = WHEELS_LEDC_DUTY_RES,
        .freq_hz          = WHEELS_LEDC_FREQ,
        .clk_cfg          = LEDC_USE_APB_CLK // Stable peripheral clock
    };
    ESP_ERROR_CHECK(ledc_timer_config(&wheels_timer));

    // 2. Configure the 4 independent PWM channels for the H-bridge inputs
    ledc_channel_config_t ch_config = {
        .speed_mode = WHEELS_LEDC_MODE,
        .intr_type  = LEDC_INTR_DISABLE,
        .timer_sel  = LEDC_TIMER_0,
        .hpoint     = 0,
        .duty       = 0 // Start stopped
    };

    // Bind Left Motor Pins
    ch_config.channel = LEDC_CHAN_LEFT_INT1;  ch_config.gpio_num = GPIO_LEFT_INT1;
    ESP_ERROR_CHECK(ledc_channel_config(&ch_config));
    ch_config.channel = LEDC_CHAN_LEFT_INT2;  ch_config.gpio_num = GPIO_LEFT_INT2;
    ESP_ERROR_CHECK(ledc_channel_config(&ch_config));

    // Bind Right Motor Pins
    ch_config.channel = LEDC_CHAN_RIGHT_INT3; ch_config.gpio_num = GPIO_RIGHT_INT3;
    ESP_ERROR_CHECK(ledc_channel_config(&ch_config));
    ch_config.channel = LEDC_CHAN_RIGHT_INT4; ch_config.gpio_num = GPIO_RIGHT_INT4;
    ESP_ERROR_CHECK(ledc_channel_config(&ch_config));

    ESP_LOGI("WHEELS", "Drive wheels initialized at 5kHz PWM resolution.");
}

//helper function to update pwm 
void set_motor_channel_speed(ledc_channel_t channel, uint8_t speed) {
    ESP_ERROR_CHECK(ledc_set_duty(WHEELS_LEDC_MODE, channel, speed));
    ESP_ERROR_CHECK(ledc_update_duty(WHEELS_LEDC_MODE, channel));
}


//differential drive function
void drive_wheels(int16_t left_speed, int16_t right_speed) {
    //Left Motor (A)
    if (left_speed >= 0) {
        if (left_speed > 255) left_speed = 255;
        set_motor_channel_speed(LEDC_CHAN_LEFT_INT1, (uint8_t)left_speed);
        set_motor_channel_speed(LEDC_CHAN_LEFT_INT2, 0); // Ground the other side
    } else {
        left_speed = -left_speed; // Convert to positive magnitude
        if (left_speed > 255) left_speed = 255;
        set_motor_channel_speed(LEDC_CHAN_LEFT_INT1, 0);
        set_motor_channel_speed(LEDC_CHAN_LEFT_INT2, (uint8_t)left_speed);
    }

    //Control Right Motor (B)
    if (right_speed >= 0) {
        if (right_speed > 255) right_speed = 255;
        set_motor_channel_speed(LEDC_CHAN_RIGHT_INT3, (uint8_t)right_speed);
        set_motor_channel_speed(LEDC_CHAN_RIGHT_INT4, 0); // Ground the other side
    } else {
        right_speed = -right_speed;
        if (right_speed > 255) right_speed = 255;
        set_motor_channel_speed(LEDC_CHAN_RIGHT_INT3, 0);
        set_motor_channel_speed(LEDC_CHAN_RIGHT_INT4, (uint8_t)right_speed);
    }
}

//translation function for target degree to pwm duty count
void write_servo_angle(uint8_t degree)
{
    //dont let degree exceed 180
    if (degree>180) degree = 180;

    //scales duty range
    uint32_t target_duty = SERVO_MIN_DUTY + ((degree*(SERVO_MAX_DUTY-SERVO_MIN_DUTY))/180);
    ESP_ERROR_CHECK(ledc_set_duty(SERVO_LEDC_MODE, SERVO_CHANNEL, target_duty));
    ESP_ERROR_CHECK(ledc_update_duty(SERVO_LEDC_MODE, SERVO_CHANNEL));

    //print out angle to terminal
    ESP_LOGI(TAG, "Dome rotated to: %d degrees (Duty: %lu)", degree, target_duty);
}

//servo steps to incrementally move servo at a defined speed
void servo_steps(void *pvParameters)
{

    while(1)
    {

        //until current angle is target angle, increment the angle by degrees per step
        if(g_current_angle != g_target_angle)
        {
            if(g_current_angle < g_target_angle)
            {
                g_current_angle += g_degrees_per_step;
                if (g_current_angle > g_target_angle) g_current_angle = g_target_angle;
            }

            else if (g_current_angle > g_target_angle)
            {
                g_current_angle -= g_degrees_per_step;
                if (g_current_angle < g_target_angle) g_current_angle = g_target_angle;
            }

            write_servo_angle((uint8_t)g_current_angle);
        }

        //delay the servo steps by a delay amount
        vTaskDelay(pdMS_TO_TICKS(g_step_delay_ms));
    }
}

//get target degree and speed and define them into a target angle and degres pet step
void set_dome_angle(uint8_t target_degree, float speed)
{
    if (target_degree>180) target_degree = 180;

    g_degrees_per_step = speed;
    g_target_angle = (float)target_degree;

    ESP_LOGI(TAG, "Dome Angle %d, Speed: %.1f)", target_degree, speed);
}

//FreeRTOS task function that listens to text commands over USB serial terminal or web page
void command_task(void *pvParameters) {

    //character buffer
    char rx_buffer[128];
    int rx_index = 0; 
    
    //print out possible commands that can be used in terminal or will be sent from web page
    ESP_LOGI(TAG, "Command interface ready.");
    ESP_LOGI(TAG, "Commands: 'drive <L> <R>', 'stop', 'dome <angle> <speed>', 'play <folder> <track> <vol>'");


    //always polling
    while (1) {
        int c = getchar(); 
        
        if (c != EOF) { 
            
            //check for new line or return meaning end of command
            if (c == '\n' || c == '\r') {
                
                if (rx_index > 0) { 
                    rx_buffer[rx_index] = '\0'; 
                    
                    ESP_LOGI(TAG, "Executing: '%s'", rx_buffer);

                    //PARSER LOGIC
                    int left, right, angle, folder, track, volume;
                    float speed; // Need a float for the servo speed

                    // 1. "drive 150 150"
                    if (sscanf(rx_buffer, "drive %d %d", &left, &right) == 2) {
                        drive_wheels(left, right);
                    } 
                    // 2. "stop"
                    else if (strcmp(rx_buffer, "stop") == 0) {
                        drive_wheels(0, 0);
                    }
                    // 3a. "dome 45 1.5" (Angle AND Speed provided)
                    else if (sscanf(rx_buffer, "dome %d %f", &angle, &speed) == 2) {
                        set_dome_angle(angle, speed);
                    }
                    // 3b. "dome 45" (Only Angle provided - uses default speed 3.0)
                    else if (sscanf(rx_buffer, "dome %d", &angle) == 1) {
                        set_dome_angle(angle, 3.0f);
                    }
                    // 4a. "play 1 2 25" (Folder, Track, AND Volume provided)
                    else if (sscanf(rx_buffer, "play %d %d %d", &folder, &track, &volume) == 3) {
                        play_sound(folder, track, volume); 
                    }
                    // 4b. "play 1 2" (Only Folder/Track provided - uses default volume 10)
                    else if (sscanf(rx_buffer, "play %d %d", &folder, &track) == 2) {
                        play_sound(folder, track, 10); 
                    }
                    else {
                        ESP_LOGW(TAG, "Unknown command! Check spelling.");
                    }

                    rx_index = 0; 
                }
            } 
            else if (rx_index < sizeof(rx_buffer) - 1) {
                rx_buffer[rx_index] = (char)c;
                rx_index++;
            }
        }
        
        vTaskDelay(pdMS_TO_TICKS(10)); 
    }
}

//HTTPS get request handler for root directory
static esp_err_t root_get_handler(httpd_req_t *req) {
    httpd_resp_set_type(req, "text/html");
    return httpd_resp_send(req, index_html, HTTPD_RESP_USE_STRLEN);
}

//get handler for command strings from phone gui
static esp_err_t cmd_get_handler(httpd_req_t *req) {
    char buf[100];
    //check if request contains query parameters
    if (httpd_req_get_url_query_str(req, buf, sizeof(buf)) == ESP_OK) {
        char command_string[64];

        //extract key value
        if (httpd_query_key_value(buf, "c", command_string, sizeof(command_string)) == ESP_OK) {
            
            char decoded[64] = {0};
            int d = 0;

            //decode url encoding sequence
            for(int i = 0; i < strlen(command_string); i++) {
                if(command_string[i] == '%' && command_string[i+1] == '2' && command_string[i+2] == '0') {
                    decoded[d++] = ' ';
                    i += 2; 
                } else if (command_string[i] == '+') {
                    decoded[d++] = ' ';
                } else {
                    decoded[d++] = command_string[i];
                }
            }

            //print decoded command
            ESP_LOGI(TAG, "Web Command Received: %s", decoded);

            //parse decoded into correct commands
            int left, right, angle, folder, track, volume;
            float speed;

            if (sscanf(decoded, "drive %d %d", &left, &right) == 2) drive_wheels(left, right);
            else if (strcmp(decoded, "stop") == 0) drive_wheels(0, 0);
            else if (sscanf(decoded, "dome %d %f", &angle, &speed) == 2) set_dome_angle(angle, speed);
            else if (sscanf(decoded, "play %d %d %d", &folder, &track, &volume) == 3) play_sound(folder, track, volume);
        }
    }
    return httpd_resp_sendstr(req, "OK");
}

//function to start embedded HTTP web server on port 80
static httpd_handle_t start_webserver(void) {
    httpd_handle_t server = NULL;
    httpd_config_t config = HTTPD_DEFAULT_CONFIG();

    if (httpd_start(&server, &config) == ESP_OK) {
        httpd_uri_t root = { .uri = "/", .method = HTTP_GET, .handler = root_get_handler, .user_ctx = NULL };
        httpd_register_uri_handler(server, &root);

        httpd_uri_t cmd = { .uri = "/cmd", .method = HTTP_GET, .handler = cmd_get_handler, .user_ctx = NULL };
        httpd_register_uri_handler(server, &cmd);
    }
    return server;
}

//init wifi access point (AP) mode
static void wifi_init_softap(void) {
    esp_netif_init();
    esp_event_loop_create_default();
    esp_netif_create_default_wifi_ap();

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    esp_wifi_init(&cfg);

    wifi_config_t wifi_config = {
        .ap = {
            .ssid = "R2D2_WIFI",
            .ssid_len = strlen("R2D2_WIFI"),
            .channel = 1,
            .password = "astromech", // Password must be 8+ characters
            .max_connection = 4,
            .authmode = WIFI_AUTH_WPA2_PSK
        },
    };

    esp_wifi_set_mode(WIFI_MODE_AP);
    esp_wifi_set_config(WIFI_IF_AP, &wifi_config);
    esp_wifi_start();

    ESP_LOGI(TAG, "Wi-Fi AP started. Connect to 'R2D2_WIFI' with password 'astromech'");
}

//main function
void app_main(void)
{
    // Initialize Non-Volatile Storage (Required for Wi-Fi to save its calibration data)
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
      ESP_ERROR_CHECK(nvs_flash_erase());
      ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    //Boot up Network and Web Server
    wifi_init_softap();
    start_webserver();

    //Initialize Hardware
    init_uart_df();
    init_servo();
    init_wheels();

    vTaskDelay(pdMS_TO_TICKS(1000)); 

    //Launch Background Tasks
    xTaskCreate(servo_steps, "servo_pacer", 2048, NULL, 5, NULL);
    xTaskCreate(command_task, "command_listener", 4096, NULL, 5, NULL); // Keep this so you can still use the USB terminal too!

    //to read the correct IP
    ESP_LOGI(TAG, "SYSTEM ONLINE. Go to http://192.168.4.1 on your phone.");

    while(1)
    {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}