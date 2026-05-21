#ifndef __COM_TYPES_H__
#define __COM_TYPES_H__

#include "gpio.h"


typedef enum
{
    COM_OK,
    COM_ERROR
} Com_Status;


// 按键类型
typedef enum
{
    KEY_NONE,
    KEY_UP,
    KEY_DOWN,
    KEY_LEFT,
    KEY_RIGHT,
    KEY_LEFT_X,
    KEY_RIGHT_X,
    KEY_LEFT_X_LONG,
    KEY_RIGHT_X_LONG
} Key_Type;


// 遥控数据，与状态不同，按一下只发一次信号
// 参数有正有负
typedef struct
{
    int16_t THR;
    int16_t YAW;
    int16_t PIT;
    int16_t ROL;
    uint8_t FIX_HEIGHT;   // 0: 表示空闲数据，1: 切换定高/不定高
    uint8_t SHUT_DOWN;    // 0: 表示空闲数据，1: 关机
} Remote_Struct;



#endif /* __COM_TYPES_H__ */

