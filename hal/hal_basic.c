#include "hal_def.h"

GPIO_TypeDef *const hal_port_table[] = 
{
    GPIOA,
    GPIOB,
    GPIOC,
    GPIOD,
    GPIOE
};

const uint32_t hal_port_rcc_table[] = 
{
    RCC_APB2Periph_GPIOA,
    RCC_APB2Periph_GPIOB,
    RCC_APB2Periph_GPIOC,
    RCC_APB2Periph_GPIOD,
    RCC_APB2Periph_GPIOE
};

const uint16_t hal_pin_table[] = 
{
    GPIO_Pin_0,
    GPIO_Pin_1,
    GPIO_Pin_2,
    GPIO_Pin_3,
    GPIO_Pin_4,
    GPIO_Pin_5,
    GPIO_Pin_6,
    GPIO_Pin_7,
    GPIO_Pin_8,
    GPIO_Pin_9,
    GPIO_Pin_10,
    GPIO_Pin_11,
    GPIO_Pin_12,
    GPIO_Pin_13,
    GPIO_Pin_14,
    GPIO_Pin_15
};

hal_dma_t hal_dma_table[2][12] = 
{
    {
        {},
        {.base = DMA1_Channel1},
        {.base = DMA1_Channel2},
        {.base = DMA1_Channel3},
        {.base = DMA1_Channel4},
        {.base = DMA1_Channel5},
        {.base = DMA1_Channel6},
        {.base = DMA1_Channel7}
    },

    {
        {},
        {.base = DMA2_Channel1},
        {.base = DMA2_Channel2},
        {.base = DMA2_Channel3},
        {.base = DMA2_Channel4},
        {.base = DMA2_Channel5},
        {.base = DMA2_Channel6},
        {.base = DMA2_Channel7},
        {.base = DMA2_Channel8},
        {.base = DMA2_Channel9},
        {.base = DMA2_Channel10},
        {.base = DMA2_Channel11},
    }
};

const uint32_t hal_dmairq_table[][4] = 
{
    {},
    {DMA1_IT_GL1, DMA1_IT_TC1, DMA1_IT_HT1, DMA1_IT_TE1},
    {DMA1_IT_GL2, DMA1_IT_TC2, DMA1_IT_HT2, DMA1_IT_TE2},
    {DMA1_IT_GL3, DMA1_IT_TC3, DMA1_IT_HT3, DMA1_IT_TE3},
    {DMA1_IT_GL4, DMA1_IT_TC4, DMA1_IT_HT4, DMA1_IT_TE4},
    {DMA1_IT_GL5, DMA1_IT_TC5, DMA1_IT_HT5, DMA1_IT_TE5},
    {DMA1_IT_GL6, DMA1_IT_TC6, DMA1_IT_HT6, DMA1_IT_TE6},
    {DMA1_IT_GL7, DMA1_IT_TC7, DMA1_IT_HT7, DMA1_IT_TE7}
};

void hal_dma_irqhandler(hal_dmax_t dmax)
{
    if(DMA_GetITStatus(hal_dmairq_table[dmax][1]) == SET)
    {
        hal_dma_table[dmax/12][dmax%12].state = HAL_DMA_IDLE;
        DMA_ClearITPendingBit(hal_dmairq_table[dmax][1]);
    }
}

void assert_failed(uint8_t *file, uint32_t line)
{
}