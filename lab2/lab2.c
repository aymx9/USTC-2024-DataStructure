#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define SIZE 1000
#define ACCURACY 200




//链表的实现与基本操作
typedef struct Lnode //定义链表结构体
{
    int data;           //链表元素
    struct Lnode *next; //指针指向下一个链表节点
} LinkNode;
LinkNode *head;
LinkNode *initList() //链表的初始化
{
    LinkNode *p;
    p = (LinkNode *)malloc(sizeof(LinkNode)); //开辟空间，使p指向该空间作为链表的头；
    if (!p)                                   //健壮性检查
    {
        printf("初始化失败\n");
        exit(0);
    }
    p->next = NULL; //链表尾为NULL
    return p;
}

int ListLength(LinkNode *p) //取链表的长度
{
    int n = 0;              //计数
    while (p->next != NULL) //判断是否到达链表尾，因为链表头为空，不计入链表长度
    {
        n++;
        p = p->next; //计数加一并处理链表的下一个节点元素
    }
    return n;
}

int ListEmpty(LinkNode *p) //判断链表是否为空
{
    if (p->next == NULL) //如果只有链表头则为空；
        return 1;        //返回1说明链表为空，0说明链表非空
    else
        return 0;
}

void ClearList(LinkNode *p) //清空链表
{
    LinkNode *q;
    while (p->next != NULL) //判断是否到达链表尾
    {
        q = p->next;       // q指向头结点的下一个节点
        p->next = q->next; //更新头节点的下一个节点
        free(q);           //删除节点
    }
}

void DestroyList(LinkNode *p) //删除链表
{
    ClearList(p); //清空链表
    free(p);      //删除头节点
}

int GetElem(LinkNode *p, int i) //取链表的第i个节点元素
{
    LinkNode *q;
    int k = 1; //计数
    q = p->next;
    while (q != NULL) //判断是否到达链表尾
    {
        if (k == i)
            return q->data; //如果是第i个元素那么返回该节点元素
        else
        {
            k++;
            q = q->next;
        }
    }
    printf("未找到第%d个元素\n", i); //若没有找到第i个元素则输出错误；
    return 0;
}
LinkNode *LocateElem(LinkNode *p, int e) //定位第一个数值为e的元素
{
    LinkNode *q;
    q = p->next;
    while (q != NULL) //判断是否到达链表尾
    {
        if (q->data == e)
            return q; //如果匹配成功则返回节点指针q
        else
            q = q->next; //未匹配成功，继续向后寻找
    }
    printf("未找到数值为%d的元素\n", e); //没有找到数值为e的节点
    return NULL;
}

LinkNode *PriorElem(LinkNode *p, LinkNode *cur_e) //寻找cur_e指向节点的前一个结点
{
    p = p->next;
    while (p != NULL) //判断是否到达链表尾
    {
        if (p->next == cur_e)
            return p; //如果匹配成功，返回前一个节点p
        else
            p = p->next; //否则继续向后寻找
    }
    printf("未找到前一个节点\n"); //寻找失败
    return NULL;
}

LinkNode *NextElem(LinkNode *p, LinkNode *cur_e) //寻找cur_e指向节点的下一个节点
{
    return cur_e->next;
}

void TailInsert(LinkNode *p, int e) //尾插法插入元素
{
    LinkNode *q;
    q = (LinkNode *)malloc(sizeof(LinkNode)); //开辟新空间存储该节点
    if (!q)                                   //健壮性检查
    {
        printf("插入节点时，空间分配失\n");
        exit(0);
    }
    q->data = e;    //将元素存入该节点
    q->next = NULL; //作为尾节点
    while (p->next != NULL)
        p = p->next; //找到当前链表的尾节点
    p->next = q;     //将q所指向的节点插入链表尾；
    return;
}

LinkNode *ListInsert(LinkNode *p, int i, int e) //将元素e插入链表的第i个位置
{
    LinkNode *q;
    if ((i < 1) || (i > ListLength(p) + 1)) //判断插入位置是否合法
    {
        printf("插入位置错误\n");
        return NULL;
    }
    while (i > 1) //找到要插入位置的前一个位置节点
    {
        p = p->next;
        i--;
    }
    q = (LinkNode *)malloc(sizeof(LinkNode)); //开辟新的节点空间
    q->data = e;                              //将元素e存入该节点
    q->next = p->next;
    p->next = q; //将节点q插入第i个位置
    return q;
}

