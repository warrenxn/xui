/*
 * @Description: 
 * @Autor: warren xu
 * @Date: 2025-09-10 09:23:52
 * @LastEditors: warren xu
 * @LastEditTime: 2025-09-10 16:29:05
 */
#include "widget/inc/xui_widget.h"

static void preview(struct xui_obj* obj){
    if (!obj){
        return;
    }
    if (XUI_OBJ_TYPE_WIDGET == xui_obj_id(obj)){
        struct list_head* item;
        list_for_each(item, &xui_obj_childlist(obj)){
            struct xui_obj* child =  obj_entry(item,struct xui_obj,child_node);
            if ((XUI_OBJ_TYPE_LABEL == xui_obj_id(child))
            ||(XUI_OBJ_TYPE_TEXTBOX == xui_obj_id(child))
            ||(XUI_OBJ_TYPE_PRPOCESSBAR == xui_obj_id(child))){
                _xui_obj_preview(child);
            }
        }
    }
    xui_obj_hw_flush(obj);
}

static void focus(struct xui_obj* obj){
    XUI_UNUSED(obj);
}

static void entry(struct xui_obj* obj){
    _xui_obj_focus(obj, NULL);
}

static struct xui_obj* update(struct xui_obj* obj, uint32_t event, void* params){
    struct xui_obj* next_obj = XUI_OBJ_NO_CHANGED;
    if (XUI_OBJ_TYPE_WIDGET == xui_obj_id(obj)){
        if ((XUI_OBJ_EVENT_TYPE_UP == event)||(XUI_OBJ_EVENT_TYPE_LEFT == event)){
            _xui_obj_move_focus(obj,false);
        }else if((XUI_OBJ_EVENT_TYPE_DOWN == event)||(XUI_OBJ_EVENT_TYPE_RIGHT == event)){
            _xui_obj_move_focus(obj,true);
        }else if(XUI_OBJ_EVENT_TYPE_ENTER == event){
            next_obj = _xui_obj_get_focus(obj);
        }else if(XUI_OBJ_EVENT_TYPE_CANCEL == event){
            if (_xui_obj_get_focus(obj)){
                _xui_obj_focus(obj, NULL);
            }else{
                next_obj = xui_obj_parent(obj);
            }
        }else if(XUI_OBJ_EVENT_TYPE_REFRESH == event){
            preview(obj);
        }
    }
    return next_obj;
}

static void exit(struct xui_obj* obj){
    XUI_UNUSED(obj);
}

bool xui_widget_creat(struct xui_widget* widget, const char* title, const struct xui_rect_area* area, struct xui* device){
    if (!widget){
        return false;
    }
    struct xui_obj_api api ={
        .preview = preview,
        .focus = focus,
        .entry = entry,
        .update = update,
        .exit = exit,
    };
    struct xui_obj_attr attr = {0};
    attr.title = title,
    _xui_obj_init(&xui_widget_obj(widget), &api, &attr, area, &XUI_OBJ_DEFAULT_FRONT, device);
    xui_obj_set_id(&xui_widget_obj(widget),XUI_OBJ_TYPE_WIDGET);
}
