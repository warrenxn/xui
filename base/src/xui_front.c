/*
 * @Description:
 * @Autor: warren xu
 * @Date: 2025-08-25 10:13:08
 * @LastEditors: warren xu
 * @LastEditTime: 2025-08-26 09:28:17
 */
#include "base/inc/xui_front.h"

bool xui_front_half_ex_bind(struct xui_front* front, const struct xui_front_ex* front_ex){
    bool ret = false;
    if (front && front_ex){
        if (front->half_size.width == front_ex->size.width && front->half_size.height == front_ex->size.height){
            front->half_front_ex = front_ex;
            ret = true;
        }
    }
    return ret;
}

bool xui_front_full_ex_bind(struct xui_front* front, const struct xui_front_ex* front_ex){
    bool ret = false;
    if (front && front_ex){
        if (front->half_size.width*2 == front_ex->size.width && front->half_size.height == front_ex->size.height){
            front->half_front_ex = front_ex;
            ret = true;
        }
    }
    return ret;
}
