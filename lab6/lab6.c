//哈夫曼树
#include <stdio.h>
#include <stdlib.h>

#define N 256//叶子数
#define M 511//节点数
#define MAX 2147483647//long类型最大值

typedef struct HTnode{
    int id;
    long w;
    struct HTnode *parent,*lchild,*rchild;
}HTNode;

typedef struct Hcode{
	unsigned code;
	int len;
}HCode;

//创建哈夫曼树
int createHTree(HTNode ht[],long *w){//使用malloc申请不连续空间似乎过于复杂
	int numZero=0;//记录w为0的节点数
	for(int i=0;i<M;i++){//初始化，把所有节点的id，内容w，指针初始化
		ht[i].id=i;
		ht[i].parent=ht[i].lchild=ht[i].rchild=NULL;
		ht[i].w=0;
		if(i<N){
			ht[i].w=w[i];//把叶子节点的内容w填进去
			if(w[i]==0)
                numZero++;
		}
	}//初始化哈夫曼树，给每个节点赋初值
	int i=N,j;
	long min1,min2;
	while(i<M-numZero){
		min1=min2=MAX;//min1<=min2
		int pos1,pos2;//pos1,pos2储存最小权点的id
		for(j=0;j<i;j++){
			if(ht[j].w!=0){//忽略权值为0的结点
                if(ht[j].parent==NULL){
                    if(ht[j].w<min1){
                        pos2=pos1;
                        min2=min1;
                        pos1=j;
                        min1=ht[j].w;
                    }//保证min1＜min2
                    else{
                        if(ht[j].w<min2){ //min1 <= ht[j].w < min2
                            pos2=j;
                            min2=ht[j].w;
                        }
                    }
                }
			}
		}//找到两个权值最小的节点
		ht[i].lchild=&ht[pos1];//为新节点赋值
		ht[i].rchild=&ht[pos2];
		ht[i].w=min1+min2;
		ht[pos1].parent=ht[pos2].parent=&ht[i];
		i++;
	}
	return M-numZero-1;//返回根的下标
}

//分析文件
unsigned char *parseFile(const char filename[],long *w,long *fsize){
	FILE *fp=fopen(filename,"rb");
	if(fp==NULL){//健壮性检查
        printf("can't open the file\n");
        exit(0);
    }
    fseek(fp,0,SEEK_END);//定位到文件末尾
	*fsize=ftell(fp);    //文件长度
	rewind(fp);          //定位到文件头部
	unsigned char *dataArray;
	dataArray=(unsigned char *)malloc(sizeof(unsigned char)*(1+*fsize));//用于储存文件的内容
	if(!dataArray){//健壮性检查
		printf("the file is too big\n");
		exit(0);
	}
	fread(dataArray,sizeof(unsigned char),*fsize,fp);//读取待压缩文件
	fclose(fp);
    dataArray[*fsize]='\0';
	for(int i=0;i<N;i++)
		w[i]=0;//初始化权值

	for(int i=0;i<*fsize;i++)
		w[dataArray[i]]++;//统计字符出现的次数，出现了就+1

	return dataArray;
}

//生成编码
void getCode(HTNode ht[],int c,unsigned *code1, int *clen1){
	int len=0;                  //编码长度
	unsigned code=0;            //初始编码
	int size=sizeof(code);      //1
	unsigned mask=1<<(size*8-1);//1000 0000
//找到此点回到根节点的路径
	HTNode *parent=ht[c].parent;
	while(parent){
		code=code>>1;
		if(parent->lchild->id!=c)//判断是双亲的左孩子还是右孩子
            code|=mask;//如果是右孩子，那么最高位设置为1，否则就是0
		len++;
		c=parent->id;//继续往上寻找
		parent=ht[c].parent;
	}
	code=code>>(size*8-len);//将编码移到末尾
	*code1=code; //返回值
	*clen1=len;  //返回值
	free(parent);

}

//生成编码表
void genHCodes(HCode hc[], HTNode ht[]){
	for(int i=0;i<N;++i)
		if(ht[i].w>0)
			getCode(ht,i,&(hc[i].code),&(hc[i].len));
}

