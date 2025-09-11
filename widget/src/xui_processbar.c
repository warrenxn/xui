/*
 * @Description: 
 * @Autor: warren xu
 * @Date: 2025-08-25 14:14:06
 * @LastEditors: warren xu
 * @LastEditTime: 2025-09-11 09:36:46
 */
#include "widget/inc/xui_processbar.h"

static void preview(struct xui_obj* obj){
    if (!obj){
        return;
    }
    if (XUI_OBJ_TYPE_PRPOCESSBAR == xui_obj_id(obj)){
        int32_t height = obj->area.end.y - obj->area.start.y;
        int32_t width =  obj->area.end.x - obj->area.start.x;
        int32_t radius = height / 2;
        struct xui_point start = {.x=0,.y=0},end;
        end.x = width-1;
        end.y = height-1;
        _xui_obj_fill_rect(obj, &start, &end, 0);
        _xui_obj_draw_rounded_rect(obj, &start, &end, radius);
        struct xui_processbar* processbar =  obj_entry(obj,struct xui_processbar,obj);
        end.x = (width * processbar->percent) / 100 - 1;
        if(end.x > 0) {
            if (end.x < height){
                end.x = height;
            }
            _xui_obj_fill_rounded_rect(obj, &start, &end, radius, 1);
        }
    }
}

void xui_processbar_set(struct xui_processbar* processbar, uint8_t percent){
    if(!processbar){
        return;
    }
    if (percent > 100){
        percent = 100;
    }
    processbar->percent = percent;
}

bool xui_processbar_creat(struct xui_processbar* processbar, const char* title, const struct xui_point* start, uint32_t width, uint32_t height, struct xui* device){
    if (!processbar || !start || !device){
        return false;
    }
    processbar->percent = 0;
    struct xui_obj_api api ={
        .preview = preview,
        .focus = NULL,
        .entry = NULL,
        .update = NULL,
        .exit = NULL,
    };
    struct xui_obj_attr attr = {0};
    struct xui_rect_area area = {0};
    area.start = *start;
    area.end.x = start->x + width-1;
    area.end.y = start->y + height-1;
    attr.title = title,
    _xui_obj_init(&xui_processbar_obj(processbar), &api, &attr, &area, &XUI_OBJ_DEFAULT_FRONT, device);
    xui_obj_set_id(&xui_processbar_obj(processbar),XUI_OBJ_TYPE_PRPOCESSBAR);
}
