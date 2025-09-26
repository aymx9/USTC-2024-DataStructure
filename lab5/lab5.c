//二叉树
#ifndef _BITREE_CPP_
#define _BITREE_CPP_
#include <stdio.h>
#include <stdlib.h>


//定义存放数据的类型,假设是可以存放多个数据的结构体类型
typedef struct
{
    int id;
    int value;
} ElemType;

//定义二叉树的结点
typedef struct tnode
{
    ElemType data;
    struct tnode *lchild;
    struct tnode *rchild;
} bNode;

//打印某个结点的信息,依据Elemtype的定义而修改,详细版本（输出存储地址）
void cPrintNode(bNode *a)
{
    printf("\n(id=%2d)= %5d",  a->data.id, a->data.value);
}

#include "showGT.h"//#include "showGT.h" //展示树和图的API

//构造二叉树（二叉排序树），输入长度为len的整数数组value
// value数组第0个元素为根的value，后续value依次和根比较，若比根小，就和根的左子树比较；否则和右子树比较；
//依次类推，若比较时遇到左子树或右子树为空，则以该value值构建新的树节点，并称为对应的左子树或右子树。
bNode *buildBTreeByValue(int *value, int len)
{
    bNode *root = (bNode *)malloc(sizeof(bNode));
    if (!root)
        exit(0);
    int idx = 0;
    root->data.id = idx;
    root->data.value = value[idx];
    root->lchild = root->rchild = NULL;
    cPrintNode(root);

    for (idx = 1; idx < len; ++idx)
    {
        //生成新节点
        bNode *t = (bNode *)malloc(sizeof(bNode));
        if (!t)
            exit(0);
        t->data.id = idx;
        t->data.value = value[idx];
        t->lchild = t->rchild = NULL;
        cPrintNode(t);

        //查找新节点在二叉树的准确位置
        bNode *q; // p的双亲结点
        for (bNode *p = root; p; p = ((value[idx] < p->data.value) ? p->lchild : p->rchild))
            q = p;
        if (value[idx] < q->data.value)
            q->lchild = t;
        else
            q->rchild = t; //将新节点链入二叉树
        printf(", the address of the parent node is %lx", q);
    }
    return root;
}

//构造二叉树,输入长度为len的数组edge和value,下标即为结点编号id，
// edge[id]表示编号为id的结点的双亲结点的编号(0~len-1) ，根结点的双亲编号为-1
// value数组记录了结点的数据域value值
//算法思想：为每个结点构造一个结点，将它们的地址存在一个指针数组中；然后依据edge将这些结点链接成二叉树
bNode *buildBTreeByEdge(int *value, int *edge, int len)
{
    //首先需要检查edge数组是否代表一棵二叉树：唯一的-1，0~len-1每个树至多出现2次,edge[i]!=i.这里省略
    bNode **allnodes = (bNode **)malloc(sizeof(bNode *) * len); // len个指针
    if (!allnodes)
        exit(0);
    for (int i = 0; i < len; ++i)
    {
        allnodes[i] = (bNode *)malloc(sizeof(bNode));
        if (!(allnodes[i]))
            exit(0);
        allnodes[i]->data.id = i;
        allnodes[i]->data.value = value[i];
        allnodes[i]->lchild = allnodes[i]->rchild = NULL;
    }
//初始化allnodes指针数组
    bNode *root;
    for (int i = 0; i < len; ++i){ //二叉树不唯一，左右子树可以互换，优先构造左子树
        if (edge[i] != -1)
            if (allnodes[edge[i]]->lchild == NULL)
//若左子树为空则构造左子树，否则构造右子树
                allnodes[edge[i]]->lchild = allnodes[i];
            else
                allnodes[edge[i]]->rchild = allnodes[i];
        else
            root = allnodes[i];
    }
    return root;
}

