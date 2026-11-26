#include "page_manager.h"
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
static PAGE_TypeDef* Page_List[MAX_PAGE_NUM] = {NULL};
static struct{
    uint8_t pagecount;
    uint8_t nowpage;
    bool needinit;
} Page_Manager = {
    .pagecount = 0,
    .nowpage = 0,
    .needinit = true
};

void Page_Init(PAGE_TypeDef* page,void (*init)(void),void (*refresh)(void))
{
    page->init = init;
    page->refresh = refresh;
}

bool Page_Regitser(PAGE_TypeDef* page)
{
    if(page == NULL || Page_Manager.pagecount >= MAX_PAGE_NUM) return false;
    Page_List[Page_Manager.pagecount] = page;
    Page_Manager.pagecount++;
    return true;
}

void Page_Refresh(void)
{
    if(Page_Manager.pagecount == 0) return;
    if (Page_Manager.needinit) {
        Page_List[Page_Manager.nowpage]->init();
        Page_Manager.needinit = false;
    }
    Page_List[Page_Manager.nowpage]->refresh();
}

void Page_SetNext(void)
{
    Page_Manager.nowpage = (Page_Manager.nowpage + 1)%Page_Manager.pagecount;
    Page_Manager.needinit = true;
}

bool Page_Set(uint8_t pageidx)
{
    if(pageidx > Page_Manager.pagecount) return false;
    Page_Manager.nowpage = pageidx;
    Page_Manager.needinit = true;
    return true;
}
