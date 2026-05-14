# Install script for directory: /home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include

# Set the install prefix
if(NOT DEFINED CMAKE_INSTALL_PREFIX)
  set(CMAKE_INSTALL_PREFIX "/usr/local")
endif()
string(REGEX REPLACE "/$" "" CMAKE_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")

# Set the install configuration name.
if(NOT DEFINED CMAKE_INSTALL_CONFIG_NAME)
  if(BUILD_TYPE)
    string(REGEX REPLACE "^[^A-Za-z0-9_]+" ""
           CMAKE_INSTALL_CONFIG_NAME "${BUILD_TYPE}")
  else()
    set(CMAKE_INSTALL_CONFIG_NAME "")
  endif()
  message(STATUS "Install configuration: \"${CMAKE_INSTALL_CONFIG_NAME}\"")
endif()

# Set the component getting installed.
if(NOT CMAKE_INSTALL_COMPONENT)
  if(COMPONENT)
    message(STATUS "Install component: \"${COMPONENT}\"")
    set(CMAKE_INSTALL_COMPONENT "${COMPONENT}")
  else()
    set(CMAKE_INSTALL_COMPONENT)
  endif()
endif()

# Is this installation the result of a crosscompile?
if(NOT DEFINED CMAKE_CROSSCOMPILING)
  set(CMAKE_CROSSCOMPILING "TRUE")
endif()

# Set path to fallback-tool for dependency-resolution.
if(NOT DEFINED CMAKE_OBJDUMP)
  set(CMAKE_OBJDUMP "/home/shiv/.espressif/tools/xtensa-esp32s3-elf/esp-2022r1-11.2.0/xtensa-esp32s3-elf/bin/xtensa-esp32s3-elf-objdump")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/mbedtls" TYPE FILE PERMISSIONS OWNER_READ OWNER_WRITE GROUP_READ WORLD_READ FILES
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/aes.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/aria.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/asn1.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/asn1write.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/base64.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/bignum.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/build_info.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/camellia.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/ccm.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/chacha20.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/chachapoly.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/check_config.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/cipher.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/cmac.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/compat-2.x.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/config_psa.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/constant_time.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/ctr_drbg.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/debug.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/des.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/dhm.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/ecdh.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/ecdsa.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/ecjpake.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/ecp.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/entropy.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/error.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/gcm.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/hkdf.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/hmac_drbg.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/legacy_or_psa.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/lms.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/mbedtls_config.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/md.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/md5.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/memory_buffer_alloc.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/net_sockets.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/nist_kw.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/oid.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/pem.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/pk.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/pkcs12.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/pkcs5.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/pkcs7.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/platform.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/platform_time.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/platform_util.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/poly1305.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/private_access.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/psa_util.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/ripemd160.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/rsa.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/sha1.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/sha256.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/sha512.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/ssl.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/ssl_cache.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/ssl_ciphersuites.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/ssl_cookie.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/ssl_ticket.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/threading.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/timing.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/version.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/x509.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/x509_crl.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/x509_crt.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/mbedtls/x509_csr.h"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/psa" TYPE FILE PERMISSIONS OWNER_READ OWNER_WRITE GROUP_READ WORLD_READ FILES
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/psa/crypto.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/psa/crypto_builtin_composites.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/psa/crypto_builtin_primitives.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/psa/crypto_compat.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/psa/crypto_config.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/psa/crypto_driver_common.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/psa/crypto_driver_contexts_composites.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/psa/crypto_driver_contexts_primitives.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/psa/crypto_extra.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/psa/crypto_platform.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/psa/crypto_se_driver.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/psa/crypto_sizes.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/psa/crypto_struct.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/psa/crypto_types.h"
    "/home/shiv/esp/esp-idf/components/mbedtls/mbedtls/include/psa/crypto_values.h"
    )
endif()

string(REPLACE ";" "\n" CMAKE_INSTALL_MANIFEST_CONTENT
       "${CMAKE_INSTALL_MANIFEST_FILES}")
if(CMAKE_INSTALL_LOCAL_ONLY)
  file(WRITE "/home/shiv/esp/r2d2_main/build/esp-idf/mbedtls/mbedtls/include/install_local_manifest.txt"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")
endif()
