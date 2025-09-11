/*
 * @Description: 
 * @Autor: warren xu
 * @Date: 2025-09-10 09:24:18
 * @LastEditors: warren xu
 * @LastEditTime: 2025-09-11 09:34:50
 */
#ifndef __XUI_WIDGET_H__
#define __XUI_WIDGET_H__

#ifdef __cplusplus 
extern "C" {
#endif

#include "widget/inc/xui_obj.h"

struct xui_widget{
    struct xui_obj obj;
};

#define xui_widget_obj(widget)              ((widget)->obj)

bool xui_widget_creat(struct xui_widget* widget, const char* title, const struct xui_point* start, uint32_t width, uint32_t height, struct xui* device);

#ifdef __cplusplus 
}
#endif

#endif
