#include <iostream>
using namespace std;

#define OK 1
#define ERROR 0
#define OVERLOAD -2
typedef int Status;

typedef char ElemType;
typedef struct ThreadNode {
	ElemType data;                   // 数据域
	struct ThreadNode* lchild, * rchild; // 左右孩子指针
	int ltag, rtag;                  // 左右线索标志
} ThreadNode, * ThreadTree;

Status IniThreadTree(ThreadTree& T);
Status visit(ThreadNode* p);


int main() {
	ThreadNode* T;

	cout << "请输入二叉树的先序序列（用#表示空节点）: ";
	IniThreadTree(T); //先序遍历初始化二叉树T

}

// 找到以p为根的子树中，最后一个被中序遍历的节点（即最右下节点）
ThreadNode* LastNode(ThreadNode* p) {
	while (p != NULL && p->rtag == 0) { // 循环遍历至最右下节点
		p = p->rchild;
	}
	return p;
}

// 在中序线索二叉树中查找节点p的中序前驱
ThreadNode* InOrderPredecessor(ThreadNode* p) {
	if (p == NULL) return NULL;

	// 如果左线索标志为1，lchild直接指向前驱
	if (p->ltag == 1) {
		return p->lchild;
	}
	// 如果左线索标志为0，则前驱是左子树中最右下角的节点
	else {
		return LastNode(p->lchild);
	}
}

// 找到以p为根的子树中，第一个被中序遍历的节点（即最左下节点）
ThreadNode* FirstNode(ThreadNode* p) {
	while (p != NULL && p->ltag == 0) { // 循环遍历至最左下节点
		p = p->lchild;
	}
	return p;
}

// 在中序线索二叉树中查找节点p的中序后继
ThreadNode* InOrderSuccessor(ThreadNode* p) {
	if (p == NULL) return NULL;

	// 如果右线索标志为1，rchild直接指向后继
	if (p->rtag == 1) {
		return p->rchild;
	}
	// 如果右线索标志为0，则后继是右子树中最左下角的节点
	else {
		return FirstNode(p->rchild);
	}
}

// 从根节点T开始进行非递归的中序遍历
void InOrderTraversal(ThreadTree T) {
	if (T == NULL) return;
	for (ThreadNode* p = FirstNode(T); p != NULL; p = InOrderSuccessor(p)) {
		visit(p); // 访问节点p，打印p->data
	}
}

Status IniThreadTree(ThreadTree& T) { //先序遍历初始化二叉树
	char chars;

	cin >> chars;

	if (chars == '#') T = NULL; //字符序列用“#”占位来代表空结点
	else { //左 根 右 （L D R）
		IniThreadTree(T->lchild);
		T = new ThreadNode; T->data = chars;
		IniThreadTree(T->rchild);
	}
	return OK;
}

Status visit(ThreadNode* p) {
	if (p != NULL) {
		cout << p->data << " ";
		return OK;
	}
	return ERROR;
}