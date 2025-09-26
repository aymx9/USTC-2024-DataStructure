#include<string.h>
#include<stdio.h>
#include<stdlib.h>
#define MAX_VALUE 30
typedef struct{
    char* ch;
    int length;
}HString;

//初始化串
HString* StrStrAssign(HString *s,char* chars){
    s->length=strlen(chars);
    s->ch=(char*)malloc((s->length)*sizeof(char));
    if(s->ch==NULL) return NULL;
    for(int i=0;i<s->length;i++){
        s->ch[i]=*(chars + i);
    }
    return s;
}

// 清空串
void ClearString(HString* s){
    s->length=0;
}

//销毁串
int DestroyString(HString* s){
    free(s);
}

//求串长度
int StrLength(HString s){
    return s.length;
}

//遍历串
void printStr(HString* s){
    for(int i=0;i<s->length;i++){
        printf("%c ",s->ch[i]);
    }
    printf("\n");
}

//连接串
void Concat(HString* t,HString s1,HString s2){
    t->length=s1.length+s2.length;
    t->ch=(char*)malloc((t->length)*sizeof(char));
    for(int i=0;i<s1.length;i++){
        t->ch[i]=s1.ch[i];
    }
    for(int i=s1.length;i<s1.length+s2.length;i++){
        t->ch[i]=s2.ch[i-s1.length];
    }      
}

//串第pos个字符起长度为len的字串
int SubString(HString* Sub,HString s,int pos,int len){
    if(pos<0 || pos>s.length || len<1 || len>(s.length-pos)){//检查
       Sub->length = 0;//清空
       printf("Not available!\n");
       return 0;
    }
     
     else{
        Sub->length=len;
        Sub->ch=(char*)malloc(len*sizeof(char));
        for(int i=0;i<len;i++){
            Sub->ch[i]=s.ch[pos+i];//将s的所求字串提取出来依次进行复制
        }
        return 1;
     }
}
/*
//穷举法求next数组?
int next1(char* t,int j){
//0<j<strlen(t)
//strncmp(t1,t2,n)比较t1和t2的前n个字符，相等返回零
for(int k=j-2;k>=0;--k){//初始化首部字串串尾下标k=j-2，字串长为k+1
    if(t[k]==t[j-1])//首部子串尾字符==尾部子串尾字符
        if(strncmp(t,&t[j-k-1],k+1)==0){//首部子串与尾部子串相等？
            return k+1;
        }
    }
    return 0;
}
*/
void next(char* t,int* p){
    int len=strlen(t);
    // malloc分配的内容在堆区，p还是分配在栈区
    p[0]=-1;
    p[1]=0;//初始化
    for(int i=2;i<len;i++){
        p[i]=next1(t,i);
    }
}

int KMP_index(HString* s,char* t){
    int i=0,j=0;
    int len=strlen(t);
    int p[len];
    next(t,p);
    while((i<(s->length))&&(j!=(strlen(t)))){
        if((j==-1)||(s->ch[i]==t[j])){
            i++,j++;//匹配成功
        }
        else j=p[j];//主串不变，匹配串滑动
    }
    if(j>=strlen(t)){
        return (i-strlen(t));
    }
    else return -1;//没有匹配上
}

//用V替换S中出现的所有与T相等的不重叠的子串
int Replace(HString* S,char* T,char* V){
    int len1=strlen(T);
    int len2=strlen(V);
    HString* TEMP = (HString*)malloc(sizeof(HString));
    TEMP->length = S->length;
    TEMP->ch = (char*)malloc(MAX_VALUE*sizeof(char));
    for(int t= 0;t<S->length;t++){
        TEMP->ch[t] = S->ch[t];
    }
    while(KMP_index(TEMP,T)!=-1){
            int i= KMP_index(TEMP,T);
            int j= TEMP->length-i-len1;
            char temp[j];
            for(int k=0;k<j;k++){
                temp[k]=TEMP->ch[i+len1+k];
            }
            for(int k=0;k<len2;k++){
                S->ch[i+k]=V[k];
            }
            for(int k=0;k<j;k++){
                S->ch[i+len2+k]=temp[k];
            }
            for(int k=0;k<len2;k++){
                TEMP->ch[i+k] = '*';
            }
            for(int k=0;k<j;k++){
                TEMP->ch[i+len2+k]=temp[k];
            }
        }
        TEMP->length=(TEMP->length-len1+len2);
        S->length=(S->length-len1+len2-2);
    return 1;
}

int main(){
    
    //测试输入
    /*
    char chars[11]={'a','b','a','a','b','a','b','a','b','a'};
    HString* p =(HString*)malloc(sizeof(HString));
    HString* q =(HString*)malloc(sizeof(HString));
    p=StrStrAssign(q,chars);
    printStr(p);
    Destroy(p);
    return 0;
    */
    
    //测试连接
    /*
    char chars1[4]={'a','b','a'};
    char chars2[3]={'b','a'};
    int len1=strlen(chars1);
    int len2=strlen(chars2);
    HString* t =(HString*)malloc(sizeof(HString));
    HString s1,s2;
    s1.length=len1;
    s2.length=len2;
    s1.ch=(char*)malloc(len1*sizeof(char));
    s2.ch=(char*)malloc(len2*sizeof(char));
    for(int i=0;i<s1.length;i++){
        s1.ch[i]=chars1[i];
    }
    for(int i=0;i<s2.length;i++){
        s2.ch[i]=chars2[i];
    }
    Concat(t,s1,s2);
    printStr(t);
    return 0;
    */
    
    //测试sub
    /*
    char chars2[]={};
    int len2=strlen(chars2);
    HString s2;
    s2.length=len2;
    s2.ch=(char*)malloc(len2*sizeof(char));
    for(int i=0;i<s2.length;i++){
        s2.ch[i]=chars2[i];
    }
    HString* Sub =(HString*)malloc(sizeof(HString));
    HString* Sub2 =(HString*)malloc(sizeof(HString));
    SubString(Sub,s2,,);
    printStr(Sub);
    SubString(Sub2,s2,,);
    return 0;
    */

   //测试next和KMP
   
//   char chars[9]={'a','b','a','c','b','a','b','c'};
//   int len=strlen(chars);
//   int p[len];
//   next(chars,p);
//   for(int i=0;i<len;i++){
//    printf("%d  ",p[i]);
//    }
//   printf("\n");
//   char chars2[9]={'a','b','a','c','b','a','b','c'};
//   HString* s=(HString*)malloc(sizeof(HString));
//   s->length=len;
//   s->ch=(char*)malloc(len*sizeof(char));
//   for(int i=0;i<len;i++){
//    s->ch[i]=chars[i];
//   }
//
//   printf("%d\n",KMP_index(s,chars2));
//   return 0;
    
//测试replace
    char chars[11]={'a','b','a','a','b','a','b','a','b','a'};
    int len=strlen(chars);
    HString* s=(HString*)malloc(sizeof(HString));
    s->length=len;
    s->ch=(char*)malloc(MAX_VALUE*sizeof(char));
    for(int i=0;i<len;i++){
        s->ch[i]=chars[i];
         }
    char T[4]={'a','b','a'};
    char V[5]={'b','a','a','a'};
    if(Replace(s,T,V)){
        printStr(s);
    }
    else{
        printf("not available\n");
    }
    return 0;

}

