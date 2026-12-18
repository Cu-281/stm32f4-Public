#include "PrioQueue.h"

bool PrioQueue_Init(PrioQueue_Template* tem,
                    PrioQueue_TypeDef* PQ,
                    void* arr,
                    uint16_t arrlen)
{
    if (tem == NULL || PQ == NULL || arr == NULL || arrlen == 0) {
        return false;
    }
    if (tem->deeps == NULL || tem->typesize == 0 || tem->ac_max == 0) {
        return false;
    }

    /* arrlen 按数组元素数使用：总深度不能超过 arr 可容纳的元素数 */
    size_t total_elems = 0;
    for (uint8_t i = 0; i < PRIONUM; i++) {
        total_elems += (size_t)tem->deeps[i];
    }
    if (total_elems > (size_t)arrlen) {
        return false;
    }

    PQ->ac_max = tem->ac_max;
    PQ->fre_max = tem->fre_max;
	PQ->typesize = tem->typesize;
	
    uint8_t* base = (uint8_t*)arr;
    size_t offset_elems = 0;

    for (uint8_t i = 0; i < PRIONUM; i++) {
        uint16_t depth = (uint16_t)tem->deeps[i];
        void* sub_buffer = base + offset_elems * tem->typesize;

        Queue_Init(&PQ->queuearr[i].queue,
                   sub_buffer,
                   (size_t)depth,
                   tem->typesize);

        if (!Queue_IsInited(&PQ->queuearr[i].queue)) {
            return false;
        }

        PQ->queuearr[i].ac_cnt = tem->ac_max;
        PQ->queuearr[i].fre_cnt = 0;

        offset_elems += depth;
    }

    return true;
}

static inline void prioqueuebase_reset(PrioQueue_TypeDef* PQ,uint8_t i){
	if(PQ == NULL){return;}
	PQ->queuearr[i].ac_cnt = PQ->ac_max;
	PQ->queuearr[i].fre_cnt = 0;
}

bool PrioQueue_Out(PrioQueue_TypeDef* PQ,void* out)			//尝试按优先级取出元素
{
	if (PQ == NULL || out == NULL) {
        return false;
    }
	int8_t nowprio = -1;							//用于记录需出队的优先级
	for(uint8_t i = 0;i < PRIONUM;i++){
		bool islast = (i == PRIONUM - 1);						//最低优先级不参与活跃/冻结周期控制
		bool active = (PQ->queuearr[i].ac_cnt > 0) && (PQ->queuearr[i].fre_cnt == 0);
		bool frozen = (PQ->queuearr[i].fre_cnt > 0) && (PQ->queuearr[i].ac_cnt == 0);
		if(!islast){
			if(!active && !frozen){
				prioqueuebase_reset(PQ,i);
				continue;
			}
		}
		
		Queue_Typedef *Q = &(PQ->queuearr[i].queue);
		if(!Queue_IsInited(Q)){continue;}
		if(!Queue_IsEmpty(Q)){
			nowprio = i;										//登记出队需求
		}
		
		if(islast){break;}
		
		
		if(active){												//活跃态
			if(nowprio == i){
				PQ->queuearr[i].ac_cnt--;												//有出队需求才衰减，保证实时性
				if(PQ->queuearr[i].ac_cnt <= 0){
					if(PQ->fre_max <= 0){												//不冻结
						PQ->queuearr[i].ac_cnt = PQ->ac_max;
					}else{
						PQ->queuearr[i].fre_cnt = PQ->fre_max;
					}
				}
				break;
			}else{
				continue;
			}
		}
		
		if(frozen){
			PQ->queuearr[i].fre_cnt--;													//冻结态无条件衰减保证高优先级实时性
			if(PQ->queuearr[i].fre_cnt <= 0){PQ->queuearr[i].ac_cnt = PQ->ac_max;}
			continue;
		}
	}
	if(nowprio == -1){return false;}
	return Queue_Out(&(PQ->queuearr[nowprio].queue),out);
}

bool PrioQueue_PeekLink(PrioQueue_TypeDef* PQ,void* out,uint8_t len)//给出未来len次出队的序列，优先级队列状态不变
{
	if (PQ == NULL || out == NULL) {
        return false;
    }
	PrioQueue_TypeDef now = *PQ;									//保存当前状态
	uint8_t* base = (uint8_t*)out;
	for(uint8_t i = 0;i < len;i++){
		void* idx = base + i * PQ->typesize;
		if(!PrioQueue_Out(PQ,idx)){
			*PQ = now;	
			return true;
		}
	}
	*PQ = now;														//退回
	return true;
}

bool PrioQueue_Add(PrioQueue_TypeDef* PQ,const void* data,uint8_t prio)//往某一优先级添加元素
{
	if(PQ == NULL || data == NULL || prio < 0 || prio >= PRIONUM){return false;}
	return Queue_Add(&(PQ->queuearr[prio].queue),data);
}