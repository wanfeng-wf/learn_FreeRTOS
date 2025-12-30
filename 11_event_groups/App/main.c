#include <stdio.h>
#include <stdlib.h>
#include "FreeRTOS.h"
#include "task.h"
#include "event_groups.h"

/* 定义事件位 */
#define BIT_FUEL    (1 << 0) // 0x01
#define BIT_WEATHER (1 << 1) // 0x02
#define BIT_ENGINE  (1 << 2) // 0x04
#define ALL_READY   (BIT_FUEL | BIT_WEATHER | BIT_ENGINE)

EventGroupHandle_t xLaunchGroup;

/* --- 发射任务 (等待者) --- */
void vLaunchTask(void *pvParameters);
/* --- 模拟检查任务 (设置者) --- */
void vCheckTask(void *pvParameters);

int main(void)
{
    xLaunchGroup = xEventGroupCreate();

    if (xLaunchGroup != NULL)
    {
        xTaskCreate(vLaunchTask, "Launch", 1000, NULL, 2, NULL);
        xTaskCreate(vCheckTask, "Check", 1000, NULL, 1, NULL);
        vTaskStartScheduler();
    }
    
    while (1) {}
    return 0;
}

void vLaunchTask(void *pvParameters)
{
    while (1)
    {
        printf("🚀 [Launch] Waiting for all systems...\n");

        /* 等待所有 3 个条件同时满足 */
        // 参数3 (ClearOnExit): pdTRUE -> 发射完后把标志位清零，防止重复发射
        // 参数4 (WaitForAll): pdTRUE -> 必须 3 个位都为 1
        EventBits_t uxBits = xEventGroupWaitBits(
            xLaunchGroup,
            ALL_READY,
            pdTRUE,
            pdTRUE,
            portMAX_DELAY);

        if ((uxBits & ALL_READY) == ALL_READY)
        {
            printf("🔥 [Launch] All Systems GO! LIFT OFF!!!\n");
        }
    }
}

void vCheckTask(void *pvParameters)
{
    // 模拟检查燃料
    vTaskDelay(pdMS_TO_TICKS(1000));
    printf("⛽ [Check] Fuel Ready.\n");
    xEventGroupSetBits(xLaunchGroup, BIT_FUEL);

    // 模拟检查气象
    vTaskDelay(pdMS_TO_TICKS(1000)); // 再过1秒
    printf("🌤️ [Check] Weather Ready.\n");
    xEventGroupSetBits(xLaunchGroup, BIT_WEATHER);

    // 模拟检查引擎
    vTaskDelay(pdMS_TO_TICKS(1000)); // 再过1秒
    printf("⚙️ [Check] Engine Ready.\n");
    xEventGroupSetBits(xLaunchGroup, BIT_ENGINE);

    // 此时 Launch 任务应该会被唤醒
    vTaskDelete(NULL); // 任务自杀
}
