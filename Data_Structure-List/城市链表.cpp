#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
	double x;                  //横坐标 
	double y;                  //纵坐标 
}Coordinate;

typedef struct CityNode {
	char cityName[50];         //城市名(空间足够大) 
	Coordinate location;       //位置 
	struct CityNode* next;     //连接到下一节点 
}CityNode;

typedef struct {                //通过定义一个数据结构来代表整个链表，方便后续操作，比光有一个node好很多
	CityNode* head;            //指向链表头
	int length;                //链表长度
}LinkedList;

int InitList(LinkedList* L);

int InsertCity(LinkedList* L, const char* name, double x, double y);

Coordinate* FindCoordinateByName(LinkedList* L, const char* cityName);

double CalculateDistance(Coordinate p1, Coordinate p2);

void FindCitiesWithinDistance(LinkedList* L, Coordinate P, double D);

int DeleteCity(LinkedList* L, const char* cityName);

void TestCityList();

//int main() {
//
//	TestCityList();
//
//	 system ("pause");
//
//	return 0;
//}

// 初始化带头结点的单链表
int InitList(LinkedList* L) {	//传进一个头指针L，L指向链表的头节点
	L->head = (CityNode*)malloc(sizeof(CityNode));
	if (!L->head) return 0;
	L->head->next = NULL;
	L->length = 0;
	return 1;
}

// 向链表插入新的城市信息
int InsertCity(LinkedList* L, const char* name, double x, double y) {	//传入常量指针，防止误操作
	CityNode* newNode = (CityNode*)malloc(sizeof(CityNode));
	if (!newNode) return 0;

	strcpy(newNode->cityName, name);
	newNode->location.x = x;
	newNode->location.y = y;

	// 头插法，新节点插入在头节点之后 成为首元节点，这样插入不需要遍历到链表末尾，使得插入操作可以在O(1)时间复杂度内完成
	newNode->next = L->head->next;
	L->head->next = newNode;
	L->length++;

	return 1;
}

// 给定城市名，返回其位置坐标
Coordinate* FindCoordinateByName(LinkedList* L, const char* cityName) {	//传入常量指针，防止误操作
	CityNode* p = L->head->next;	//让p指针指向首元节点

	while (p != NULL) {		//从首元节点开始遍历
		if (strcmp(p->cityName, cityName) == 0) {
			return &(p->location);
		}
		p = p->next;
	}
	return NULL; // 未找到
}

// 计算两点之间的距离
double CalculateDistance(Coordinate p1, Coordinate p2) {
	return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

// 给定一个位置坐标P和一个距离D，返回所有与P的距离小于等于D的城市
void FindCitiesWithinDistance(LinkedList* L, Coordinate P, double D) {
	CityNode* p = L->head->next;
	int found = 0;
	double distance = 0;

	printf("距离(%.2f,%.2f)小于等于%.2f的城市有：\n", P.x, P.y, D);

	while (p != NULL) {
		distance = CalculateDistance(P, p->location);
		if (distance <= D) {
			printf("城市：%s, 坐标：(%.2f,%.2f), 距离：%.2f\n",
				p->cityName, p->location.x, p->location.y, distance);
			found = 1;
		}
		p = p->next;
	}

	if (!found) {
		printf("未找到符合条件的城市\n");
	}
}

// 根据城市名删除结点
int DeleteCity(LinkedList* L, const char* cityName) {	//传入常量指针，防止误操作
	CityNode* p = L->head;

	while (p->next != NULL) {
		if (strcmp(p->next->cityName, cityName) == 0) {
			CityNode* temp = p->next;
			p->next = temp->next;
			free(temp);
			L->length--;
			return 1;
		}
		p = p->next;
	}
	return 0;
}

// 测试函数
void TestCityList() {
	LinkedList cityList;
	InitList(&cityList);

	// 添加测试数据
	InsertCity(&cityList, "北京", 116.40, 39.90);
	InsertCity(&cityList, "上海", 121.47, 31.23);
	InsertCity(&cityList, "广州", 113.23, 23.16);
	InsertCity(&cityList, "深圳", 114.07, 22.62);

	// 测试按名称查找
	Coordinate* coord = FindCoordinateByName(&cityList, "北京");
	if (coord) {
		printf("北京的坐标：(%.2f,%.2f)\n", coord->x, coord->y);
	}

	// 测试按距离查找
	Coordinate testPoint = { 115.0, 25.0 };
	FindCitiesWithinDistance(&cityList, testPoint, 500.0);

	// 边界测试：空链表测试
	LinkedList emptyList;
	InitList(&emptyList);
	FindCitiesWithinDistance(&emptyList, testPoint, 100.0);
}