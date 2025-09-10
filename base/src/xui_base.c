/*
 * @Description: 
 * @Autor: warren xu
 * @Date: 2025-08-21 13:25:14
 * @LastEditors: warren xu
 * @LastEditTime: 2025-09-09 15:01:14
 */
#include "base/inc/xui_base.h"
#include <string.h>
#include <stdlib.h>

static uint8_t xui_bitmap_get_pixel(const struct xui_bitmap* bit_map, uint32_t x, int32_t y){
    uint8_t bit = 0;
    if (bit_map){
        if((x < bit_map->size.width)&&(y < bit_map->size.height)){
            uint32_t index = (bit_map->size.height-1)/8 + 1;
            index = index*x+(y/8);
            bit = bit_map->buf[index];
            bit = ((bit&(1<<y%8))!=0)?1:0;
        }
    }
    return bit;
}

bool xui_base_rect_area_legal(const struct xui_rect_area* area){
    if (!area){
        return false;
    }
    if ((area->end.x-area->start.x)<=0){
        return false;
    }
    if((area->end.y-area->start.y)<=0){
        return false;
    }
    return true;
}

bool xui_base_init(struct xui* device, uint32_t width, uint32_t height, const struct xui_hw* hw){
    bool ret = false;
    if (device && hw){
        memset(device, 0, sizeof(struct xui));
        device->size.width = width;
        device->size.height = height;
        device->hw = *hw;
        if (device->hw.init){
            device->hw.init();
        }
        if (device->hw.clear){
            device->hw.clear();
        }
        ret = true;
    }
    return ret;
}

void xui_base_clear(struct xui* device){
    if (device){
        if (device->hw.clear){
            device->hw.clear();
        }
    }
}

void xui_base_flush(struct xui* device){
    if (device){
        if (device->hw.flush){
            device->hw.flush();
        }
    }
}

void xui_base_set_mask(struct xui* device, const struct xui_point* start, const struct xui_point* end){
    if (device && start && end){
        device->mask.start.x = start->x<0?0:start->x;
        device->mask.start.y = start->y<0?0:start->y;
        device->mask.end.x = (end->x+device->mask.start.x)>(device->size.width-1)?(device->size.width-1):end->x;
        device->mask.end.y = (end->y+device->mask.start.y)>(device->size.height-1)?(device->size.height-1):end->y;
    }
}

void xui_base_clear_mask(struct xui* device){
    if (device){
        device->mask.start.x = 0;
        device->mask.start.y = 0;
        device->mask.end.x = 0;
        device->mask.end.y = 0;
    }
}

void _xui_base_draw_bitmap(const struct xui* device, const struct xui_point* start, const struct xui_bitmap* bit_map, bool is_inverse, bool is_flush){
    if (device && start && bit_map){
        if (device->hw.paint_pixel){
            struct xui_point paint_start = *start;
            struct xui_point paint_end = *start;
            struct xui_point bit_map_index;
            paint_end.x += bit_map->size.width-1;
            paint_end.y += bit_map->size.height-1;

            for (int x = paint_start.x; x <= paint_end.x; ++x) {
                for (int y = paint_start.y; y <= paint_end.y; ++y) {
                    if (x >= device->mask.start.x && x <= device->mask.end.x &&
                        y >= device->mask.start.y && y <= device->mask.end.y) {
                        bit_map_index.x = x - paint_start.x;
                        bit_map_index.y = y - paint_start.y;
                        if (bit_map_index.x >= 0 && bit_map_index.x < bit_map->size.width &&
                            bit_map_index.y >= 0 && bit_map_index.y < bit_map->size.height) {
                            uint8_t color = xui_bitmap_get_pixel(bit_map, bit_map_index.x, bit_map_index.y);
                            if (is_inverse){
                                color = color?0:1;
                            }
                            device->hw.paint_pixel(x, y, color);
                        }
                    }
                }
            }
            if (device->hw.flush && is_flush){
                device->hw.flush();
            }
        }
    }
}