//递归算法：构造二叉树,输入长度为len=2n+1的数组prelist，二叉树的节点数量为n
//先序序列prelist[i],若序列中遇到空结点，其值为NULLNODE，prelist中有n+1个NULLNODE
#define NULLNODE -9999
bNode *buildBTreeByPrelist(int *prelist, int len)
{
    bNode *t;
    static int idx = 0; //递归中每次调用自身都需要访问的“特殊”变量用静态变量或全局变量
    if (prelist[idx] == NULLNODE)
    {
        idx++;
        return NULL;
    }
    if (!(t = (bNode *)malloc(sizeof(bNode *))))
        exit(0);
    t->data.value = prelist[idx];
    t->data.id = idx;
    idx++; //准备访问prelist[idx]的下一个数据构建结点,idx无法放入形参列表
    t->lchild = buildBTreeByPrelist(prelist, len);
//左子树构造
    t->rchild = buildBTreeByPrelist(prelist, len);
    return t;
} //如果prelist中的数据无法全部放入到一棵二叉树，如何检测？（构造结束后 idx<len-1)
//学习形参列表中无法表示子问题的“特征时”时，采用全局变量或静态变量来处理

//递归算法(先序遍历)：构造二叉树 ，输入先序序列pre和中序序列in，以及两个序列各自的上界pu,iu和下界pl,il
bNode *buildBTreeByPI(int *pre, int pl, int pu, int *in, int il, int iu)
{
    printf("\n%d-%d,%d-%d", pl, pu, il, iu);
    int il1, iu1, il2, iu2, pl1, pl2, pu1, pu2; //根节点把中序序列分成两个子序列，同样得到先序序列的两个子序列，这是子序列的下标
    if (pu - pl != iu - il)
        exit(0); //检查输入参数
    if (pu - pl < 0)
        return NULL; //若序列为空，返回空结点/空树
    bNode *t = (bNode *)malloc(sizeof(bNode));
    if (!t)
        exit(0);
    t->data.value = pre[pl];
    t->data.id = pl;
    for (int i = il; i <= iu; ++i)
    {
        if (in[i] == pre[pl])
        {
            iu1 = i - 1;
            il1 = il;
            il2 = i + 1;
            iu2 = iu; //完成中序序列in的切割
            pl1 = pl + 1;
            pu1 = pl + (iu1 - il1 + 1);
            pl2 = pu1 + 1;
            pu2 = pu; //完成先徐序列pre的切割
        }
    }
    t->lchild = buildBTreeByPI(pre, pl1, pu1, in, il1, iu1);
    t->rchild = buildBTreeByPI(pre, pl2, pu2, in, il2, iu2);
    return t;
}

/*** 二叉树的其它基本操作  ***/
//查找给定结点p的父节点 , t非空时，表示已经找到，就不需要递归调用，直接返回
bNode *parent(bNode *root, bNode *p)
{
    bNode *t = NULL;
    if (!root || root == p)
        return NULL; //根无父节点，空树也没有p的父节点

    if (p && (root->lchild == p || root->rchild == p))
        return root;
    if (root->lchild && !t)
        t = parent(root->lchild, p);
    if (root->rchild && !t)
        t = parent(root->rchild, p);
    return t;
}

//由结点的id（可以改成其它数据域的值）查找结点，返回结点指针 (先序遍历）
bNode *locateByID(bNode *root, int id)
{
    if (!root)
        return NULL;
    if (root->data.id == id)
        return root;
    bNode *t = locateByID(root->lchild, id);
    if (t)
        return t;
    return locateByID(root->rchild, id);
}

//采用后序遍历销毁树  思考：可以用先序遍历吗？
void DestroyBTree(bNode *root)
{
    if (root->lchild)
    {
        DestroyBTree(root->lchild);
        root->lchild = NULL;
    }
    if (root->rchild)
    {
        DestroyBTree(root->rchild);
        root->rchild = NULL;
    }
    if (!root->lchild && !root->rchild)
        free(root);
}

/***-下面的代码是结点访问函数 visit() 的不同实现方式，实现对单个结点的处理，函数名通常作为二叉树遍历函数的参数 ***/
//打印某个结点的信息,依据Elemtype的定义而修改,简单版本（不输出存储地址）
void bPrintNode(bNode *a)
{
    printf("\n(id = %2d) = %5d", a->data.id, a->data.value);
}

