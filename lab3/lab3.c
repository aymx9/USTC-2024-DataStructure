#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define n 1000
//将n 个皇后放置在n × n 的棋盘上，并且使皇后彼此之间不能相互攻击，用随机搜索算法找到解
//本程序中int *s即为记录皇后排列的

int solution[n],best[n];//存储当前解与最佳解

//判断解是否正确，并输出
int NqueenTest(int* s, int length)		//传入 N皇后的数组 以及 N的大小
{
	int size_set = 10;
	if (length <= 4) {//太小直接报错
		printf("棋盘太小！\n");
		return -4;
	}
	if (length <= size_set) {//对于小棋盘可二维打印
		for (int i = 0; i < length; i++) {
			for (int j = 0; j < length; j++) {
				if (j == s[i]) {
					printf("* ");
				}
				else {
					printf("0 ");
				}
			}
			printf("\n");
		}
	}
	else {//大棋盘则输出皇后数组
		for (int i = 0; i < length; i++) {
			printf("%d\n", s[i]);
		}
	}
	for (int i = 0; i < length; i++) {//错误状况2：摆出棋盘了
		if (s[i] < 0 || s[i] >= length) {
			printf("queen outside the board\n");
			printf("皇后摆出棋盘了\n");
			return -3;
		}
		for (int j = i + 1; j < length; j++) {//错误状况3：皇后间冲突
			if (s[i] == s[j]) {
				printf("straight line conflict\n");
				printf("直线冲突\n");
				return -2;
			}
			if (abs(s[i] - s[j]) == abs(i - j)) {//若两皇后间直线的斜率为正负1，说明有斜线冲突
				printf("slash conflict\n");
				printf("斜线冲突\n");
				return -1;
			}
		}
	}
	printf("n-queens solution correct\n");//没错，那么就正确了
	printf("N皇后的解正确\n");
	return 1;
}

//随机生成N皇后棋盘
int *getRandBoard(int *s){
	int i,temp;//i是行，遍历整个1~n；temp是列，由随机数生成，不遍历
	int count[n];//记录每一列是否有皇后
	srand((unsigned)time(NULL));
	for(i=0;i<n;i++)//初始每一列都没有皇后
		count[i]=0;
	for(i=0;i<n;i++){
		temp=rand()%n;
		if(count[temp]!=1){//如果第temp列没有皇后，那就让第i行第temp列放置一个皇后
			s[i]=temp;
			count[temp]++;
		}
		else//如果第temp列有皇后，让i--重新循环来重新生成随机数
			i--;
	}
/*	i=0;
	while(i<n){
		printf("%d	",s[i++]);
	}*/
	return s;
}

//计算棋盘上皇后的冲突数（仅需考虑对角）
int MinTarget(int *s){
	int i,j,total=0;
	int count1[2*n-1],count2[2*n-1];//两个方向的每条对角线上的皇后数量的数组，每个方向共2*n-1条
//count1:'/'
//count2:'\'
	for(i=0;i<2*n-1;i++){//初始化
		count1[i]=0;
		count2[i]=0;
	}
	for(i=0;i<n;i++){//如何判断某个皇后归属于哪个对角线？
		count1[i+s[i]]++;
		count2[i-s[i]+n-1]++;
	}
	for(i=0;i<2*n-1;i++){//计算总冲突数量
		if(count1[i]!=0)
			total+=(count1[i]*(count1[i]-1));//每一个皇后每冲突一次都要算一次，后面total需/2
		if(count2[i]!=0)
			total+=(count2[i]*(count2[i]-1));
	}
//	printf("total:%d\n",total/2);
	return total/2;
}

//执行操作，返回最好结果，不改变原皇后数组
int *operateBoard(int *s){
	int i,j,k,l,a,b;
	int temp[n];
	for(i=0;i<n;i++)//目前的暂定为best
		best[i]=s[i];
	for(i=0;i<n;i++){//交换第i和第j行，结果保存在新的temp数组里
		for(j=i+1;j<n;j++){
			for(k=0;k<n;k++)
				temp[k]=s[k];
			temp[i]=s[j];
			temp[j]=s[i];
			if(MinTarget(best)>MinTarget(temp)){//如果temp冲突更少，best被替换为temp
				for(l=0;l<n;l++){
					best[l]=temp[l];
				}
				return best;
			}
		}
	}
//	return best;
}

//遍历打印棋盘
void BoardTraverse(int *s){
	int i,j;
	for(i=0;i<n;i++){
		for(j=0;j<n;j++){
			if(s[i]==j){
				printf("1   ");
			}
			else
				printf("0   ");
		}
		printf("\n\n");
	}
}

//
int main(){
	int i;
	int *board,*nextboard;
	int originTarget,count=0;
	board=getRandBoard(solution);
	while(MinTarget(board)!=0){
		nextboard=operateBoard(board);
		count=0;//计数器，用于计算nextboard(更好的版本)是不是board
		for(i=0;i<n;i++){
			if(board[i]!=nextboard[i])
				count++;
		}
		if(count==0){//如果nextboard仍为board
				board=getRandBoard(solution);//生成新的棋盘
			}
		else{//如果nextboard不是board
			for(i=0;i<n;i++)//nextboard成为新的board，继续循环
				board[i]=nextboard[i];
			printf("MinTarget:%d\n",MinTarget(nextboard));
		}
	}
	NqueenTest(board,n);
	return 0;
}

//输出：mintarget：x逐渐减小到0，随后输出solution；