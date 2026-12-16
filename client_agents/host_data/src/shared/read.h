#ifndef READ_H
#define READ_H

#include <stdint.h>
uint16_t read_u16(const uint8_t *data);

uint32_t read_u32(const uint8_t *data);

uint64_t read_u64(const uint8_t *data);

#endif