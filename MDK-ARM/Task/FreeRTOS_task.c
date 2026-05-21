#include "FreeRTOS_task.h"


// 遥控数据
Remote_Struct remote_data = {0};


// 电源任务 
void power_task(void *pvParameters);
#define POWER_TASK_PRIORITY 3
#define POWER_TASK_STACK_SIZE 128
// 电源芯片持续24s-40s就会关机，设置24s以内激活即可
#define POWER_TASK_PERIOD 10000
TaskHandle_t power_task_handle;


// 通信任务
void communication_task(void *pvParameters);
#define COMMUNICATION_TASK_PRIORITY 4
#define COMMUNICATION_TASK_STACK_SIZE 128
#define COMMUNICATION_TASK_PERIOD 6
TaskHandle_t communication_task_handle;


// 按键任务
void key_task(void *pvParameters);
#define KEY_TASK_PRIORITY 4
#define KEY_TASK_STACK_SIZE 128
#define KEY_TASK_PERIOD 10
TaskHandle_t key_task_handle;


// 摇杆任务
void joystick_task(void *pvParameters);
#define JOYSTICK_TASK_PRIORITY 4
#define JOYSTICK_TASK_STACK_SIZE 128
#define JOYSTICK_TASK_PERIOD 10
TaskHandle_t joystick_task_handle;


// 显示任务
void display_task(void *pvParameters);
#define DISPLAY_TASK_PRIORITY 3
#define DISPLAY_TASK_STACK_SIZE 128
#define DISPLAY_TASK_PERIOD 10
TaskHandle_t display_task_handle;


void FreeRTOS_Start(void)
{
    // 1. 创建电源任务
    xTaskCreate(power_task, "power_task", POWER_TASK_STACK_SIZE, NULL, POWER_TASK_PRIORITY, &power_task_handle);

    // 2. 创建通信任务
    xTaskCreate(communication_task, "communication_task", COMMUNICATION_TASK_STACK_SIZE, NULL, COMMUNICATION_TASK_PRIORITY, &communication_task_handle);

    // 3. 创建按键任务
    xTaskCreate(key_task, "key_task", KEY_TASK_STACK_SIZE, NULL, KEY_TASK_PRIORITY, &key_task_handle);

    // 4. 创建摇杆任务
    xTaskCreate(joystick_task, "joystick_task", JOYSTICK_TASK_STACK_SIZE, NULL, JOYSTICK_TASK_PRIORITY, &joystick_task_handle);

    // 5. 创建显示任务
    xTaskCreate(display_task, "display_task", DISPLAY_TASK_STACK_SIZE, NULL, DISPLAY_TASK_PRIORITY, &display_task_handle);

    //启动调度器
    vTaskStartScheduler();
}



/**
 * @brief 电源任务
 * 定时启动一次，避免进入低功耗模式(关机)
 */
void power_task(void *pvParameters)
{
    // 获取当前时间
    TickType_t tick_count = xTaskGetTickCount();
    while(1)
    {
        // 开启电源
        Int_IP5305T_Start();
        vTaskDelayUntil(&tick_count, POWER_TASK_PERIOD);
    }
}



/**
 * @brief 通信任务
 * 1. 接收遥控数据
 * 2. 发送飞控数据
 */
void communication_task(void *pvParameters)
{
    // 初始化SI24R1
    Int_SI24R1_Init();

    // 获取当前时间
    TickType_t tick_count = xTaskGetTickCount();
    while(1)
    { 

        // 发送遥控数据
        App_Comm_Send_Data(&remote_data);

        vTaskDelayUntil(&tick_count, COMMUNICATION_TASK_PERIOD);
    }
}


/**
 * @brief 按键任务
 * 1. 读取按键数据
 * 2. 发送按键数据
 */
void key_task(void *pvParameters)
{
    // 获取当前时间
    TickType_t tick_count = xTaskGetTickCount();
    while(1)
    { 
        App_Process_Key_Data(&remote_data);

        vTaskDelayUntil(&tick_count, KEY_TASK_PERIOD);
    }
}


/**
 * @brief 摇杆任务
 * 1. 读取摇杆数据
 * 2. 发送摇杆数据
 */
void joystick_task(void *pvParameters)
{
    Int_Joystick_Init();
    // 获取当前时间
    TickType_t tick_count = xTaskGetTickCount();
    while(1)
    { 
        // 处理摇杆数据
        App_Process_Joystick_Data(&remote_data);

        vTaskDelayUntil(&tick_count, JOYSTICK_TASK_PERIOD);
    }
}

/**
 * @brief 显示任务
 * 1. 显示数据
 */
void display_task(void *pvParameters)
{
    App_Display_Start();
    // 获取当前时间
    TickType_t tick_count = xTaskGetTickCount();
    while(1)
    { 
        // 显示数据
        App_Display_Show();

        vTaskDelayUntil(&tick_count, DISPLAY_TASK_PERIOD);
    }
}