//压缩
void encode(unsigned char *org, long ori_len, unsigned char *newc, long *nlen, HCode hc[]){
	int sizec=sizeof(unsigned int);//要确保字符编码的最大长度要小于sizec*8-8
	long i=0; //org的下标
	long j=0; //newc的下标
	newc[j]=0;
	unsigned code;
	int len;
	int usedbits=0;     //newc[j]中被占用的bits数
	while(i<ori_len){   //对原始数据逐个字符处理
		int idx=org[i];
		code=hc[idx].code;
		len=hc[idx].len;//得到编码及其长度
		while(len+usedbits>=8){//当前剩余位数不够时，先填满当前位数，然后再得到下一位编码
			unsigned code1=code>>len+usedbits-8;
			newc[j]=newc[j]|code1;   //填满前一个编码字符
			len=len+usedbits-8;      //code现在有效长度
			usedbits=0;
			newc[++j]=0;
		}
		code=code&((1<<len)-1);     //将code的前面各位清0
		code=code<<8-len-usedbits;  //向前移动若干位
		newc[j]=newc[j]|code;       //拼接
		usedbits=len+usedbits;
		i++;
	}
	*nlen=j+1;
}

//压缩并保存
void zip(char fout[],HTNode ht[],int root,HCode hc[],unsigned char *content,long fsize){
	unsigned char *zipContent; //压缩后的内容
	long zipsize;               //压缩后文件大小
	zipContent=(unsigned char *)malloc(sizeof(unsigned char)*(fsize+10000));//压缩后的文件可能更大，考虑将fsize扩大一点
	if(!zipContent){
		printf("fail to read\n");
		exit(0);
	}
	encode(content,fsize,zipContent,&zipsize,hc);//压缩

	FILE *fp=fopen(fout,"wb");
	if(fp == NULL){
        printf("fail to zip\n");
        exit(0);
    }
    long ht_size=sizeof(HTNode)*M;      //哈夫曼编码表的大小
    fwrite(&ht_size,sizeof(ht_size),1,fp);//保存哈夫曼树的大小
	fwrite(&zipsize,sizeof(zipsize),1,fp);//保存编码内容的大小
	fwrite(&fsize,sizeof(fsize),1,fp);    //保存原始内容的大小
	fwrite(&root,sizeof(root),1,fp);      //保存哈夫曼树根节点的下标
    fwrite(ht,sizeof(HTNode),M,fp);       //保存哈夫曼树 ，解码要用到
	fwrite(&ht,sizeof(HTNode *),1,fp);	//##存储当前哈夫曼树结构体数组的地址##
    fwrite(zipContent,sizeof(unsigned char),zipsize,fp);//保存编码后的内容
	fclose(fp);

	free(zipContent);//释放文件内容
	printf("success\n");
}

//解压
void unzip(char zfile[],char ofile[]){
	FILE *fp=fopen(zfile,"rb");
	if(fp==NULL){
        printf("can't read\n");
        exit(0);
    }
    long ht_size1,zipsize1,fsize1;
    int root;
    fread(&ht_size1,sizeof(ht_size1),1,fp);
    fread(&zipsize1,sizeof(zipsize1),1,fp);
    fread(&fsize1,sizeof(fsize1),1,fp);
    fread(&root,sizeof(root),1,fp);
	unsigned char *zcontent=(unsigned char *)malloc(zipsize1);
	unsigned char *ocontent=(unsigned char *)malloc(fsize1);
	HTNode ht1[M],*ht2;//##ht1储存哈夫曼树结构体数组现在的地址，h2储存哈夫曼树结构体数组当时的地址##
	fread(ht1,ht_size1,1,fp);//???????????为什么定义时用ht2[M]就不行？？？？？？？？？？？？
	fread(&ht2,sizeof(HTNode *),1,fp);//##读出文件中哈夫曼树结构体数组当时的首地址##
//	long ht=ht1-ht2;//##ht是地址偏移量##
	fread(zcontent,zipsize1,1,fp);
	fclose(fp);//以上均为读入数据
	
	fp=fopen(ofile,"wb");
	if(fp==NULL){
        printf("can't unzip\n");
        exit(0);
    }

	int idx=root;
	int j,k=0,i=0;
	while(i<fsize1){
		j=128; //10000000
		while(j>0){
			if((zcontent[k]&j)>0){ //向右走
				if(ht1[idx].rchild==NULL){//##问题出在lchild，rchild等保存的都是当时的地址，所以需要把非0的lchild、rchild的加上偏移量##
					ocontent[i++]=ht1[idx].id;
					idx=root;//解码了下一个字符的第一个bit
					fprintf(fp,"%c",ocontent[i-1]);
					if(i>=fsize1)
						break;
					j=j<<1;//回退
				}
				else
					idx=ht1[idx].rchild-ht2;
			}
			else{//向左走
				if (ht1[idx].lchild==NULL){
					ocontent[i++]=ht1[idx].id;
					idx=root;//解码了下一个字符的第一个bit
					fprintf(fp,"%c",ocontent[i-1]);
					if(i>=fsize1)
						break;
					j=j<<1;
				}
				else
					idx=ht1[idx].lchild-ht2;
			}
			j=j>>1;//求出zcontent[k]的每一位
		}
		if(i>=fsize1)//解码结束
            break;
		k++;//准备读取下一个字符
	}
	fclose(fp);
	free(ocontent);
	free(zcontent);
	printf("unzip success\n");
}

