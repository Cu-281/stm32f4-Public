#include "pid.h"

void pid_init_float(PID_typedef* PID,float Kp,float Ki,float Kd,float limiti,float limit_out,uint8_t shift){
	PID->Kp = (int)(Kp * (1<<shift));
	PID->Ki = (int)(Ki * (1<<shift));
	PID->Kd = (int)(Kd * (1<<shift));
	PID->limiti = (int)(limiti * (1<<shift));
	PID->limit_out = (int)(limit_out * (1<<shift));
	PID->lerror = 0;
	PID->lprev2_error = 0;
	PID->intergal = 0;
	PID->shift = shift;
}

/*float pid_use(float aim,float val,PID_typedef* PID){
	float r = 0;
	float error = aim - val;
	float P = error*(PID->Kp);
	
	PID->intergal += error*PID->Ki;
	if(PID->intergal > PID->limiti){PID->intergal = PID->limiti;}
	else if(PID->intergal < -PID->limiti){PID->intergal = -PID->limiti;}
	
	float D = (PID->Kd)*(error - PID->lerror);
	r = P + PID->intergal + D;
	
	PID->lerror = error;
	if(r > PID->limit_out){r = PID->limit_out;}
	else if(r < -PID->limit_out){r = -PID->limit_out;}
	return r;
}*/

void pid_init_int(PID_typedef* PID,int Kp,int Ki,int Kd,int64_t limiti,int64_t limit_out)
{
	PID->Kp = Kp;
	PID->Ki = Ki;
	PID->Kd = Kd;
	PID->limiti = limiti;
	PID->limit_out = limit_out;
	PID->lerror = 0;
	PID->lprev2_error = 0;
	PID->intergal = 0;
	PID->shift = 0;
}

int pid_use(int aim,int val,PID_typedef* PID)
{
	int64_t r = 0;
	int64_t error = aim - val;
	int64_t P = error*(PID->Kp);
	
	PID->intergal += error*PID->Ki;
	if(PID->intergal > PID->limiti){PID->intergal = PID->limiti;}
	else if(PID->intergal < -PID->limiti){PID->intergal = -PID->limiti;}
	
	int64_t D = (PID->Kd)*(error - PID->lerror);
	r = P + PID->intergal + D;
	
	PID->lerror = error;
	if(r > PID->limit_out){r = PID->limit_out;}
	else if(r < -PID->limit_out){r = -PID->limit_out;}
	return (int)((r)>>(PID->shift));
}

int pid_use_incremental(int aim, int val, PID_typedef* PID) {
    // 1. 计算当前误差
    int64_t error = aim - val;
    
    // 2. 计算增量 Δu（使用定点数，注意Ki已放大）
    int64_t delta = PID->Kp * (error - PID->lerror)          // 比例增量
                  + PID->Ki * error                         // 积分增量（消除静差）
                  + PID->Kd * (error - 2*PID->lerror + PID->lprev2_error); // 微分增量
    
    // 3. 限幅（防止单次增量过大，保护执行器）
    if (delta > PID->limit_out) delta = PID->limit_out;
    if (delta < -PID->limit_out) delta = -PID->limit_out;
    
    // 4. 更新误差历史（供下一拍使用）
    PID->lprev2_error = PID->lerror;
    PID->lerror = (int)error;
    
    // 5. 返回右移后的结果（与位置式一致）
    return (int)(delta >> PID->shift);
}
