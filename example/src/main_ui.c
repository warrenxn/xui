/*
 * @Description: 
 * @Autor: warren xu
 * @Date: 2025-08-25 13:31:13
 * @LastEditors: warren xu
 * @LastEditTime: 2025-08-28 10:00:51
 */
#include "example/inc/main_ui.h"
#include "image/images.h"
#include "base/inc/xui_front.h"
#include "base/inc/xui_text.h"
#include "base/inc/xui_process_bar.h"

static const uint32_t full_front_ex_12x12_unicodes[] = {
    0x4f4e,/*"低"*/
    0x4f7f,/*"使"*/
    0x5145,/*"充"*/
    0x529b,/*"力"*/
    0x538b,/*"压"*/
    0x540e,/*"后"*/
    0x6c60,/*"池"*/
    0x7528,/*"用"*/
    0x7535,/*"电"*/
    0x77e9,/*"矩"*/
    0x8bf7,/*"请"*/
    0x91cf,/*"量"*/
};

static const uint8_t full_front_ex_12x12_bitmaps[][24] = {
{0x20,0x00,0x10,0x00,0xFC,0x0F,0x03,0x00,0xFE,0x07,0x22,0x02,0x22,0x05,0xFE,0x08,0x21,0x03,0x21,0x04,0x20,0x0F,0x00,0x00},/*"低"*/
{0x20,0x00,0x10,0x00,0xFC,0x0F,0x03,0x00,0xF4,0x08,0x54,0x05,0x54,0x02,0xFF,0x05,0x54,0x04,0x54,0x08,0x74,0x08,0x00,0x00},/*"使"*/
{0x04,0x08,0x44,0x08,0x64,0x04,0xD4,0x03,0x4D,0x00,0x46,0x00,0x44,0x00,0xD4,0x07,0x64,0x08,0xC4,0x08,0x04,0x0E,0x00,0x00},/*"充"*/
{0x08,0x08,0x08,0x04,0x08,0x02,0x88,0x01,0x7F,0x00,0x08,0x00,0x08,0x08,0x08,0x08,0x08,0x08,0xF8,0x07,0x00,0x00,0x00,0x00},/*"力",*/
{0x00,0x08,0xFE,0x07,0x02,0x08,0x42,0x08,0x42,0x08,0x42,0x08,0xFA,0x0F,0x42,0x08,0x42,0x09,0x42,0x0A,0x02,0x08,0x00,0x00},/*"压",*/
{0x00,0x08,0x00,0x06,0xFE,0x01,0x12,0x00,0x92,0x0F,0x92,0x04,0x92,0x04,0x91,0x04,0x91,0x04,0x91,0x04,0x90,0x0F,0x00,0x00},/*"后"*/
{0x22,0x04,0x44,0x02,0x40,0x00,0xFC,0x07,0x20,0x08,0x10,0x08,0xFF,0x0B,0x08,0x08,0x04,0x09,0xFC,0x09,0x00,0x0C,0x00,0x00},/*"池"*/
{0x00,0x08,0xFE,0x07,0x92,0x00,0x92,0x00,0x92,0x00,0xFE,0x07,0x92,0x00,0x92,0x08,0x92,0x08,0xFE,0x0F,0x00,0x00,0x00,0x00},/*"用"*/
{0xFC,0x03,0x24,0x01,0x24,0x01,0x24,0x01,0xFF,0x07,0x24,0x09,0x24,0x09,0x24,0x09,0xFC,0x09,0x00,0x08,0x00,0x0E,0x00,0x00},/*"电",*/
{0x48,0x08,0x47,0x06,0xFC,0x01,0x44,0x06,0x40,0x00,0xFE,0x0F,0x12,0x09,0x12,0x09,0x12,0x09,0x12,0x09,0xF2,0x09,0x00,0x00},/*"矩",*/
{0x11,0x00,0xF2,0x0F,0x00,0x04,0x22,0x00,0xEA,0x0F,0xAA,0x02,0xBF,0x02,0xAA,0x02,0xAA,0x0A,0xEA,0x0F,0x22,0x00,0x00,0x00},/*"请"*/
{0x08,0x08,0xFF,0x0A,0xA9,0x0A,0xA9,0x0A,0xA9,0x0A,0xFB,0x0F,0xAD,0x0A,0xA9,0x0A,0xA9,0x0A,0xFF,0x0A,0x08,0x08,0x00,0x00},/*"量"*/
};

static struct xui_front_ex FULL_FRONT_EX_12X12 = {
    .size={
        .width = 12,
        .height = 12,
    },
    .unicodes = full_front_ex_12x12_unicodes,
    .bitmaps = full_front_ex_12x12_bitmaps[0],
    .count = sizeof(full_front_ex_12x12_unicodes)/sizeof(full_front_ex_12x12_unicodes[0]),
};

