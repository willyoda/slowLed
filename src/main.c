/*!
    \file    main.c
    \brief   running LED

    \version 2026-07-31, V2.3.0, demo for GD32H73x_75x
*/

/*
    Copyright (c) 2026 GigaDevice Semiconductor Inc.

    Redistribution and use in source and binary forms, with or without modification, 
are permitted provided that the following conditions are met:

    1. Redistributions of source code must retain the above copyright notice, this 
       list of conditions and the following disclaimer.
    2. Redistributions in binary form must reproduce the above copyright notice, 
       this list of conditions and the following disclaimer in the documentation 
       and/or other materials provided with the distribution.
    3. Neither the name of the copyright holder nor the names of its contributors 
       may be used to endorse or promote products derived from this software without 
       specific prior written permission.

    THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" 
AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED 
WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. 
IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, 
INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT 
NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR 
PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, 
WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) 
ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY 
OF SUCH DAMAGE.
*/

#include "gd32h73x_75x.h"
#include "systick.h"
#include "app_confirm.h"
#include "app_status.h"

/*!
    \brief      enable the CPU Chache
    \param[in]  none
    \param[out] none
    \retval     none
*/
static void cache_enable(void)
{
    /* Enable I-Cache */
    SCB_EnableICache();

    /* Enable D-Cache */
    SCB_EnableDCache();
}

/*!
    \brief      main function
    \param[in]  none
    \param[out] none
    \retval     none
*/
int main(void)
{
    /* Earliest alive markers (before cache / confirm) */
    rcu_periph_clock_enable(RCU_GPIOC);
    gpio_mode_set(GPIOC, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO_PIN_6 | GPIO_PIN_7 | GPIO_PIN_8 | GPIO_PIN_9);
    gpio_output_options_set(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_60MHZ, GPIO_PIN_6 | GPIO_PIN_7 | GPIO_PIN_8 | GPIO_PIN_9);
    gpio_bit_reset(GPIOC, GPIO_PIN_6 | GPIO_PIN_7 | GPIO_PIN_8 | GPIO_PIN_9);
    gpio_bit_set(GPIOC, GPIO_PIN_9); /* LED4 on = reached App main */

    app_status_uart_init();
    /* raw marker even if param_load later fails */
    {
        const char *m = "APP_MAIN\r\n";
        while (*m != '\0') {
            while (usart_flag_get(USART0, USART_FLAG_TBE) == RESET) {
            }
            usart_data_transmit(USART0, (uint16_t)*m++);
        }
    }
    app_status_print_banks();

    /* raw markers around cache enable — poll-driven, cache independent */
    {
        const char *m = "BEFORE_CACHE\r\n";
        while (*m != '\0') {
            while (usart_flag_get(USART0, USART_FLAG_TBE) == RESET) {
            }
            usart_data_transmit(USART0, (uint16_t)*m++);
        }
    }
    /* EXP-C: drop any BL-residual I-Cache lines before App enables cache */
    SCB_InvalidateICache();
    /* enable the CPU Cache */
    cache_enable();
    {
        const char *m = "AFTER_CACHE\r\n";
        while (*m != '\0') {
            while (usart_flag_get(USART0, USART_FLAG_TBE) == RESET) {
            }
            usart_data_transmit(USART0, (uint16_t)*m++);
        }
    }
    /* configure systick */
    systick_config();
    {
        const char *m = "AFTER_SYSTICK\r\n";
        while (*m != '\0') {
            while (usart_flag_get(USART0, USART_FLAG_TBE) == RESET) {
            }
            usart_data_transmit(USART0, (uint16_t)*m++);
        }
    }

    /*
     * P4 / ⑲: trial boot reached App — promote pending to active.
     */
    if (app_confirm_boot() != 0) {
        /* keep running; status line above already showed PENDING */
    } else {
        app_status_print_banks();
    }
    {
        const char *m = "AFTER_CONFIRM\r\n";
        while (*m != '\0') {
            while (usart_flag_get(USART0, USART_FLAG_TBE) == RESET) {
            }
            usart_data_transmit(USART0, (uint16_t)*m++);
        }
    }

    while(1){
        {
            const char *m = "IN_LOOP\r\n";
            while (*m != '\0') {
                while (usart_flag_get(USART0, USART_FLAG_TBE) == RESET) {
                }
                usart_data_transmit(USART0, (uint16_t)*m++);
            }
        }
        /* turn on LED1, turn off LED4 */
        // gpio_bit_set(GPIOC, GPIO_PIN_6);
        // gpio_bit_reset(GPIOC, GPIO_PIN_9);
        // delay_1ms(500);

        // /* turn on LED2, turn off LED1 */
        // gpio_bit_set(GPIOC, GPIO_PIN_7);
        // gpio_bit_reset(GPIOC, GPIO_PIN_6);
        // delay_1ms(500);

        // /* turn on LED3, turn off LED2 */
        // gpio_bit_set(GPIOC, GPIO_PIN_8);
        // gpio_bit_reset(GPIOC, GPIO_PIN_7);
        // delay_1ms(500);

        /* LED4 on/off 500ms — App B marker */
        gpio_bit_set(GPIOC, GPIO_PIN_9);
        delay_1ms(500);
        gpio_bit_reset(GPIOC, GPIO_PIN_9);
        delay_1ms(500);
    }
}
