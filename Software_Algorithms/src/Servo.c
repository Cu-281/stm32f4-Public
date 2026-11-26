#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "Servo.h"
//伺服控制库，传入电机控制和控制器回调即可使用
static inline int32_t ABS(int32_t num){
    return (num >= 0) ? num : (-num);
}
//初始化
void Servo_Init(Servo_TypeDef* servo,
    servo_get_cnt get_cnt,
    servo_set_motor_speed set_motor_speed,
    servo_pos_ctrl pos_ctrl,
    servo_speed_ctrl speed_ctrl,
    float spd_fac,//单位为r/T,1/T*N，T为调用周期，N为每转cnt值
    uint8_t shift)
{
    //函数指针
    servo->get_cnt = get_cnt;
    servo->set_motor_speed = set_motor_speed;
    servo->pos_ctrl = pos_ctrl;
    servo->speed_ctrl = speed_ctrl;
    //默认参数
    servo->spd_ctrl_use_max = 100;
    servo->spd_ctrl_use_min = 5;
    servo->pos_deadband = 1;
    servo->spd_deadband = 5;
    //初始参数
    int32_t init_cnt = get_cnt();
    servo->target_cnt = init_cnt;
    servo->target_speed = 0;
    servo->speed = 0;
    servo->last_cnt = init_cnt;
    servo->spd_fac = (int64_t)(spd_fac*(1ULL<<shift));
    servo->shift = shift;
}


//更新输出
void Servo_spd_Update(Servo_TypeDef* servo)//定时器中断或主循环非阻塞调用维持控制，建议频率1000Hz以上，最少不低于200Hz
{
    if (servo == NULL) return;
    int32_t now_cnt = servo->get_cnt();
    int32_t last_cnt = servo->last_cnt;
    int32_t speed = ((now_cnt - last_cnt)*servo->spd_fac)>>servo->shift;
    int32_t target_cnt = servo->target_cnt;
    int32_t target_speed = 0;
    //位置环输出期望速度
    if (ABS(now_cnt - target_cnt) > servo->pos_deadband) {
        target_speed = servo->pos_ctrl(target_cnt,now_cnt);
    }
    //范围内启用速度环
    if (ABS(now_cnt - target_cnt) >= servo->spd_ctrl_use_max) {
        servo->set_motor_speed(target_speed);
    }else if (ABS(now_cnt - target_cnt) >= servo->spd_ctrl_use_min) {
        if (ABS(speed - target_speed) > servo->spd_deadband) {
            servo->set_motor_speed(servo->speed_ctrl(target_speed,speed));
        }else {
            servo->set_motor_speed(target_speed);
        }
    }else{
        servo->set_motor_speed(target_speed);
    }
    servo->last_cnt = now_cnt;
    servo->speed = speed;
}
