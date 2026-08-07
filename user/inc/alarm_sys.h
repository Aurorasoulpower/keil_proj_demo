/**
 * @file    alarm_sys.h                            // ← 文件名
 * @brief   8.8 作业四：流水灯报警系统的声明与常量。  // ← 一句话说清这文件干嘛的
 */
#ifndef ALARM_SYS_H
#define ALARM_SYS_H
#include "stm32h7xx_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ── 系统模式 ── */
#define ALARM_MODE_STANDBY  0U
#define ALARM_MODE_RUN      1U
#define ALARM_MODE_ALARM    2U

#define LED_COUNT     4U
#define DELAY_NORMAL  300U
#define DELAY_FAST    100U
#define BEEP_SHORT    80U
#define MODE_CYCLES   3U

void blink_led(uint8_t led_num, uint16_t times, uint32_t delay_ms);
void beep(uint32_t beep_ms);
void alarm_sys_func(void);

#endif /* ALARM_SYS_H */