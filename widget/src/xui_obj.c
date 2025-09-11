/*
 * @Description: 
 * @Autor: warren xu
 * @Date: 2025-08-29 15:36:59
 * @LastEditors: warren xu
 * @LastEditTime: 2025-09-11 09:22:24
 */
#include "widget/inc/xui_obj.h"

void _xui_obj_init(struct xui_obj* obj, const struct xui_obj_api* api, const struct xui_obj_attr* attr, const struct xui_rect_area* area, const struct xui_front* front, struct xui* device){
    obj->type_id = XUI_OBJ_TYPE_UNKNOW, 
    obj->parent = NULL;
    obj->children.next = &obj->children;
    obj->children.prev = &obj->children;
    obj->child_node.next = &obj->child_node;
    obj->child_node.prev = &obj->child_node;
    obj->front = front;
    obj->dev = device;
    if (api){
        obj->api = *api; 
    }else{
        obj->api.entry = NULL;
        obj->api.update = NULL;
        obj->api.exit = NULL;
    }
    if (attr){
        obj->attr = *attr; 
    }else{
        obj->attr.title = NULL;
    }    
    if (area){
        obj->area = *area; 
    }else{
        obj->area.start.x = obj->area.start.y = obj->area.end.x = obj->area.end.y = 0;
    }
}

bool xui_obj_add_child(struct xui_obj* obj, struct xui_obj* child_obj){
    bool ret = false;
    if (obj && child_obj){
        child_obj->ab_zero.x = obj->ab_zero.x + obj->area.start.x;
        child_obj->ab_zero.y = obj->ab_zero.y + obj->area.start.y;
        child_obj->parent = obj;
        list_add(&child_obj->child_node,&obj->children);
        ret = true;
    }
    return ret;
}

bool xui_obj_delet_child(struct xui_obj* obj, struct xui_obj* child_obj){
    bool ret = false;
    if (obj && child_obj){
        if (child_obj->parent == obj){
            child_obj->parent = NULL;
            list_del(&child_obj->child_node);
            ret = true;
            obj->status.is_dirty = true;
        }
    }
    return ret;
}

void xui_obj_hw_flush(struct xui_obj* obj){
    if (!obj){
        return;
    }
    xui_base_flush(obj->dev);
}

void _xui_obj_clear(struct xui_obj* obj){
    if (!obj){
        return;
    }
    struct xui_point start = {
        .x = 0,
        .y = 0,
    };
    struct xui_point end = {0};
    end.x = obj->area.end.x-obj->area.start.x;
    end.y = obj->area.end.y-obj->area.start.y;
    _xui_obj_fill_rect(obj, &start, &end, 0);
}

void _xui_obj_preview(struct xui_obj* obj){
    if (!obj){
        return;
    }
    if (obj->status.is_dirty){
        _xui_obj_clear(obj);
        obj->status.is_dirty = false;
    }
    if (obj->api.preview){
        obj->api.preview(obj);
    }
}

struct xui_obj* _xui_obj_get_focus(struct xui_obj* obj){
    if (!obj){
        return NULL;
    }
    return obj->focus;
}

void _xui_obj_focus(struct xui_obj* obj, struct xui_obj* focus){
    if (!obj){
        return;
    }
    if (obj->focus){
        obj->focus->api.preview(obj->focus);
    }
    if (focus && (focus->parent == obj)){
        obj->focus = focus;
        focus->api.focus(focus);
    }else if(!focus){
        obj->focus = focus;
    }
}

static struct xui_obj* _xui_obj_find_legal_focus(struct xui_obj* focus_obj, bool is_next){
    if (!focus_obj){
        NULL;
    }
    if (!focus_obj->parent){
        return NULL;
    }
    if (is_next){
        if (focus_obj->child_node.next != &focus_obj->parent->children){
            struct xui_obj* next = obj_entry(&focus_obj->child_node.next,struct xui_obj, child_node);
            if (!next->api.focus){
                return _xui_obj_find_legal_focus(next, is_next);
            }
        }else{
            return focus_obj;
        }
    }else{
        if (focus_obj->child_node.prev != &focus_obj->parent->children){
            struct xui_obj* prev = obj_entry(&focus_obj->child_node.prev,struct xui_obj, child_node);
            if (!prev->api.focus){
                return _xui_obj_find_legal_focus(prev, is_next);
            }
        }else{
            return focus_obj;
        }
    }
}

