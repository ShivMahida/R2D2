#ifndef R2D2_AUDIO_H
#define R2D2_AUDIO_H

#include <stdint.h>

void init_uart_df(void);
void play_sound(uint8_t folder, uint8_t track, uint8_t volume);

#endif