#include "App_Comm_Data.h"


uint8_t tx_data_buff[TX_PLOAD_WIDTH];


/**
 * 线程安全问题，通信任务和按键任务都会对定高和关机数据进行修改
 * 
 */
void App_Comm_Send_Data(Remote_Struct *remote_data)
{
    // 1.唯一性校验，帧头校验   3个字节
    // 2.将需要发送的数据以最小的字节占用打包，数字int16_t存放
    // THR: 2个字节  YAW: 2个字节  PIT: 2个字节  ROL: 2个字节  FIX_HEIGHT: 1个字节  SHUT_DOWN: 1个字节,共10个字节
    // 3.确保数据的准确性，帧尾校验  校验和 4个字节

    // 帧头校验
    tx_data_buff[0] = FRAME0;
    tx_data_buff[1] = FRAME1;
    tx_data_buff[2] = FRAME2;

    // 拼接数据，低八位在前
    tx_data_buff[3] = remote_data->THR;
    tx_data_buff[4] = remote_data->THR >> 8;

    tx_data_buff[5] = remote_data->YAW;
    tx_data_buff[6] = remote_data->YAW >> 8;

    tx_data_buff[7] = remote_data->PIT;
    tx_data_buff[8] = remote_data->PIT >> 8;

    tx_data_buff[9] = remote_data->ROL;
    tx_data_buff[10] = remote_data->ROL >> 8;

    taskENTER_CRITICAL();
    tx_data_buff[11] = remote_data->FIX_HEIGHT;
    tx_data_buff[12] = remote_data->SHUT_DOWN;

    // 每次使用完数据之后，清空为0
    remote_data->FIX_HEIGHT = 0;
    remote_data->SHUT_DOWN = 0;
    taskEXIT_CRITICAL();

    // 准确性校验   校验和
    uint32_t check_sum = 0;
    for (int i = 0; i < 13; i++)
    {
        check_sum += tx_data_buff[i];
    }

    tx_data_buff[13] = check_sum;
    tx_data_buff[14] = check_sum >> 8;
    tx_data_buff[15] = check_sum >> 16;
    tx_data_buff[16] = check_sum >> 24;
    

    // 使用SI24R1发送数据
    Int_SI24R1_TxPacket(tx_data_buff);
    
}


