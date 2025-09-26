//用邻接表实现图
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<stdbool.h>

#define MAX_VERTEX_COUNT 20//最大顶点数量
#define FALSE 0
#define TRUE 1
#define MAX_DISTANCE 9999

typedef int VertexType;

//有关结构体定义
typedef struct ArcNode{//弧结构体
    int adjvex; //该弧所指向的顶点的位置
    struct ArcNode *nextarc;// 指向下一条弧指针
    int w; // 该弧的权
}ArcNode;

typedef struct VertexNode{//顶点结构体
    VertexType data; //顶点信息
    ArcNode *firstarc; //指向第一条依附该顶点的弧
    int in;
    int out;
}VertexNode, AdjList[MAX_VERTEX_COUNT];

typedef struct{//图结构体
    AdjList vertices;
    int vexnum,arcnum;//图的当前顶点数和弧数
    int dirctional;//t:有向图，f:无向图
	int weighted;//t:带权图，f:等权图
}ALGraph;

typedef struct{//用于BFS算法的队列结构体
    int *head;
    int *rear;
}quene;

int visited_dfs[MAX_VERTEX_COUNT];//DFS算法的辅助数组，=0说明未被访问过,全局变量似乎会被初始化为0，与局部变量不同

//下面是BFS算法需要的队列基本操作
void init_quene(quene *S){
    S->head=(VertexType *)malloc(sizeof(MAX_VERTEX_COUNT));
    S->rear=S->head;
}//初始化

int pop_head(quene *S){
    int a=*S->head;
    S->head++;
    return a;
}//从头开始返回

void push_rear(quene *S,int i){
    *(S->rear)=i;
    S->rear++;
}//从尾部进入

//下面是图的基本操作
//插入顶点
int insert_vex(ALGraph *G,VertexType v){
    if(G->vexnum>=MAX_VERTEX_COUNT){
        printf("overflow.");
        exit(0);
    }
    G->vertices[G->vexnum].data=v;
    G->vertices[G->vexnum].firstarc=NULL;
    G->vexnum++;
    return 1;
}

//在ij间连一条边，边值为w
int insert_arc(ALGraph *G,int i,int j,int w){
    ArcNode *p=(ArcNode *)malloc(sizeof(ArcNode));//i的边节点
    p->adjvex=j;
    p->nextarc=NULL;
    p->w=w;
    ArcNode *q=(ArcNode *)malloc(sizeof(ArcNode));//j的边节点
    q->adjvex=i;
    q->nextarc=NULL;
    q->w=w;
    if(G->dirctional==0){//无向图要变动i和j的邻接表
        p->nextarc=G->vertices[i].firstarc;
        G->vertices[i].firstarc=p;
        q->nextarc=G->vertices[j].firstarc;
        G->vertices[j].firstarc=q;
    }
    else{//有向图只用变j的
        p->nextarc=G->vertices[i].firstarc;
        G->vertices[i].firstarc=p;
    }
    G->arcnum++;//改动图的信息
    return 1;
}

//从文件中读入图，在内存中生成图的表示
void initGraphFromFile(ALGraph *g, char *gfile) {
	FILE *fp=fopen(gfile,"r");
	if(!fp) {//健壮性检查
		printf("读取图数据文件出错！\n");
		exit(0);
	}
	char bv[10];
	//读取图的基本信息
	int vexnum;
    fscanf(fp,"%d%d%s",&(vexnum),&(g->arcnum),bv);
	g->weighted=strcmp(bv,"true")==0 ? 1 : 0;
	fscanf(fp,"%s",bv);
	g->dirctional=strcmp(bv,"true")==0 ? 1 : 0;

	//读取顶点信息
	int id,date;
    g->vexnum=0;
	for(int i=0;i<vexnum;i++) {
		fscanf(fp,"%d%d",&id,&date);
		insert_vex(g,date);
	}

	//读取边信息
	int u,v,w;
	for(unsigned long i=0;i<g->arcnum;i++){
		fscanf(fp,"%d%d%d",&u,&v,&w);
		insert_arc(g,u,v,w);
		g->arcnum--;
	}
	fclose(fp);
}