//测试函数值，结点数据域的value值+1
void add1(bNode *a)
{
    a->data.value += 1;
}

/***-下面的代码是实现先序遍历、中序遍历和后序遍历的模板，大多数二叉树的操作基于对它们的修改 ***/
//先序遍历二叉树
void preTraverseTree(bNode *root, void (*ptrf)(bNode *a))
{
    if (root)
    { //递归出口
        (*ptrf)(root);
        preTraverseTree(root->lchild, (*ptrf));
        preTraverseTree(root->rchild, (*ptrf));
    }
}

//中序遍历二叉树
void inTraverseTree(bNode *root, void (*ptrf)(bNode *a))
{
    if (root)
    { //递归出口
        inTraverseTree(root->lchild, (*ptrf));
        (*ptrf)(root);
        inTraverseTree(root->rchild, (*ptrf));
    }
}

//后序遍历二叉树
void postTraverseTree(bNode *root, void (*ptrf)(bNode *a))
{
    if (root)
    { //递归出口
        postTraverseTree(root->lchild, (*ptrf));
        postTraverseTree(root->rchild, (*ptrf));
        (*ptrf)(root);
    }
}

/***-下面的代码用于线索化二叉树：层序遍历结果以链表(链式队列)形式输出 ***/
//以下构成一个链式队列，存放二叉树的结点的地址，用于层序遍历二叉树
struct qNode
{                       //队列结点
    bNode *ptr;         //队列的节点包括的数据域是二叉树结点的指针
    struct qNode *next; //队列的下一个结点，队列是单链表
};

typedef struct queue
//队列
{
    struct qNode *front;
    struct qNode *rear;
} linkQueue;

//从二叉树生成层序遍历的队列：分层线索化。输入二叉树，输出队列
//将该队列当成单链表遍历一次，可以实现层序遍历
//该算法也可以稍作修改即得到“层序遍历”算法（尝试一下）
linkQueue *ToHiraQueue(bNode *root)
{
    linkQueue *hQueue = (linkQueue *)malloc(sizeof(linkQueue));
    if (!hQueue)
        exit(0);
    if (!root)
    {
        hQueue->front = NULL;
        hQueue->rear = NULL;
        return hQueue;
    }

    struct qNode *head;
//线索化过程中的队头(不能修改hQueue->front，防止丢失)，队尾直接用hQueue->rear
    struct qNode *t = (struct qNode *)malloc(sizeof(struct qNode));
//创建队列哨兵结点（头结点，不存放有效数据的结点）
    if (!t)
        exit(0);
    hQueue->front = hQueue->rear = head = t; //此时是空队列

    // root入队
    t = (struct qNode *)malloc(sizeof(struct qNode)); //创建队列结点
    if (!t)
        exit(0);
    t->ptr = root; //数据域赋值，指针next可以不用赋值(why?)
    hQueue->rear->next = t;
    hQueue->rear = t;

    while (head != hQueue->rear)
    {                      //队列不空 ,head是哨兵结点，数据无效，有效数据从head->next开始
        head = head->next; //出队（模拟出队，因为要返回线索化的队列，所以不能修改队列的头指针)
        // printf("de-%lx,",head->ptr);	//打印语句，调试用，查看入队、出队过程
        if (head->ptr->lchild)
        { // head->next存放数据（结点）的左孩子非空，构建新队列结点，入队
            t = (struct qNode *)malloc(sizeof(struct qNode));
            if (!t)
                exit(0);
            t->ptr = head->ptr->lchild; //新结点的数据域赋值
            hQueue->rear->next = t;     //新节点接到队列尾部
            hQueue->rear = t;
            // printf("en-%lx,",t->ptr); //打印语句，调试用，查看入队、出队过程
        }
        if (head->ptr->rchild)
        { // head存放数据（结点）的右孩子非空，构建新队列结点，入队
            t = (struct qNode *)malloc(sizeof(struct qNode));
            if (!t)
                exit(0);
            t->ptr = head->ptr->rchild; //新结点的数据域赋值
            hQueue->rear->next = t;     //新节点接到队列尾部
            hQueue->rear = t;
            // printf("en-%lx,",t->ptr);//打印语句，调试用，查看入队、出队过程
        }
    }
    return hQueue;
} //思考如何实现先序/中序/后序遍历的线索化？并输出线索化后的队列

