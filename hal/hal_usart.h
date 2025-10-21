#ifndef HAL_USART_H
#define HAL_USART_H


#include "hal_def.h"

#define USART_BUFFER_SIZE 1024

typedef enum
{
    HAL_USART1 = 1,
    HAL_USART2,
    HAL_USART3,
    HAL_USART_MAX,
}hal_usartx_t;

typedef struct
{
    hal_usartx_t    id;
    USART_TypeDef   *base;
    uint8_t         tx_buf[USART_BUFFER_SIZE];
    uint16_t        tx_write_ptr;
    hal_dma_t       *tx_dma;
    hal_dma_t       *rx_dma;
    uint8_t         rx_buf[2][USART_BUFFER_SIZE/2];
    uint16_t        rx_len[2];
    uint8_t         rx_index;
}hal_dev_usart_t;

typedef struct 
{
    hal_dev_usart_t *pdev_usart;
    void            *next;
}hal_dev_usart_list_t;

extern hal_dev_usart_t  *new_dev_usart(hal_usartx_t usart);
extern hal_result_t     hal_usart_init(hal_dev_usart_t *pdev, hal_pin_t tx_pin, hal_pin_t rx_pin, uint32_t baudrate);
extern hal_result_t     hal_usart_write(hal_dev_usart_t *pdev, char *buf, int size);
extern hal_result_t     hal_usart_read(hal_dev_usart_t *pdev, char *buf, uint16_t *size);
extern void             hal_usart_flush_all(void);
extern void             hal_usart_irqhandler(hal_dev_usart_t *pdev);
#endif // HAL_USART_H 
