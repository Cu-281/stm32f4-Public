#ifndef __SOFT_WWDG_H
#define __SOFT_WWDG_H
//其实不只是看门狗，可用于一切需要延时执行的任务
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

#ifndef MAX_SOFTWWDG_NUM
#define MAX_SOFTWWDG_NUM 12
#endif
#if MAX_SOFTWWDG_NUM > 32
#error "MAX_SOFTWWDG_NUM must between 1 and 32!"
#endif
typedef enum{
	SOFTWWDG_TRIGGERMODE_SINGLE = 0,
	SOFTWWDG_TRIGGERMODE_LOOP
}SOFTWWDG_TRIGGERMODE;
/*时基回调*/
typedef uint32_t(*timebase_callback)(void);

/*触发回调*/
typedef void(*timeout_callback)(void* avg);

typedef struct SoftWWDG_TypeDef SoftWWDG_Handle;

typedef struct {
	timebase_callback timebase;
	uint32_t timeouttick;
	SOFTWWDG_TRIGGERMODE mode;
	void* avg;					//上下文，方便库复用，不需要就填NULL
}SoftWWDG_Config;

SoftWWDG_Handle* SoftWWDG_Init(SoftWWDG_Config* cfg,timeout_callback timeout_callback,bool initalstatu);//initstatu表示初始化默认开启还是关闭

bool SoftWWDG_Feed(SoftWWDG_Handle* Handle);

bool SoftWWDG_Enable(SoftWWDG_Handle* Handle);

bool SoftWWDG_Disable(SoftWWDG_Handle* Handle);

bool SoftWWDG_SetTimeOutTick(SoftWWDG_Handle* Handle,uint32_t outtick);

void SoftWWDG_Check(void);


#endif
