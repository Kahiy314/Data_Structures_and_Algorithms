#include <iostream>
#include <stdlib.h>
using namespace std;

#define OK      1
#define ERROR   0
#define OVERFLOW -2
#define MAXSIZE 100

typedef int Status;

typedef struct {
	int* base; //栈底指针
	int* top; //栈顶指针
	int stacksize; //栈容量
}SqStack;

Status InitStack(SqStack& S);
Status Push(SqStack& S, int e);
Status Pop(SqStack& S, int& e);
Status DestroyStack(SqStack& S);
Status DecimalToOctal(SqStack& S, int N_Decimal);

//Status main() {
//	int N_Decimal = 0;
//	int result = 0;
//
//	cout << "请输入一个十进制非负整数: " << endl;
//
//	cin >> N_Decimal;
//
//	if (N_Decimal < 0) {
//		cout << "输入错误: 请输入非负整数" << endl;
//		return ERROR;
//	}
//
//	SqStack S;
//	InitStack(S); //初始化顺序栈
//
//	DecimalToOctal(S, N_Decimal); //进制转换并输出结果
//
//	DestroyStack(S); //销毁栈S
//
//	return OK;
//}

Status InitStack(SqStack& S) { //构造一个空栈S
	S.base = new int[MAXSIZE];
	if (!S.base) exit(OVERFLOW);
	S.top = S.base;
	S.stacksize = MAXSIZE;
	return OK;
}

Status Push(SqStack& S, int e) { //插入元素e为新的栈顶元素
	if (S.top - S.base == S.stacksize) return ERROR;
	*S.top++ = e;
	return OK;
}

Status Pop(SqStack& S, int& e) { //删除S的栈顶元素，用e返回其值
	if (S.top == S.base) return ERROR;
	e = *--S.top;
	return OK;
}

Status DestroyStack(SqStack& S) { //销毁已存在的栈
	if (S.base) {
		delete[] S.base;  // 释放动态数组
		S.base = NULL;    // 避免野指针
		S.top = NULL;     // 避免野指针
		S.stacksize = 0;
	}

	return OK;
}

Status DecimalToOctal(SqStack& S, int N_Decimal) { //进制转换并输出结果
	int N_mod8 = 0;
	int e = 0;

	if (N_Decimal == 0) { //处理边界情况
		cout << "十进制数 " << N_Decimal << " 转换为八进制是: " << N_Decimal << endl;
		exit(OK);
	}

	cout << "十进制数 " << N_Decimal << " 转换为八进制是: ";

	while (N_Decimal > 0) { //计算每位八进制数并利用栈先进后出的特性存储每位数据
		N_mod8 = N_Decimal % 8;
		Push(S, N_mod8);
		N_Decimal = N_Decimal / 8;
	}
	while (S.top != S.base) { //出栈并输出结果
		Pop(S, e);
		cout << e;
	}

	cout << endl;
}