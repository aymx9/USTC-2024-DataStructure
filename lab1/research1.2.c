//使用宏定义函数

#include<stdio.h>
#include<stdlib.h>
//结构体栈的元素定义
typedef struct stru{
	int a;
	double b;
}stru;

//对栈进行操作的函数
//栈初始化
#define InitStack(StackType,size)\
    StackType ## StackBasePoint=(StackType *)malloc(sizeof(StackType)*size);\
    if(!StackType ## StackBasePoint)\
      exit(0);\
    StackType ## StackTopPoint=StackType ## StackBasePoint;\
    StackType ## StackSize=size

//删除栈
#define DestroyStack(StackType)\
    if(!StackType ## StackBasePoint)\
      exit(0);\
    free(StackType ## StackBasePoint)

//清空栈
#define ClearStack(StackType)\
    if(StackEmpty(StackType));\
      exit(0);\
    StackType ## StackTopPoint=StackType ## StackBasePoint

//判断栈是否为空
#define StackEmpty(StackType)\
    if(StackType ## StackBasePoint==StackType ## StackTopPoint)\
      StackType ## StackBasePoint=1;\
    else\
      StackType ## StackBasePoint=0

//查询栈长度，相比于普通函数的返回值，宏函数可以直接表示一个值或表达式
#define StackLength(StackType)\
    (StackType ## StackTopPoint-StackType ## StackBasePoint)

//取栈中最上层的值
#define GetTop(StackType)\
    if(StackType ## StackBasePoint==StackType ## StackTopPoint)\
      exit(0);\
    else\
	i =*(StackType ## StackTopPoint-1);\
	printf("%d\n",i);

//入栈
#define Push(element,StackType)\
    if(StackType ## StackTopPoint-StackType ## StackBasePoint>=StackType ## StackSize)\
      exit(0);\
    *StackType ## StackTopPoint=element;\
    StackType ## StackTopPoint++

//出栈
#define Pop(StackType)\
    if(StackType ## StackBasePoint==StackType ## StackTopPoint)\
      exit(0);\
    else{\
    	StackType i=*(StackType ## StackTopPoint-1);\
    	StackType ## StackTopPoint--;\
		printf("pop %d success\n",i);\
	}

int main(){
	//定义整数栈
	int *intStackTopPoint;
	int *intStackBasePoint;
	int intStackSize;
	//定义字符栈
	char *charStackTopPoint;
	char *charStackBasePoint;
	int charStackSize;
	//定义结构体栈
	stru *struStackTopPoint;
	stru *struStackBasePoint;
	int struStackSize;
	//此处三个初始化得到的栈名字即为 int，char 和 stru
	int i;//验证
	InitStack(int,50);
	InitStack(char,100);
	InitStack(stru,50);
	Push(3,int);
	GetTop(int);
	Push(4,int);
	Pop(int);
	GetTop(int);
	StackEmpty(int);
	return 0;
}