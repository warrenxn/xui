/*
 * @Description: 
 * @Autor: warren xu
 * @Date: 2025-08-22 13:19:52
 * @LastEditors: warren xu
 * @LastEditTime: 2025-08-28 09:59:38
 */
#ifndef __XUI_FRONT_H__
#define __XUI_FRONT_H__

#ifdef __cplusplus 
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#include "base/inc/xui_config.h"
#include "base/inc/xui_base.h"

struct xui_front_ex{
    const struct xui_size size;
    const uint32_t* unicodes;       // need to be sorted in ascending order
    const uint8_t* bitmaps;
    const uint32_t count;
};

struct xui_front{
    const struct xui_size half_size;
    bool (*half_front_get_bitmap)(const struct xui_front* front, uint32_t unicode, struct xui_bitmap* bitmap);
    bool (*full_front_get_bitmap)(const struct xui_front* front, uint32_t unicode, struct xui_bitmap* bitmap);
    const struct xui_front_ex* half_front_ex;
    const struct xui_front_ex* full_front_ex;
};

#if(XUI_FRONT_12X8_ENABLE)
extern struct xui_front XUI_FRONT_12X8;
#endif
#if(XUI_FRONT_12X12_ENABLE)
extern struct xui_front XUI_FRONT_12X12;
#endif

bool xui_front_half_ex_bind(struct xui_front* front, const struct xui_front_ex* front_ex);
bool xui_front_full_ex_bind(struct xui_front* front, const struct xui_front_ex* front_ex);

#ifdef __cplusplus 
}
#endif

#endif
