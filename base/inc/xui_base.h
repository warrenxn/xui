/*
 * @Description: 
 * @Autor: warren xu
 * @Date: 2025-08-21 13:41:01
 * @LastEditors: warren xu
 * @LastEditTime: 2025-09-10 09:29:11
 */
#ifndef __XUI_H__
#define __XUI_H__

#ifdef __cplusplus 
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>

struct xui_point{
    int32_t x;
    int32_t y;
};

struct xui_size{
    uint32_t width;
    uint32_t height;
};

struct xui_rect_area{
    struct xui_point start;
    struct xui_point end;
};

struct xui_bitmap{
    struct xui_size size;
    uint8_t const* buf;
};

struct xui_hw{
    void (*init)(void);
    void (*clear)(void);
    void (*flush)(void);
    void (*paint_pixel)(int32_t x, int32_t y, uint8_t color);
};

struct xui_mask{
    struct xui_point start;
    struct xui_point end;
};

struct xui{
    struct xui_size size;
    struct xui_hw hw;
    struct xui_mask mask;
};

void _xui_base_fill_rect(const struct xui* device, const struct xui_point* start, const struct xui_point* end, uint8_t color, bool is_flush);
void _xui_base_fill_rounded_rect(const struct xui* device, const struct xui_point* start, const struct xui_point* end, int32_t radius, uint8_t color, bool is_flush);
void _xui_base_fill_circle(const struct xui* device, const struct xui_point* center, int32_t radius, uint8_t color, bool is_flush);

bool xui_base_rect_area_legal(const struct xui_rect_area* area);

bool xui_base_init(struct xui* device, uint32_t width, uint32_t height, const struct xui_hw* hw);
void xui_base_clear(struct xui* device);
void xui_base_flush(struct xui* device);
void xui_base_set_mask(struct xui* device, const struct xui_point* start, const struct xui_point* end);
void xui_base_clear_mask(struct xui* device);

void _xui_base_draw_bitmap(const struct xui* device, const struct xui_point* start, const struct xui_bitmap* bit_map, bool is_inverse, bool is_flush);
void _xui_base_draw_line(const struct xui* device, const struct xui_point* start, const struct xui_point* end, uint8_t color, bool is_flush);
void _xui_base_draw_rect(const struct xui* device, const struct xui_point* start, const struct xui_point* end, bool is_flush);
void _xui_base_draw_rounded_rect(const struct xui* device, const struct xui_point* start, const struct xui_point* end, int32_t radius, bool is_flush);
void _xui_base_draw_circle(const struct xui* device, const struct xui_point* center, int32_t radius, bool is_flush);

#define xui_base_draw_line(device,start,end) _xui_base_draw_line(device,start,end,1,true)
#define xui_base_draw_line_inverse(device,start,end) _xui_base_draw_line(device,start,end,0,true)
#define xui_base_draw_rect(device,start,end) _xui_base_draw_rect(device,start,end,true)
#define xui_base_draw_rounded_rect(device,start,end,radius) _xui_base_draw_rounded_rect(device,start,end,radius,true)
#define xui_base_draw_circle(device,center,radius) _xui_base_draw_circle(device,center,radius,true)

#define xui_base_draw_bitmap(device,start,bit_map) _xui_base_draw_bitmap(device,start,bit_map,false,true)
#define xui_base_draw_bitmap_inverse(device,start,bit_map) _xui_base_draw_bitmap(device,start,bit_map,true,true)

#define xui_base_clear_rect(device,start,end) _xui_base_fill_rect(device,start,end,0,true)
#define xui_base_fill_rect(device,start,end) _xui_base_fill_rect(device,start,end,1,true)

#define xui_base_clear_rounded_rect(device,start,end,radius) _xui_base_fill_rounded_rect(device,start,end,radius,0,true)
#define xui_base_fill_rounded_rect(device,start,end,radius) _xui_base_fill_rounded_rect(device,start,end,radius,1,true)

#define xui_base_clear_circle(device,center,radius) _xui_base_fill_circle(device,center,radius,0,true)
#define xui_base_fill_circle(device,center,radius) _xui_base_fill_circle(device,center,radius,1,true)

#ifdef __cplusplus 
}
#endif

#endif
