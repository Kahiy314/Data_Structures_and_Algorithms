#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

// 定义链表结点结构体
typedef struct Node {
    int id;           // 人员编号
    int password;     // 人员持有的密码
    struct Node* next; // 指向下一个结点的指针
} Node;

// 函数声明
Node* createCircularList(int passwords[], int n);
void JoephProblem(Node** head, int initialM);
void printList(Node* head);

int main() {
    int n; // 总人数
    int m; // 初始报数上限值 m

    printf("请输入初始报数上限值 m: ");
    scanf("%d", &m);

    printf("请输入总人数 n (n <= 30): ");
    scanf("%d", &n);

    if (n > 30) {
        printf("错误：n 必须小于等于 30。\n");
        return 1;
    }

    int* passwords = (int*)malloc(n * sizeof(int));
    if (passwords == NULL) {
        printf("内存分配失败！\n");
        return 1;
    }

    printf("请依次输入 %d 个人的密码: \n", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &passwords[i]);
    }

    // 1. 创建带密码的循环链表
    Node* head = createCircularList(passwords, n);
    free(passwords); // 释放动态数组

    printf("创建的链表为: ");
    printList(head); // 可选：查看创建的链表

    printf("\n出列顺序为: ");

    // 2. 解决约瑟夫问题
    JoephProblem(&head, m);

    system("pause");

    return 0;
}

// 创建单向循环链表,返回创建好的循环链表的头指针
Node* createCircularList(int passwords[], int n) {
    if (n == 0) return NULL;

    Node* head = NULL;
    Node* prev = NULL;
    Node* current = NULL;

    // 创建第一个结点
    head = (Node*)malloc(sizeof(Node));
    if (head == NULL) {
        printf("内存分配失败！\n");
        exit(1);
    }
    head->id = 1;
    head->password = passwords[0];
    prev = head;

    // 创建第 2 到第 n 个结点，并连接起来
    for (int i = 2; i <= n; i++) {
        current = (Node*)malloc(sizeof(Node));
        if (current == NULL) {
            printf("内存分配失败！\n");
            exit(1);
        }
        current->id = i;
        current->password = passwords[i - 1]; // 数组索引从0开始

        prev->next = current;
        prev = current;
    }

    // 将最后一个结点的 next 指向头结点，形成循环链表
    prev->next = head;

    return head;
}

// 解决约瑟夫环问题，模拟出列过程

void JoephProblem(Node** head_ref, int initialM) {
    if (*head_ref == NULL) {
        return;
    }

    Node* current = *head_ref;
    Node* prev = NULL;
    int m = initialM;
    int count;

    // 当链表中不止一个结点时循环
    while ((*head_ref)->next != *head_ref) {
        // 报数：从 1 开始，到 m 结束
        // 因为当前结点算第一个，所以循环 m-1 次找到第 m 个结点
        for (count = 1; count < m; count++) {
            prev = current;
            current = current->next;
        }

        // 此时 current 指向要出列的结点
        printf("%d ", current->id); // 打印出列编号

        // 更新 m 值为出列结点的密码
        m = current->password;

        // 从链表中删除出列结点
        // 如果要删除的是头结点，需要更新头指针
        if (current == *head_ref) {
            *head_ref = (*head_ref)->next;
        }
        // 连接前后结点
        prev->next = current->next;

        // 释放出列结点内存
        Node* temp = current;
        current = current->next; // current 移动到下一个开始报数的人
        free(temp);
    }

    // 处理最后一个结点
    printf("%d\n", (*head_ref)->id);
    free(*head_ref);
    *head_ref = NULL; // 将头指针设为 NULL，表示链表为空
}

// 辅助函数：打印循环链表（用于调试）
void printList(Node* head) {
    if (head == NULL) {
        printf("链表为空。\n");
        return;
    }

    Node* temp = head;
    do {
        printf("[编号:%d, 密码:%d] -> ", temp->id, temp->password);
        temp = temp->next;
    } while (temp != head);
    printf("(头结点)\n");
}