const uint8_t* battery_image[] = {
    battery_0p5,
    battery_1p5,
    battery_2p5,
    battery_3p5,
    battery_4p5,
    battery_5p5,
};

static struct xui dev;

void main_ui_init(const struct xui_hw* hw_if){
    xui_base_init(&dev, 128, 32, hw_if);
    xui_front_full_ex_bind(&XUI_FRONT_12X12, &FULL_FRONT_EX_12X12);
}

void main_ui_fresh_battery(uint8_t percent){
    struct xui_bitmap bitmap ={
        .size.width = 13,
        .size.height = 8,
        .buf = battery_image[(percent>100)?5:(percent/20)],
    };
    struct xui_point start = {
        .x = 114,
        .y = 0,
    };
    struct xui_point end = {
        .x = 127,
        .y = 7,
    };
    xui_base_set_mask(&dev, &start, &end);
    xui_base_draw_bitmap(&dev, &start, &bitmap);
}

void main_ui_fresh_arrow(bool is_up){
    struct xui_bitmap bitmap ={
        .size.width = 8,
        .size.height = 8,
        .buf = arrow_down,
    };
    if (is_up){
        bitmap.buf = arrow_up;
    }
    struct xui_point start = {
        .x = 104,
        .y = 0,
    };
    struct xui_point end = {
        .x = 111,
        .y = 7,
    };
    xui_base_set_mask(&dev, &start, &end);
    xui_base_draw_bitmap(&dev, &start, &bitmap);
}

void main_ui_fresh_light(bool is_on){
    struct xui_bitmap bitmap ={
        .size.width = 8,
        .size.height = 8,
        .buf = led_off,
    };
    if (is_on){
        bitmap.buf = led_on;
    }
    struct xui_point start = {
        .x = 94,
        .y = 0,
    };
    struct xui_point end = {
        .x = 101,
        .y = 7,
    };
    xui_base_set_mask(&dev, &start, &end);
    xui_base_draw_bitmap(&dev, &start, &bitmap);
}

void main_ui_fresh_grind(bool is_on){
    struct xui_point start = {
        .x = 84,
        .y = 0,
    };
    struct xui_point end = {
        .x = 91,
        .y = 7,
    };
    xui_base_set_mask(&dev, &start, &end);
    if (!is_on){
        xui_base_clear_rect(&dev, &start, &end);
    }else{
        struct xui_bitmap bitmap ={
            .size.width = 8,
            .size.height = 8,
            .buf = grind,
        };
        xui_base_draw_bitmap(&dev, &start, &bitmap);
    }
}

void main_ui_fresh_voltage(float voltage){
    struct xui_point start = {
        .x = 0,
        .y = 8,
    };
    struct xui_point end = {
        .x = 63,
        .y = 20,
    };
    xui_base_set_mask(&dev, &start, &end);
    xui_base_clear_rect(&dev, &start, &end);
    xui_text_print(&dev, &start, &XUI_FRONT_12X12, "电压:%.1fV  ", voltage);
}

void main_ui_fresh_torque(uint8_t torque){
    struct xui_point start = {
        .x = 64,
        .y = 8,
    };
    struct xui_point end = {
        .x = 127,
        .y = 20,
    };
    xui_base_set_mask(&dev, &start, &end);
    xui_base_clear_rect(&dev, &start, &end);
    xui_text_print(&dev, &start, &XUI_FRONT_12X12, "力矩:%dL", torque);
}

void main_ui_fresh_process(float percent){
    struct xui_point start = {
        .x = 0,
        .y = 22,
    };
    struct xui_point end = {
        .x = 127,
        .y = 31,
    };
    xui_base_set_mask(&dev, &start, &end);
    xui_process_bar_draw(&dev, &start, 128, 10, percent);
}

void main_ui_fresh_low_battery(void){
    struct xui_point start = {
        .x = 0,
        .y = 0,
    };
    struct xui_point end = {
        .x = 127,
        .y = 31,
    };
    xui_base_set_mask(&dev, &start, &end);
    xui_base_clear_rect(&dev, &start, &end);
    xui_base_set_mask(&dev, &start, &end);
    xui_base_draw_rounded_rect(&dev, &start, &end,9);
    start.x = 4;
    start.y = 4;
    end.x = 124;
    end.y = 27;
    xui_base_set_mask(&dev, &start, &end);
    xui_text_print_wrap(&dev, &start, &XUI_FRONT_12X12, "电池电量低,请充电后使用!!!", false);
}
