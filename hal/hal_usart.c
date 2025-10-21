#include "hal_usart.h"

#ifdef USE_HAL_USART

USART_TypeDef *const hal_usart_table[] = 
{
    NULL,
    USART1,
    USART2,
    USART3,
    UART4
};

const hal_pin_t tx_pin_table[][5] = 
{
    {},
    {5, A9, B6, B15, A6},// USART1
    {3, A2, D5},  // USART2
    {5, B10, C10, A13, D8}
};

const hal_pin_t rx_pin_table[][5] = 
{
    {},
    {5, A10, B7, A8, A7},// USART1
    {3, A3, D6},  // USART2
    {5, B11, C11, A14, D9}
};

const uint32_t usart_remap_table[][5] = 
{
    {},
    {},// USART1
    {GPIO_Remap_USART2},  // USART2
    {GPIO_PartialRemap_USART3, GPIO_PartialRemap1_USART3, GPIO_FullRemap_USART3}
};

const hal_dmax_t hal_usartdma_table[][2] = /*[tx][rx],hal_dma_table[n/12][n%12]*/
{
    {},
    {dma1_ch4, dma1_ch5},// {DMA1_Channel4, DMA1_Channel5},
    {dma1_ch7, dma1_ch6},// {DMA1_Channel7, DMA1_Channel6},
    {dma1_ch2, dma1_ch3},// {DMA1_Channel2, DMA1_Channel3},
    {dma2_ch5, dma2_ch3},// {DMA2_Channel5, DMA2_Channel3},
    {dma2_ch4, dma2_ch2},// {DMA2_Channel4, DMA2_Channel2},
    {dma2_ch6, dma2_ch7},// {DMA2_Channel6, DMA2_Channel7}
};

const IRQn_Type usart_dmairq_table[][2] = 
{
    {},
    {DMA1_Channel4_IRQn, DMA1_Channel5_IRQn},
    {DMA1_Channel7_IRQn, DMA1_Channel6_IRQn},
    {DMA1_Channel2_IRQn, DMA1_Channel3_IRQn},
    {DMA2_Channel5_IRQn, DMA2_Channel3_IRQn},
    {DMA2_Channel4_IRQn, DMA2_Channel2_IRQn},
    {DMA2_Channel6_IRQn, DMA2_Channel7_IRQn}
};

const IRQn_Type usart_irq_table[] = 
{
    0, USART1_IRQn, USART2_IRQn, USART3_IRQn
};

const uint32_t usart_rcc_table[] = 
{
    0,
    0,
    RCC_APB1Periph_USART2,
    RCC_APB1Periph_USART3,
    RCC_APB1Periph_UART4
};

static hal_dev_usart_list_t dev_usart_list_head = 
                            {
                                .pdev_usart = NULL,
                                .next = NULL
                            };

hal_dev_usart_t *new_dev_usart(hal_usartx_t usart)
{
    if(usart <1 || usart >= HAL_USART_MAX)
    {
        return NULL;
    }
    hal_dev_usart_list_t *pcur = dev_usart_list_head.next;
    for(; pcur != NULL;)
    {
        if(pcur->pdev_usart->id == usart)
        {
            return NULL;
        }
        pcur = pcur->next;
    }
    hal_dev_usart_t *pdev_usart = (hal_dev_usart_t *)malloc(sizeof(hal_dev_usart_t));
    if(pdev_usart == NULL)
    {
        return NULL;
    }

    uint8_t temp_txdma = hal_usartdma_table[usart][0]/12, temp_txdma_ch = hal_usartdma_table[usart][0]%12,
            temp_rxdma = hal_usartdma_table[usart][1]/12, temp_rxdma_ch = hal_usartdma_table[usart][1]%12;

    pdev_usart->id            = usart;
    pdev_usart->base          = hal_usart_table[usart];    
    pdev_usart->tx_write_ptr  = 0;
    pdev_usart->tx_dma        = &hal_dma_table[temp_txdma][temp_txdma_ch];
    pdev_usart->rx_dma        = &hal_dma_table[temp_rxdma][temp_rxdma_ch];
    pdev_usart->tx_dma->state = HAL_DMA_IDLE;
    pdev_usart->rx_dma->state = HAL_DMA_IDLE;
    pdev_usart->rx_len[0]     = 0;
    pdev_usart->rx_len[1]     = 0;
    pdev_usart->rx_index      = 0;

    memset(pdev_usart->tx_buf, 0, USART_BUFFER_SIZE);
    memset(pdev_usart->rx_buf, 0, USART_BUFFER_SIZE);


    pcur   = (hal_dev_usart_list_t *)malloc(sizeof(hal_dev_usart_list_t));
    if(pcur == NULL)
    {
        free(pdev_usart);
        return NULL;
    }
    pcur->pdev_usart = pdev_usart;
    pcur->next = dev_usart_list_head.next;
    dev_usart_list_head.next = pcur;

    return pdev_usart;
}

