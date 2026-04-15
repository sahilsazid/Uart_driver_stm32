#include "stm32f446xx.h"

uint8_t receiveUart(void);

void transmitUart(uint8_t data);

void uart_init();

void uart_config();

void uart_send_string(const char *str);