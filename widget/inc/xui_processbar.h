/*
 * @Description: 
 * @Autor: warren xu
 * @Date: 2025-08-25 14:14:32
 * @LastEditors: warren xu
 * @LastEditTime: 2025-09-10 17:35:08
 */
#ifndef __XUI_PROCESSBAR_H__
#define __XUI_PROCESSBAR_H__

#ifdef __cplusplus 
extern "C" {
#endif

#include "widget/inc/xui_obj.h"

struct xui_processbar{
    struct xui_obj obj;
    uint8_t percent;
};

#define xui_processbar_obj(processbar)              ((processbar)->obj)

bool xui_processbar_creat(struct xui_processbar* processbar, const char* title, const struct xui_point* start, uint32_t width, uint32_t height, struct xui* device);
void xui_processbar_set(struct xui_processbar* processbar, uint8_t percent);

#ifdef __cplusplus 
}
#endif

#endif
