#include <stdio.h>
#include "FreeRTOS.h"
#include "task.h"

/* --- 任务函数声明 --- */
void vBossTask(void *pvParameters);
void vEmployeeTask(void *pvParameters);

int main(void)
{
    /* 1. 创建 Boss 任务 (优先级 2 - 高) */
    xTaskCreate(vBossTask, /* 任务函数 */
                "Boss",    /* 任务名 */
                1000,      /* 栈大小 */
                NULL,      /* 参数 */
                2,         /* 优先级 */
                NULL       /* 句柄 */
    );

    /* 2. 创建 Employee 任务 (优先级 1 - 低) */
    xTaskCreate(vEmployeeTask, "Employee", 1000, NULL, 1, NULL);

    /* 3. 启动调度器 (从这里开始，main 函数停止执行，交给 FreeRTOS 接管) */
    printf("Starting Scheduler...\n");
    vTaskStartScheduler();

    /* 正常情况下永远不到这里 */
    while (1) {}
    return 0;
}

/* --- Boss 任务：优先级高 --- */
void vBossTask(void *pvParameters)
{
    while (1)
    {
        /* 模拟重要工作 */
        printf("[BOSS] I am working. (Priority 2)\n");

        // 用忙等待代替（模拟繁重的计算任务）
        for (int i = 0; i < 50000000; i++)
        {
            __asm volatile("nop");
        }
    }
}

/* --- Employee 任务：优先级低 --- */
void vEmployeeTask(void *pvParameters)
{
    while (1)
    {
        /* 模拟日常工作 */
        printf("  [Employee] I am working. (Priority 1)\n");

        /* 休息 500ms */
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}