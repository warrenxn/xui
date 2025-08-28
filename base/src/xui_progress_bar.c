/*
 * @Description: 
 * @Autor: warren xu
 * @Date: 2025-08-25 14:14:06
 * @LastEditors: warren xu
 * @LastEditTime: 2025-08-26 13:52:36
 */
#include "base/inc/xui_process_bar.h"

void _xui_process_bar_draw(const struct xui* device, const struct xui_point* start, uint32_t width, uint32_t height, float percent, bool is_flush){
    if (device && start && width>0 && height>0 && percent<=100){
        struct xui_point end = {
            .x = start->x + width - 1,
            .y = start->y + height - 1,
        };
        int32_t radius = height / 2;
        _xui_base_fill_rect(device, start, &end, 0, false);
        if (percent > 0) {
            struct xui_point fill_end = {
                .x = start->x + (width * percent) / 100 - 1,
                .y = end.y,
            };
            _xui_base_fill_rounded_rect(device, start, &fill_end, radius, 1, false);
        }
        _xui_base_draw_rounded_rect(device, start, &end, radius,true);
    }
}
