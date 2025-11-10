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
Status RDL_OrderTraversal(BiTree& root, int depth);
Status PrintTreeStructure(BiTree& root);

int main() {
	BiTree T;

	cout << "请输入二叉树的先序序列（用#表示空节点）: ";
	PreOrderIniBiTree(T); //先序遍历初始化二叉树T

	PrintTreeStructure(T); //打印二叉树结构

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


Status RDL_OrderTraversal(BiTree& root, int depth) {
	if(!root) return OK; //叶子节点的“归”

	//右 根 左 （R D L），“右”遍历右子树，“根”打印当前节点，“左”遍历左子树
	RDL_OrderTraversal(root->rchild, depth+1);

	for (int i = 0; i < depth; i++) cout << "	"; //每增加一层深度，打印一个tab
	cout << root->ch << endl;

	RDL_OrderTraversal(root->lchild, depth+1);

	return OK; //内部节点的“归”
}

Status PrintTreeStructure(BiTree& root) {

	cout << endl << "=== 二叉树结构（凹入表形式） ===" << endl;

	if (!root) {
		cout << "空二叉树" << endl;
		return OK;
	}

	//从深度0开始遍历
	RDL_OrderTraversal(root, 0);

	return OK; 
}