int ListDelete(LinkNode *p, int i, int *e) //删除第i个位置的节点，并将元素存于e中
{
    LinkNode *q;
    if ((i < 1) || (i > ListLength(p))) //判断删除位置是否合法
    {
        printf("删除位置错误\n");
        return 0;
    }
    while (i > 1) //找到第i个节点的前一个节点
    {
        p = p->next;
        i--;
    }
    q = p->next;
    p->next = q->next; //重新连接链表
    *e = q->data;      //存储节点元素
    free(q);           //删除节点
    return 1;          //删除成功
}

void PrintLinkNode(LinkNode *p) //打印链表节点
{
    printf("%d,", p->data);
    return;
}

void Add2(LinkNode *p) //链表每个元素+2
{
    p->data += 2;
    printf("+2,");
}

void DebugLinkNode(LinkNode *p) //检查链表（同时输出其地址与内容）
{
    printf("节点-(*addr)=value : ");
    printf("(*%lx)=%d\n", p, p->data);
}

void ListTraverse(LinkNode *p, void (*ptrFunc)(LinkNode *ptr)) //链表遍历，用函数指针可完成各种操作
{
    printf("链表(表长=%d):", ListLength(p));
    while (p = p->next)
        (*ptrFunc)(p);
    printf("\n");
}





//科学计算器有关操作
typedef struct{//储存较大数据
    int base;     //进制
    int sign;     //符号
    int in[SIZE]; //整数部分
    int de[SIZE]; //小数部分
    int len_in;   //整数部分长度
    int len_de;   //小数部分长度（抹去后面的0）
} num;

num *init_num(){//初始化较大数据
    num *p;
    p = (num *)malloc(sizeof(num)); //申请此较大数据的的空间
    p->base = 0;
    p->sign = 0;
    p->len_in = 0;
    p->len_de = 0;
    memset(p->in, 0, sizeof(p->in));//用memset将整个整数存储空间初始化为0
    memset(p->de, 0, sizeof(p->de));//用memset将整个小数存储空间初始化为0
    return p;
}

num *read_num(char *s, int base, int len){//将一个字符串转化为较大数据
    num *p = init_num();          //初始化
    p->base = base;               
    int flag = 0;                 //flag来判断输入数字是否有小数
    for (int k = 0; k < len; k++){
        if (s[k] == '.')
            flag = 1; 
    }
    if (flag == 0){
        s[len] = '.';
        s[len + 1] = '\0';//没有小数点需补上，并补一位小数0
    }
    int i = 0;
    int j = 0;
    if (s[0] == '-'){//判断符号
        p->sign = 1;
        i++;
    }
    while (s[i] != '.'){//小数点的存在会对len产生干扰，需注意
        i++;
    }
    p->len_in = i - p->sign; //更新整数部分的长度
    for (i = 0; i < p->len_in; i++){
        p->in[i] = s[p->len_in - 1 - i + p->sign] - '0'; //存储整数部分
    }
    for (i++, j = 0; i < len - p->sign; i++, j++){//存储小数部分
        p->de[j] = s[i + p->sign] - '0';
    }
    p->len_de = j;      //更新小数部分的长度
    if (p->len_in == 0){//整数部分为0，需补上一位0   
        p->len_in = 1;
        p->in[0] = 0;
    }
    if (p->len_de == 0){//小数部分为0，需补上一位0
        p->len_de = 1;
        p->de[0] = 0;
    }
    return p;
}

void Readstr(char *s){//一个字符一个字符输入较大数据，保存为字符串
    int i = 0;
    char ch;
    ch = getchar();
    while (ch != '\n'){//输入'\n'时停止    
        s[i] = ch; //放入字符串
        i++;
        ch = getchar(); 
    }
    s[i] = '\0'; //添加\0作为字符串结尾
}

void print_num(num *p){//打印较大数据
    int i, j;
    printf("the %d number system data is:", p->base);
    if (p->sign == 1) //判断符号
        printf("-");
    for (i = p->len_in - 1; i >= 0; i--){//打印整数部分  
        if (p->in[i] < 10) //总位数小于10用整型输出
            printf("%d", p->in[i]);
        else
            printf("%c", p->in[i] - 10 + 'A'); //多于10位用字符输出
    }
    printf(".");                                        //打印小数点 .
    for (i = 0; (i < p->len_de) && (i < ACCURACY); i++){//打印小数部分
        if (p->de[i] < 10)
            printf("%d", p->de[i]);
        else
            printf("%c", p->de[i] - 10 + 'A');
    }
    printf("\n");
    return;
}

