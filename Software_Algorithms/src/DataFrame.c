#include "DataFrame.h"
#define NOCHACK 256
static inline uint16_t Chack_Data(const DataFrame_t* Frame){
	uint8_t Chack = 0;
	switch((uint8_t)Frame->CheckType){
		/*case FRAME_CHECK_NONE:
			return NOCHACK;*/
		case FRAME_CHECK_CRC8:
			return NOCHACK;//暂不支持，等后续实现CRC校验器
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


/* 按句柄初始化/归零一帧 */
bool DataFrame_Creat(DataFrame_t *Frame, const FrameHandle_t *Handle){
	if(Frame == NULL || Handle == NULL) {return false;}
	if(Handle->DataNum > MAX_DATANUM){return false;}
	Frame->CheckType = Handle->CheckType;
	Frame->DataNum = Handle->DataNum;
	Frame->FrameHead = Handle->FrameHead;
	Frame->FrameTail = Handle->FrameTail;
	Frame->SendMask = Handle->SendMask;
	Frame->valid = true;
	for(uint8_t i = 0;i < MAX_DATANUM;i++){Frame->Datas[i] = 0;}
	return true;
}

/* 修改帧中数据的一个段 */
bool DataFrame_SetData(DataFrame_t *Frame, const uint8_t *Data,
                       uint8_t startidx, uint8_t lenth)
{
	if(Frame == NULL) {return false;}
	if(startidx + lenth > Frame->DataNum){return false;}
	for(uint8_t i = 0;i < lenth;i++){
		Frame->Datas[startidx + i] = Data[i];
	}
	return true;
}

/* 帧转字节流，直接入队到发送队列。
 * 若队列剩余空间不足以放下整帧，则不做任何入队并返回 false。 */
bool DataFrame_ToStream(const DataFrame_t *Frame, Queue_Typedef *ByteQueue)
{
	if(Queue_Get_FreeData(ByteQueue) < DataFrame_StreamLen(Frame)){return false;}
	if(Frame->SendMask & FRAME_FIELD_HEAD){Queue_AddByte(ByteQueue,Frame->FrameHead);}
	if(Frame->SendMask & FRAME_FIELD_NUM){Queue_AddByte(ByteQueue,Frame->DataNum);}
	for(uint8_t i = 0;i < Frame->DataNum;i++){
		Queue_AddByte(ByteQueue,Frame->Datas[i]);
	}
	if(Frame->SendMask & FRAME_FIELD_CHECK){Queue_AddByte(ByteQueue,Chack_Data(Frame));}
	if(Frame->SendMask & FRAME_FIELD_TAIL){Queue_AddByte(ByteQueue,Frame->FrameTail);}
	return true;
}

//组帧校验状态机
typedef enum {
	CHECK_HEAD = 0,
	CHECK_NUM,
	GET_DATA,
	CHECK_CMASK,
	CHECK_TAIL,
	CHECK_END
} Check_Status;

bool DataFrame_ScanData(DataFrame_t* Frame,Queue_Typedef* ByteQueue,uint8_t Head,uint8_t Tail,uint8_t DataNum\
						,uint8_t ScanMask,FrameCheckType_t CheckType,uint16_t MaxScanlen,bool Deletdata)
{
	if(Frame == NULL || DataNum > MAX_DATANUM){return false;}
	Frame->SendMask = ScanMask;
	Frame->DataNum = DataNum;
	Frame->CheckType = CheckType;
	Frame->valid = false;
	uint16_t needlen = DataFrame_StreamLen(Frame);
	if(needlen > MaxScanlen){return false;}
	Check_Status s = CHECK_HEAD;
	if(!Queue_IsInited(ByteQueue) || Queue_IsEmpty(ByteQueue) || Queue_Get_count(ByteQueue) < needlen){return false;}
	uint8_t nowdata = 0;
	uint16_t headidx = 0;
	uint16_t datastartidx = 0;
	uint16_t out_wait_data_num = 0;
	for(int16_t i = 0; i < MaxScanlen; i++){
		i = (i < 0) ? 0 : i;
		if(!Queue_Check(ByteQueue,&nowdata,i)){break;};
		switch((uint8_t)s){
			//检查头帧
			case CHECK_HEAD:
				headidx = i;
				if(!(ScanMask & FRAME_FIELD_HEAD)){//无需检查，跳过
					Frame->FrameHead = Head;
					i--;
					s = CHECK_NUM;
				}else if(nowdata == Head){//匹配
					Frame->FrameHead = Head;
					out_wait_data_num = headidx;
					s = CHECK_NUM;
				}
				break;
			//检查有效数据数标识
			case CHECK_NUM:
				if(!(ScanMask & FRAME_FIELD_NUM)){//无需检查，跳过
					Frame->DataNum = DataNum;
					datastartidx = i;//当前字节为第一个数据
					i--;
					s = GET_DATA;
				}else if(nowdata == DataNum){//匹配
					Frame->DataNum = DataNum;
					datastartidx = i + 1;
					s = GET_DATA;
				}else{//错误，回退
					i = headidx;
					out_wait_data_num = headidx;
					s = CHECK_HEAD;
				}
				break;
			//拷贝数据
			case GET_DATA:
				if(DataNum == 0){//所需数据为0，跳过
					i--;
					s = CHECK_CMASK;
				}
				else if(i < datastartidx + DataNum){//还有所需数据，填充
					Frame->Datas[i - datastartidx] = nowdata;
					break;
				}else{//所需数据满，推进
					s = CHECK_CMASK;
					i--;//当前帧为校验帧
				}
				break;
			//校验校验帧
			case CHECK_CMASK:
				if(!(ScanMask & FRAME_FIELD_CHECK)){//无需检验，跳过
					i--;
					s = CHECK_TAIL;
				}else if(nowdata == Chack_Data(Frame)){//匹配
					s = CHECK_TAIL;
				}else{//错误，回退
					i = headidx;
					out_wait_data_num = headidx;
					s = CHECK_HEAD;
				}
				break;
			//检查尾帧
			case CHECK_TAIL:
				if(!(ScanMask & FRAME_FIELD_TAIL)){//跳过
					Frame->FrameTail = Tail;
					i--;
					s = CHECK_END;
				}else if(nowdata == Tail){//匹配
					Frame->FrameTail = Tail;
					i--;
					s = CHECK_END;
				}else{//错误，回退
					i = headidx;
					out_wait_data_num = headidx;
					s = CHECK_HEAD;
				}
				break;
			//进入END，校验成功
			case CHECK_END:
				Frame->valid = true;
				for(uint16_t j = 0; j < i + 1; j++){
					Queue_OutByte(ByteQueue,&nowdata);
				}
				return true;
		}
		out_wait_data_num++;
	}
	if(Deletdata){
		for(uint16_t j = 0; j < out_wait_data_num; j++){
			Queue_OutByte(ByteQueue,&nowdata);
		}
	}
	return false;
}
/* 由句柄推算一帧序列化后的字节数（等价于 .c 里的 static 辅助，避免跨文件依赖） */
/*static inline uint16_t unpack_stream_len(const FrameHandle_t *H)
{
    uint16_t len = H->DataNum;
    if (H->SendMask & FRAME_FIELD_HEAD)  len += 1;
    if (H->SendMask & FRAME_FIELD_NUM)   len += 1;
    if (H->SendMask & FRAME_FIELD_CHECK) len += 1;
    if (H->SendMask & FRAME_FIELD_TAIL)  len += 1;
    return len;
}*/

/* 按句柄解包，返回整帧（按值）。是 ScanData 的“返回值版”外壳。 */
DataFrame_t DataFrame_UnpackByHandle(const FrameHandle_t *Handle, Queue_Typedef *ByteQueue)
{
    DataFrame_t out;
    /* 先清成干净的空帧：失败路径下返回的 valid=false 帧字段不会带脏数据 */
    out.valid = false;
    out.DataNum = 0;
    out.SendMask = 0;
    out.FrameHead = 0;
    out.FrameTail = 0;
    out.CheckType = FRAME_CHECK_SUM8;
    for (uint8_t i = 0; i < MAX_DATANUM; i++) out.Datas[i] = 0;

    if (Handle == NULL || ByteQueue == NULL) return out;

    /* 扫描上限取 2*帧长：既保证 >= needlen（能过 ScanData 的前置判断），
       又给状态机足够的回退余量；与 ScanData 内部 int16_t 循环兼容 */
    uint16_t maxscan = (uint16_t)(DataFrame_StreamLen_FromHandle(Handle) * 2);

    /* 真正干活的是 ScanData：句柄字段逐一对应传入即可 */
    bool ok = DataFrame_ScanData(
        &out, ByteQueue,
        Handle->FrameHead,
        Handle->FrameTail,
        Handle->DataNum,
        Handle->SendMask,
        Handle->CheckType,
        maxscan,
        true);          /* Deletdata=true：丢弃帧头之前的无效前导字节，行为与原实现一致 */

    out.valid = ok;     /* 成功时 ScanData 已置 true，失败时强制无效 */
    return out;
}

/* 按句柄解包并填充到调用方提供的帧。是 ScanData 的“就地填充版”外壳。 */
bool DataFrame_Unpack_FillData(const FrameHandle_t *Handle, DataFrame_t *Frame, Queue_Typedef *ByteQueue)
{
    if (Handle == NULL || Frame == NULL || ByteQueue == NULL) return false;

    uint16_t maxscan = (uint16_t)(DataFrame_StreamLen_FromHandle(Handle) * 2);

    bool ok = DataFrame_ScanData(
        Frame, ByteQueue,
        Handle->FrameHead,
        Handle->FrameTail,
        Handle->DataNum,
        Handle->SendMask,
        Handle->CheckType,
        maxscan,
        true);

    if (!ok) Frame->valid = false;   /* ScanData 失败时帧内字段可能半途被写，统一置无效 */
    return ok;
}

/* 直接根据帧实例自身的参数（格式按 SendMask）解包，并覆盖 Datas 字段。
 * 与 UnpackByHandle 的差别：参数来源是 Frame 自己，而非 Handle。
 * 成功返回 true 并把 valid 置 true；失败返回 false 且 valid 置 false。 */
bool DataFrame_UnpackByFrame(DataFrame_t *Frame, Queue_Typedef *ByteQueue)
{
    if (Frame == NULL || ByteQueue == NULL) return false;

    /* 帧长 = 数据段 + SendMask 命中的各字段 */
    uint16_t needlen = Frame->DataNum;
    if (Frame->SendMask & FRAME_FIELD_HEAD)  needlen += 1;
    if (Frame->SendMask & FRAME_FIELD_NUM)   needlen += 1;
    if (Frame->SendMask & FRAME_FIELD_CHECK) needlen += 1;
    if (Frame->SendMask & FRAME_FIELD_TAIL)  needlen += 1;

    /* 扫描上限给 2*帧长的回退余量 */
    uint16_t maxscan = needlen * 2;

    /* 关键：参数全部取自 Frame 自身，DataNum/SendMask/Head/Tail/CheckType 都从帧里读 */
    bool ok = DataFrame_ScanData(
        Frame, ByteQueue,
        Frame->FrameHead,
        Frame->FrameTail,
        Frame->DataNum,
        Frame->SendMask,
        Frame->CheckType,
        maxscan,
        true);                  /* Deletdata=true，丢弃帧头之前的无效前导字节 */

    Frame->valid = ok;          /* 成功即有效，失败强制无效 */
    return ok;
}

