/*!
    \file    app_confirm.c
    \brief   P4: promote pending trial image to official active bank
*/

#include "gd32h73x_75x.h"
#include "../inc/app_confirm.h"
#include "../inc/param.h"

int32_t app_confirm_boot(void)
{
    param_record_t rec;

    if (param_load(&rec) != PARAM_OK) {
        return -1;
    }

    /* Already official — idempotent no-op (e.g. second power-on after confirm) */
    if (rec.state == STATE_IDLE) {
        return 0;
    }

    if ((rec.state != STATE_PENDING_BOOT) && (rec.state != STATE_CONFIRMING)) {
        return -1;
    }

    if ((rec.pending_bank != PARAM_BANK_A) && (rec.pending_bank != PARAM_BANK_B)) {
        return -1;
    }

    rec.active_bank    = rec.pending_bank;
    rec.pending_bank   = PARAM_PENDING_NONE;
    rec.state          = STATE_IDLE;
    rec.boot_try_count = 0U;
    rec.rollback_flag  = 0U;

    /* D-cache off around FMC — same sticky hang seen in BL param_save */
    SCB_CleanDCache();
    SCB_DisableDCache();
    if (param_save(&rec) != PARAM_OK) {
        SCB_EnableDCache();
        return -1;
    }
    SCB_EnableDCache();

    return 0;
}