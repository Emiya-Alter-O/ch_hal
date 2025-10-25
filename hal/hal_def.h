#ifndef HAL_DEF_H
#define HAL_DEF_H

#include <stdint.h>
#include <string.h>
#include <stdlib.h>

#include "hal_cfg.h"

#ifdef CH32V3xx
#include "ch32v30x.h"
#endif






#if HAL_ASSERT_ENABLE == 1
    #define HAL_ASSERT(expr) ((expr) ? (void)0U : assert_failed((uint8_t *)__FILE__, __LINE__))
#else
    #define HAL_ASSERT(expr)      ((void)0)
#endif

#define ARRAY_LEN(x)            (sizeof(x)/sizeof((x)[0]))

typedef enum
{
    HAL_OK     = 0,
    HAL_DEV_NOEXIST,
    HAL_TXPIN_NOEXIST,
    HAL_RXPIN_NOEXIST

    HAL_WRITE_OVERLEN,
    HAL_WRITE_BUSY,

    HAL_READ_NODATA
}hal_result_t;

typedef enum
{
    HAL_DMA_IDLE = 0,
    HAL_DMA_BUSY
}hal_dma_state_t;

typedef enum
{
    A0 = 0,A1,A2,A3,A4,A5,A6,A7,A8,A9,A10,A11,A12,A13,A14,A15,
    B0,B1,B2,B3,B4,B5,B6,B7,B8,B9,B10,B11,B12,B13,B14,B15,
    C0,C1,C2,C3,C4,C5,C6,C7,C8,C9,C10,C11,C12,C13,C14,C15,
    D0,D1,D2,D3,D4,D5,D6,D7,D8,D9,D10,D11,D12,D13,D14,D15,
    E0,E1,E2,E3,E4,E5,E6,E7,E8,E9,E10,E11,E12,E13,E14,E15,

    PIN_MAX,
}hal_pin_t;

typedef enum
{
    dma1_ch1 = 1,  dma1_ch2, dma1_ch3, dma1_ch4, dma1_ch5, dma1_ch6, dma1_ch7,
    dma2_ch1 = 12, dma2_ch2, dma2_ch3, dma2_ch4, dma2_ch5, dma2_ch6, dma2_ch7, dma2_ch8, dma2_ch9, dma2_ch10, dma2_ch11,

    DMA_MAX,
}hal_dmax_t;

typedef struct
{
    DMA_Channel_TypeDef *const base;
    __IO hal_dma_state_t     state;
}hal_dma_t;

#include "hal_basic.h"

#endif // HAL_DEF_H
