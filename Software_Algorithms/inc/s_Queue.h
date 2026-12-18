#ifndef __S_QUEUE_H
#define __S_QUEUE_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>

/*
 * 通用元素队列（void* + element_size 深拷贝）
 *
 * 设计要点：
 *   - 队列不关心元素具体类型，只按 element_size 字节用 memcpy 深拷贝搬运；
 *   - element_size == 1 时即等价于 uint8_t 字节流队列；
 *   - 是否把某队列当作“字节流”由调用者决定，队列库不做语义判断；
 *   - 字节流便捷 API 仅在 element_size == 1 时有效，否则返回 false 防御；
 *   - head/tail/length/count 为元素下标（非字节下标），类型 uint16_t。
 */
typedef struct {
    uint8_t* dataarr;       /* 外部字节缓冲（用户静态分配） */
    size_t   element_size;  /* 每个元素的字节大小 */
    uint16_t head;          /* 队头元素下标 */
    uint16_t tail;          /* 队尾元素下标 */
    uint16_t length;        /* 最大元素个数 = 缓冲字节数 / element_size */
    uint16_t count;         /* 当前有效元素个数 */
	bool inited;			/*是否经过初始化*/
} Queue_Typedef;

/* ---- 通用接口（任意元素） ---- */

/* 初始化：buffer 为字节缓冲，buf_bytes 为字节数，element_size 为元素大小 */
void Queue_Init(Queue_Typedef* q, void* buffer, size_t elem_count, size_t element_size);
#define Queue_InitArr(q, arr, element_size) \
    Queue_Init((q), (arr), sizeof(arr) / (element_size), (element_size))

/* 入队一个元素（深拷贝 element_size 字节），满则返回 false */
bool Queue_Add(Queue_Typedef* q, const void* data);

/* 从队头插入一个元素 */
bool Queue_Put(Queue_Typedef* q, const void* data);
	
/* 出队一个元素到 out_data，空则返回 false */
bool Queue_Out(Queue_Typedef* q, void* out_data);

/* 查看第 index 个元素（0 为队头），不取出 */
bool Queue_Check(Queue_Typedef* q, void* out_data, uint16_t index);

/* ---- 字节流便捷接口（element_size == 1 时有效） ---- */

/* 按字节流初始化：等价于 Queue_Init(q, buffer, buf_bytes, 1) */
void Queue_InitByte(Queue_Typedef* q, void* buffer, size_t buf_bytes);
#define Queue_InitByteArr(q, arr) \
    do { \
        /* 编译期检查：确保传入的数组元素大小必须是 1 字节 */ \
        _Static_assert(sizeof(arr[0]) == 1, "QueueByte element must be 1 byte"); \
        /*(void)sizeof(_static_assert); \*/\
        Queue_InitByte((q), (arr), sizeof(arr)); \
    } while(0)
	
/* 入队一个字节，直接传值（无需取地址） */
bool Queue_AddByte(Queue_Typedef* q, uint8_t data);

/* 出队一个字节 */
bool Queue_OutByte(Queue_Typedef* q, uint8_t* out_data);

/* 查看第 index 个字节（0 为队头），不取出 */
bool Queue_CheckByte(Queue_Typedef* q, uint8_t* out_data, uint16_t index);

/* ---- 内联辅助 ---- */

static inline bool Queue_IsEmpty(const Queue_Typedef* q)
{
	if(q == NULL) {return true;}							//由于查空主要是为了确认某些事情的结束，这里NULL返回true，实际使用必须先初始化以及先检查Queue_IsInited
    return (q != NULL) && (q->count == 0);
}

static inline bool Queue_IsFull(const Queue_Typedef* q)
{
	if(q == NULL) {return true;}
    return (q != NULL) && (q->count == q->length);
}

static inline bool Queue_IsInited(const Queue_Typedef* q){
	if(q == NULL) {return false;}
	return q->inited;
}

static inline uint16_t Queue_Get_count(const Queue_Typedef* q)
{
    return q->count;
}
//剩余空位
static inline uint16_t Queue_Get_FreeData(const Queue_Typedef* q)
{
	return q->length - q->count;
}

static inline void Queue_Clear(Queue_Typedef* q)
{
    if (q) { q->head = q->tail = q->count = 0; }
}

#endif /* !__S_QUEUE_H */