static void hal_usart_dma_init(hal_dev_usart_t *pdev)
{
    HAL_ASSERT((pdev->id >0 && pdev->id < HAL_USART_MAX));

    DMA_InitTypeDef dma_init_struct   = {0};
    NVIC_InitTypeDef nvic_init_struct = {0};

    if(pdev->id <= HAL_USART3)
    {
        RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1, ENABLE);
    }
    // else  if(pdev->id <= HAL_UART6)
    // {
    //     RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA2, ENABLE);
    // }
    // else
    // {
        
    // }

    DMA_DeInit(pdev->tx_dma->base);
    DMA_DeInit(pdev->rx_dma->base);

    dma_init_struct.DMA_PeripheralBaseAddr  = (uint32_t)(&pdev->base->DATAR);
    dma_init_struct.DMA_MemoryBaseAddr      = (uint32_t)pdev->tx_buf;
    dma_init_struct.DMA_DIR                 = DMA_DIR_PeripheralDST;
    dma_init_struct.DMA_BufferSize          = USART_BUFFER_SIZE;
    dma_init_struct.DMA_PeripheralInc       = DMA_PeripheralInc_Disable;
    dma_init_struct.DMA_MemoryInc           = DMA_MemoryInc_Enable;
    dma_init_struct.DMA_PeripheralDataSize  = DMA_PeripheralDataSize_Byte;
    dma_init_struct.DMA_MemoryDataSize      = DMA_MemoryDataSize_Byte;
    dma_init_struct.DMA_Mode                = DMA_Mode_Normal;
    dma_init_struct.DMA_Priority            = DMA_Priority_VeryHigh;
    dma_init_struct.DMA_M2M                 = DMA_M2M_Disable;

    DMA_Init(pdev->tx_dma->base, &dma_init_struct);

    dma_init_struct.DMA_MemoryBaseAddr      = (uint32_t)pdev->rx_buf[0];
    dma_init_struct.DMA_DIR                 = DMA_DIR_PeripheralSRC;
    dma_init_struct.DMA_BufferSize          = USART_BUFFER_SIZE/2;

    DMA_Init(pdev->rx_dma->base, &dma_init_struct);

    DMA_ITConfig(pdev->tx_dma->base, DMA_IT_TC, ENABLE);
    DMA_ITConfig(pdev->rx_dma->base, DMA_IT_TC, ENABLE);

    nvic_init_struct.NVIC_IRQChannel                   = usart_dmairq_table[pdev->id][1];
    nvic_init_struct.NVIC_IRQChannelPreemptionPriority = 1;
    nvic_init_struct.NVIC_IRQChannelSubPriority        = 0;
    nvic_init_struct.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&nvic_init_struct);
    nvic_init_struct.NVIC_IRQChannel                   = usart_dmairq_table[pdev->id][0];
     nvic_init_struct.NVIC_IRQChannelSubPriority       = 1;
    NVIC_Init(&nvic_init_struct);

    DMA_Cmd(pdev->rx_dma->base, ENABLE);

    return;
}

static int is_usartdev_exist(hal_dev_usart_t *pdev)
{
    hal_dev_usart_list_t *pcur = dev_usart_list_head.next;
    for(; pcur != NULL;)
    {
        if(pcur->pdev_usart == pdev)
        {
            return 1; 
        }
        pcur = pcur->next;
    }
    return 0;
}

