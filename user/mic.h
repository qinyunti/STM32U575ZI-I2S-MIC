#ifndef MIC_H
#define MIC_H

#ifdef __cplusplus
extern "C" {
#endif
  
#include <stdint.h>

void mic_init(void);
uint32_t mic_fifo_out(uint8_t* buffer, uint32_t len);
uint32_t mic_uacfifo_len(void);

#ifdef __cplusplus
}
#endif

#endif


