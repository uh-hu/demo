#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int val;
    struct Node *next;
} Node;

int main(void) {
    Node *head = NULL;
    int x;

    /* 从标准输入读取整数序列，以 0 结束（0 不入链表） */
    while (scanf("%d", &x) == 1 && x != 0) {
        Node *n = (Node *)malloc(sizeof(Node));
        if (n == NULL) return 1; /* 分配失败 */
        n->val = x;
        /* 将新节点插到链表头，从而实现输出时顺序为输入的逆序 */
        n->next = head;
        head = n;
    }

    /* 输出链表内容（已经是逆序） */
    Node *cur = head;
    int first = 1;
    while (cur) {
        if (!first) printf(" ");
        printf("%d", cur->val);
        first = 0;
        cur = cur->next;
    }
    printf("\n");

    /* 释放链表 */
    cur = head;
    while (cur) {
        Node *t = cur->next;
        free(cur);
        cur = t;
    }

    return 0;
}