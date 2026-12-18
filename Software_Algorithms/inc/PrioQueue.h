#ifndef PRIOQUEUE_H
#define PRIOQUEUE_H
#include "s_Queue.h"			//队列基类

#ifndef PRIONUM
#define PRIONUM 4				//有多少优先级，也标示数组大小
#endif
#if PRIONUM > 8 || PRIONUM < 2
#error "PRIONUM must between 2 and 8!"
#endif

typedef struct{
	Queue_Typedef queue;
	uint8_t ac_cnt;				//活跃周期计数
	uint8_t fre_cnt;			//冻结周期计数
} PrioQueue_Base;

typedef struct{
	PrioQueue_Base queuearr[PRIONUM];	//队列基类数组，下标即优先级		
	uint8_t ac_max;				//活跃周期持续数，即ac_cnt的最大值
	uint8_t fre_max;			//冻结周期持续数，即fre_cnt的最大值
	size_t typesize;			//队列类型单个元素大小
} PrioQueue_TypeDef;

typedef struct{
	uint8_t* deeps;				//每个优先级的对应深度，大小必须是PRIONUM
	uint8_t ac_max;				//活跃周期持续数，即ac_cnt的最大值
	uint8_t fre_max;			//冻结周期持续数，即fre_cnt的最大值
	size_t typesize;			//队列类型单个元素大小
} PrioQueue_Template;

bool PrioQueue_Init(PrioQueue_Template* tem,PrioQueue_TypeDef* PQ,void* arr,uint16_t arrlen);//arrlen为arr的元素个数，不管单个元素大小

bool PrioQueue_Out(PrioQueue_TypeDef* PQ,void* out);			//尝试按优先级取出元素

bool PrioQueue_PeekLink(PrioQueue_TypeDef* PQ,void* out,uint8_t len);//给出未来len次出队的序列，优先级队列状态不变，要求out的大小放得下

bool PrioQueue_Add(PrioQueue_TypeDef* PQ,const void* data,uint8_t prio);//往某一优先级添加元素

static inline bool PrioQueue_Base_IsEmpty(PrioQueue_TypeDef* PQ,uint8_t prio){
	if(PQ == NULL){return true;}
	return Queue_IsEmpty(&(PQ->queuearr[prio].queue));
}

static inline bool PrioQueue_IsEmpty(PrioQueue_TypeDef* PQ){
	if(PQ == NULL){return true;}
	for(uint8_t i = 0;i < PRIONUM;i++){
		if(!PrioQueue_Base_IsEmpty(PQ,i)){
			return false;
		}
	}
	return true;
}

static inline bool PrioQueue_Base_IsFull(PrioQueue_TypeDef* PQ,uint8_t prio){
	if(PQ == NULL){return true;}
	return Queue_IsFull(&(PQ->queuearr[prio].queue));
}

static inline bool PrioQueue_IsFull(PrioQueue_TypeDef* PQ){
	if(PQ == NULL){return true;}
	for(uint8_t i = 0;i < PRIONUM;i++){
		if(!PrioQueue_Base_IsFull(PQ,i)){
			return false;
		}
	}
	return true;
}



#endif
