#include <stdio.h>
#include <stdlib.h>
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

// 定义互斥量句柄
SemaphoreHandle_t xMutex = NULL;

void vPrintString(const char *pcString);
void vTaskA(void *pvParameters);
void vTaskB(void *pvParameters);

int main(void)
{
    // 创建互斥量
    xMutex = xSemaphoreCreateMutex();

    if (xMutex != NULL)
    {
        xTaskCreate(vTaskA, "TaskA", 1000, NULL, 1, NULL);
        xTaskCreate(vTaskB, "TaskB", 1000, NULL, 1, NULL);
        vTaskStartScheduler();
    }

    while (1) {}
    return 0;
}

void vPrintString(const char *pcString)
{
    // 进入临界区前：拿锁
    // portMAX_DELAY 表示：如果锁被别人占着，我就死等，直到拿到锁为止
    if (xMutex != NULL && xSemaphoreTake(xMutex, portMAX_DELAY) == pdTRUE)
    {
        // --- 开始：受保护区域 ---
        for (int i = 0; pcString[i] != '\0'; i++)
        {
            putchar(pcString[i]);
            fflush(stdout);
            // 加入微小延时，增加被打断的概率 (模拟慢速串口)
            for (int k = 0; k < 1000000; k++)
            {
                __asm volatile("nop");
            }
        }
        putchar('\n');
        // --- 结束：受保护区域 ---

        // 离开临界区后：还锁
        xSemaphoreGive(xMutex);
    }
}

void vTaskA(void *pvParameters)
{
    while (1)
    {
        vPrintString("AAAAAAAAAAAAAAAAAAAA");
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}

void vTaskB(void *pvParameters)
{
    while (1)
    {
        vPrintString("BBBBBBBBBBBBBBBBBBBB");
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}