#include <iostream>
using namespace std;

#define OK 1
#define ERROR 0
#define OVERLOAD -2
typedef int Status;

typedef struct BiTNode {
	char ch;
	BiTNode* lchild, * rchild;
}BiTNode, * BiTree;

Status PreOrderIniBiTree(BiTree& T);
Status SwapSubtrees(BiTree T);

int main() {
	BiTNode* T;

	cout << "请输入二叉树的先序序列（用#表示空节点）: ";
	PreOrderIniBiTree(T); //先序遍历初始化二叉树T

	SwapSubtrees(T); //交换每个结点的左右子树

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

Status SwapSubtrees(BiTree T) {
	if (T == NULL) {
		return OK;
	}
	// 先交换当前结点的左右孩子
	BiTNode* temp = T->lchild;
	T->lchild = T->rchild;
	T->rchild = temp;
	// 再递归交换左右子树
	SwapSubtrees(T->lchild);
	SwapSubtrees(T->rchild);
	return OK;
}