/*!
    \file    app_status.h
    \brief   UART status line: ACTIVE / PENDING / STATE (same pins as BL CH340)
*/

#ifndef APP_STATUS_H
#define APP_STATUS_H

#include <stdint.h>

/* USART0 PB14/PB15 AF4, 115200-8-N-1 — match BL_min download UART */
void app_status_uart_init(void);

/* Read param and print one status line, prefixed with [tag] to tell
 * the before-confirm (1) and after-confirm (2) prints apart.
 * Safe if param_load fails. */
void app_status_print_banks(uint8_t tag);

#endif /* APP_STATUS_H */