void _xui_base_fill_rect(const struct xui* device, const struct xui_point* start, const struct xui_point* end, uint8_t color, bool is_flush){
    if (device && start && end){
        if (device->hw.paint_pixel){
            struct xui_point fill_start = *start;
            struct xui_point fill_end = *end;
            for (int x = fill_start.x; x <= fill_end.x; ++x) {
                for (int y = fill_start.y; y <= fill_end.y; ++y) {
                    if (x >= device->mask.start.x && x <= device->mask.end.x &&
                        y >= device->mask.start.y && y <= device->mask.end.y) {
                        device->hw.paint_pixel(x, y, color);
                    }
                }
            }
            if (device->hw.flush && is_flush){
                device->hw.flush();
            }
        }
    }
}

void _xui_base_fill_rounded_rect(const struct xui* device, const struct xui_point* start, const struct xui_point* end, int32_t radius, uint8_t color, bool is_flush) {
    if (device && start && end && radius > 0 && device->hw.paint_pixel) {
        int32_t x0 = start->x + radius;
        int32_t y0 = start->y + radius;
        int32_t x1 = end->x - radius;
        int32_t y1 = end->y - radius;

        // Fill center rectangle
        for (int x = x0; x <= x1; ++x) {
            for (int y = start->y; y <= end->y; ++y) {
                if (x >= device->mask.start.x && x <= device->mask.end.x &&
                    y >= device->mask.start.y && y <= device->mask.end.y) {
                    device->hw.paint_pixel(x, y, color);
                }
            }
        }
        // Fill left and right rectangles
        for (int x = start->x; x < x0; ++x) {
            for (int y = y0; y <= y1; ++y) {
                if (x >= device->mask.start.x && x <= device->mask.end.x &&
                    y >= device->mask.start.y && y <= device->mask.end.y) {
                    device->hw.paint_pixel(x, y, color);
                }
            }
        }
        for (int x = x1 + 1; x <= end->x; ++x) {
            for (int y = y0; y <= y1; ++y) {
                if (x >= device->mask.start.x && x <= device->mask.end.x &&
                    y >= device->mask.start.y && y <= device->mask.end.y) {
                    device->hw.paint_pixel(x, y, color);
                }
            }
        }
        // Fill corners (quarter circles)
        int32_t xc[4] = {x0, x1, x1, x0};
        int32_t yc[4] = {y0, y0, y1, y1};
        int32_t x_offset[4] = {-1, 1, 1, -1};
        int32_t y_offset[4] = {-1, -1, 1, 1};

        for (int corner = 0; corner < 4; ++corner) {
            int32_t x = 0;
            int32_t y = radius;
            int32_t d = 1 - radius;
            while (y >= x) {
                // Draw horizontal lines between symmetric points in the quarter circle
                for (int dx = -x; dx <= x; ++dx) {
                    int px = xc[corner] + dx * x_offset[corner];
                    int py1 = yc[corner] + y * y_offset[corner];
                    int py2 = yc[corner] - y * y_offset[corner];
                    if (px >= device->mask.start.x && px <= device->mask.end.x) {
                        if (py1 >= device->mask.start.y && py1 <= device->mask.end.y)
                            device->hw.paint_pixel(px, py1, color);
                        if (py2 >= device->mask.start.y && py2 <= device->mask.end.y)
                            device->hw.paint_pixel(px, py2, color);
                    }
                }
                for (int dx = -y; dx <= y; ++dx) {
                    int px = xc[corner] + dx * x_offset[corner];
                    int py1 = yc[corner] + x * y_offset[corner];
                    int py2 = yc[corner] - x * y_offset[corner];
                    if (px >= device->mask.start.x && px <= device->mask.end.x) {
                        if (py1 >= device->mask.start.y && py1 <= device->mask.end.y)
                            device->hw.paint_pixel(px, py1, color);
                        if (py2 >= device->mask.start.y && py2 <= device->mask.end.y)
                            device->hw.paint_pixel(px, py2, color);
                    }
                }
                x++;
                if (d < 0) {
                    d += 2 * x + 1;
                } else {
                    y--;
                    d += 2 * (x - y) + 1;
                }
            }
        }
        if (device->hw.flush && is_flush) {
            device->hw.flush();
        }
    }
}

