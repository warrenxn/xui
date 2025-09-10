/*
 * @Description: 
 * @Autor: warren xu
 * @Date: 2025-08-21 17:12:06
 * @LastEditors: warren xu
 * @LastEditTime: 2025-08-26 13:35:26
 */
#include "base/inc/xui_text.h"
#include <stdarg.h>
#include <stdio.h> 

#define XUI_UNICODE_ERROR               0xFFFFFFFF
#define XUI_TEXT_WRITE_MAX_LEN          128

static uint8_t xui_get_step(const char* str_character){
    if (!str_character || *str_character == '\0') {
        return 0;
    }
    unsigned char c = (unsigned char)str_character[0];
    if (c < 0x80) {
        return 1;
    } else if ((c & 0xE0) == 0xC0) {
        return 2;
    } else if ((c & 0xF0) == 0xE0) {
        return 3;
    } else if ((c & 0xF8) == 0xF0) {
        return 4;
    }
    return 1;
}

static uint32_t xui_get_unicode(const char* character){
    if (!character || *character == '\0') {
        return XUI_UNICODE_ERROR;
    }
    unsigned char c = (unsigned char)character[0];
    if (c < 0x80) {
        return c;
    } else if ((c & 0xE0) == 0xC0) {
        // 2-byte UTF-8
        if ((character[1] & 0xC0) != 0x80) return XUI_UNICODE_ERROR;
        return ((c & 0x1F) << 6) | (character[1] & 0x3F);
    } else if ((c & 0xF0) == 0xE0) {
        // 3-byte UTF-8
        if ((character[1] & 0xC0) != 0x80 || (character[2] & 0xC0) != 0x80) return XUI_UNICODE_ERROR;
        return ((c & 0x0F) << 12) | ((character[1] & 0x3F) << 6) | (character[2] & 0x3F);
    } else if ((c & 0xF8) == 0xF0) {
        // 4-byte UTF-8
        if ((character[1] & 0xC0) != 0x80 || (character[2] & 0xC0) != 0x80 || (character[3] & 0xC0) != 0x80) return XUI_UNICODE_ERROR;
        return ((c & 0x07) << 18) | ((character[1] & 0x3F) << 12) | ((character[2] & 0x3F) << 6) | (character[3] & 0x3F);
    }
    return XUI_UNICODE_ERROR;
}

static bool find_unicode_in_front_ex(const struct xui_front_ex* front_ex, uint32_t unicode, struct xui_bitmap* bitmap){
    bool ret = false;
    if (front_ex && bitmap){
        uint32_t left = 0;
        uint32_t right = front_ex->count - 1;
        while (left <= right) {
            uint32_t mid = left + (right - left) / 2;
            if (front_ex->unicodes[mid] == unicode) {
                uint32_t bitmap_index = (front_ex->size.height-1)/8 +1;
                bitmap_index *= mid;
                bitmap_index *= front_ex->size.width;
                bitmap->size = front_ex->size;
                bitmap->buf = &front_ex->bitmaps[bitmap_index];
                ret = true;
                break;
            } else if (front_ex->unicodes[mid] < unicode) {
                left = mid + 1;
            } else {
                if (mid == 0) {
                    break; // Prevent underflow
                }
                right = mid - 1;
            }
        }
    }
    return ret;
}

void _xui_text_write(const struct xui* device, const struct xui_point* start, const struct xui_front* front, const char* str, bool is_inverse, bool is_flush){
    if (device && start && front && str){
        struct xui_point draw_point = *start;
        uint32_t unicode = xui_get_unicode(str);
        const char* current_char = str;
        while (*current_char != '\0' && unicode != XUI_UNICODE_ERROR){
            struct xui_bitmap bit_map = {.buf = NULL};
            unicode = xui_get_unicode(current_char);
            bool find_next = front->half_front_get_bitmap(front, unicode, &bit_map)?false:true;
            if (front->full_front_get_bitmap && find_next){
                find_next = (front->full_front_get_bitmap(front, unicode, &bit_map))?false:true;
            }
            if(front->half_front_ex && find_next){
                find_next = (find_unicode_in_front_ex(front->half_front_ex, unicode, &bit_map))?false:true;
            }
            if (front->full_front_ex && find_next){
                find_unicode_in_front_ex(front->full_front_ex, unicode, &bit_map);
            }
            if (bit_map.buf){
                _xui_base_draw_bitmap(device, &draw_point, &bit_map, is_inverse, is_flush);
                current_char += xui_get_step(current_char);
            }
            draw_point.x += bit_map.size.width;
        }
    }
}