int max(int a, int b){
    if (a >= b)
        return a;
    else
        return b;
}

//进制转化，base为进制，n为精确度
num *conversion_num(num *oldn, int base, int n){
    int i, j;
    if(n==oldn->base)
    	return oldn;
    num *newn;
    newn = init_num();       //存储结果的新地址
    newn->base = base;
    newn->sign = oldn->sign; 
    //转化整数部分，运用累除法
    int tl = 0;                             //记录新的整数部分的长度
    for (i = oldn->len_in - 1; i >= 0; i--){
//start from bigger ones
        for (j = 0; j < tl; j++) {
            newn->in[j] *= oldn->base;
        }
        newn->in[0] += oldn->in[i]; //store the in-processing number into the lowest position of the new number
        for (j = 0; (j < tl) || (newn->in[j]); j++){
            newn->in[j + 1] += (newn->in[j] / base); //judge if theres a carry
            newn->in[j] %= base;
            tl = max(tl, j + 1);
        }
    }
    newn->len_in = tl; //request the integer part

    //转化小数部分，运用累乘法
    int temp[SIZE + 1] = {0};
    for (i = 0; i < oldn->len_de; i++){
//store the decimal part in temp and temp[0] as the first number in integer part
        temp[i + 1] = oldn->de[i];
    }
    for (i = 0; i < n; i++){
        for (j = oldn->len_de; j > 0; j--){
            temp[j] *= base;
        }
        for (j = oldn->len_de; j > 0; j--){//carry
            if (temp[j] >= oldn->base){
                temp[j - 1] += (temp[j] / oldn->base); //carry
                temp[j] %= oldn->base;
            }
        }
        if (temp[0] != 0){
//if integer part !=0 then place it here and set integer part 0
            newn->de[i] = temp[0];
            temp[0] = 0;
        }
        else
            newn->de[i] = 0;
    }
    newn->len_de = n;      
    if (newn->len_in == 0){//整数时0补一位0
        newn->len_in = 1;
        newn->in[0] = 0;
    }
    if (newn->len_de == 0){//小数是0时补一位0
        newn->len_de = 1;
        newn->de[0] = 0;
    }

    return newn;
}

//同号加法
num *same_add_num(num *num1, num *num2){
    int i;                 
    int tl;                //记录长度
    num *add = init_num(); 
    int base = num1->base; 
    add->base = num1->base;
    add->sign = num1->sign;
    int len_deci = max(num1->len_de, num2->len_de); //找出整数位更多的
    int len_int = max(num1->len_in, num2->len_in);  //找出小数位更多的
    //计算小数部分
    for (i = len_deci - 1; i > 0; i--){
        add->de[i] += (num1->de[i] + num2->de[i]); 
        add->de[i - 1] += add->de[i] / base;       //进位
        add->de[i] %= base;
    }
    add->de[0] += (num1->de[0] + num2->de[0]); //防溢出
    if (add->de[0] >= base){//小数0位要进位给整数部分
        add->in[0] += add->de[0] / base;
        add->de[0] %= base;
    }
//计算整数部分
    for (i = 0; i < len_int; i++){
        add->in[i] += (num1->in[i] + num2->in[i]);
        add->in[i + 1] += add->in[i] / base;       //进位
        add->in[i] %= base;
    }
//计算结果的长度
    for (tl = len_deci - 1; tl >= 0; tl--){//小数部分长度
        if (add->de[tl] != 0) //仍然是抛掉后面全部为0的部分
            break;
    }
    add->len_de = tl + 1;              
    for (tl = SIZE - 1; tl >= 0; tl--){//整数部分长度
        if (add->in[tl] != 0) //找到一个非0数以此来抛去小数后多余的0
            break;
    }
    add->len_in = tl + 1; //request integer length
    if (add->len_in == 0){
//整数全0时补一位0
        add->len_in = 1;
        add->in[0] = 0;
    }
    if (add->len_de == 0){
//小数全0时补一位0
        add->len_de = 1;
        add->de[0] = 0;
    }
    return add;
}