void _xui_base_draw_line(const struct xui* device, const struct xui_point* start, const struct xui_point* end, uint8_t color, bool is_flush){
    if (device && start && end){
        if (device->hw.paint_pixel){
            int32_t x0 = start->x;
            int32_t y0 = start->y;
            int32_t x1 = end->x;
            int32_t y1 = end->y;
            int32_t dx = abs(x1 - x0);
            int32_t dy = -abs(y1 - y0);
            int32_t sx = (x0 < x1) ? 1 : -1;
            int32_t sy = (y0 < y1) ? 1 : -1;
            int32_t err = dx + dy;  // error value e_xy

            while (true) {
                if (x0 >= device->mask.start.x && x0 <= device->mask.end.x &&
                    y0 >= device->mask.start.y && y0 <= device->mask.end.y) {
                    device->hw.paint_pixel(x0, y0, color);
                }
                if (x0 == x1 && y0 == y1) break;
                int32_t e2 = 2 * err;
                if (e2 >= dy) { // e_xy+e_x > 0
                    err += dy;
                    x0 += sx;
                }
                if (e2 <= dx) { // e_xy+e_y < 0
                    err += dx;
                    y0 += sy;
                }
            }

            if (device->hw.flush && is_flush){
                device->hw.flush();
            }
        }
    }
}

void _xui_base_draw_rect(const struct xui* device, const struct xui_point* start, const struct xui_point* end, bool is_flush){
    if (device && start && end){
        if (device->hw.paint_pixel){
            struct xui_point tmp_start, tmp_end;
            tmp_start = *start;
            tmp_end.x = end->x;
            tmp_end.y=start->y;
            _xui_base_draw_line(device, &tmp_start, &tmp_end, 1, false);
            tmp_start.x = end->x;
            tmp_start.y = start->y;
            tmp_end.x   = end->x;
            tmp_end.y   = end->y;
            _xui_base_draw_line(device, &tmp_start, &tmp_end, 1, false);
            tmp_start.x = end->x;
            tmp_start.y = end->y;
            tmp_end.x   = start->x;
            tmp_end.y   = end->y;
            _xui_base_draw_line(device, &tmp_start, &tmp_end, 1, false);
            tmp_start.x = start->x;
            tmp_start.y = end->y;
            tmp_end.x   = start->x;
            tmp_end.y   = start->y;
            _xui_base_draw_line(device, &tmp_start, &tmp_end, 1, false);
        }
    }
}

void _xui_base_fill_circle(const struct xui* device, const struct xui_point* center, int32_t radius, uint8_t color, bool is_flush) {
    if (device && center && radius > 0 && device->hw.paint_pixel) {
        int32_t x0 = center->x;
        int32_t y0 = center->y;
        int32_t x = 0;
        int32_t y = radius;
        int32_t d = 1 - radius;

        while (y >= x) {
            // Draw horizontal lines between symmetric points
            for (int dx = -x; dx <= x; ++dx) {
                int px1 = x0 + dx;
                int py1 = y0 + y;
                int py2 = y0 - y;
                if (px1 >= device->mask.start.x && px1 <= device->mask.end.x) {
                    if (py1 >= device->mask.start.y && py1 <= device->mask.end.y)
                        device->hw.paint_pixel(px1, py1, color);
                    if (py2 >= device->mask.start.y && py2 <= device->mask.end.y)
                        device->hw.paint_pixel(px1, py2, color);
                }
            }
            for (int dx = -y; dx <= y; ++dx) {
                int px2 = x0 + dx;
                int py3 = y0 + x;
                int py4 = y0 - x;
                if (px2 >= device->mask.start.x && px2 <= device->mask.end.x) {
                    if (py3 >= device->mask.start.y && py3 <= device->mask.end.y)
                        device->hw.paint_pixel(px2, py3, color);
                    if (py4 >= device->mask.start.y && py4 <= device->mask.end.y)
                        device->hw.paint_pixel(px2, py4, color);
                }
            }
            x++;
            if (d < 0) {
                d += 2 * x + 1;
            } else {
                y--;
                d += 2 * (x - y) + 1;
            }
        }
        if (device->hw.flush) {
            device->hw.flush();
        }
    }
}

