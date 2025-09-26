//单链表设计，并调用函数指针
#include <stdio.h>
#include <stdlib.h>
#define elemtype int        //数据类型

typedef struct node{        //单链表结构体声明
    elemtype data;          //数据元素
    struct node *next;      //下一节点
}linknode, *linklist;

linknode *InitList(){       //构造一个空的线性表
    linknode *p = (linknode *)malloc(sizeof(linknode));     //分配空间
    if(!p){         //检查
        printf("initlist fail!");      //初始化失败
        exit(0);
    }
    p->next = NULL;         //下一结点指向空
    return p;       //返回头结点
}

void ClearList(linklist p){     //重置为空表
    linknode *q = (linknode *)malloc(sizeof(linknode));     //分配空间
    if(!q){         //检查
        printf("initlist fail!");      //初始化失败
        exit(0);
    }
    while(!(p->next)){      //若下一结点不为空
        q = p->next;
        p->next = q->next;      //将q指向结点取出删除
        free(q);
    }
}

void DestroyList(linklist p){       //销毁线性表
    ClearList(p);           //清空
    free(p);                //释放p的空间
}

int ListEmpty(linklist p){      //判断是否为空
    if(!(p->next)){             //判断p的下一结点是否为空即可
        return 1;
    }
    return 0;               //不为空返回0
}

int ListLength(linklist p){     //返回线性表数据元素个数
    int length = 0;         //length为长度，即元素个数
    while(p->next){      //当下一结点不为空
        length++;
        p = p->next;        //每移动一次length加1
    }
    return length;          //返回元素个数
}

int GetElem(linklist p, int i, elemtype *e){    //用e返回线性表中第i个元素的值
    if(i <= 0 || i > ListLength(p)){        //若i不符合要求则报错
        printf("error");                //报错
        return 0;
    }
    int n = 0;              //n用于计数
    linknode *q = (linknode *)malloc(sizeof(linknode));     //分配空间
    if(!q){             //检查
        exit(0);
    }
    q = p;          //将p赋给q
    while(q = q->next){
        n++;        //每移动一次n加1
        if(n == i){         //当移到第i位开始操作
            *e = q->data;   //将第i个元素值赋给e
            return 1;
        }
    }
}

linknode *LocateElem(linklist p, elemtype e){   //返回第一个与e满足关系compare（）的数据元素为序
    while(p = p->next){
        if(p->data == e){           //当移动到第一个相同元素时返回指针
            return p;
        }
    }
    return NULL;        //未找到则返回空指针
}

linknode *PriorElem(linklist p, linknode *cur_e){        //用pre_e返回cur_e的前驱
    for(;p->next;p = p->next){
        if(p->next == cur_e){
            return p;
        }
    }
    return NULL;            //未找到返回空
}

linknode *NextElem(linklist p, linknode *cur_e){      //用next_e返回cur_e的后继
    return cur_e->next;
}

linknode *ListInsert(linklist p, int i, elemtype e){    //在线性表第i位插入新元素e
    if(i < 1){          //位置没有意义则返回空
        return NULL;
    }
    for(;p;p = p->next){        //遍历
        i--;
        if(i < 1){      //到第i-1位
            linknode *q = (linknode *)malloc(sizeof(linknode));     //分配空间
            if(!q){             //检查
                exit(0);
            }
            q->data = e;        //将e赋给q的数据
            q->next = p->next;      //将q插入第i位
            p->next = q;
            return q;       //返回q
        }
    }
    return NULL;        //如果i超出范围返回空
}

linklist *ListDelete(linklist p, int i, elemtype *e){   //删除线性表第i个数据元素，用e返回值
    if(i < 1){          //i值无意义返回空
        return NULL;
    }
    linknode *q = (linknode *)malloc(sizeof(linknode));     //分配空间
    if(!q){
        exit(0);            //检查
    }
    q = p;              //p赋给q
    while(p = p->next){         //后移至i位
        i--;
        if(i == 0){
            *e = p->data;           //用e将数据元素取出
            q->next = p->next;
            free(p);            //释放内存
            return e;       //返回e
        }
        q = q->next;
        if(p == NULL){      //未找到所求元素
            return NULL;
        }
    }
}


void ListTraverse(linklist p, void(*ptrfunc)(linknode *ptr)){//调用函数指针的函数
	while (p=p->next)
        (*ptrfunc)(p);          //调用函数指针
    printf("\n");
}

void PrintLinkNode(linknode *p)
{
	printf("%d	",p->data);
}

int main(){ //测试

    linklist l = InitList();    //初始化为l

    ListInsert(l, 1, 2);
    ListInsert(l, 1, 3);
    ListInsert(l, 1, 4);
    ListInsert(l, 1, 5);
    ListInsert(l, 1, 6);
    ListInsert(l, 1, 7);
    ListInsert(l, 1, 8);
    ListInsert(l, 1, 9);
    ListInsert(l, 1, 666);
    ListInsert(l, 1, 777);
    ListInsert(l, 1, 888);
    ListInsert(l, 6, 999);

    elemtype ei;
    //printf("取数据前 %d --", ei);
    GetElem(l, 10, &ei);
    //printf("取数据后 %d \n", ei);

    linknode *q = LocateElem(l, 888);
    if(!q)
        printf("没找到值所对应结点\n");
    else{
        q = PriorElem(l, q);
        if(q!=l)printf("找到结点的前驱为 %d --", q->data);      //首节点前驱是头节点无意义
        printf("找到结点为 %d --", q->next->data);
        if(q->next->data)   printf("找到结点的后继为 %d --", NextElem(l, NextElem(l, q))->data);
        printf("\n");
    }
    ListTraverse(l, PrintLinkNode);
    printf("\n\n\n\n\n\n\n              删除前的值 %d --", ei);
    if(ListDelete(l, 15, &ei) > 0)
        printf("           删除的值为success %d\n", ei);
    else
        printf("          删除失败fail %d \n", ei);
    printf("            删除前的值 %d --", ei);
    if(ListDelete(l, 6, &ei) > 0)
        printf("           删除的值为success %d\n", ei);
    else
        printf("           删除失败fail %d \n", ei);
    ListTraverse(l, PrintLinkNode);

    DestroyList(l);
    return 0;
}