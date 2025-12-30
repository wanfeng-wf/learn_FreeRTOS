#include <stdio.h>
#include <stdlib.h>
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

/* 定义计数信号量句柄 */
SemaphoreHandle_t xParkingLot = NULL;
/* --- 车辆任务 --- */
void vCarTask(void *pvParameters);

int main(void)
{
    /* 创建计数信号量 */
    // 参数 1 (Max): 3 个车位
    // 参数 2 (Init): 3 (一开始是空的，有 3 个可用资源)
    xParkingLot = xSemaphoreCreateCounting(3, 3);

    if (xParkingLot != NULL)
    {
        // 创建 5 辆车 (任务)
        xTaskCreate(vCarTask, "Car A", 1000, "Car A", 1, NULL);
        xTaskCreate(vCarTask, "Car B", 1000, "Car B", 1, NULL);
        xTaskCreate(vCarTask, "Car C", 1000, "Car C", 1, NULL);
        xTaskCreate(vCarTask, "Car D", 1000, "Car D", 1, NULL);
        xTaskCreate(vCarTask, "Car E", 1000, "Car E", 1, NULL);

        printf("=== Parking Lot Demo (3 Spots, 5 Cars) ===\n");
        vTaskStartScheduler();
    }

    while (1) {}
    return 0;
}

void vCarTask(void *pvParameters)
{
    // 获取车牌号 (任务名)
    char *pcCarName = (char *)pvParameters;

    while (1)
    {
        printf("🚗 [%s] Approaching parking lot...\n", pcCarName);

        /* 试图进闸 (Take) */
        // 如果计数器 > 0，成功进入，计数器减 1
        // 如果计数器 = 0，在此阻塞等待
        if (xSemaphoreTake(xParkingLot, portMAX_DELAY) == pdTRUE)
        {

            printf("✅ [%s] PARKED! (Occupying space)\n", pcCarName);

            // 模拟停车时间：随机 1~3 秒
            // 这里的 rand() 只是简单演示，实际工程中要注意重入性
            int wait_time = 1000 + (rand() % 2000);
            vTaskDelay(pdMS_TO_TICKS(wait_time));

            printf("👋 [%s] LEAVING... (Freeing space)\n", pcCarName);

            /* 出闸 (Give) */
            // 计数器加 1，唤醒外面排队的车
            xSemaphoreGive(xParkingLot);

            // 离开后去兜风一会儿，别立刻又回来抢，给别人点机会
            vTaskDelay(pdMS_TO_TICKS(1000));
        }
    }
}