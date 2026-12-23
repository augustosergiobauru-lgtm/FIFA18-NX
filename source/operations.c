#include <stdint.h>
uint32_t add32(uint32_t a,uint32_t b){return a+b;}
uint32_t sub32(uint32_t a,uint32_t b){return a-b;}
uint32_t xor32(uint32_t a,uint32_t b){return a^b;}
uint32_t and32(uint32_t a,uint32_t b){return a&b;}
uint32_t or32(uint32_t a,uint32_t b){return a|b;}
uint32_t mul32(uint32_t a,uint32_t b){return a*b;}
uint32_t read_be32(const uint8_t *p){return ((uint32_t)p[0]<<24)|((uint32_t)p[1]<<16)|((uint32_t)p[2]<<8)|p[3];}