void _xui_base_draw_circle(const struct xui* device, const struct xui_point* center, int32_t radius, bool is_flush) {
    if (device && center && radius > 0 && device->hw.paint_pixel) {
        int32_t x0 = center->x;
        int32_t y0 = center->y;
        int32_t x = 0;
        int32_t y = radius;
        int32_t d = 1 - radius;

        while (y >= x) {
            int points[8][2] = {
                {x0 + x, y0 + y}, {x0 - x, y0 + y},
                {x0 + x, y0 - y}, {x0 - x, y0 - y},
                {x0 + y, y0 + x}, {x0 - y, y0 + x},
                {x0 + y, y0 - x}, {x0 - y, y0 - x}
            };
            for (int i = 0; i < 8; ++i) {
                int px = points[i][0];
                int py = points[i][1];
                if (px >= device->mask.start.x && px <= device->mask.end.x &&
                    py >= device->mask.start.y && py <= device->mask.end.y) {
                    device->hw.paint_pixel(px, py, 1);
                }
            }
            x++;
            if (d < 0) {
                d += 2 * x + 1;
            } else {
                y--;
                d += 2 * (x - y) + 1;
            }
        }
        if (device->hw.flush) {
            device->hw.flush();
        }
    }
}


void _xui_base_draw_rounded_rect(const struct xui* device, const struct xui_point* start, const struct xui_point* end, int32_t radius, bool is_flush) {
    if (device && start && end && radius > 0) {
        int32_t x0 = start->x + radius;
        int32_t y0 = start->y + radius;
        int32_t x1 = end->x - radius;
        int32_t y1 = end->y - radius;

        // Draw straight edges
        struct xui_point p1, p2;
        // Top edge
        p1.x = x0; p1.y = start->y;
        p2.x = x1; p2.y = start->y;
        _xui_base_draw_line(device, &p1, &p2, 1, false);
        // Bottom edge
        p1.x = x0; p1.y = end->y;
        p2.x = x1; p2.y = end->y;
        _xui_base_draw_line(device, &p1, &p2, 1, false);
        // Left edge
        p1.x = start->x; p1.y = y0;
        p2.x = start->x; p2.y = y1;
        _xui_base_draw_line(device, &p1, &p2, 1, false);
        // Right edge
        p1.x = end->x; p1.y = y0;
        p2.x = end->x; p2.y = y1;
        _xui_base_draw_line(device, &p1, &p2, 1, false);

        // Draw corners (quarter circles)
        int32_t xc[4] = {x0, x1, x1, x0};
        int32_t yc[4] = {y0, y0, y1, y1};
        int32_t x_offset[4] = {-1, 1, 1, -1};
        int32_t y_offset[4] = {-1, -1, 1, 1};

        for (int corner = 0; corner < 4; ++corner) {
            int32_t x = 0;
            int32_t y = radius;
            int32_t d = 1 - radius;
            while (y >= x) {
                int32_t px = xc[corner] + x * x_offset[corner];
                int32_t py = yc[corner] + y * y_offset[corner];
                if (px >= device->mask.start.x && px <= device->mask.end.x &&
                    py >= device->mask.start.y && py <= device->mask.end.y) {
                    device->hw.paint_pixel(px, py, 1);
                }
                px = xc[corner] + y * x_offset[corner];
                py = yc[corner] + x * y_offset[corner];
                if (px >= device->mask.start.x && px <= device->mask.end.x &&
                    py >= device->mask.start.y && py <= device->mask.end.y) {
                    device->hw.paint_pixel(px, py, 1);
                }
                x++;
                if (d < 0) {
                    d += 2 * x + 1;
                } else {
                    y--;
                    d += 2 * (x - y) + 1;
                }
            }
        }

        if (device->hw.flush && is_flush) {
            device->hw.flush();
        }
    }
}
