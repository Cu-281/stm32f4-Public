#ifndef __SERVO_H
#define __SERVO_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

//需要用户实现的外部逻辑
typedef int32_t (*servo_pos_ctrl)(int32_t target,int32_t val);
typedef int32_t (*servo_speed_ctrl)(int32_t target,int32_t val);
typedef int32_t (*servo_get_cnt)(void);
typedef void (*servo_set_motor_speed)(int32_t speed);
//伺服控制结构体
typedef struct{
//必要的外部函数回调
    servo_get_cnt get_cnt;
    servo_set_motor_speed set_motor_speed;
    servo_pos_ctrl pos_ctrl;
    servo_speed_ctrl speed_ctrl;
//控制相关参数
    int32_t target_cnt;
    int32_t target_speed;
    int32_t last_cnt;
    int32_t speed;
//死区参数
    uint32_t pos_deadband;
    uint32_t spd_deadband;
//控制界限
    uint32_t spd_ctrl_use_max;//速度环使用上界
    uint32_t spd_ctrl_use_min;//速度环使用下界
/*速度单位修正系数，用户合理填写以使编码器测量值与其电机控制函数相适应，
如果出现无法闭环的情况请将这个参数取相反数或者在电机速度设置回调里处理*/
    int64_t spd_fac;
    uint8_t shift;
	
} Servo_TypeDef;
//初始化
void Servo_Init(Servo_TypeDef* servo,
    servo_get_cnt get_cnt,
    servo_set_motor_speed set_motor_speed,
    servo_pos_ctrl pos_ctrl,
    servo_speed_ctrl speed_ctrl,
    float spd_fac,
    uint8_t shift);
//更新输出
void Servo_spd_Update(Servo_TypeDef* servo);//定时器中断或主循环非阻塞调用维持控制，建议频率200Hz以上
//可修改参数
static inline void Set_targrt_cnt(Servo_TypeDef* servo,int32_t target)//设定目标cnt值，主循环主要调用这个
{
    if(servo == NULL) return;
    servo->target_cnt = target;
}
static inline void Target_cnt_ADD(Servo_TypeDef* servo,int32_t ADD)
{
    if(servo == NULL) return;
    servo->target_cnt += ADD;
}
static inline void Set_pos_deadband(Servo_TypeDef* servo,uint32_t deadband)
{
    if(servo == NULL) return;
    servo->pos_deadband = deadband;
}
static inline void Set_spd_deadband(Servo_TypeDef* servo,uint32_t deadband)
{
    if(servo == NULL) return;
    servo->spd_deadband = deadband;
}
static inline void Set_spd_ctrl_use_max(Servo_TypeDef* servo,uint32_t line)
{
    if(servo == NULL) return;
    servo->spd_ctrl_use_max = line;
}
static inline void Set_spd_ctrl_use_min(Servo_TypeDef* servo,uint32_t line)
{
    if(servo == NULL) return;
    servo->spd_ctrl_use_min = line;
}
static inline void Set_spd_fac(Servo_TypeDef* servo,float fac)
{
    if(servo == NULL) return;
    servo->spd_fac = (int64_t)(fac*(1<<(servo->shift)));
}
/*将这个函数传给pos_ctrl即可跳过位置环，此时target_cnt为目标速度值（单位：cnt/调用周期），伺服退化为速度闭环;
 *传给spd_ctrl即可跳过速度环，任何情况下直接使用位置环输出的目标速度进行位置闭环
*/
static inline int32_t Ctrl_Pass_CallBack(int32_t target,int32_t val)
{
    (void)val;
    return target;
}



#endif
