/*
 * @Description: 
 * @Autor: warren xu
 * @Date: 2025-08-21 17:12:37
 * @LastEditors: warren xu
 * @LastEditTime: 2025-09-10 09:28:33
 */
#ifndef __XUI_TEXT_H__
#define __XUI_TEXT_H__

#ifdef __cplusplus 
extern "C" {
#endif

#include "base/inc/xui_base.h"
#include "base/inc/xui_front.h"


void _xui_text_write(const struct xui* device, const struct xui_point* start, const struct xui_front* front, const char* str, bool is_inverse, bool is_flush);
void _xui_text_write_wrap(const struct xui* device, const struct xui_point* start, const struct xui_front* front, const char *str, bool is_inverse, bool is_flush);
void _xui_text_print(const struct xui* device, const struct xui_point* start, const struct xui_front* front, bool is_inverse, bool is_flush, const char *fmt, ...);
void _xui_text_print_wrap(const struct xui* device, const struct xui_point* start, const struct xui_front* front, bool is_inverse, bool is_flush, const char *fmt, ...);


void xui_text_print(const struct xui* device, const struct xui_point* start, const struct xui_front* front, const char *fmt, ...);
void xui_text_print_inverse(const struct xui* device, const struct xui_point* start, const struct xui_front* front, const char *fmt, ...);
void xui_text_print_wrap(const struct xui* device, const struct xui_point* start, const struct xui_front* front, const char *fmt, ...);
void xui_text_print_wrap_inverse(const struct xui* device, const struct xui_point* start, const struct xui_front* front, const char *fmt, ...);

#ifdef __cplusplus 
}
#endif

#endif
