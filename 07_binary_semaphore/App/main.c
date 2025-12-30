#include <stdio.h>
#include <stdlib.h>
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

/* 定义二值信号量句柄 */
SemaphoreHandle_t xWorkSignal = NULL;

/* --- 任务 A：负责生产/计算 (生产者) --- */
void vTaskCalculator(void *pvParameters);
/* --- 任务 B：负责处理 (消费者) --- */
void vTaskHandler(void *pvParameters);

int main(void)
{
    // 创建二值信号量
    // 注意：二值信号量创建后，默认是 "空 (0)" 的。
    // 这意味着第一次 Take 一定会阻塞，直到有人 Give。
    xWorkSignal = xSemaphoreCreateBinary();

    if (xWorkSignal != NULL)
    {
        // 创建任务
        // 这里的优先级很有讲究：
        // 让 Handler (接收方) 优先级高一点，确保信号一来立刻响应
        xTaskCreate(vTaskHandler, "Handler", 1000, NULL, 2, NULL);
        xTaskCreate(vTaskCalculator, "Calc", 1000, NULL, 1, NULL);

        vTaskStartScheduler();
    }

    while (1) {}
    return 0;
}

void vTaskCalculator(void *pvParameters)
{
    while (1)
    {
        printf("[Calc] Calculating data... (2 seconds)\n");

        // 模拟耗时计算，延时 2 秒
        vTaskDelay(pdMS_TO_TICKS(2000));

        printf("[Calc] Calculation Done! Giving Signal.\n");

        // 发出信号 (Give)
        // 告诉等待的任务：活干完了，接棒！
        xSemaphoreGive(xWorkSignal);
    }
}

void vTaskHandler(void *pvParameters)
{
    while (1)
    {
        // 等待信号 (Take)
        // portMAX_DELAY: 只要没信号，我就死等，完全不占 CPU
        // 一旦 xWorkSignal 变为 1，这里立刻返回 pdTRUE，并扣除信号量变为 0
        if (xSemaphoreTake(xWorkSignal, portMAX_DELAY) == pdTRUE)
        {
            printf("  >>> [Handler] Signal received! Processing result.\n");
            // 模拟处理过程
            printf("  >>> [Handler] Process complete.\n\n");
        }
    }
}