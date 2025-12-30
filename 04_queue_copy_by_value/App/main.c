#include <stdio.h>
#include <stdlib.h>
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

/* --- 定义数据结构 --- */
// 这是一个典型的传感器数据包
typedef struct
{
    uint8_t ucSensorID;   // 传感器 ID (比如 1=温度, 2=湿度)
    float fTemperature;   // 采集到的数值
    uint32_t ulTimeStamp; // 采集的时间 (Tick)
} SensorData_t;

/* 定义队列句柄 */
QueueHandle_t xSensorQueue = NULL;

/* --- 生产者任务：模拟传感器读取 --- */
void vSenderTask(void *pvParameters);
/* --- 消费者任务：处理数据 --- */
void vReceiverTask(void *pvParameters);

int main(void)
{
    printf("=== FreeRTOS Struct Queue Demo ===\n");

    /* 创建队列 */
    // 关键点：每个单元的大小必须是 sizeof(SensorData_t)
    // 我们让队列深度为 3，意味着最多能存 3 个结构体
    xSensorQueue = xQueueCreate(3, sizeof(SensorData_t));

    if (xSensorQueue != NULL)
    {
        // 创建任务
        xTaskCreate(vSenderTask, "SensorNode", 1000, NULL, 2, NULL);
        xTaskCreate(vReceiverTask, "Display", 1000, NULL, 1, NULL);

        vTaskStartScheduler();
    }
    else
    {
        printf("Queue creation failed!\n");
    }

    while (1) {}
    return 0;
}

void vSenderTask(void *pvParameters)
{
    SensorData_t xDataToSend;
    BaseType_t xStatus;

    // 初始化固定 ID
    xDataToSend.ucSensorID   = 1;
    xDataToSend.fTemperature = 25.0;

    while (1)
    {
        // 1. 更新数据 (模拟温度升高)
        xDataToSend.fTemperature += 0.5;
        if (xDataToSend.fTemperature > 40.0)
            xDataToSend.fTemperature = 25.0;

        // 记录当前系统时间
        xDataToSend.ulTimeStamp = xTaskGetTickCount();

        printf("[Sender] Measuring... Temp: %.2f (Tick: %u)\n",
               xDataToSend.fTemperature, xDataToSend.ulTimeStamp);

        // 发送结构体到队列
        // 注意：这里传入的是结构体的地址 &xDataToSend
        // FreeRTOS 会自动把 sizeof(SensorData_t) 这么大的数据拷进队列
        xStatus = xQueueSend(xSensorQueue, &xDataToSend, pdMS_TO_TICKS(100));

        if (xStatus != pdPASS)
        {
            printf("[Sender] Queue is full! Data lost.\n");
        }

        // 模拟采样间隔 1秒
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void vReceiverTask(void *pvParameters)
{
    SensorData_t xReceivedData; // 创建一个本地变量来接收数据
    BaseType_t xStatus;

    while (1)
    {
        // 从队列读取结构体
        // 数据会从队列拷贝到 &xReceivedData 这个变量里
        xStatus = xQueueReceive(xSensorQueue, &xReceivedData, portMAX_DELAY);

        if (xStatus == pdPASS)
        {
            printf("  [Receiver] Got Data! ID: %d | Temp: %.2f | Time: %u ms\n",
                   xReceivedData.ucSensorID,
                   xReceivedData.fTemperature,
                   xReceivedData.ulTimeStamp);
        }
    }
}