void _xui_obj_move_focus(struct xui_obj* obj, bool is_next){
    if (!obj){
        return;
    }
    if (!obj->focus){
        if(!list_empty(&obj->children)){
            obj->focus = obj_entry(&obj->children,struct xui_obj, child_node);
        }
    }else{
        _xui_obj_find_legal_focus(obj->focus, is_next);
    }
}

struct xui_obj* _xui_obj_update(struct xui_obj* obj, uint32_t event, void * params){
    struct xui_obj* next_obj = obj;
    if (!obj){
        return NULL;
    }
    if (obj->api.update){
        next_obj = obj->api.update(obj, event, params);
    }
    if (next_obj){
        if(next_obj->api.entry){
            if(obj->api.exit){
                obj->api.exit(next_obj);
            }
            next_obj->api.entry(next_obj);
        }
    }
    return next_obj;
}

static bool xui_obj_caculate_absolute_point(const struct xui_point* position, const struct xui_point* offset, struct xui_point* result){
    if(!position || !offset || !result){
        return false;
    }
    result->x = position->x + offset->x;
    result->y = position->y + offset->y;
    return true;
}

static bool xui_obj_caculate_relative_point(const struct xui_point* position, const struct xui_point* relative_zero, struct xui_point* result){
    if(!position || !relative_zero || !result){
        return false;
    }
    result->x = position->x - relative_zero->x;
    result->y = position->y - relative_zero->y;
    return true;
}

void _xui_obj_fill_rect(const struct xui_obj* obj, const struct xui_point* start, const struct xui_point* end, uint8_t color){
    if (!obj || !start || !end){
       return;
    }
    if (xui_base_rect_area_legal(&obj->area)){
        struct xui_point ab_start, ab_end;
        struct xui_point area_start = obj->area.start;
        struct xui_point area_end = obj->area.end;
        xui_obj_caculate_absolute_point(&obj->area.start, &obj->ab_zero, &area_start);
        xui_obj_caculate_absolute_point(&obj->area.end, &obj->ab_zero, &area_end);
        if (xui_obj_caculate_absolute_point(start, &area_start, &ab_start)){
            if (xui_obj_caculate_absolute_point(end, &area_start, &ab_end)){
                xui_base_set_mask(obj->dev, &area_start, &area_end);
                _xui_base_fill_rect(obj->dev, &ab_start, &ab_end, color, false);
                xui_base_clear_mask(obj->dev);
            }
        }
    }
}

void _xui_obj_fill_rounded_rect(const struct xui_obj* obj, const struct xui_point* start, const struct xui_point* end, int32_t radius, uint8_t color){
    if (!obj || !start || !end){
       return;
    }
    if (xui_base_rect_area_legal(&obj->area)){
        struct xui_point ab_start, ab_end;
        struct xui_point area_start = obj->area.start;
        struct xui_point area_end = obj->area.end;
        xui_obj_caculate_absolute_point(&obj->area.start, &obj->ab_zero, &area_start);
        xui_obj_caculate_absolute_point(&obj->area.end, &obj->ab_zero, &area_end);
        if (xui_obj_caculate_absolute_point(start, &area_start, &ab_start)){
            if (xui_obj_caculate_absolute_point(end, &area_start, &ab_end)){
                xui_base_set_mask(obj->dev, &area_start, &area_end);
                _xui_base_fill_rounded_rect(obj->dev, &ab_start, &ab_end, radius, color, false);
                xui_base_clear_mask(obj->dev);
            }
        }
    }
}

