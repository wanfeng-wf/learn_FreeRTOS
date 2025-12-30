#include <stdio.h>
#include "FreeRTOS.h"
#include "task.h"
#include "event_groups.h"

/* 定义事件位 */
#define BIT_FIRE_ALARM (1 << 0) // 第0位代表火警

EventGroupHandle_t xSystemEventGroup;

/* --- 警报任务 (接收者 A) --- */
void vSirenTask(void *pvParameters);
/* --- 门禁任务 (接收者 B) --- */
void vGateTask(void *pvParameters);
/* --- 烟雾传感器任务 (触发者) --- */
void vSensorTask(void *pvParameters);
/* --- 消防员复位任务 (用于清除标志) --- */
void vFiremanTask(void *pvParameters);

int main(void)
{
    xSystemEventGroup = xEventGroupCreate();

    if (xSystemEventGroup != NULL)
    {
        // 创建任务
        xTaskCreate(vSirenTask, "Siren", 1024, NULL, 2, NULL);
        xTaskCreate(vGateTask, "Gate", 1024, NULL, 2, NULL);
        xTaskCreate(vSensorTask, "Sensor", 1024, NULL, 3, NULL); // 传感器优先级高一点，确保先发出
        xTaskCreate(vFiremanTask, "Fireman", 1024, NULL, 3, NULL);

        vTaskStartScheduler();
    }

    while (1) {}
    return 0;
}

void vSirenTask(void *pvParameters)
{
    while (1)
    {
        /* 等待火警信号 */
        // 参数3 (ClearOnExit): pdFALSE -> 我醒来后不要清除标志，让别人也能看到！
        // 参数4 (WaitForAll): pdFALSE -> 这里只等 1 个位，无所谓
        EventBits_t uxBits = xEventGroupWaitBits(
            xSystemEventGroup,
            BIT_FIRE_ALARM,
            pdFALSE, // <--- 关键：醒来不清除
            pdFALSE,
            portMAX_DELAY);

        if ((uxBits & BIT_FIRE_ALARM) != 0)
        {
            printf("📢 [Siren] ALARM ON! Wee-Woo-Wee-Woo!\n");
            // 模拟处理时间
            vTaskDelay(pdMS_TO_TICKS(1000));
        }
    }
}

void vGateTask(void *pvParameters)
{
    while (1)
    {
        EventBits_t uxBits = xEventGroupWaitBits(
            xSystemEventGroup,
            BIT_FIRE_ALARM,
            pdFALSE, // <--- 关键：醒来不清除
            pdFALSE,
            portMAX_DELAY);

        if ((uxBits & BIT_FIRE_ALARM) != 0)
        {
            printf("🚪 [Gate] Emergency Protocol: Opening all doors!\n");
            // 模拟处理时间
            vTaskDelay(pdMS_TO_TICKS(1000));
        }
    }
}

void vSensorTask(void *pvParameters)
{
    // 模拟正常运行 3秒
    printf("🟢 [Sensor] System Normal...\n");
    vTaskDelay(pdMS_TO_TICKS(3000));

    printf("\n🔥 [Sensor] FIRE DETECTED! Broadcasting event...\n");

    /* --- 广播事件：置位 --- */
    // 这一行执行后，Siren 和 Gate 会几乎同时醒来
    xEventGroupSetBits(xSystemEventGroup, BIT_FIRE_ALARM);

    // 任务完成使命，自杀
    vTaskDelete(NULL);
}

void vFiremanTask(void *pvParameters)
{
    // 假设消防员 5秒 后赶到并灭火
    vTaskDelay(pdMS_TO_TICKS(8000));

    printf("\n🚒 [Fireman] Fire extinguished. Resetting system.\n");

    // 手动清除标志位，警报解除
    xEventGroupClearBits(xSystemEventGroup, BIT_FIRE_ALARM);

    vTaskDelete(NULL);
}