/*** 下面是一些典型应用 ***/
//求二叉树的高度/深度
int deepth(bNode *root)
{
    if (!root)
        return 0;
    int d = deepth(root->lchild);
    int n = deepth(root->rchild);
    return (d > n) ? d + 1 : n + 1;
}

//求二叉树度为2的结点数目
int node2(bNode *root)
{
    int c = 0;
    if (!root)
        return 0;
    if (root->lchild && root->rchild)
        c = 1;
    return c + node2(root->lchild) + node2(root->rchild);
}

//求二叉树度为1的结点数目
int node1(bNode *root)
{
    int c = 0;
    if (!root)
        return 0;
    if ((!root->lchild && root->rchild) || (root->lchild && !root->rchild))
        c = 1;
    return c + node1(root->lchild) + node1(root->rchild);
}

//求二叉树度为0的结点数目 (叶子结点数目）
int node0(bNode *root)
{
    if (!root)
        return 0;
    if (!root->lchild && !root->rchild)
        return 1;
    return node0(root->lchild) + node0(root->rchild);
}

//求二叉树度为0的结点数目的value之和
int value0(bNode *root)
{
    if (!root)
        return 0;
    if (!root->lchild && !root->rchild)
        return root->data.value;
    return value0(root->lchild) + value0(root->rchild);
}

/********实验需要实现的操作********/

//由节点的value值查找节点，返回结点指针（先序遍历）
bNode *locateByValue(bNode *root, int value)
{
    if (!root) //如果当前处理节点是空结点，返回空指针
        return NULL;
    if (root->data.value == value) //如果当前节点即目标节点，则返回当前节点
        return root;
    bNode *temp;
    temp = locateByValue(root->lchild, value); //在左子树中递归查找
    if (temp)
        return temp; //如果左子树中找到，则返回目标节点
    else
        return locateByValue(root->rchild, value); //左子树没找到，在右子树中递归查找
}

//删除value为x的结点以及其子树
void DeleteByx(bNode *root, int x)
{
    bNode *p;
    p = locateByValue(root, x);
    if (p == NULL)
        printf("Null node, can't be deleted'\n");//合法性检查
    else
    {
        bNode *parent_p = parent(root, p);
        if (parent_p != NULL)
            if (parent_p->lchild == p)
                parent_p->lchild = NULL;
            else
                parent_p->rchild = NULL;
        DestroyBTree(p);
        //删除子树
    }
    return;
}

//查找id1和id2结点的最近共同祖先
int Ancestor_ID(bNode *root, int id1, int id2)
{
    bNode *p = locateByID(root, id1);
    bNode *q = locateByID(root, id2); //找到id1和id2对应的结点
    if ((root == p) || (root == q))   //当其中有一个结点是根节点时，返回根节点
        return root->data.id;
    bNode *left1 = locateByID(root->lchild, id1); //判断id1结点在不在root的左子树
    bNode *left2 = locateByID(root->lchild, id2); //判断id2结点在不在root的左子树
    if (left1 && left2)                           //如果都在左子树，则从左孩子继续找
        Ancestor_ID(root->lchild, id1, id2);
    else if (!left1 && !left2) //如果都在右子树，则从右孩子继续找
        Ancestor_ID(root->rchild, id1, id2);
    else //如果一个在左子树，一个在右子树，说明当前节点是最近的共同祖先
        return root->data.id;
}

