#pragma once

#include <stdio.h>
#include <stdint.h>
#include "message.h"

#define LITTLE_ENDIANNESS 'L'
#define BIG_ENDIANNESS 'B'

int16_t convert_int16(char endian, int16_t value);
int32_t convert_int32(char endian, int32_t value);
int64_t convert_int64(char endian, int64_t value);

char detect_host_endian(void);
void print_system_error(void);

int make_socket_non_blocking(int fd);
int create_socket(const char* host, int port);

