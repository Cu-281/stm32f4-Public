#ifndef __DATAFRAME_H
#define __DATAFRAME_H

#include <stdint.h>
#include <stdbool.h>
#include "s_Queue.h"

#ifndef MAX_DATANUM
#define MAX_DATANUM 32
#endif

#if MAX_DATANUM >= 256 || MAX_DATANUM <= 0
#error "MAX_DATANUM must between 1 and 255!"
#endif

#define CRC8_INIT 0xFF

/* 发送字段掩码（低 4 位有效，数据段恒发不参与掩码） */
#define FRAME_FIELD_HEAD   (1u << 0)  /* 帧头 */
#define FRAME_FIELD_NUM    (1u << 1)  /* 数据数 */
#define FRAME_FIELD_CHECK  (1u << 2)  /* 校验 */
#define FRAME_FIELD_TAIL   (1u << 3)  /* 帧尾 */

#define FRAME_SEND_RAW      0x00
#define FRAME_SEND_HEADTAIL (FRAME_FIELD_HEAD | FRAME_FIELD_TAIL)              /* 0x09 */
#define FRAME_SEND_FULL     (FRAME_FIELD_HEAD | FRAME_FIELD_NUM | \
                             FRAME_FIELD_CHECK | FRAME_FIELD_TAIL)             /* 0x0F */
#define FRAME_SEND_NOCHECK  (FRAME_FIELD_HEAD | FRAME_FIELD_NUM | \
                             FRAME_FIELD_TAIL)                                 /* 0x0B */

/* 校验类型 */
typedef enum {
    //FRAME_CHECK_NONE = 0,暂时取消NONE类型简化参数，无需校验时在格式码里将校验字节设为0即自动忽略CheckType字段
    FRAME_CHECK_SUM8 = 0,
    FRAME_CHECK_XOR8,
    FRAME_CHECK_CRC8,        /* CRC-8 (poly 0x07) */
} FrameCheckType_t;

/* 数据帧（实例） */
typedef struct {
    uint8_t         FrameHead;
    uint8_t         FrameTail;
    uint8_t         DataNum;
    uint8_t         Datas[MAX_DATANUM];
    uint8_t 		SendMask;
	uint8_t 		CheckPoly;
    FrameCheckType_t CheckType;
	bool 			valid;
} DataFrame_t;

/* 帧句柄（协议模板，不含数据） */
typedef struct {
    uint8_t         FrameHead;
    uint8_t         FrameTail;
    uint8_t         DataNum;
    uint8_t 		SendMask;
	uint8_t 		CheckPoly;
    FrameCheckType_t CheckType;
} FrameHandle_t;

/* 按句柄初始化/归零一帧 */
bool DataFrame_Creat(DataFrame_t *Frame, const FrameHandle_t *Handle);

/* 修改帧中数据的一个段 */
bool DataFrame_SetData(DataFrame_t *Frame, const uint8_t *Data,
                       uint8_t startidx, uint8_t lenth);

/* 帧转字节流，直接入队到发送队列。
 * 若队列剩余空间不足以放下整帧，则不做任何入队并返回 false。 */
bool DataFrame_ToStream(const DataFrame_t *Frame, Queue_Typedef *ByteQueue);

bool DataFrame_ScanData(DataFrame_t* Frame,Queue_Typedef* ByteQueue,uint8_t Head,uint8_t Tail,uint8_t DataNum\
						,uint8_t ScanMask,FrameCheckType_t CheckType,uint16_t MaxScanlen,bool Deletdata);

DataFrame_t DataFrame_UnpackByHandle(const FrameHandle_t* Handle, Queue_Typedef* ByteQueue);

bool DataFrame_Unpack_FillData(const FrameHandle_t* Handle,DataFrame_t* Frame,Queue_Typedef* ByteQueue);

bool DataFrame_UnpackByFrame(DataFrame_t *Frame, Queue_Typedef *ByteQueue);

/*返回校验值*/
#define NOCHACK 256
static inline uint8_t CHECK_CRC8(const DataFrame_t* Frame){
	uint8_t init = CRC8_INIT;
	for(int i = 0;i < Frame->DataNum;i++){
		init ^= Frame->Datas[i];
		if(init & 0x80){
			init <<= 1;
			init ^= Frame->CheckPoly;
		}else{
			init <<= 1;
		}
	}
	return init;
}
static inline uint16_t Chack_Data(const DataFrame_t* Frame){
	uint8_t Chack = 0;
	switch((uint8_t)Frame->CheckType){
		/*case FRAME_CHECK_NONE:
			return NOCHACK;*/
		case FRAME_CHECK_CRC8:
			return CHECK_CRC8(Frame);
		case FRAME_CHECK_SUM8:
			Chack += Frame->DataNum;
			for(uint8_t i = 0;i < Frame->DataNum;i++){Chack += Frame->Datas[i];}
			return Chack;
		case FRAME_CHECK_XOR8:
			Chack ^= Frame->DataNum;
			for(uint8_t i = 0;i < Frame->DataNum;i++){Chack ^= Frame->Datas[i];}
			return Chack;
		default:
			return NOCHACK;
	}
}

/* 计算本帧按 SendMode 序列化后需要的字节数 */
static uint16_t DataFrame_StreamLen(const DataFrame_t *Frame)
{
    uint16_t len = Frame->DataNum;   /* 数据恒发（除非DataNum为0） */

    if (Frame->SendMask & FRAME_FIELD_HEAD)  len += 1;
    if (Frame->SendMask & FRAME_FIELD_NUM)   len += 1;
    if (Frame->SendMask & FRAME_FIELD_CHECK) len += 1;
    if (Frame->SendMask & FRAME_FIELD_TAIL)  len += 1;

    return len;
}

static uint16_t DataFrame_StreamLen_FromHandle(const FrameHandle_t *Handle)
{
    uint16_t len = Handle->DataNum;   /* 数据恒发 */

    if (Handle->SendMask & FRAME_FIELD_HEAD)  len += 1;
    if (Handle->SendMask & FRAME_FIELD_NUM)   len += 1;
    if (Handle->SendMask & FRAME_FIELD_CHECK) len += 1;
    if (Handle->SendMask & FRAME_FIELD_TAIL)  len += 1;

    return len;
}

#endif /* __DATAFRAME_H */