void _xui_obj_fill_circle(const struct xui_obj* obj, const struct xui_point* center, int32_t radius, uint8_t color){
    if (!obj || !center){
       return;
    }
    if (xui_base_rect_area_legal(&obj->area)){
        struct xui_point ab_center;
        struct xui_point area_start = obj->area.start;
        struct xui_point area_end = obj->area.end;
        xui_obj_caculate_absolute_point(&obj->area.start, &obj->ab_zero, &area_start);
        xui_obj_caculate_absolute_point(&obj->area.end, &obj->ab_zero, &area_end);
        if (xui_obj_caculate_absolute_point(center, &area_start, &ab_center)){
            xui_base_set_mask(obj->dev, &area_start, &area_end);
            _xui_base_fill_circle(obj->dev, &ab_center, radius, color, false);
            xui_base_clear_mask(obj->dev);
        }
    }
}

void _xui_obj_draw_bitmap(const struct xui_obj* obj, const struct xui_point* start, const struct xui_bitmap* bit_map, bool is_inverse){
    if (!obj || !start || !bit_map){
       return;
    }
    if (xui_base_rect_area_legal(&obj->area)){
        struct xui_point ab_start;
        struct xui_point area_start = obj->area.start;
        struct xui_point area_end = obj->area.end;
        xui_obj_caculate_absolute_point(&obj->area.start, &obj->ab_zero, &area_start);
        xui_obj_caculate_absolute_point(&obj->area.end, &obj->ab_zero, &area_end);
        if (xui_obj_caculate_absolute_point(start, &area_start, &ab_start)){
            xui_base_set_mask(obj->dev, &area_start, &area_end);
            _xui_base_draw_bitmap(obj->dev, &ab_start, bit_map, is_inverse, false);
            xui_base_clear_mask(obj->dev);
        }
    }
}

void _xui_obj_draw_line(const struct xui_obj* obj, const struct xui_point* start, const struct xui_point* end, uint8_t color){
    if (!obj || !start || !end){
       return;
    }
    if (xui_base_rect_area_legal(&obj->area)){
        struct xui_point ab_start, ab_end;
        struct xui_point area_start = obj->area.start;
        struct xui_point area_end = obj->area.end;
        xui_obj_caculate_absolute_point(&obj->area.start, &obj->ab_zero, &area_start);
        xui_obj_caculate_absolute_point(&obj->area.end, &obj->ab_zero, &area_end);
        if (xui_obj_caculate_absolute_point(start, &area_start, &ab_start)){
            if (xui_obj_caculate_absolute_point(end, &area_start, &ab_end)){
                xui_base_set_mask(obj->dev, &area_start, &area_end);
                _xui_base_draw_line(obj->dev, &ab_start, &ab_end, color, false);
                xui_base_clear_mask(obj->dev);
            }
        }
    }
}

void _xui_obj_draw_rect(const struct xui_obj* obj, const struct xui_point* start, const struct xui_point* end){
    if (!obj || !start || !end){
       return;
    }
    if (xui_base_rect_area_legal(&obj->area)){
        struct xui_point ab_start, ab_end;
        struct xui_point area_start = obj->area.start;
        struct xui_point area_end = obj->area.end;
        xui_obj_caculate_absolute_point(&obj->area.start, &obj->ab_zero, &area_start);
        xui_obj_caculate_absolute_point(&obj->area.end, &obj->ab_zero, &area_end);
        if (xui_obj_caculate_absolute_point(start, &area_start, &ab_start)){
            if (xui_obj_caculate_absolute_point(end, &area_start, &ab_end)){
                xui_base_set_mask(obj->dev, &area_start, &area_end);
                _xui_base_draw_rect(obj->dev, &ab_start, &ab_end, false);
                xui_base_clear_mask(obj->dev);
            }
        }
    }
}

