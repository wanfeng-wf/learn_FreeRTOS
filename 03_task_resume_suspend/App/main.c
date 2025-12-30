#include <stdio.h>
#include "FreeRTOS.h"
#include "task.h"

// 任务句柄，用于在外部操作任务
TaskHandle_t xTask2Handle = NULL;

void Task1(void *pvParameters);
void Task2(void *pvParameters);

int main()
{
    // 优先级 1 的周期任务
    xTaskCreate(Task1, "Sampler", 1000, NULL, 1, NULL);

    // 优先级 2 的突发任务
    xTaskCreate(Task2, "Processor", 1000, NULL, 2, &xTask2Handle);

    vTaskStartScheduler();

    while (1) {}
    return 0;
}

void Task1(void *pvParameters)
{
    TickType_t xLastWakeTime    = xTaskGetTickCount(); // 获取当前时间
    const TickType_t xFrequency = pdMS_TO_TICKS(1000);

    while (1)
    {
        // 使用绝对延时，保证每 1000ms 精准执行一次
        vTaskDelayUntil(&xLastWakeTime, xFrequency);

        printf("[Task1] I am running. (Priority 1)\n");
        printf("[Task1] Resume Task2. (Priority 1)\n");
        // 恢复 Task2 的运行
        if (xTask2Handle != NULL)
        {
            vTaskResume(xTask2Handle);
        }
    }
}

void Task2(void *pvParameters)
{
    while (1)
    {
        // 执行一段逻辑后主动挂起自己
        printf("[Task2] I am running. (Priority 2)\n");
        printf("[Task2] Suspend myself. (Priority 2)\n");
        // 等待 Task1 周期性地恢复它
        vTaskSuspend(NULL);
    }
}