#ifndef __PAGE_MANAGER_H
#define __PAGE_MANAGER_H

#ifndef MAX_PAGE_NUM
#define MAX_PAGE_NUM 10 //默认最多10页
#endif

#include <stdbool.h>
#include <stdint.h>
typedef struct {
    void (*init)(void);
    void (*refresh)(void);
} PAGE_TypeDef;

void Page_Init(PAGE_TypeDef* page,void (*init)(void),void (*refresh)(void));
bool Page_Regitser(PAGE_TypeDef* page);
void Page_Refresh(void);
void Page_SetNext(void);
bool Page_Set(uint8_t pageidx);





#endif
