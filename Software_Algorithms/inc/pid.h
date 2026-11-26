#ifndef PID_H
#define PID_H
#include <stdint.h>
/*typedef struct {
	float Kp;
	float Ki;
	float Kd;
	float limiti;
	float limit_out;
	float lerror;
	float intergal;
	
} PID_typedef;*/

typedef struct {
	int Kp,Ki,Kd;
	int64_t limiti;
	int64_t limit_out;
	int lerror;
	int lprev2_error; 
	int64_t intergal;
	uint8_t shift;
} PID_typedef;

void pid_init_float(PID_typedef* PID,float Kp,float Ki,float Kd,float limiti,float limit_out,uint8_t shift);
//float pid_use(float aim,float val,PID_typedef* PID);
void pid_init_int(PID_typedef* PID,int Kp,int Ki,int Kd,int64_t limiti,int64_t limit_out);
int pid_use(int aim,int val,PID_typedef* PID);
int pid_use_incremental(int aim, int val, PID_typedef* PID);


#endif
