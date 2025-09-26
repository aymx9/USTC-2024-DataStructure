//顺序存储
#include<string.h>
#include<stdio.h>
#include<stdlib.h>
#define MAX_STRLEN 255//串的最大长度

typedef struct{
    char str[MAX_STRLEN];//存储串的一维数组
    int length;//串的长度
}StringType;

//初始化串
StringType* StrStrAssign(StringType *s,char* chars){
    s->length=strlen(chars);//需保证字符串长度小于MAX—strlen
    for(int i=0;i<s->length;i++){
        s->str[i]=*(chars + i);
    }
    return s;
}

// 清空串
void ClearString(StringType* s){
    s->length=0;
}

//销毁串
void DestroyString(StringType* s){
    free(s);
}

//求串s长度
int StrLength(StringType s){
    return s.length;
}

//遍历并输出串
void printStr(StringType* s){
    for(int i=0;i<s->length;i++){
        printf("%c ",s->str[i]);
    }
    printf("\n");
}

//拼接串
void Concat(StringType* t,StringType s1,StringType s2){
    t->length = (s1.length+s2.length>MAX_STRLEN) ? MAX_STRLEN : s1.length+s2.length;//由于初始化函数的限制，str1.length一定不超上限
    for(int i=0;i<s1.length;i++){
        t->str[i]=s1.str[i];
    }
    for(int i=s1.length;i<t->length;i++){
        t->str[i]=s2.str[i-s1.length];
    }
}//t即为两串的拼接

//返回串的第pos个字符起长度为len的字串(pos不是计算机概念里的第几)
int SubString(StringType* Sub,StringType s,int pos,int len){
    if(pos<0 || pos>s.length || len<1 || len>(s.length-pos+1)){//合法性检查
       Sub->length = 0;
       printf("Not available!\n");
       return 0;
    }
     
     else{
        Sub->length=len;
        for(int i=0;i<len;i++){
            Sub->str[i]=s.str[pos-1+i];//将s的所求字串提取出来依次进行复制
        }
        return 1;
     }
}//sub即为此子串

//求next数组
void NEXT(char* t,int next[]){
	int i=1;
	next[1]=0;
    next[0]=-1;
	int j=0;
	while(i<strlen(t)){
		if(j==0||t[i]==t[j]){
			++i;
			++j;
			next[i]=j;
		}
		else
			j=next[j];
	}
}

//匹配模式串与主串,返回其位置(计算机意义上的)
int KMP_index(StringType* s,char* t){
    int i=0,j=0;
    int len=strlen(t);
    int next[len];
    NEXT(t,next);
    while((i<(s->length))&&(j!=len)){
        if((j==next[0])||(s->str[i]==t[j])){//next[0]=-1,防止出错
            i++,j++;//匹配成功
        }
        else j=next[j];//适配，主串不变，匹配串滑动
    }
    if(j>=len){
        return (i-len);
    }
    else return -1;//没有匹配上
}

//用V替换S中出现的所有与T相等的不重叠的子串，用KMP算法找相同子串
int Replace(StringType* S,char* T,char* V){
    int len1=strlen(T);
    int len2=strlen(V);
    StringType* TEMP = (StringType*)malloc(sizeof(StringType));
    TEMP->length = S->length;//开一个新串作为中间串
    for(int t= 0;t<S->length;t++){
        TEMP->str[t] = S->str[t];
    }
    while(KMP_index(TEMP,T)!=-1){
        if((S->length+len2-len1)>MAX_STRLEN||(S->length+len2-len1)<0){//合法性检查
            //printf("not available\n");
            return 0;
        }
        else{
            int i= KMP_index(TEMP,T);
            int j= TEMP->length-i-len1;
            char temp[j];
            for(int k=0;k<j;k++){
                temp[k]=TEMP->str[i+len1+k];//保存替换结尾的后续字符串
            }
            for(int k=0;k<len2;k++){
                S->str[i+k]=V[k];//将V插入S的对应位置
            }
            for(int k=0;k<j;k++){
                S->str[i+len2+k]=temp[k];//S补上后续
            }
            for(int k=0;k<len2;k++){
                TEMP->str[i+k] = ' ';//将TEMP插入部分对应位置补上占位符
            }
            for(int k=0;k<j;k++){
                TEMP->str[i+len2+k]=temp[k];//TEMP补上后续
            }
        }
        TEMP->length=(TEMP->length-len1+len2);
        S->length=(S->length-len1+len2);//别忘了改变记录的长度
    }
    return 1;
}

int main(){
    //测试
    
    char chars[7]={'a','b','c','d','e','f'};
    StringType* p =(StringType*)malloc(sizeof(StringType));
    StringType* q =(StringType*)malloc(sizeof(StringType));
    p=StrStrAssign(q,chars);
    printStr(p);
    printStr(q);
    DestroyString(p);
    
    
    
    //测试concat
    //用T返回s1和s2连接成的新串
    char chars1[7]={'a','b','c','d','e','f'};
    char chars2[6]={'A','B','C','D','E'};
    int len1=strlen(chars1);
    int len2=strlen(chars2);
    StringType* t =(StringType*)malloc(sizeof(StringType));
    StringType s1,s2;
    s1.length=len1;
    s2.length=len2;
    for(int i=0;i<s1.length;i++){
        s1.str[i]=chars1[i];
    }
    for(int i=0;i<s2.length;i++){
        s2.str[i]=chars2[i];
    }
    Concat(t,s1,s2);
    printStr(t);
    DestroyString(t);
    
    
    //用Sub返回串s的第pos个字符起长度为len的字串
    char chars3[7]={'a','b','c','d','e','f'};
    int len3=strlen(chars3);
    StringType s3;
    s3.length=len3;
    for(int i=0;i<s3.length;i++){
        s3.str[i]=chars3[i];
    }
    StringType* Sub =(StringType*)malloc(sizeof(StringType));
    StringType* Sub2 =(StringType*)malloc(sizeof(StringType));
    SubString(Sub,s3,1,3);
    printStr(Sub);
    SubString(Sub2,s3,2,6);
    DestroyString(Sub);
    DestroyString(Sub2);

   //测试next数组与KMP   
   char chars4[9]={'a','b','a','c','b','a','b','c'};
   int len=strlen(chars4);
   int next[len];
   NEXT(chars4,next);
   for(int i=0;i<len;i++){
    printf("%d  ",next[i]);
    }
   printf("\n");
   char chars5[9]={'c','b','a','b','c'};
   StringType* s=(StringType*)malloc(sizeof(StringType));
   s->length=len;
   for(int i=0;i<len;i++){
    s->str[i]=chars4[i];
   }

   printf("%d\n",KMP_index(s,chars5));
   DestroyString(s);
   return 0;

/*
//测试replace
//用V替换S中出现的所有与T相等的不重叠的子串，用KMP算法找相同子串
    char chars[7]={'aabaaa'};
    int len=strlen(chars);
    StringType* s=(StringType*)malloc(sizeof(StringType));
    s->length=len;
    for(int i=0;i<len;i++){
        s->str[i]=chars[i];
         }
    char T[3]={aa};
    char V[4]={aab};
    if(Replace(s,T,V)){
        printStr(s);
    }
    else{
        printf("not available\n");
    }
    return 0;
*/    
}