//删除顶点
void delete_vex(ALGraph *G,int i){
    if(i<0||i>=G->vexnum){//防止删除不存在的东西
        printf("the vex you want to delete do not exist.");
        exit(0);
    }
    else{//开始删除
        G->vexnum--;//改变图的信息

        ArcNode *p=G->vertices[i].firstarc;
        if(p){
            ArcNode *q=p->nextarc;
            while(q){
                free(p);
                p=q;
                q=q->nextarc;
                G->arcnum--;
            }
            free(p);
            G->arcnum--;
        }//删除所有从v出发的边

        for(int j=i;j<G->vexnum;j++)
            G->vertices[j]=G->vertices[j+1];//将i后所有的顶点下标往前移一位

        for(int j=0;j<G->vexnum;j++){
            p=G->vertices[j].firstarc;
            if(p){//j有边时
                ArcNode *pn=p->nextarc;//pn即为p->next
                if(!pn){//j只有一条边
                    if(p->adjvex==i){
                        G->vertices[j].firstarc=NULL;
                        free(p);
                    }//删除边
                    else if(p->adjvex>i)
                        p->adjvex--;//将大于i的下标往前移
                }
                else {//j有多条边
                    if(p->adjvex==i){//如果第一个边就是需要删除的
                        G->vertices[j].firstarc=pn;
                        free(p);
                        p=pn;
                        pn=p->nextarc;
                    }
                    if(p->adjvex>i)
                        p->adjvex--;//此处不用else if，因为考虑到在前面删去一条边后，还需对当前的第一条边检查，
                                    //且因为一个顶点最多只有一条边与v相邻，在前面删去一条边的情况下，不需要再检查是否与v相邻
                    while(pn){
                        if(pn->adjvex==i){
                            p->nextarc=pn->nextarc;
                            free(pn);
                            pn=p->nextarc;
                        }//删除边
                        if(pn->adjvex>i)
                            pn->adjvex--;//将大于i的下标往前移
                        p=pn;
                        pn=p->nextarc;//继续遍历
                    }
                }
            }
        }//调整其他的顶点和边
    }
}

void delete_arc(ALGraph *G,int i,int j){//删除边ij
    G->arcnum--;

    ArcNode *p=G->vertices[i].firstarc;
    ArcNode *pn=p->nextarc;
    int d=0;//记录是否找到并删除边，方便避免不必要的循环
    if(!pn){//如果i只有一条边
        if(p->adjvex==j){
            G->vertices[i].firstarc=NULL;
            free(p);
        }
    }
    else {//i有多条边
        if(p->adjvex==j){//先判断i的第一条边
            G->vertices[i].firstarc=pn;
            free(p);
            p=pn;
            pn=p->nextarc;
            d=1;
        }
        while(pn&&(d==0)){//判断i的后续边
            if(pn->adjvex==j){
                p->nextarc=pn->nextarc;
                free(pn);
                pn=p->nextarc;
                d=1;
                break;//删除后直接退出
            }
            p=pn;
            pn=p->nextarc;//继续遍历
        }
    }//删除i中与j相连的边
    //完全同上
    p=G->vertices[j].firstarc;
    pn=p->nextarc;
    d=0;
    if(!pn){
        if(p->adjvex==i){
            G->vertices[j].firstarc=NULL;
            free(p);
        }
    }
    else {
        if(p->adjvex==i){
            G->vertices[j].firstarc=pn;
            free(p);
            p=pn;
            pn=p->nextarc;
            d=1;
        }
        while(pn&&(d==0)){
            if(pn->adjvex==i){
                p->nextarc=pn->nextarc;
                free(pn);
                pn=pn->nextarc;
                d=1;
            }
            p=pn;
            pn=p->nextarc;
        }
    }//删除j中与i相连的边
}

void change_vex(ALGraph *G,int id,int date){//改变顶点值
    G->vertices[id].data=date;
}

void change_arc(ALGraph *G,int i,int j,int w){//改变边ij的值为w
    ArcNode *p=G->vertices[i].firstarc;
    while(p){//改变i的邻接表
        if(p->adjvex==j){
            p->w=w;
            break;
        }
        p=p->nextarc;
    }

    if(!G->dirctional){//无向图还需改变j的邻接表（没这个if也行）
        p=G->vertices[j].firstarc;
        while(p){
            if(p->adjvex==i){
                p->w=w;
                break;
            }
            p=p->nextarc;
        }
    }
}

