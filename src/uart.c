#include<stm32f446xx.h>

/*Procedure:
1. Enable the USART by writing the UE bit in USART_CR1 register to 1.
2. Program the M bit in USART_CR1 to define the word length.
3. Program the number of stop bits in USART_CR2.
4. Select DMA enable (DMAT) in USART_CR3 if Multi buffer Communication is to take
place. Configure the DMA register as explained in multibuffer communication. */

uint8_t receiveUart(void)
{
    uint8_t rxData = 0;

    while (!(USART1->SR & USART_SR_RXNE)); // Wait for RXNE bit to be set
    rxData = USART1->DR;

    return rxData;
}

void uart_send_string(const char *str)
{
    // Loop until the end of the string (null terminator)
    while (*str)
    {
        transmitUart(*str++);
    }
}

void transmitUart(uint8_t data)
{
    while(!(USART1->SR & USART_SR_TXE));

    USART1->DR = data;
}

void uart_init()
{
 RCC->AHB1ENR|=RCC_AHB1ENR_GPIOAEN; //Enabling GPIOA Clock Access
 
 GPIOA->MODER &= ~(3 << (9 * 2));
 GPIOA->MODER|=GPIO_MODER_MODE9_1; //Configuring PA9 as alternate function register
 GPIOA->MODER|=GPIO_MODER_MODE10_1; //Configuring PA10 as alternate function register 

 GPIOA->AFR[1]&=~(7<<4);
 GPIOA->AFR[1]|=(7<<4); //Configuring AF7 for PA9

 GPIOA->AFR[1]&=~(7<<8);
 GPIOA->AFR[1]|=(7<<8); //Configuring AF7 for PA10
 
}

void uart_config()
{

    RCC->APB2ENR |= RCC_APB2ENR_USART1EN; //Enabling clock for USART1


    USART1->CR1&=~(USART_CR1_M|    //8 data bits and 1 start bit 
                USART_CR1_OVER8|  // oversampling by 16
                0x1F<<4|         // To disable all the interrupts
                USART_CR1_PCE|  // Not enabling the parity
                USART_CR1_TE|  // Do not enable transmitter yet
                USART_CR1_RE| // Do not enable receiver yet
                USART_CR1_UE // Do not enable UART yet
            );

    USART1->CR3|=(USART_CR3_ONEBIT); //ONE SAMPLE 

    USART1->BRR|=139; // 139 FOR THE BAUDRATE OF 115200 WITH CLOCK FREQUENCY OF 16MHz

    USART1->CR1|=(USART_CR1_TE|USART_CR1_RE|USART_CR1_UE); // ENABLE UART TX AND RX



}



