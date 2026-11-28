#include "s_Queue.h"




/* ---- 私有辅助（static，仅库内可见） ---- */
/* 元素下标 idx → dataarr 中的字节偏移 */
static inline size_t elem_offset(const Queue_Typedef* q, uint16_t idx)
{
    return (size_t)idx * q->element_size;
}

/* 第 idx 个元素的起始地址 */
static inline void* elem_ptr(const Queue_Typedef* q, uint16_t idx)
{
    return &q->dataarr[elem_offset(q, idx)];
}

/* 环形下标 +1 */
static inline uint16_t next_idx(const Queue_Typedef* q, uint16_t idx)
{
    return (idx + 1u >= q->length) ? 0u : idx + 1u;
}



/* ---- 通用接口 ---- */

void Queue_Init(Queue_Typedef* q, void* buffer, size_t elem_count, size_t element_size)
{
    if (q == NULL || buffer == NULL || element_size == 0) return;
	q->inited = false;
    q->dataarr = (uint8_t*)buffer;
    q->element_size = element_size;
    q->length = (uint16_t)elem_count;
    q->head = q->tail = q->count = 0;
	q->inited = true;
}

bool Queue_Add(Queue_Typedef* q, const void* data)
{
	if (Queue_IsFull(q) || data == NULL) return false;
    memcpy(elem_ptr(q, q->tail), data, q->element_size);
    q->tail = next_idx(q, q->tail);
    q->count++;
    return true;
}

bool Queue_Put(Queue_Typedef* q, const void* data)
{
	if (Queue_IsFull(q) || data == NULL) return false;
	int16_t k = (int16_t)q->head;
	if (q->head == 0){
		q->head = (uint16_t)(q->length - 1);
	}
    else{
        q->head--;
	}
    memcpy(elem_ptr(q, q->head), data, q->element_size);
    q->count++;
    return true;
}

bool Queue_Out(Queue_Typedef* q, void* out_data)
{
    if (Queue_IsEmpty(q) || out_data == NULL) return false;
    memcpy(out_data, elem_ptr(q, q->head), q->element_size);
    q->head = next_idx(q, q->head);
    q->count--;
    return true;
}

bool Queue_Check(Queue_Typedef* q, void* out_data, uint16_t index)
{
    if (Queue_IsEmpty(q) || out_data == NULL || index >= q->count) return false;
    uint16_t idx = (q->head + index) % q->length;
    memcpy(out_data, elem_ptr(q, idx), q->element_size);
    return true;
}

/* ---- 字节流便捷接口：对外纯 uint8_t，内部转调通用实现 ---- */

void Queue_InitByte(Queue_Typedef* q, void* buffer, size_t buf_bytes)
{
    Queue_Init(q, buffer, buf_bytes, sizeof(uint8_t));
}

bool Queue_AddByte(Queue_Typedef* q, uint8_t data)
{
    if (q == NULL || q->element_size != 1) return false;  /* 防御：仅 1 字节元素可用 */
    return Queue_Add(q, &data);
}

bool Queue_OutByte(Queue_Typedef* q, uint8_t* out_data)
{
    if (q == NULL || q->element_size != 1) return false;
    return Queue_Out(q, out_data);
}

bool Queue_CheckByte(Queue_Typedef* q, uint8_t* out_data, uint16_t index)
{
    if (q == NULL || q->element_size != 1) return false;
    return Queue_Check(q, out_data, index);
}

