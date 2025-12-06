#include <iostream>
#include <queue>
#include <stack>
using namespace std;

#define OK 1
#define ERROR 0
#define OVERFLOW -2
//-----图的邻接表存储表示-----
#define MVNum 100								//最大顶点数
typedef char VertexType;						//假设顶点的数据类型为字符型
typedef int Status;

typedef struct ArcNode {						//边结点
	int adjvex;									//该边所指向的顶点的位置
	struct ArcNode* nextarc;					//指向下一条边的指针
	//OtherInfo info;							  //和边相关的信息
}ArcNode;
typedef struct Vnode {							//顶点信息
	ArcNode* firstarc;							//指向第一条依附该顶点的边的指针
}Vnode, AdjList[MVNum];							//AdjList表示邻接表类型
typedef struct {								//邻接表
	AdjList vertices;							
	int vexnum, arcnum;							//图的当前顶点数和边数
}ALGraph;

Status CreateUDG(ALGraph& G);
void DFS(ALGraph G, int v, bool visited[], vector<pair<int, int>>& treeEdges);
void DFSNonRecursive(ALGraph& G, int startV, vector<pair<int, int>>& treeEdges);
void DisplayTreeEdges(const vector<pair<int, int>>& edges, const string& traversalType);
void BFS(ALGraph& G, int startV, vector<pair<int, int>>& treeEdges);

int main() {
	ALGraph G;
	int startVertex;

	CreateUDG(G);

	cout << "请输入起始顶点编号：";
	cin >> startVertex;
	startVertex--;								//转换为0-based索引

	bool visited[MVNum] = { false };			//初始化visited数组，使每个元素都为false
	vector<pair<int, int>> treeEdges1;			//定义生成树
	cout << "DFS递归遍历序列：";
	DFS(G, startVertex, visited, treeEdges1);	//DFS递归遍历，维护生成树，输出结点访问序列
	cout << endl;
	DisplayTreeEdges(treeEdges1, "DFS递归");	//按序输出生成树的边集

	vector<pair<int, int>> treeEdges2;			//定义生成树
	DFSNonRecursive(G, startVertex, treeEdges2);//利用栈进行非递归遍历，维护生成树，输出结点访问序列
	DisplayTreeEdges(treeEdges2, "DFS非递归");	//按序输出生成树的边集

	vector<pair<int, int>> treeEdges3;			//定义生成树
	BFS(G, startVertex, treeEdges3);			//利用队列进行BFS遍历，维护生成树，输出结点访问序列
	DisplayTreeEdges(treeEdges3, "BFS");		//按序输出生成树的边集

	return 0;
}

Status CreateUDG(ALGraph& G) {
	int i = 0, j = 0, k = 0;
	cin >> G.vexnum >> G.arcnum;				//输入总顶点数，总边数
	for (i = 0; i < G.vexnum; ++i) {			//输入各点，构造表头结点表
		G.vertices[i].firstarc = nullptr;		//初始化表头结点的指针域为NULL
	}
	for (k = 0; k < G.arcnum; ++k) {			//输入各边，构造邻接表
		cin >> i >> j;							//输入一条边依附的两个结点
		i--; j--;								//顶点编号从1开始，数组索引从0开始
		ArcNode* p1 = new ArcNode;				//生成一个新的边结点*p1
		p1 -> adjvex = j;						//邻接点序号为j
		p1 -> nextarc = G.vertices[i].firstarc; G.vertices[i].firstarc = p1;
		//头插法，将新结点 *p1 插入顶点 i 的边表头部
		ArcNode* p2 = new ArcNode;				//生成另一个对称的新的边结点*p2
		p2 -> adjvex = i;						//邻接点序号为i
		p2->nextarc = G.vertices[j].firstarc; G.vertices[j].firstarc = p2;
		//头插法，将新结点 *p2 插入顶点 j 的边表头部
	}
	return OK;
}

void DFS(ALGraph G, int v, bool visited[], vector<pair<int, int>>& treeEdges) {
	//从第v个顶点出发递归地深度优先遍历图G
	cout << v + 1 << " "; visited[v] = true;	//访问第v个顶点，并置访问标志数组相应分量值为true
	ArcNode* p = G.vertices[v].firstarc;		//p指向v的边链表的第一个边结点
	while (p != nullptr) {
		int w = p->adjvex;						//表示w是v的邻接点
		if (!visited[w]) {
			treeEdges.push_back({ v + 1, w + 1 });
			//记录生成树边

			DFS(G, w, visited, treeEdges);		//如果w未访问，则递归调用DFS
		}
		p = p->nextarc;							//p指向下一个边结点
	}
}

void DFSNonRecursive(ALGraph& G, int startV, vector<pair<int, int>>& treeEdges) {
	bool visited[MVNum] = { false };
	stack<int> s;

	cout << "DFS非递归遍历序列：";
	s.push(startV);
	visited[startV] = true;
	cout << startV + 1 << " ";

	while (!s.empty()) {
		int v = s.top();
		ArcNode* p = G.vertices[v].firstarc;

		// 查找下一个未访问的邻接点
		while (p != nullptr) {
			int w = p->adjvex;
			if (!visited[w]) {
				visited[w] = true;
				cout << w + 1 << " ";

				//记录生成树边
				treeEdges.push_back({ v + 1, w + 1 });

				s.push(w);
				break;
			}
			p = p->nextarc;
		}

		// 如果当前顶点没有未访问的邻接点，则回溯
		if (p == nullptr) {
			s.pop();
		}
	}
	cout << endl;
}

// 广度优先遍历
void BFS(ALGraph& G, int startV, vector<pair<int, int>>& treeEdges) {
	bool visited[MVNum] = { false };
	queue<int> q;

	cout << "BFS遍历序列：";
	visited[startV] = true;
	cout << startV + 1 << " ";
	q.push(startV);
	/*
	* 把起始结点放进队列
	* 当队列不为空时：
	*		队头结点出队（访问它）
	*		把它的邻接点入队
	*/
	while (!q.empty()) {						//或者是q.front() == q.rear()
		int v = q.front();
		q.pop();

		ArcNode* p = G.vertices[v].firstarc;
		while (p != nullptr) {
			int w = p->adjvex;
			if (!visited[w]) {
				visited[w] = true;
				cout << w + 1 << " ";

				//记录生成树边
				treeEdges.push_back({ v + 1, w + 1 });

				q.push(w);
			}
			p = p->nextarc;
		}
	}
	cout << endl;
}

void DisplayTreeEdges(const vector<pair<int, int>>& edges, const string& traversalType) {
	cout << traversalType << "生成树的边集：";
	if (edges.empty()) {
		cout << "空" << endl;
		return;
	}

	for (size_t i = 0; i < edges.size(); i++) {
		cout << "(" << edges[i].first << "," << edges[i].second << ")";
		if (i != edges.size() - 1) cout << " ";
	}
	cout << endl;
}