#include <iostream>
using namespace std;

#define OK 1
#define ERROR 0
#define OVERLOAD -2
#define MAXLENGTH 100 //用于动态分配resArray所占内存大小
typedef int Status;

typedef struct BiTNode {
	char ch;
	BiTNode* lchild, * rchild;
}BiTNode, * BiTree;

Status PreOrderIniBiTree(BiTree& T);
Status PreOrderPrint(BiTree& root);
Status InOrderPrint(BiTree& root);
Status PostOrderPrint(BiTree& root);
Status PreOrderTraversal(BiTree& root, char* resArray, int& resSize);
Status InOrderTraversal(BiTree& root, char* resArray, int& resSize);
Status PostOrderTraversal(BiTree& root, char* resArray, int& resSize);

int main() {
	BiTree T;
	PreOrderIniBiTree(T); //先序遍历初始化二叉树T

	PreOrderPrint(T); //先序遍历并输出遍历所得序列
	InOrderPrint(T); //中序遍历并输出遍历所得序列
	PostOrderPrint(T); //后序遍历并输出遍历所得序列

	return 0;
}

Status PreOrderIniBiTree(BiTree& T) { //先序遍历初始化二叉树
	char chars;

	cin >> chars;

	if (chars == '#') T = NULL; //字符序列用“#”占位来代表空结点
	else { //根 左 右 （D L R）
		T = new BiTNode; T->ch = chars;
		PreOrderIniBiTree(T->lchild);
		PreOrderIniBiTree(T->rchild);
	}
	return OK;
}

Status PreOrderPrint(BiTree& root) {
	char* resArray = new char[MAXLENGTH]; //动态分配结果数组内存
	int resSize = 0; //结果数组大小

	PreOrderTraversal(root, resArray, resSize); //开始先序遍历

	cout << "先序：";
	for (int i = 0; i < resSize; i++) { cout << resArray[i]; } //依次输出先序序列
	cout << endl;

	delete[] resArray; //释放内存！
	return OK;
}
Status PreOrderTraversal(BiTree& root, char* resArray, int& resSize) { //先序遍历，用递归实现
	if (!root) return OK; //叶子节点的“归”
	//根 左 右 （D L R）
	resArray[resSize++] = root->ch;
	PreOrderTraversal(root->lchild, resArray, resSize);
	PreOrderTraversal(root->rchild, resArray, resSize);
	return OK; //内部节点的“归”
}

Status InOrderPrint(BiTree& root) {
	char* resArray = new char[MAXLENGTH]; //动态分配结果数组内存
	int resSize = 0; //结果数组大小

	InOrderTraversal(root, resArray, resSize); //开始中序遍历

	cout << "中序：";
	for (int i = 0; i < resSize; i++) { cout << resArray[i]; } //依次输出中序序列
	cout << endl;

	delete[] resArray; //释放内存！
	return OK;
}
Status InOrderTraversal(BiTree& root, char* resArray, int& resSize) { //中序遍历，用递归实现
	if (!root) return OK; //叶子节点的“归”
	//左 根 右 （L D R）
	InOrderTraversal(root->lchild, resArray, resSize);
	resArray[resSize++] = root->ch;
	InOrderTraversal(root->rchild, resArray, resSize);
	return OK; //内部节点的“归”
}

Status PostOrderPrint(BiTree& root) {
	char* resArray = new char[MAXLENGTH]; //动态分配结果数组内存
	int resSize = 0; //结果数组大小

	PostOrderTraversal(root, resArray, resSize); //开始后序遍历

	cout << "后序：";
	for (int i = 0; i < resSize; i++) { cout << resArray[i]; } //依次输出后序序列
	cout << endl;

	delete[] resArray; //释放内存！
	return OK;
}
Status PostOrderTraversal(BiTree& root, char* resArray, int& resSize) { //后序遍历，用递归实现
	if (!root) return OK; //叶子节点的“归”
	//左 右 根 （L R D）
	PostOrderTraversal(root->lchild, resArray, resSize);
	PostOrderTraversal(root->rchild, resArray, resSize);
	resArray[resSize++] = root->ch;
	return OK; //内部节点的“归”
}
