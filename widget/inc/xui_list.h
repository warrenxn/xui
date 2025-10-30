/*
 * @Description: 
 * @Autor: warren xu
 * @Date: 2025-09-26 17:20:15
 * @LastEditors: warren xu
 * @LastEditTime: 2025-09-26 17:43:50
 */
#ifndef __XUI_LIST_H__
#define __XUI_LIST_H__

#ifdef __cplusplus 
extern "C" {
#endif

#include "widget/inc/xui_obj.h"

struct xui_list{
    struct xui_obj obj;
    uint32_t selected;
    uint32_t count;
};

#define xui_list_obj(list)              ((list)->obj)

bool xui_list_creat(struct xui_list* list, const char* title, const struct xui_point* start, uint32_t width, uint32_t height, struct xui* device);
bool xui_list_add_item(struct xui_list* list, struct xui_obj* obj);

#ifdef __cplusplus 
}
#endif

#endif
