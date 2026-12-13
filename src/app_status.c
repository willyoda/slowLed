/*!
    \file    app_status.c
    \brief   print active/pending/state so the operator need not remember the bank
*/

#include "app_status.h"
#include "gd32h73x_75x.h"
#include "param.h"

#define APP_STATUS_BAUD  115200U

static void uart_putc(char c)
{
    while (usart_flag_get(USART0, USART_FLAG_TBE) == RESET) {
    }
    usart_data_transmit(USART0, (uint16_t)c);
}

static void uart_puts(const char *s)
{
    while (*s != '\0') {
        uart_putc(*s++);
    }
}

static void uart_puts_bank(uint32_t bank)
{
    if (bank == PARAM_BANK_A) {
        uart_puts("A");
    } else if (bank == PARAM_BANK_B) {
        uart_puts("B");
    } else if (bank == PARAM_PENDING_NONE) {
        uart_puts("NONE");
    } else {
        uart_puts("?");
    }
}

static void uart_puts_state(uint32_t state)
{
    switch (state) {
    case STATE_IDLE:
        uart_puts("IDLE");
        break;
    case STATE_DOWNLOADING:
        uart_puts("DOWNLOADING");
        break;
    case STATE_VERIFYING:
        uart_puts("VERIFYING");
        break;
    case STATE_PENDING_BOOT:
        uart_puts("PENDING_BOOT");
        break;
    case STATE_CONFIRMING:
        uart_puts("CONFIRMING");
        break;
    case STATE_ROLLBACK:
        uart_puts("ROLLBACK");
        break;
    default:
        uart_puts("?");
        break;
    }
}

void app_status_uart_init(void)
{
    /* Same as BL: GD32H757V-START CH340 on USART0 PB14/PB15 AF4 */
    rcu_periph_clock_enable(RCU_GPIOB);
    rcu_periph_clock_enable(RCU_USART0);

    gpio_af_set(GPIOB, GPIO_AF_4, GPIO_PIN_14 | GPIO_PIN_15);
    gpio_mode_set(GPIOB, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO_PIN_14 | GPIO_PIN_15);
    gpio_output_options_set(GPIOB, GPIO_OTYPE_PP, GPIO_OSPEED_60MHZ, GPIO_PIN_14);

    usart_deinit(USART0);
    usart_baudrate_set(USART0, APP_STATUS_BAUD);
    usart_word_length_set(USART0, USART_WL_8BIT);
    usart_stop_bit_set(USART0, USART_STB_1BIT);
    usart_parity_config(USART0, USART_PM_NONE);
    usart_hardware_flow_rts_config(USART0, USART_RTS_DISABLE);
    usart_hardware_flow_cts_config(USART0, USART_CTS_DISABLE);
    usart_transmit_config(USART0, USART_TRANSMIT_ENABLE);
    usart_receive_config(USART0, USART_RECEIVE_DISABLE);
    usart_enable(USART0);
}

static void uart_put_u8(uint8_t v)
{
    uart_putc((char)('0' + (v % 10U)));
}

void app_status_print_banks(uint8_t tag)
{
    param_record_t rec;

    uart_puts("[");
    uart_put_u8(tag);
    uart_puts("] ");
    uart_puts("APP=B ");

    if (param_load(&rec) != PARAM_OK) {
        uart_puts("PARAM=FAIL\r\n");
        return;
    }

    uart_puts("ACTIVE=");
    uart_puts_bank(rec.active_bank);
    uart_puts(" PENDING=");
    uart_puts_bank(rec.pending_bank);
    uart_puts(" STATE=");
    uart_puts_state(rec.state);
    uart_puts("\r\n");
}
