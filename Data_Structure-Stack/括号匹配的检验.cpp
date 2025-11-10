#include <iostream>
#include <stdlib.h>
using namespace std;

#define OK      1
#define ERROR   0
#define OVERFLOW -2
#define MAXSIZE 100

typedef int Status;

typedef struct {
	char* base; //栈底指针
	char* top; //栈顶指针
	int stacksize; //栈容量
}SqStack;


Status InitStack(SqStack& S);
Status Push(SqStack& S, char e);
Status Pop(SqStack& S, char& e);
Status DestroyStack(SqStack& S);
bool StackEmpty(SqStack& S);
bool IsLeftBracket(char ch);
bool IsRightBracket(char ch);
bool MatchBrackets(char left, char right);
Status BracketMatch(SqStack& S, const char* str);

Status main() {

		SqStack S;
		InitStack(S); // 初始化顺序栈

		char expression[100];
		cout << "请输入包含括号的表达式: ";
		cin.getline(expression, 100);  // 读取整行输入

		Status result = BracketMatch(S, expression);

		if (result == OK) {
			cout << "括号匹配成功！" << endl;
		}
		else {
			cout << "括号匹配失败！" << endl;
		}

		DestroyStack(S); // 销毁栈

	return OK;
}

Status InitStack(SqStack& S) { //构造一个空栈S
	S.base = new char[MAXSIZE];
	if (!S.base) exit(OVERFLOW);
	S.top = S.base;
	S.stacksize = MAXSIZE;
	return OK;
}

Status Push(SqStack& S, char e) { //插入元素e为新的栈顶元素
	if (S.top - S.base == S.stacksize) return ERROR;
	*S.top++ = e;
	return OK;
}

Status Pop(SqStack& S, char& e) { //删除S的栈顶元素，用e返回其值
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

bool StackEmpty(SqStack& S) {
	return S.top == S.base;
}

bool IsLeftBracket(char ch) {
	return ch == '(' || ch == '[' || ch == '{';
}

bool IsRightBracket(char ch) {
	return ch == ')' || ch == ']' || ch == '}';
}

bool MatchBrackets(char left, char right) {
	switch (left) {
	case '(': return right == ')';
	case '[': return right == ']';
	case '{': return right == '}';
	default: return false;
	}
}

Status BracketMatch(SqStack& S, const char* str) {
	int i = 0;
	char currentChar;
	char topChar;

	while (str[i] != '\0') {
		currentChar = str[i];

		if (IsLeftBracket(currentChar)) {
			// 左括号入栈[3,6](@ref)
			if (Push(S, currentChar) == ERROR) {
				cout << "栈满，无法继续处理！" << endl;
				return ERROR;
			}
		}
		else if (IsRightBracket(currentChar)) {
			// 右括号需要与栈顶元素匹配[6,7](@ref)
			if (StackEmpty(S)) {
				cout << "错误：右括号 '" << currentChar << "' 缺少对应的左括号" << endl;
				return ERROR;
			}

			// 获取栈顶元素但不弹出
			char topChar = *(S.top - 1);

			if (MatchBrackets(topChar, currentChar)) {
				// 匹配成功，弹出左括号[2,7](@ref)
				Pop(S, topChar);
			}
			else {
				cout << "错误：括号不匹配！'" << topChar << "' 与 '" << currentChar << "' 不配对" << endl;
				return ERROR;
			}
		}
		i++;
	}

	// 检查栈中是否还有未匹配的左括号[6](@ref)
	if (!StackEmpty(S)) {
		cout << "错误：左括号多余" << endl;
		return ERROR;
	}

	return OK;
}