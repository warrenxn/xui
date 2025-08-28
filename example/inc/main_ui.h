/*
 * @Description: 
 * @Autor: warren xu
 * @Date: 2025-08-25 13:32:17
 * @LastEditors: warren xu
 * @LastEditTime: 2025-08-28 10:03:08
 */
#ifndef __MAIN_UI_H__
#define __MAIN_UI_H__

#include <stdint.h>
#include <stdbool.h>

#include "base/inc/xui_base.h"

void main_ui_init(const struct xui_hw* hw_if);
void main_ui_fresh_battery(uint8_t percent);
void main_ui_fresh_light(bool is_on);
void main_ui_fresh_grind(bool is_on);
void main_ui_fresh_arrow(bool is_up);
void main_ui_fresh_voltage(float voltage);
void main_ui_fresh_torque(uint8_t torque);
void main_ui_fresh_process(float percent);
void main_ui_fresh_low_battery(void);

#endif