//判断两个文件是否相同
int check(char file1[], char file2[]) {
	FILE *fp1=fopen(file1,"r");
	FILE *fp2=fopen(file2,"r");
	unsigned fsize1,fsize2;
	fseek(fp1, 0, SEEK_END);	fseek(fp2, 0, SEEK_END);
	fsize1 = ftell(fp1);		fsize2 = ftell(fp2);
	rewind(fp1);				rewind(fp2);
	if(fsize1!=fsize2) return 0;
	char c1,c2;
	for(unsigned i=0;i<fsize1;++i){
		fread(&c1, 1, 1, fp1);		fread(&c2, 1, 1, fp2);
		if (c1!=c2){
            printf("at fsize = %d, c1 is %d, c2 is %d\n", i, c1, c2);
            return 0;
		}
	}
	fclose(fp1);
	fclose(fp2);
	return 1;
}

int main(){
	HTNode ht[M];   //结构体数组，表示哈夫曼树
	HCode hc[N];    //结构体数组，表示哈夫曼编码表

// 读取文件，分析文件字符出现规律，构建哈夫曼树，生成哈夫曼编码表

	// char infile[]="D:\\Desktop\\C\\data structure\\lab6\\wtf.mp4";
	// char zfile[]="D:\\Desktop\\C\\data structure\\lab6\\wtf.mp4";
	// char ofile[]="D:\\Desktop\\C\\data structure\\lab6\\wtf.mp4";


	// char infile[]="D:\\Desktop\\C\\data structure\\lab6\\AAtF.pdf";
	// char zfile[]="D:\\Desktop\\C\\data structure\\lab6\\AAtF_zip.pdf";
	// char ofile[]="D:\\Desktop\\C\\data structure\\lab6\\AAtF_unzip.pdf";


	// char infile[]="D:\\Desktop\\C\\data structure\\lab6\\op.png";
	// char zfile[]="D:\\Desktop\\C\\data structure\\lab6\\op_zip.png";
	// char ofile[]="D:\\Desktop\\C\\data structure\\lab6\\op_unzip.png";

	 char infile[]="D:\\Desktop\\C\\data structure\\lab6\\KIY.txt";
	 char zfile[]="D:\\Desktop\\C\\data structure\\lab6\\KIY_zip.txt";
	 char ofile[]="D:\\Desktop\\C\\data structure\\lab6\\KIY_unzip.txt";

	//char infile[]="D:\\Desktop\\C\\data structure\\lab6\\Htree.zip";
	//char zfile[]="D:\\Desktop\\C\\data structure\\lab6\\Htree_zip.zip";
	//char ofile[]="D:\\Desktop\\C\\data structure\\lab6\\Htree_unzip.zip";

	// long wDist[256]; //保存字符的分布（字符在文件中出现的次数）
	// long fsize;      //文件长度
	// unsigned char *content=parseFile(infile,wDist,&fsize);
	// int root=createHTree(ht,wDist); //root是哈夫曼树ht的根结点的id

	// genHCodes(hc,ht);//生成完整的编码表,用于编码文件

	// zip(zfile,ht,root,hc,content,fsize);
	unzip(zfile,ofile);
	// free(content);

	if(check(infile,ofile))
        printf("%s is equal to %s",infile,ofile);
    else printf("%s is not equal to %s",infile,ofile);

	return 0;
}

