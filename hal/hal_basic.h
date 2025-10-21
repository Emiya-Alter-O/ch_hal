#ifndef HAL_BASIC_H
#define HAL_BASIC_H

#define HAL_GET_GPIO_PORT(pin)   (hal_port_table[pin/16])
#define HAL_GET_GPIO_RCC(pin)    (hal_port_rcc_table[pin/16])
#define HAL_GET_GPIO_PIN(pin)    (hal_pin_table[pin%16])
#define HAL_PIN_ALL              (GPIO_Pin_All)

extern hal_dma_t hal_dma_table[2][12];

extern GPIO_TypeDef *const hal_port_table[];
extern const uint32_t hal_port_rcc_table[];
extern const uint16_t hal_pin_table[];

extern void hal_dma_irqhandler(hal_dmax_t dmax);
extern void assert_failed(uint8_t *file, uint32_t line);

#endif // HAL_BASIC_H