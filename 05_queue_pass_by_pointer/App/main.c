#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

/* 定义大数据类型 */
typedef struct
{
    char buffer[100]; // 假设这是 1KB 的数据，这里用 100 演示
    uint32_t timestamp;
} BigData_t;

QueueHandle_t xPointerQueue = NULL;

/* --- 发送者：申请内存 -> 填数据 -> 发送指针 --- */
void vSenderTask(void *pvParameters);
/* --- 接收者：接收指针 -> 读数据 -> 释放内存 --- */
void vReceiverTask(void *pvParameters);

int main(void)
{
    // 关键点：队列的单元大小是 sizeof(BigData_t *)，也就是 4 字节
    // 即使 BigData_t 有 1MB 大，队列也只占 5 * 4 = 20 字节！
    xPointerQueue = xQueueCreate(5, sizeof(BigData_t *));

    if (xPointerQueue != NULL)
    {
        xTaskCreate(vSenderTask, "Sender", 1024, NULL, 2, NULL);
        xTaskCreate(vReceiverTask, "Receiver", 1024, NULL, 1, NULL);
        vTaskStartScheduler();
    }

    while (1) {}
    return 0;
}

void vSenderTask(void *pvParameters)
{
    BigData_t *pData = NULL; // 定义一个指针
    int count        = 0;

    while (1)
    {
        // 1. 动态申请内存 (只申请一份)
        pData = (BigData_t *)malloc(sizeof(BigData_t));

        if (pData != NULL)
        {
            // 2. 填充数据
            sprintf(pData->buffer, "Message #%d from Heap", count++);
            pData->timestamp = xTaskGetTickCount();

            printf("[Sender] Malloc & Send Addr: %p\n", pData);

            // 3. 发送指针 (注意：这里发送的是 pData 变量本身的地址，即指针的指针)
            // 队列里存的是：这块内存的地址
            if (xQueueSend(xPointerQueue, &pData, pdMS_TO_TICKS(100)) != pdPASS)
            {
                printf("Queue full! Freeing memory manually.\n");
                free(pData); // 发送失败必须释放，否则内存泄漏
            }
        }
        else
        {
            printf("Malloc failed!\n");
        }

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

/* --- 接收者：接收指针 -> 读数据 -> 释放内存 --- */
void vReceiverTask(void *pvParameters)
{
    BigData_t *pReceivedData = NULL; // 准备一个指针变量来接

    while (1)
    {
        // 1. 接收指针
        // 注意：我们读取的是一个地址
        if (xQueueReceive(xPointerQueue, &pReceivedData, portMAX_DELAY) == pdPASS)
        {

            // 2. 访问数据 (直接通过指针访问，不需要拷贝)
            if (pReceivedData != NULL)
            {
                printf("  [Receiver] Got Addr: %p | Msg: %s\n",
                       pReceivedData, pReceivedData->buffer);

                // 3. 关键：用完了必须释放！
                // 因为是 Sender 申请的，Receiver 负责释放 (Transfer of Ownership)
                free(pReceivedData);
                pReceivedData = NULL; // 防御性编程
            }
        }
    }
}
