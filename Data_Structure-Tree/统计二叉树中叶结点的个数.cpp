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
int CountLeaves(BiTree T);

int main() {
    BiTNode* T;

	cout << "请输入二叉树的先序序列（用#表示空节点）: ";
	PreOrderIniBiTree(T); //先序遍历初始化二叉树T

	int leafCount = CountLeaves(T);
	cout << "二叉树的叶子结点个数为: " << leafCount << endl;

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

int CountLeaves(BiTree T) {
    if (T == NULL) {
        return 0; // 空树没有叶子结点
    }
    if (T->lchild == NULL && T->rchild == NULL) {
        return 1; // 找到叶子结点
    }
    return CountLeaves(T->lchild) + CountLeaves(T->rchild); // 递归统计左右子树
}