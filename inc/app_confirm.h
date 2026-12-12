/*!
    \file    app_confirm.h
    \brief   P4: App promotes pending bank to active after a successful trial boot
*/

#ifndef APP_CONFIRM_H
#define APP_CONFIRM_H

#include <stdint.h>

/*
 * Call after critical init succeeds (not on the first line of main).
 * Only acts when state is PENDING_BOOT or CONFIRMING.
 * Returns 0 on success / already IDLE (nothing to do), -1 on error.
 */
int32_t app_confirm_boot(void);

#endif /* APP_CONFIRM_H */