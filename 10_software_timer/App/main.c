#include <stdio.h>
#include <stdlib.h>
#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"

/* 定义定时器句柄 */
TimerHandle_t xAutoTimer    = NULL;
TimerHandle_t xOneShotTimer = NULL;

/* --- 周期性心跳 --- */
// 必须是非阻塞的！快进快出！
void vAutoReloadCallback(TimerHandle_t xTimer);
/* --- 单次执行 (模拟关背光) --- */
void vOneShotCallback(TimerHandle_t xTimer);

int main(void)
{
    /* 创建自动重装定时器 (Auto-reload) */
    xAutoTimer = xTimerCreate(
        "Heartbeat",         // 名字
        pdMS_TO_TICKS(1000), // 周期: 1000ms
        pdTRUE,              // pdTRUE = 自动重装
        (void *)0,           // 定时器 ID (如果有多个定时器共用一个回调，可以用 ID 区分)
        vAutoReloadCallback  // 回调函数
    );

    /* 创建单次定时器 (One-shot) */
    xOneShotTimer = xTimerCreate(
        "Backlight",         // 名字
        pdMS_TO_TICKS(5000), // 周期: 5000ms
        pdFALSE,             // pdFALSE = 单次模式
        (void *)1,           // ID
        vOneShotCallback     // 回调函数
    );

    /* 启动定时器 */
    // 注意：xTimerStart 实际上是向命令队列发送命令，需要调度器启动后才会真正处理
    // 但在这里调用是可以的，命令会先存着
    if ((xAutoTimer != NULL) && (xOneShotTimer != NULL))
    {
        xTimerStart(xAutoTimer, 0);
        xTimerStart(xOneShotTimer, 0); // 启动 5秒 倒计时
    }

    /* 启动调度器 */
    vTaskStartScheduler();

    while (1) {}
    return 0;
}

void vAutoReloadCallback(TimerHandle_t xTimer)
{
    static int count = 0;
    count++;

    // 获取当前 Tick
    TickType_t xNow = xTaskGetTickCount();

    printf("❤️ [Heartbeat] Count: %d | Time: %lu ms\n", count, xNow);
}

void vOneShotCallback(TimerHandle_t xTimer)
{
    TickType_t xNow = xTaskGetTickCount();
    printf("🌑 [Backlight] Timeout! Turning off screen. | Time: %lu ms\n", xNow);
}