//比绝对值大小，第一个更大返回1，否则-1
int abscompare(num *num1, num *num2){
    if (num1->len_in > num2->len_in) //整数部分更长则直接胜利
        return 1;
    else if (num1->len_in < num2->len_in)
        return -1;
    else{
//等长
        int len = num1->len_in; //逐位比较整数部分
        for (int i = len - 1; i >= 0; i--){
            if (num1->in[i] > num2->in[i]) //num1 bigger
                return 1;
            else if (num1->in[i] < num2->in[i]) //num2 bigger
                return -1;
        }
        len = max(num1->len_de, num2->len_de); //逐位比较小数部分
        for (int i = 0; i < len; i++){
            if (num1->de[i] > num2->de[i]) //num1 bigger
                return 1;
            else if (num1->de[i] < num2->de[i]) //num2 bigger
                return -1;
        }
    }
    return 0; //num1 = num2
}

//异号加法
num *contray_add_num(num *num1, num *num2){
    int i;
    int temp;
    num *add = init_num(); 
    int base = num1->base; 
    add->base = base;
    int judge;             //判断那个数字绝对值更大
    judge = abscompare(num1, num2);
    num *p, *q;     //p存储较大者，q存储较小者
    if (judge == 1){//根据大小不同为结果的符号赋值
        p = num1;
        q = num2;
        add->sign = p->sign; //相同的符号
    }
    else if (judge == -1){ 
        p = num2;
        q = num1;
        add->sign = p->sign; 
    }
    else{
//num1=num2，结果为0
        add->sign = 0;
        add->len_in = 1;
        add->in[0] = 0;
        add->len_de = 1;
        add->de[0] = 0;
        return add;
    }
    int len_int = max(p->len_in, q->len_in);
    int len_deci = max(p->len_de, q->len_de); //获取两部分长度
//计算decimal part
    for (int i = len_deci - 1; i > 0; i--){
        add->de[i] += (p->de[i] - q->de[i]);
        if (add->de[i] < 0){
            add->de[i] += base;
            add->de[i - 1]--;
        }
    }
    add->de[0] += (p->de[0] - q->de[0]);//prevent overflow
    if (add->de[0] < 0){
        add->de[0] += base;
        add->in[0]--;
    }
//计算integer part
    for (int i = 0; i < len_int; i++){
        add->in[i] += (p->in[i] - q->in[i]);
        if (add->in[i] < 0){
            add->in[i] += base;
            add->in[i + 1]--;
        }
    }
//计算结果
    for (temp = len_deci - 1; temp >= 0; temp--){
//计算decimal length
        if (add->de[temp] != 0) //find the first non-0 number
            break;
    }
    add->len_de = temp + 1;                     //decimal length
    for (temp = len_int - 1; temp >= 0; temp--){
//计算integer length
        if (add->in[temp] != 0) //find the first non-0 number
            break;
    }
    add->len_in = temp + 1; //integer length
    if (add->len_in == 0){
//整数部分为0补一位0
        add->len_in = 1;
        add->in[0] = 0;
    }
    if (add->len_de == 0){
//小数部分为0补一位0
        add->len_de = 1;
        add->de[0] = 0;
    }
    return add;
}

//整合同号加法与异号加法即得加法
num *add_num(num *num1, num *num2){
    num *add = init_num();        
    if (num1->sign == num2->sign) //同符号直接加
        add = same_add_num(num1, num2);
    else //异号用异号加
	    add = contray_add_num(num1, num2);
    return add;
}

//减法，减法等于加负数
num *minus_num(num *num1, num *num2){
    num *minus = init_num(); 
    if (num2->sign == 1)     //减法等于加负数
        num2->sign = 0;
    else
        num2->sign = 1;
    minus = add_num(num1, num2); //num1-num2=num1+(-num2);
//将num2符号再改回来    
    if (num2->sign == 1)         
        num2->sign = 0;
    else
        num2->sign = 1;
    return minus;
}

