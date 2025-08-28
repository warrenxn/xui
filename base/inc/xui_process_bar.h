/*
 * @Description: 
 * @Autor: warren xu
 * @Date: 2025-08-25 14:14:32
 * @LastEditors: warren xu
 * @LastEditTime: 2025-08-25 14:47:47
 */
#ifndef __XUI_PROCESS_BAR_H__
#define __XUI_PROCESS_BAR_H__

#include "base/inc/xui_base.h"

void _xui_process_bar_draw(const struct xui* device, const struct xui_point* start, uint32_t width, uint32_t height, float percent, bool is_flush);

#define xui_process_bar_draw(device,start,width,height,percent) _xui_process_bar_draw(device,start,width,height,percent,true)

#endif