void visit_id(ALGraph *G,int i){//输出位置i的顶点的信息
    ArcNode *p=G->vertices[i].firstarc;
    printf("%d(%d)",i,G->vertices[i].data);
    while(p){
        printf("--%d(%d)",p->adjvex,p->w);
        p=p->nextarc;
    }
    printf("\n");
    free(p);
}

int id_of_vex(ALGraph *G,VertexType v){//查找某顶点的id
    int id;
    for(id=0;id<G->vexnum;id++){
        if(G->vertices[id].data==v){
            return id;
        }
    }
    return -1;
}

void visit_graph(ALGraph *G){//输出图结构体的信息
    printf("vexnum:%d   arcnum:%d\n",G->vexnum,G->arcnum);
    for(int i=0;i<G->vexnum;i++)
        visit_id(G,i);
}

//返回待访问的下一个顶点
int next_adjvex(ALGraph *G,int j,int visited_BFS[]){
    ArcNode *p=G->vertices[j].firstarc;
    while(p && visited_BFS[p->adjvex])//一直到发现所有相邻顶点都已访问过或出现第一个还未访问过的相邻顶点
        p=p->nextarc;
    if(p)
        return p->adjvex;//返回还未访问过的顶点
    else return -1;//所有相邻顶点都访问过，返回-1
}

//广度优先搜索，输出从id1到id2的路线
int BFS(ALGraph *G,int id1,int id2,int Do_Print){//Do_Print=1表示要打印，state=0表示无需打印
    quene S;
    init_quene(&S);
    int visited_BFS[G->vexnum];//BFS算法的辅助数组
    for(int i=0;i<G->vexnum;i++)
        visited_BFS[i]=0;//初始化辅助数组

    if(Do_Print)
        printf("->%d",id1);
    if(id1==id2)
        return 1;
    visited_BFS[id1]=1;
    push_rear(&S,id1);

    while(S.rear-S.head!=0){//队列为空，广度优先搜索完成
        int j=pop_head(&S);
        int k=next_adjvex(G,j,visited_BFS);//k为j的相邻顶点
        while(k!=-1){//k-1时说明此顶点的所有相邻顶点已完成访问，可以丢弃
            if(Do_Print)
                printf("->%d",k);
            if(k==id2)//找到目标顶点，结束循环返回1
                return 1;
            visited_BFS[k]=1;
            push_rear(&S,k);
            k=next_adjvex(G,j,visited_BFS);
        }//将此顶点的所有相邻顶点入队
    }
    return 0;//未找到目标返回0
}

//深度优先搜索，输出从id1到id2的路线
int DFS(ALGraph *G,int id1,int id2){
    printf("->%d",id1);
    if(id1==id2)
       return 1;//找到了，返回1
    visited_dfs[id1]=1;
    ArcNode *p=G->vertices[id1].firstarc;//指向vi的第一条边
    while(p){
        int j=p->adjvex;//记录与vi相邻顶点的序号
        if(!visited_dfs[j]){//如果顶点j未被访问
            visited_dfs[j]=1;
            if(DFS(G,j,id2))
                return 1;//id下的p起始的路径中找到了，返回1
        }
        p=p->nextarc;//访问vi的下一条边
    }
    return 0;//id下的任何路径没找到，返回0
}

//计算连通片的数量，并输出每个连通片中的顶点
int cal_w(ALGraph *G){
    int w=0;//w为连通片数
    int visited_BFS[G->vexnum];
    for(int i=0;i<G->vexnum;i++)//初始化辅助数组
        visited_BFS[i]=0;
    for(int i=0;i<G->vexnum;i++){
        if(visited_BFS[i]==0){
            w++;
            visited_BFS[i]=w;//顶点i属于第w个连通片
            for(int j=i;j<G->vexnum;j++){//找出所有同为w组的顶点
                if(visited_BFS[j]==0&&BFS(G,i,j,0)&&BFS(G,j,i,0))//互相之间存在道路的点在同一个连通片中
                        visited_BFS[j]=w;
            }
        }
    }
    for(int i=1;i<=w;i++){//输出每个连通片
        for(int j=0;j<G->vexnum;j++){
            if(visited_BFS[j]==i)
                printf("%d ",j);
        }
        printf("\n");
    }

    return w;//返回连通片数量
}

