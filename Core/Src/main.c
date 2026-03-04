/*
 * STM32F4 PIR Motion Detection using FreeRTOS
 *
 * Board  : STM32F4 (Tested on STM32F446 / Nucleo)
 * Author : Dhairya Modi
 *
 * Features:
 * - Bare-metal register configuration
 * - FreeRTOS task scheduling
 * - PIR motion detection
 * - LED indication
 * - UART logging to PC (PuTTY)
 *
 * Hardware Connections
 * --------------------
 * PIR OUT  -> PA0
 * LED      -> PA5
 * UART TX  -> PA2
 * UART RX  -> PA3
 */

#include "stm32f4xx.h"
#include "FreeRTOS.h"
#include "task.h"

/* Task Prototypes */
void MotionTask(void *argument);
void LedTask(void *argument);

/* Global motion flag shared between tasks */
volatile uint8_t motion_flag = 0;

/* =========================================================
   UART FUNCTIONS
   ========================================================= */

void UART_SendChar(char c)
{
    while(!(USART2->SR & (1 << 7)));   // Wait until TX empty
    USART2->DR = c;
}

void UART_SendString(char *str)
{
    while(*str)
        UART_SendChar(*str++);
}

/* =========================================================
   MOTION DETECTION TASK
   ========================================================= */

void MotionTask(void *argument)
{
    while(1)
    {
        if(GPIOA->IDR & (1 << 0))      // PIR sensor HIGH
        {
            motion_flag = 1;
            UART_SendString("Motion Detected\r\n");
        }
        else
        {
            motion_flag = 0;
        }

        vTaskDelay(pdMS_TO_TICKS(200));
    }
}

/* =========================================================
   LED CONTROL TASK
   ========================================================= */

void LedTask(void *argument)
{
    while(1)
    {
        if(motion_flag)
            GPIOA->BSRR = (1 << 5);          // LED ON
        else
            GPIOA->BSRR = (1 << (5 + 16));   // LED OFF

        vTaskDelay(pdMS_TO_TICKS(50));
    }
}

/* =========================================================
   MAIN FUNCTION
   ========================================================= */

int main(void)
{

/* Enable GPIOA and USART2 clocks */

RCC->AHB1ENR |= (1 << 0);
RCC->APB1ENR |= (1 << 17);

/* Configure PA0 as input (PIR sensor) */

GPIOA->MODER &= ~(3 << 0);

/* Configure PA5 as output (LED) */

GPIOA->MODER &= ~(3 << 10);
GPIOA->MODER |=  (1 << 10);

/* Configure UART pins PA2 (TX) and PA3 (RX) */

GPIOA->MODER &= ~(0xF << 4);
GPIOA->MODER |=  (0xA << 4);

GPIOA->AFR[0] |= (0x77 << 8);

/* Configure USART2 */

USART2->BRR = 0x8B;        // 115200 baud (16 MHz clock)
USART2->CR1 |= (1 << 3);   // Enable TX
USART2->CR1 |= (1 << 13);  // Enable USART

/* Create FreeRTOS tasks */

xTaskCreate(MotionTask, "MotionTask", 256, NULL, 1, NULL);
xTaskCreate(LedTask, "LedTask", 256, NULL, 1, NULL);

/* Start scheduler */

vTaskStartScheduler();

/* Infinite loop */

while(1);

}
