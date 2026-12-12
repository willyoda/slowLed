/*!
    \file    app_status.h
    \brief   UART status line: ACTIVE / PENDING / STATE (same pins as BL CH340)
*/

#ifndef APP_STATUS_H
#define APP_STATUS_H

/* USART0 PB14/PB15 AF4, 115200-8-N-1 — match BL_min download UART */
void app_status_uart_init(void);

/* Read param and print one status line. Safe if param_load fails. */
void app_status_print_banks(void);

#endif /* APP_STATUS_H */