void _xui_text_write_wrap(const struct xui* device, const struct xui_point* start, const struct xui_front* front, const char *str, bool is_inverse, bool is_flush){
    if (device && start && front && str) {
        int max_width = device->mask.end.x - device->mask.start.x;
        if (device->mask.start.x < start->x) {
            max_width = device->mask.end.x- start->x;
        }
        struct xui_point draw_point = *start;
        const char* current_char = str;
        int line_height = front->half_size.height;
        int line_start_x = start->x;
        int current_line_width = 0;

        while (*current_char != '\0') {
            uint32_t unicode = xui_get_unicode(current_char);
            struct xui_bitmap bit_map = {.size.width=0, .buf = NULL};
            bool find_next = front->half_front_get_bitmap(front, unicode, &bit_map)?false:true;
            if (front->full_front_get_bitmap && find_next){
                find_next = (front->full_front_get_bitmap(front, unicode, &bit_map))?false:true;
            }
            if(front->half_front_ex && find_next){
                find_next = (find_unicode_in_front_ex(front->half_front_ex, unicode, &bit_map))?false:true;
            }
            if (front->full_front_ex && find_next){
                find_unicode_in_front_ex(front->full_front_ex, unicode, &bit_map);
            }
            int char_width = bit_map.size.width;
            if (current_line_width + char_width > max_width) {
                draw_point.x = line_start_x;
                draw_point.y += line_height;
                current_line_width = 0;
            }
            if (bit_map.buf) {
                _xui_base_draw_bitmap(device, &draw_point, &bit_map, is_inverse, is_flush);
            }
            draw_point.x += char_width;
            current_line_width += char_width;
            current_char += xui_get_step(current_char);
        }
    }
}

void _xui_text_print(const struct xui* device, const struct xui_point* start, const struct xui_front* front, bool is_inverse, bool is_flush, const char *fmt, ...){
    va_list varglist;
	va_start(varglist,fmt);
    char str[XUI_TEXT_WRITE_MAX_LEN] = {0};
	vsnprintf(str,XUI_TEXT_WRITE_MAX_LEN,fmt,varglist);
	va_end(varglist);
    _xui_text_write(device,start,front,str,is_inverse,is_flush);
}

void _xui_text_print_wrap(const struct xui* device, const struct xui_point* start, const struct xui_front* front, bool is_inverse, bool is_flush, const char *fmt, ...){
    va_list varglist;
    va_start(varglist,fmt);
    char str[XUI_TEXT_WRITE_MAX_LEN] = {0};
    vsnprintf(str,XUI_TEXT_WRITE_MAX_LEN,fmt,varglist);
    va_end(varglist);
    _xui_text_write_wrap(device,start,front,str,is_inverse,is_flush);
}

inline void xui_text_print(const struct xui* device, const struct xui_point* start, const struct xui_front* front, const char *fmt, ...){
    _xui_text_print(device,start,front,false,true,fmt);
}

inline void xui_text_print_inverse(const struct xui* device, const struct xui_point* start, const struct xui_front* front, const char *fmt, ...){
    _xui_text_print(device,start,front,false,true,fmt);
}

inline void xui_text_print_wrap(const struct xui* device, const struct xui_point* start, const struct xui_front* front, const char *fmt, ...){
    _xui_text_print_wrap(device,start,front,false,true,fmt);
}

inline void xui_text_print_wrap_inverse(const struct xui* device, const struct xui_point* start, const struct xui_front* front, const char *fmt, ...){
    _xui_text_print_wrap(device,start,front,false,true,fmt);
}
