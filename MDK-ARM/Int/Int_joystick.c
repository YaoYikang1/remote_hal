#include "Int_joystick.h"

uint16_t joystick_value[4] = {0};

void Int_Joystick_Init(void)
{
    // ADC 校验
    HAL_ADCEx_Calibration_Start(&hadc1);

    // 1.启动ADC
    // DMA传输数据的顺序
    // 0：油门，1：偏航角，2：俯仰角，3：横滚角
    HAL_ADC_Start_DMA(&hadc1, (uint32_t *)joystick_value, 4);
}

void Int_Joystick_Scan(Remote_Struct *remote_data)
{
    // 将扫描得到的数据存入结构体中
    remote_data->THR = joystick_value[0];
    remote_data->YAW = joystick_value[1];
    remote_data->PIT = joystick_value[2];
    remote_data->ROL = joystick_value[3];
}


