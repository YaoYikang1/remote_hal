#include "App_Process_Data.h"


int16_t joystick_bias[4] = {0};
#define JOYSTICK_BIAS_CALCULATE_COUNT 50

// 校验一次摇杆数据的时间间隔 = joystick_task的周期 * JOYSTICK_BIAS_CALCULATE_COUNT
static void App_Process_Calculate_Joystick(Remote_Struct *remote_data)
{
    // 测量多次数据，取平均值，作为需减去的偏移量
    int16_t joystick_bias_sum[4] = {0};
    for(uint8_t i = 0; i < JOYSTICK_BIAS_CALCULATE_COUNT; i++)
    {
        joystick_bias_sum[0] += remote_data->THR - 0;
        joystick_bias_sum[1] += remote_data->YAW - 500;
        joystick_bias_sum[2] += remote_data->PIT - 500;
        joystick_bias_sum[3] += remote_data->ROL - 500;
        vTaskDelay(10);
    }

    // joystick_bias[i] = joystick_bias_sum[i] / JOYSTICK_BIAS_CALCULATE_COUNT;
    joystick_bias[0] += joystick_bias_sum[0] / JOYSTICK_BIAS_CALCULATE_COUNT;
    joystick_bias[1] += joystick_bias_sum[1] / JOYSTICK_BIAS_CALCULATE_COUNT;
    joystick_bias[2] += joystick_bias_sum[2] / JOYSTICK_BIAS_CALCULATE_COUNT;
    joystick_bias[3] += joystick_bias_sum[3] / JOYSTICK_BIAS_CALCULATE_COUNT;
}

// 处理按键数据
void App_Process_Key_Data(Remote_Struct *remote_data)
{
    // 读取按键数据
    Key_Type key = Int_Key_Scan();

    switch (key)
    {
    case KEY_UP:
        // 上键按下
        debug_printfln("KEY_UP");
        // 操作偏移量，不然不会持续生效
        joystick_bias[2] -= 10;
        break;
    case KEY_DOWN:
        // 下键按下
        debug_printfln("KEY_DOWN");
        joystick_bias[2] += 10;
        break;
    case KEY_LEFT:
        // 左键按下
        debug_printfln("KEY_LEFT");
        joystick_bias[3] += 10;
        break;
    case KEY_RIGHT:
        // 右键按下
        debug_printfln("KEY_RIGHT");
        joystick_bias[3] -= 10;
        break;
    case KEY_LEFT_X:
        // 左上键按下
        debug_printfln("KEY_LEFT_X");
        remote_data->SHUT_DOWN = 1;
        break;
    case KEY_RIGHT_X:
        // 右上键按下
        debug_printfln("KEY_RIGHT_X");
        remote_data->FIX_HEIGHT = 1;
        break;
    case KEY_LEFT_X_LONG:
        // 左上键长按
        debug_printfln("KEY_LEFT_X_LONG");
        break;
    case KEY_RIGHT_X_LONG:
        // 右上键长按
        debug_printfln("KEY_RIGHT_X_LONG");
        // 校准摇杆
        App_Process_Calculate_Joystick(remote_data);
        break;
    default:
        break;
    }
}


// 摇杆任务与按键任务同时使用遥控数据问题，即线程安全问题
// 使用进入临界区解决该问题，执行一轮计算时间短的进入临界区
// 处理摇杆数据
void App_Process_Joystick_Data(Remote_Struct *remote_data)
{
    // 进入临界区
    taskENTER_CRITICAL();

    // 读取摇杆原始数据
    Int_Joystick_Scan(remote_data);

    // 确定范围和极性
    remote_data->THR = 1000 - (int32_t)remote_data->THR * 1000 / 4095;
    remote_data->YAW = 1000 - (int32_t)remote_data->YAW * 1000 / 4095;
    remote_data->PIT = 1000 - (int32_t)remote_data->PIT * 1000 / 4095;
    remote_data->ROL = 1000 - (int32_t)remote_data->ROL * 1000 / 4095;

    // 修正偏移量
    remote_data->THR -= joystick_bias[0];
    remote_data->YAW -= joystick_bias[1];
    remote_data->PIT -= joystick_bias[2];
    remote_data->ROL -= joystick_bias[3];

    // 限定数值范围，0 - 1000
    remote_data->THR = LIMIT(remote_data->THR, 0, 1000);
    remote_data->YAW = LIMIT(remote_data->YAW, 0, 1000);
    remote_data->PIT = LIMIT(remote_data->PIT, 0, 1000);
    remote_data->ROL = LIMIT(remote_data->ROL, 0, 1000);

    taskEXIT_CRITICAL();
}