void _xui_obj_draw_rounded_rect(const struct xui_obj* obj, const struct xui_point* start, const struct xui_point* end, int32_t radius){
    if (!obj || !start || !end){
       return;
    }
    if (xui_base_rect_area_legal(&obj->area)){
        struct xui_point ab_start, ab_end;
        struct xui_point area_start = obj->area.start;
        struct xui_point area_end = obj->area.end;
        xui_obj_caculate_absolute_point(&obj->area.start, &obj->ab_zero, &area_start);
        xui_obj_caculate_absolute_point(&obj->area.end, &obj->ab_zero, &area_end);
        if (xui_obj_caculate_absolute_point(start, &area_start, &ab_start)){
            if (xui_obj_caculate_absolute_point(end, &area_start, &ab_end)){
                xui_base_set_mask(obj->dev, &area_start, &area_end);
                _xui_base_draw_rounded_rect(obj->dev, &ab_start, &ab_end, radius, false);
                xui_base_clear_mask(obj->dev);
            }
        }
    }
}

void _xui_obj_draw_circle(const struct xui_obj* obj, const struct xui_point* center, int32_t radius){
    if (!obj || !center){
       return;
    }
    if (xui_base_rect_area_legal(&obj->area)){
        struct xui_point ab_center;
        struct xui_point area_start = obj->area.start;
        struct xui_point area_end = obj->area.end;
        xui_obj_caculate_absolute_point(&obj->area.start, &obj->ab_zero, &area_start);
        xui_obj_caculate_absolute_point(&obj->area.end, &obj->ab_zero, &area_end);
        if (xui_obj_caculate_absolute_point(center, &area_start, &ab_center)){
            xui_base_set_mask(obj->dev, &area_start, &area_end);
            _xui_base_draw_circle(obj->dev, &ab_center, radius, false);
            xui_base_clear_mask(obj->dev);
        }
    }
}

void _xui_obj_print(const struct xui_obj* obj, const struct xui_point* start, bool is_inverse, const char *fmt, ...){
    if (!obj || !start ){
       return;
    }
    if (xui_base_rect_area_legal(&obj->area)){
        struct xui_point ab_start, ab_end;
        struct xui_point area_start = obj->area.start;
        struct xui_point area_end = obj->area.end;
        xui_obj_caculate_absolute_point(&obj->area.start, &obj->ab_zero, &area_start);
        xui_obj_caculate_absolute_point(&obj->area.end, &obj->ab_zero, &area_end);
        if (xui_obj_caculate_absolute_point(start, &area_start, &ab_start)){
            xui_base_set_mask(obj->dev, &area_start, &area_end);
            _xui_text_print(obj->dev, &ab_start, obj->front, is_inverse, false, fmt);
            xui_base_clear_mask(obj->dev);
        }
    }
}

void _xui_obj_print_wrap(const struct xui_obj* obj, const struct xui_point* start, const struct xui_point* end, bool is_inverse, const char *fmt, ...){
    if (!obj || !start || !end){
       return;
    }
    if (xui_base_rect_area_legal(&obj->area)){
        struct xui_point ab_start, ab_end;
        struct xui_point area_start = obj->area.start;
        struct xui_point area_end = obj->area.end;
        xui_obj_caculate_absolute_point(&obj->area.start, &obj->ab_zero, &area_start);
        xui_obj_caculate_absolute_point(&obj->area.end, &obj->ab_zero, &area_end);
        if (xui_obj_caculate_absolute_point(start, &area_start, &ab_start)){
            if (xui_obj_caculate_absolute_point(end, &area_start, &ab_end)){
                if (ab_start.x < area_start.x){    ab_start.x = area_start.x; }                
                if (ab_start.y < area_start.y){    ab_start.y = area_start.y; }
                if (ab_end.x > area_end.x){        ab_end.x = area_end.x;     }
                if (ab_end.y > area_end.y){        ab_end.y = area_end.y;     }
                xui_base_set_mask(obj->dev, &ab_start, &ab_end);
                _xui_text_print(obj->dev, &ab_start, obj->front, is_inverse, false, fmt);
                xui_base_clear_mask(obj->dev);
            }
        }
    }
}
