#include "soft_WWDG.h"

struct SoftWWDG_TypeDef{
	timebase_callback timebase;
	timeout_callback timeout;
	uint32_t timeouttick;
	uint32_t lastfeedtick;
	uint8_t index;
	SOFTWWDG_TRIGGERMODE mode;
	void* avg;					//上下文，方便库复用，不需要就填NULL
	bool inited;
};

static SoftWWDG_Handle SoftWWDG_List[MAX_SOFTWWDG_NUM] = {0};
static uint8_t softwwdg_num = 0;
static uint32_t enabled_softwwdg = 0x00000000;

SoftWWDG_Handle* SoftWWDG_Init(SoftWWDG_Config* cfg,timeout_callback timeout_callback,bool initalstatu)//initstatu表示初始化默认开启还是关闭
{
	SoftWWDG_Handle* out = NULL;
	if(cfg == NULL || cfg->timebase == NULL || timeout_callback == NULL || softwwdg_num >= MAX_SOFTWWDG_NUM){return out;}
	out = &SoftWWDG_List[softwwdg_num++];
	out->index = softwwdg_num - 1;
	out->timebase = cfg->timebase;
	out->avg = cfg->avg;
	out->mode = cfg->mode;
	out->timeout = timeout_callback;
	out->timeouttick = cfg->timeouttick;
	out->lastfeedtick = cfg->timebase();
	out->inited = true;
	if(initalstatu){
		SoftWWDG_Enable(out);
	}else{
		SoftWWDG_Disable(out);
	}
	return out;
}
bool SoftWWDG_Feed(SoftWWDG_Handle* Handle)
{
	if(Handle == NULL || Handle->timebase == NULL || Handle->inited == false){return false;}
	Handle->lastfeedtick = Handle->timebase();
	return true;
}

bool SoftWWDG_Enable(SoftWWDG_Handle* Handle)
{
	if(Handle == NULL || Handle->index >= MAX_SOFTWWDG_NUM || Handle->inited == false){return false;}
	enabled_softwwdg |= (1 << Handle->index);
	return true;
}

bool SoftWWDG_Disable(SoftWWDG_Handle* Handle)
{
	if(Handle == NULL || Handle->index >= MAX_SOFTWWDG_NUM || Handle->inited == false){return false;}
	enabled_softwwdg &= ~(1 << Handle->index);
	return true;
}

bool SoftWWDG_SetTimeOutTick(SoftWWDG_Handle* Handle,uint32_t outtick)
{
	if(Handle == NULL || Handle->index >= MAX_SOFTWWDG_NUM || Handle->inited == false){return false;}
	Handle->timeouttick = outtick;
	return true;
}

void SoftWWDG_Check(void)
{
	uint32_t n = enabled_softwwdg;
	uint8_t idx = 0;
	while(n){
		idx = __builtin_ctz(n);
		n &= ~(1 << idx);
		SoftWWDG_Handle* dog = &SoftWWDG_List[idx];
		if(dog->index >= MAX_SOFTWWDG_NUM || dog->inited == false || dog->timebase == NULL || dog->timeout == NULL){continue;}
		if(dog->timebase() - dog->lastfeedtick > dog->timeouttick){
			dog->timeout(dog->avg);
			if(dog->mode == SOFTWWDG_TRIGGERMODE_SINGLE){
				SoftWWDG_Disable(dog);
			}else{
				SoftWWDG_Enable(dog);
			}
		}
	}
}



