#include "ControlNode.h"

void CtrNodeInit(CtrlNode_TypeDef* Node,
                 ctrl_data_t* data,
                 uint8_t datalenth,
                 ctrl_data_t* processeddata,
                 uint8_t processeddatalenth,
                 controllaw controllaw_callback,
                 out_cb out_callback)
{
    if (Node == NULL || data == NULL || processeddata == NULL) {
        return;
    }

    Node->data               = data;
    Node->datalenth          = datalenth;
    Node->processeddata      = processeddata;
    Node->processeddatalenth = processeddatalenth;
    Node->controllaw_callback = controllaw_callback;
    Node->out_callback       = out_callback;
    Node->outnum             = 0;
	Node->divcount			 = 0;								
	Node->div				 = 0;								//需要的话外部自己改
	Node->inited = true;
}

void CtrlNodeExcute(CtrlNode_TypeDef* Node)
{
    if (Node == NULL) {
        return;
    }

    /* 无控制律时执行直通拷贝 */
    if (Node->controllaw_callback == NULL) {
        uint8_t n = (Node->datalenth < Node->processeddatalenth)
                    ? Node->datalenth
                    : Node->processeddatalenth;
        for (uint8_t i = 0; i < n; i++) {
            Node->processeddata[i] = Node->data[i];
        }
    } else {
        Node->controllaw_callback(Node->data, Node->processeddata);
    }

    /* 输出回调可选 */
    if (Node->out_callback != NULL) {
		if(Node->divcount >= Node->div || Node->div == 0){
			Node->out_callback(Node->processeddata);
			Node->divcount = 1;
		}else{
			Node->divcount++;
		}
    }

    Node->outnum++;
}

void CtrlNodeIn(CtrlNode_TypeDef* Node,
                uint8_t start,
                const ctrl_data_t* data,
                uint8_t lenth)
{
    if (Node == NULL || data == NULL || lenth == 0) {
        return;
    }

    /* 修复 off-by-one：原条件 >= 导致恰好写满时被拒绝
     * 同时防止 start + lenth 溢出 */
    if (start >= Node->datalenth || lenth > Node->datalenth - start) {
        return;
    }

    for (uint8_t i = 0; i < lenth; i++) {
        Node->data[start + i] = data[i];
    }
}
