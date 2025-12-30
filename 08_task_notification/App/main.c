#include <stdio.h>
#include <stdlib.h>
#include "FreeRTOS.h"
#include "task.h"

/* 定义任务句柄 (不再需要 SemaphoreHandle_t) */
// 发送方需要知道接收方是谁，所以我们需要保存 Handler 的句柄
TaskHandle_t xHandlerTaskHandle = NULL;

/* --- 任务 A：生产者 (Calculator) --- */
void vTaskCalculator(void *pvParameters);
/* --- 任务 B：消费者 (Handler) --- */
void vTaskHandler(void *pvParameters);

int main(void)
{
    // 创建任务
    // 注意：我们将 xHandlerTaskHandle 的地址传进去，以便在创建时就把句柄存起来
    // 这里的 &xHandlerTaskHandle 就是用来回传句柄的
    xTaskCreate(vTaskHandler, "Handler", 1000, NULL, 2, &xHandlerTaskHandle);

    // Calculator 不需要句柄，因为它不接收通知
    xTaskCreate(vTaskCalculator, "Calc", 1000, NULL, 1, NULL);

    vTaskStartScheduler();

    while (1) {}
    return 0;
}

void vTaskCalculator(void *pvParameters)
{
    while (1)
    {
        printf("[Calc] Calculating... (2s)\n");
        vTaskDelay(pdMS_TO_TICKS(2000));

        printf("[Calc] Done! Sending Notification directly to Handler.\n");

        /* 发送通知 (Give) */
        // 直接告诉 xHandlerTaskHandle 这个任务：“醒醒，有活了！”
        // 这会把目标任务的通知值 +1
        if (xHandlerTaskHandle != NULL)
        {
            xTaskNotifyGive(xHandlerTaskHandle);
        }
    }
}

void vTaskHandler(void *pvParameters)
{
    uint32_t ulNotificationValue;

    while (1)
    {
        /* 等待通知 (Take) */
        // 参数 1 (pdTRUE): 退出时将通知值清零 (模拟二值信号量)
        // 参数 2 (portMAX_DELAY): 死等
        // 返回值: 收到通知前的通知值
        ulNotificationValue = ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

        if (ulNotificationValue > 0)
        {
            printf("  >>> [Handler] Notification received! Value: %u\n", ulNotificationValue);
            printf("  >>> [Handler] Process complete.\n\n");
        }
    }
}