//求根结点到给定ID的结点的路径，并标记左右
void PrintPath(bNode *root, int id)
{
    bNode *p = locateByID(root, id);
    if (p == NULL)
    {
        printf("the node of this id don't exist'\n");//合法性
        return;
    }
    if (p == root)
    { //如果是根结点，则直接输出路径为根结点
        printf("the path to id %d is:\n", id);
        return;
    }
    bNode *left, *right, *q = root;
    printf("the path to id %d is:", id);
    while (q != p)
    {                                      //从q一直走到p
        left = locateByID(q->lchild, id);  //判断p是否在左子树
        right = locateByID(q->rchild, id); //判断p是否在右子树
        if (left)
        { //如果在左子树，则往左孩子走，q更新为左孩子
            printf("%d-(left)->", q->data.id);
            q = q->lchild;
        }
        else if (right)
        { //如果在右子树，则往右孩子走，q更新为右孩子
            printf("%d-(right)->", q->data.id);
            q = q->rchild;
        }
        else //如果都不在，说明出现错误
            printf("Error, node not found\n");
    }
    printf("%d\n", id); //输出目标节点作为路径终点
    return;
}

int Max(bNode *root)
{ //递归求最大的value
    if ((root->lchild == NULL) && (root->rchild == NULL))
        return root->data.value; //叶子节点的最大值为本身
    else if (root->lchild == NULL)
    { //如果没有左子树，则返回右子树中最大value和自身value中较大的
        int r = Max(root->rchild);
        return root->data.value > r ? root->data.value : r;
    }
    else if (root->rchild == NULL)
    { //如果没有右子树，则返回左子树中最大value和自身value中较大的
        int l = Max(root->lchild);
        return root->data.value > l ? root->data.value : l;
    }
    //如果左右都有，则比较左右子树最大value和自身value
    int left = Max(root->lchild);
    int right = Max(root->rchild);
    if ((root->data.value >= left) && (root->data.value >= right))
        return root->data.value; //root自身value最大
    else if ((left >= right) && (left >= root->data.value))
        return left; //左子树最大value最大
    else if ((right >= left) && (right >= root->data.value))
        return right; //右子树最大value最大
}

int Min(bNode *root)
{ //递归求最小的value
    if ((root->lchild == NULL) && (root->rchild == NULL))
        return root->data.value; //叶子结点的最小值为自身value
    else if (root->lchild == NULL)
    { //没有左子树，返回右子树最小值和自身值更小的一个
        int r = Min(root->rchild);
        return root->data.value < r ? root->data.value : r;
    }
    else if (root->rchild == NULL)
    { //没有右子树，返回左子树最小值和自身值更小的一个
        int l = Min(root->lchild);
        return root->data.value < l ? root->data.value : l;
    }
    //如果都存在，则返回左子树最小值，右子树最小值，自身值中最小的
    int left = Min(root->lchild);
    int right = Min(root->rchild);
    if ((root->data.value <= left) && (root->data.value <= right))
        return root->data.value; //自身值最小
    else if ((left <= right) && (left <= root->data.value))
        return left; //左子树最小值最小
    else if ((right <= left) && (right <= root->data.value))
        return right; //右子树最小值最小
}

int Max_minus(bNode *root)
{//求最大小值之差
    int max = Max(root);
    int min = Min(root);
    return (max - min);
}

int f(bNode *root)
{
    
}

int main()
{
    int value[] = {23, 7, 33, 13, 76,10, 14, 42, 89, 8, 17, 18};
    int n = 12;
    printf("\ntest constructing binary tree with value:");
    bNode *t1 = buildBTreeByValue(value, n); //测试由value数组生成二叉树
    preTraverseTree(t1, add1);             //测试先序遍历

    saveTree(t1, "sg.html");

    //实验操作测试
    
    //操作1：删除value为x的结点及其子树
    DeleteByx(t1, 17);
    
    //操作2:给定id1 和id2，输出其最近共同祖先id
    printf("\nthe ancestor's id of node %dth and node %dth is %d\n", 9, 10, Ancestor_ID(t1, 9, 10));
    // id = 9的结点value = 8;id=11的结点value = 18;

    
    //操作3:求根节点到给定ID的结点的路径，并标记左右
    PrintPath(t1, 7);

    
    //操作4：求二叉树结点中最大value和最小value的差值
    printf("max-min=%d\n", Max_minus(t1));
    
    saveTree(t1, "sgdelete.html");

    DestroyBTree(t1);
    return 1;
}

#endif
