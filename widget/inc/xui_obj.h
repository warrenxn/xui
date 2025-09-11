/*
 * @Description: 
 * @Autor: warren xu
 * @Date: 2025-08-28 10:49:31
 * @LastEditors: warren xu
 * @LastEditTime: 2025-09-11 09:59:49
 */
#ifndef __XUI_OBJ_H__
#define __XUI_OBJ_H__

#ifdef __cplusplus 
extern "C" {
#endif

#include "base/inc/xui_base.h"
#include "base/inc/xui_text.h"
#include "base/inc/xui_front.h"
#include "widget/inc/list.h"

enum XUI_OBJ_TYPE{
    XUI_OBJ_TYPE_UNKNOW = 0,
    XUI_OBJ_TYPE_WIDGET,
    XUI_OBJ_TYPE_PRPOCESSBAR,
    XUI_OBJ_TYPE_LABEL,
    XUI_OBJ_TYPE_TEXTBOX,
    XUI_OBJ_TYPE_LIST,
    XUI_OBJ_TYPE_MAX,
};


enum XUI_OBJ_EVENT_TYPE{
    XUI_OBJ_EVENT_TYPE_UNKNOW = 0x00000000,
    XUI_OBJ_EVENT_TYPE_UP = 0x10000000,
    XUI_OBJ_EVENT_TYPE_DOWN = 0x20000000,
    XUI_OBJ_EVENT_TYPE_LEFT = 0x30000000,
    XUI_OBJ_EVENT_TYPE_RIGHT = 0x40000000,
    XUI_OBJ_EVENT_TYPE_ENTER = 0x50000000,
    XUI_OBJ_EVENT_TYPE_CANCEL = 0x60000000,
    XUI_OBJ_EVENT_TYPE_REFRESH = 0x70000000,
    XUI_OBJ_EVENT_TYPE_USER_DEFINE_START = 0x01,
};

#define XUI_SYSTEM_EVENT_MASK       0xF0000000

struct xui_obj;

struct xui_obj_api{
    void (*preview)(struct xui_obj* obj);
    void (*focus)(struct xui_obj* obj);

    void (*entry)(struct xui_obj* obj);
    struct xui_obj* (*update)(struct xui_obj* obj, uint32_t event, void* params);
    void (*exit)(struct xui_obj* obj);
};

struct xui_obj_attr{
    const char* title;
};

struct xui_obj{
    uint32_t type_id;

    struct xui_obj* parent;
    struct list_head children;
    struct list_head child_node;         //parent of children list item
    struct xui_obj_api api;
    struct xui_obj* focus;

    struct{
        bool is_dirty    : 1;
    }status;
    struct xui_obj_attr attr;
    struct xui_point ab_zero;           //real zero position
    struct xui_rect_area area;          //relative parent zero position
    const struct xui_front* front;
    struct xui* dev;
};

#define obj_entry(ptr, type, member)            ((type *)((char *)(ptr) - offsetof(type, member)))
#define XUI_UNUSED(x)                           (void)(x)
#define xui_obj_parent(obj)                     ((obj)->parent)
#define xui_obj_childlist(obj)                  ((obj)->children)
#define xui_obj_childnode(obj)                  ((obj)->child_node)
#define xui_obj_id(obj)                         ((obj)->type_id)
#define xui_obj_set_id(obj, id)                 ((obj)->type_id = id)

#define XUI_OBJ_NO_CHANGED                      NULL
#define XUI_OBJ_DEFAULT_FRONT                   XUI_FRONT_12X12

bool xui_obj_add_child(struct xui_obj* obj, struct xui_obj* child_obj);
bool xui_obj_delet_child(struct xui_obj* obj, struct xui_obj* child_obj);
void xui_obj_hw_flush(struct xui_obj* obj);
void _xui_obj_clear(struct xui_obj* obj);

void _xui_obj_init(struct xui_obj* obj, const struct xui_obj_api* api, const struct xui_obj_attr* attr, const struct xui_rect_area* area, const struct xui_front* front, struct xui* device);

void _xui_obj_preview(struct xui_obj* obj);
struct xui_obj* _xui_obj_get_focus(struct xui_obj* obj);
void _xui_obj_focus(struct xui_obj* obj, struct xui_obj* focus);
void _xui_obj_move_focus(struct xui_obj* obj, bool is_next);
struct xui_obj* _xui_obj_update(struct xui_obj* obj, uint32_t event, void * params);

void _xui_obj_fill_rect(const struct xui_obj* obj, const struct xui_point* start, const struct xui_point* end, uint8_t color);
void _xui_obj_fill_rounded_rect(const struct xui_obj* obj, const struct xui_point* start, const struct xui_point* end, int32_t radius, uint8_t color);
void _xui_obj_fill_circle(const struct xui_obj* obj, const struct xui_point* center, int32_t radius, uint8_t color);

void _xui_obj_draw_bitmap(const struct xui_obj* obj, const struct xui_point* start, const struct xui_bitmap* bit_map, bool is_inverse);
void _xui_obj_draw_line(const struct xui_obj* obj, const struct xui_point* start, const struct xui_point* end, uint8_t color);
void _xui_obj_draw_rect(const struct xui_obj* obj, const struct xui_point* start, const struct xui_point* end);
void _xui_obj_draw_rounded_rect(const struct xui_obj* obj, const struct xui_point* start, const struct xui_point* end, int32_t radius);
void _xui_obj_draw_circle(const struct xui_obj* obj, const struct xui_point* center, int32_t radius);

void _xui_obj_print(const struct xui_obj* obj, const struct xui_point* start, bool is_inverse, const char *fmt, ...);
void _xui_obj_print_wrap(const struct xui_obj* obj, const struct xui_point* start, const struct xui_point* end, bool is_inverse, const char *fmt, ...);

#ifdef __cplusplus 
}
#endif

#endif
