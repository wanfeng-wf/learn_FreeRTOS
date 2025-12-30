#include "FreeRTOS.h"
#include "task.h"
#include <stdio.h>

// 1. 定义任务函数
void vTaskFunction(void *pvParameters)
{
    const char *pcTaskName = "Task 1 is running\n";
    while (1)
    {
        printf("%s", pcTaskName);
        // 使用 vTaskDelay 而不是普通的 sleep，这样会释放 CPU 给其他任务
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

int main(void)
{
    // 2. 创建任务
    xTaskCreate(vTaskFunction, // 任务函数名
                "Task1",       // 任务名称（方便调试）
                1000,          // 栈大小
                NULL,          // 传递给任务的参数
                1,             // 优先级
                NULL           // 任务句柄
    );

    // 3. 启动调度器
    vTaskStartScheduler();

    // 正常情况下永远不会执行到这里
    while (1) {}

    return 0;
}