//乘法
num *multi_num(num *num1, num *num2) {
    num *multi = init_num(); 
    int base = num1->base;
    multi->base = base; // 如果两个数的进制相同
    if (num1->sign == num2->sign)
        multi->sign = 0;
    else
        multi->sign = 1;
    multi->len_de = num1->len_de + num2->len_de;

    for (int i = num2->len_de - 1; i >= 0; i--) {
        // 用 num2 的小数部分乘 num1 的小数部分
        for (int j = num1->len_de - 1; j >= 0; j--)
            multi->de[i + j + 1] += (num1->de[j] * num2->de[i]);
    }
    for (int i = num2->len_de - 1; i >= 0; i--) {
        // 用 num2 的小数部分乘 num1 的小数部分
        // 然后放在整数部分
        for (int j = 0; j < num1->len_in; j++)
            if (j > i)
                multi->in[j - i - 1] += (num1->in[j] * num2->de[i]);
            else
                multi->de[i - j] += (num1->in[j] * num2->de[i]);
    }

    for (int i = 0; i < num2->len_in; i++) {
        // 用 num2 的整数部分乘 num1 的小数部分
        // 如果 i > j，则放在整数部分
        for (int j = num1->len_de - 1; j >= 0; j--) {
            if (i > j)
                multi->in[i - j - 1] += (num1->de[j] * num2->in[i]);
            else
                multi->de[j - i] += (num1->de[j] * num2->in[i]);
        }
    }
    for (int i = 0; i < num2->len_in; i++) {
        // 用 num2 的整数部分乘 num1 的整数部分
        for (int j = 0; j < num1->len_in; j++)
            multi->in[j + i] += (num1->in[j] * num2->in[i]);
    }

    for (int i = multi->len_de - 1; i > 0; i--) {
        // 计算小数部分的进位
        if (multi->de[i] >= base) {
            multi->de[i - 1] += (multi->de[i] / base);
            multi->de[i] = (multi->de[i] % base);
        }
    }
    if (multi->de[0] >= base) {
        // 防止进位溢出
        multi->in[0] += (multi->de[0] / base);
        multi->de[0] = (multi->de[0] % base);
    }

    for (int i = 0; i < SIZE; i++) {
        // 计算整数部分的进位
        if (multi->in[i] >= base) {
            multi->in[i + 1] += (multi->in[i] / base);
            multi->in[i] = (multi->in[i] % base);
        }
    }

    int temp; // 获取整数部分的长度
    for (temp = SIZE - 1; temp >= 0; temp--) {
        if (multi->in[temp] != 0)
            break; // 找到第一个非0数字
    }
    multi->len_in = temp + 1;
    if (multi->len_in == 0) {   // 给整数部分加0
        multi->len_in = 1;
        multi->in[0] = 0;
    }
    if (multi->len_de == 0) { // 给小数部分加0
        multi->len_de = 1;
        multi->de[0] = 0;
    }
    return multi;
}

//计算多项式值，a[]为系数数组，x为未知数取值，n为最高次幂
num *polynomial(num *a[], num *x, int n){
    num *res = init_num(); 
    res->base = x->base;   
    res->len_de = 1;
    for (int i = n; i > 0; i--){
//秦九韶算法
        res = add_num(res, a[i]);
        res = multi_num(res, x);
//        print_num(res);
    }
    res = add_num(res, a[0]);
    return res;
}

int main()
{
	char s[50];
/*
//	convert number system
    num *n1, *n2, *n3;
    printf("Please enter the number:");
    Readstr(s);
	n1 = read_num(s, 10, strlen(s));
    n2 = conversion_num(n1, 19, 200);//accuracy:200
    n3 = conversion_num(n2, 10, 200);
    printf("The number your enter is:");
    print_num(n1);
    printf("The binary system of your enter is:");
    print_num(n2);
    printf("The decimal system of the number above is:");
    print_num(n3);
*/
/*
//	add and minus and multiply
    num *n1, *n2;
    printf("Please enter the number1:");    
    Readstr(s);
	n1 = read_num(s, 10, strlen(s));
    printf("Please enter the number2:");
    Readstr(s);
    n2 = read_num(s, 10, strlen(s));
    num *add1, *add2, *sum;
    num *minus; 
    num *multi;
	add1 = conversion_num(n1, 2, 4);
	add2 = conversion_num(n2, 2, 4);
    sum = add_num(add1, add2);
    minus = minus_num(add1, add2);
    multi = multi_num(add1, add2);
    printf("The number1 your enter is:");
    print_num(add1);
    printf("The number2 your enter is:");
    print_num(add2);
	printf("sum: ");
	print_num(sum);
	printf("minus: ");
    print_num(minus);
	printf("multiply: ");
    print_num(multi);
*/

//  polynomial
    int acc, n;
    char ch;
    num *a[10], *res;
    num *x;
    printf("please enter the accuracy:");
    scanf("%d", &acc);
    printf("please enter the highest power of polynomial:");
    scanf("%d", &n);
    ch = getchar();
    for (int i = 0; i < n + 1; i++){
        printf("please enter the constant of the %d power:", i);
        Readstr(s);
        a[i] = read_num(s, 10, strlen(s));
    }
    printf("please enter the value of x:");
    Readstr(s);
    x = read_num(s, 10, strlen(s));
    res = polynomial(a, x, n);
    print_num(res);
   
    
    return 0;
}