hal_result_t hal_usart_init(hal_dev_usart_t *pdev, hal_pin_t tx_pin, hal_pin_t rx_pin, uint32_t baudrate)
{
    HAL_ASSERT(baudrate);
    HAL_ASSERT(pdev);

    uint8_t i;

    if(!is_usartdev_exist(pdev))
    {
        return HAL_DEV_NOEXIST;
    }
    
    for(i = 1; i < tx_pin_table[pdev->id][tx_pin_table[pdev->id][0]]; i++)
    {
        if(tx_pin_table[pdev->id][i] == tx_pin)
        {
            goto txpin_exist;
        }
    }
    return HAL_PIN_NOEXIST;
txpin_exist:
    //check rx pin exist
    if(rx_pin != rx_pin_table[pdev->id][i])
    {
        return HAL_PIN_NOEXIST;
    }

    hal_usart_dma_init(pdev);

    GPIO_InitTypeDef  GPIO_InitStructure  = {0};
    USART_InitTypeDef USART_InitStructure = {0};
    NVIC_InitTypeDef nvic_init_struct     = {0};

    RCC_APB2PeriphClockCmd(HAL_GET_GPIO_RCC(tx_pin) | HAL_GET_GPIO_RCC(rx_pin), ENABLE);

    if(pdev->id == HAL_USART1)
    {
        RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);
    }
    else
    {
        RCC_APB1PeriphClockCmd(usart_rcc_table[pdev->id], ENABLE);
    }

    if(i>1)
    {
        RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
        GPIO_PinRemapConfig(usart_remap_table[pdev->id][i-2], ENABLE);
    }

    GPIO_InitStructure.GPIO_Pin   = HAL_GET_GPIO_PIN(tx_pin);
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF_PP;

    GPIO_Init(HAL_GET_GPIO_PORT(tx_pin), &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin   = HAL_GET_GPIO_PIN(rx_pin);
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_IN_FLOATING;

    GPIO_Init(HAL_GET_GPIO_PORT(rx_pin), &GPIO_InitStructure);

    USART_InitStructure.USART_BaudRate            = baudrate;
    USART_InitStructure.USART_WordLength          = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits            = USART_StopBits_1;
    USART_InitStructure.USART_Parity              = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode                = USART_Mode_Tx|USART_Mode_Rx;

    USART_Init(pdev->base, &USART_InitStructure);
    USART_Cmd(pdev->base, ENABLE);
    USART_DMACmd(pdev->base, USART_DMAReq_Tx | USART_DMAReq_Rx, ENABLE);    

    USART_ITConfig(pdev->base, USART_IT_IDLE, ENABLE);

    nvic_init_struct.NVIC_IRQChannel                   = usart_irq_table[pdev->id];
    nvic_init_struct.NVIC_IRQChannelPreemptionPriority = 1;
    nvic_init_struct.NVIC_IRQChannelSubPriority        = 1;
    nvic_init_struct.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&nvic_init_struct);

    return HAL_OK;
} 
#endif

static void hal_usart_flush(hal_dev_usart_t *pdev)
{
    if(pdev->tx_dma->state == HAL_DMA_IDLE && pdev->tx_write_ptr > 0)
    {
        DMA_Cmd(pdev->tx_dma->base, DISABLE);
        DMA_SetCurrDataCounter(pdev->tx_dma->base, pdev->tx_write_ptr);
        DMA_Cmd(pdev->tx_dma->base, ENABLE);

        pdev->tx_write_ptr  = 0;
        pdev->tx_dma->state = HAL_DMA_BUSY;
    }
    return;
}

void hal_usart_flush_all(void)
{
    hal_dev_usart_list_t *pcur = dev_usart_list_head.next;
    for(; pcur != NULL;)
    {
        hal_usart_flush(pcur->pdev_usart);
        pcur = pcur->next;
    }
    return;
}

hal_result_t hal_usart_write(hal_dev_usart_t *pdev, char *buf, int size)
{
    HAL_ASSERT(size);
    HAL_ASSERT(buf);

    if(!is_usartdev_exist(pdev))
    {
        return HAL_DEV_NOEXIST;
    }

    if(pdev->tx_write_ptr + size >= USART_BUFFER_SIZE)
    {
        hal_usart_flush(pdev);
        return HAL_WRITE_OVERLEN;
    }

    if(pdev->tx_dma->state == HAL_DMA_IDLE)
    {  
        memcpy(pdev->tx_buf + pdev->tx_write_ptr, buf, size);
        pdev->tx_write_ptr  += size;
        return HAL_OK;
    }
    else
    {
        return HAL_WRITE_BUSY;
    }    
}

hal_result_t hal_usart_read(hal_dev_usart_t *pdev, char *buf, uint16_t *size)
{
    HAL_ASSERT(size);
    HAL_ASSERT(buf);

    if(!is_usartdev_exist(pdev))
    {
        return HAL_DEV_NOEXIST;
    }

    uint16_t temp_index = pdev->rx_index^0x01;
    uint16_t temp_size  = pdev->rx_len[temp_index];

    if(temp_size == 0)
    {
        *size = 0;
        return HAL_READ_NODATA;
    }

    memcpy(buf, pdev->rx_buf[temp_index], temp_size);
    *size = temp_size;
    pdev->rx_len[temp_index] = 0;

    return HAL_OK;  
}

void hal_usart_irqhandler(hal_dev_usart_t *pdev)
{
    if(USART_GetITStatus(pdev->base, USART_IT_IDLE) != RESET)
    {
        uint16_t rxlen     = (USART_BUFFER_SIZE/2 - pdev->rx_dma->base->CNTR);

        
        DMA_Cmd(pdev->rx_dma->base, DISABLE);
        DMA_SetCurrDataCounter(pdev->rx_dma->base, USART_BUFFER_SIZE/2);
        pdev->rx_len[pdev->rx_index] = rxlen;
        pdev->rx_index ^= 0x01;
        pdev->rx_dma->base->MADDR = (uint32_t)pdev->rx_buf[pdev->rx_index];
        DMA_Cmd(pdev->rx_dma->base, ENABLE);
        USART_ReceiveData(pdev->base);         
    }
}
