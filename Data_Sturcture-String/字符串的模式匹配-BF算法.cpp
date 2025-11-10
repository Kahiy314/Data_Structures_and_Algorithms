#include <iostream>
#include <stdlib.h>
using namespace std;

#define OK 1
#define ERROR 0
#define OVERLOAD -2
#define MAXLEN 255

typedef int Status;
//教材的定义，课件中的定义更紧凑一点 typedef unsigned char SString[MAXLEN+1];
//教材中数组下标为0的分量闲置不用，课件中下标为0的变量用来存储字符串的长度
typedef struct{
	char ch[MAXLEN + 1];
	int length;
}SString;

//6个最小操作单元
Status StrAssign(SString &T, char *chars);
/*Status StrCopy(SString& T, SString S);
Status StrCompare(SString S, SString T);
Status StrLength(SString S);
Status Concat(SString &T, SString S1, SString S2);
Status SubString(SString &Sub, SString S, int pos, int len);*/
int Index_BF(SString S, SString T, int pos);

Status main(){
	SString S, T;
	char Schars [MAXLEN], Tchars[10];
	int pos = 0, result = 0;
	cout << "请输入主串(不超过MAXLEN)：" << endl;
	cin >> Schars;
	cout << "请输入模式串(10字以内)：" << endl;
	cin >> Tchars;
	cout << "请输入起始位：" << endl;
	cin >> pos;
	StrAssign(S, Schars);
	StrAssign(T, Tchars);

	result = Index_BF(S, T, pos);

	if (result == 0) { cout << "匹配失败：未找到子串, 请检查输入是否合法" << endl; }
	else{ cout << "匹配成功：子串起始位置为" << result << endl; }

	return OK;
}

Status StrAssign(SString& T, char *chars) {
	int i = 1;
	int len = 0;
	//检查并设置目标串T的长度
	while (chars[len] != '\0') len++;
	if (len > MAXLEN) len = MAXLEN;// 边界处理
	T.length = len;
	//从下标一开始复制字符序列
	for (i; i <= len; i++) T.ch[i] = chars[i - 1];

	return OK;
}

int Index_BF(SString S, SString T, int pos) {
	//返回模式T在主串S中第pos个字符开始第一次出现的位置。若不存在，则返回值为0
	if (pos < 1 || pos > S.length || T.length > S.length - pos + 1) //边界情况检查
		return ERROR;
	int i = pos, j = 1;
	while (i <= S.length && j <= T.length) { //两个串均未比较到串尾
		if (S.ch[i] == T.ch[j]) { i++; j++; } //若当前字符相同，则继续比较后继字符
		else { i = i - j + 2; j = 1; } //索引后退重新开始匹配
	}
	if (j > T.length) { return i - T.length; } //匹配成功
	else return 0; //匹配失败
}
/*
Status StrCopy(SString& T, SString S) {

}

Status StrCompare(SString S, SString T) {

}

Status StrLength(SString S) {

}

Status Concat(SString& T, SString S1, SString S2) {
	int uncut = 0;
	if (S1.length + S2.length <= MAXLEN) { //No Cut-off
		for (int i = 1; i <= S1.length; i++) { T.ch[i] = S1.ch[i]; } //将S1.ch赋值给T.ch
		for (int i = S1.length + 1, j = 1; j <= S2.length; i++, j++) { T.ch[i] = S2.ch[j]; } //接着尾巴将S2.ch赋值给T.ch
		T.length = S1.length + S2.length;
		uncut = 1;//TRUE
	}
	else if(S1.length < MAXLEN){ //Cut-off
		for (int i = 1; i <= S1.length; i++) { T.ch[i] = S1.ch[i]; } //将S1.ch赋值给T.ch
		for (int i = S1.length + 1, j = 1; i <= MAXLEN; i++, j++) { T.ch[i] = S2.ch[j]; } //接着尾巴将S2.ch赋值给T.ch，然后S2超出的部分被Cut
		T.length = MAXLEN;
		uncut = 0; //FALSE
	}
	else { //S1.length = MAXLEN Cut-off
		for (int i = 1; i <= MAXLEN; i++) { T.ch[i] = S1.ch[i]; }
		T.length = MAXLEN;
		uncut = 0; //FALSE
	}//默认了以SString类型定义的数组的最大长度都不会超过MAXLEN，所以没有再进行S1.length > MAXLEN的讨论
	return uncut;
}

Status SubString(SString& Sub, SString S, int pos, int len) { //Get the string [pos,pos+len-1]
	if (pos < 1 || pos > S.length || len < 0 || len > S.length - pos + 1) //边界情况检查
		return ERROR;
	for (int i = 1, j = pos; j <= pos + len - 1 ; i++, j++) { Sub.ch[i] = S.ch[j]; } //复制子串
	Sub.length = len; //设置子串长度
	return OK;
}
*/