int find_min(ALGraph *G,int visited_BFS[],int dis[]){//在未确定最短距离的节点中找到距离最小的节点
    int min=MAX_DISTANCE;
    for(int i=0;i<G->vexnum;i++){//遍历所有节点
        if(visited_BFS[i]==0 && dis[i]<min)//找到未确定最短距离且距离最小的节点的距离min
            min=dis[i];//更新min
    }
    for(int i=0;i<G->vexnum;i++){//遍历所有节点
        if(visited_BFS[i]==0 && dis[i]==min)//找到距离等于min的未确定最短距离节点
            return i;//返回其下标
    }
    return -1;//错误
}

//dijistra求最短路径，打印出过程表
void dijistra(ALGraph *G,int id){
    int dis[2][G->vexnum];
    int visited_BFS[G->vexnum];//辅助数组，判断此顶点是否已确定最短路径
    for(int i=0;i<G->vexnum;i++){
        dis[0][i]=MAX_DISTANCE;//这一排储存目前的最短距离
        dis[1][i]=-1;//这一排储存前驱顶点的序号
        visited_BFS[i]=0;
    }

    ArcNode *p=G->vertices[id].firstarc;
    while(p){//第一步，更新起始顶点及其邻接点的距离与前驱
        dis[0][p->adjvex]=p->w;
        dis[1][p->adjvex]=id;
        p=p->nextarc;
    }
    dis[0][id]=0;//自己到自己距离为0

    for(int i=0;i<G->vexnum;i++){//打印表头
        printf("%5d",i);
    }
    printf("\n");

    for(int i=0;i<G->vexnum;i++){
        int j=find_min(G,visited_BFS,dis[0]);//j是未确定最短距离的节点中找到距离最小的节点
        printf("j=%d\n",j);
        if(j!=-1){
            p=G->vertices[j].firstarc;
            while(p){//更新所有与j相邻接的顶点的前驱与距离
                if(dis[0][j] + p->w < dis[0][p->adjvex]){
                    dis[0][p->adjvex]=dis[0][j]+p->w;
                    dis[1][p->adjvex]=j;
                }
                p=p->nextarc;
            }
            visited_BFS[j]=1;//j确定为最短距离
        }
        for(int x=0;x<G->vexnum;x++){//打表
            printf("%5d",dis[0][x]);
        }
        printf("\n");
    }
}

int main(){
    ALGraph g;
	char file[]="graph.txt";
    
    printf("lab7:\n");
	initGraphFromFile(&g,file);
	visit_graph(&g);
    printf("insert vertex:\n");
	insert_vex(&g,7);
    visit_graph(&g);
    printf("delete vertex:\n");
    delete_vex(&g,id_of_vex(&g,0));
	visit_graph(&g);
    printf("insert arc:\n");
	insert_arc(&g,id_of_vex(&g,7),id_of_vex(&g,1),1);
	visit_graph(&g);
    printf("delete arc:\n");
	delete_arc(&g,id_of_vex(&g,5),id_of_vex(&g,3));
	visit_graph(&g);
    printf("visit vertex:\n");
    visit_id(&g,id_of_vex(&g,2));
    printf("change arc:\n");
    change_arc(&g,id_of_vex(&g,5),id_of_vex(&g,6),5);
	visit_graph(&g);  

    printf("\nlab8:\n\n");
	initGraphFromFile(&g,file); 
	visit_graph(&g);
	BFS(&g,0,4,1);
    printf("\n\n");
    DFS(&g,0,4);
    printf("\n\n");
    int i=cal_w(&g);
    printf("\namount:%d",i);
    printf("\n\n");
    dijistra(&g,0); 
    
    return 0;
}


//输出格式：id(data)--id(weight of arcs)--......
//dijistra输出格式：顶点序号：0 1 2 3 ......
//            前驱顶点\：j=0   
//                      j=*      距离
//                      j=*
//                      ...
//某顶点距离最终变化时的前驱顶点即为其前驱顶点，然后再如法寻找其前驱顶点的前驱顶点...得到路径



















