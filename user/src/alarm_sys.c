/**
 * @file    alarm_sys.c
 * @brief   8.8 作业四：流水灯报警系统的实现。
 *          blink_led() / beep() 从 main.c 迁入，
 *          alarm_sys_func() 为死循环唯一入口。
 */
#include "alarm_sys.h"
#include "led.h"
#include "buzzer.h"

/* 函数定义：这里才是函数的具体实现 */
void blink_led(uint8_t led_num, uint16_t times, uint32_t delay_ms)
{
  uint16_t i = 0U; /* 循环计数变量 */

  /* if 判断：LED 编号只允许 1~4 */
  if (led_num > LED_COUNT)
  {
    return; /* return 直接结束当前函数 */
  }

  /* for 循环：初始化; 判断条件; 每次循环后执行 */
  for (i = 0U; i < times; i++)
  {
    led_on(led_num);          /* 点亮指定 LED */
    HAL_Delay(delay_ms);      /* 延时一段时间 */
    led_off(led_num);         /* 熄灭指定 LED */
    HAL_Delay(delay_ms);
  }
}

void beep(uint32_t beep_ms)
{
  buzzer_on();          /* 打开蜂鸣器 */
  HAL_Delay(beep_ms);   /* 保持响一段时间 */
  buzzer_off();         /* 关闭蜂鸣器 */
}

void alarm_sys_func(void)
{
    static uint8_t current_mode = ALARM_MODE_STANDBY; /* 系统当前模式 */
    static uint8_t cycle_count = 0;
    uint8_t i;

    /* switch 根据当前模式执行不同行为 */
    switch(current_mode)
    {
        case ALARM_MODE_STANDBY:
            /* 执行待机模式下的行为 */
            for (i = 1U; i <= LED_COUNT; i++)
            {
                led_off(i);
            }
            buzzer_off();
            HAL_Delay(500);
            break;

        case ALARM_MODE_RUN:
            /* 执行运行模式下的行为 */
            for (i = 1U; i <= LED_COUNT; i++)
            {
                blink_led(i, i, DELAY_NORMAL);
            }
            break;

        case ALARM_MODE_ALARM:
            /* 执行报警模式下的行为 */
            for (i = 1U; i <= LED_COUNT; i++)
            {
                blink_led(i, i, DELAY_FAST);
                beep(BEEP_SHORT);
            }
            break;

        default:
            /* 如果模式不合法，重置为待机模式 */
            current_mode = ALARM_MODE_STANDBY;
            break;
        }
    /* 每调用一次，计数器加 1；攒够 MODE_CYCLES 轮就切模式 */
    cycle_count++;
    if (cycle_count >= MODE_CYCLES)
    {
        cycle_count = 0;
        current_mode++;
        if (current_mode > ALARM_MODE_ALARM)
        {
            current_mode = ALARM_MODE_STANDBY;
        }
    }   
}
