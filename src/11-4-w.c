#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>


#define MAX_NAME_LENGTH 50

// 商品类型
enum ProductType {
    DRINK, // 饮品
    SNACK, // 零食
    INSTANTFOOD, // 速食
    CANDY, // 糖果
    OTHER
};

// 支付状态
enum PaymentStatus {
    SUCCESS, // 成功
    FAILED, // 失败
    PENDING // 待处理
};

// 交易记录
struct RecordItem{
    int userID; // 用户ID
    enum ProductType productType; // 商品类型
    char productName[MAX_NAME_LENGTH]; // 商品名称
    float price; // 销售价格
    int quantity; // 销售数量
    enum PaymentStatus paymentStatus; // 支付状态
    struct tm purchaseTime; // 购买时间
    struct RecordItem* next;
};

/**
 * 生成用户消费汇总报告
 * 
 * 统计每个用户的总消费金额和购买次数
 *   - 按消费总额从高到低排序写入文件summary.txt
 *   - 如消费总额相同以消费次数从高到低排序，
 *   - 如消费次数相同以用户编号从小到大排序。
 * 
 * @param historyRecords 历史交易记录链表头指针, 链表按时间排序，最新的记录在链表头
 *                       
 */
void reportConsumerSummary(const struct RecordItem *historyRecords){
    struct RecordItem *p = historyRecords;

    typedef struct User {
        float money;
        int num;
        int id;
    } User;

    User users[1000];
    int i = 0; // 用户数量

    // 初始化
    for (int k = 0; k < 1000; k++) {
        users[k].id = 0;
        users[k].money = 0;
        users[k].num = 0;
    }

    // 遍历链表统计用户信息
    while (p) {
        if (p->paymentStatus == SUCCESS) {
            int hasbefore = 0;
            for (int j = 0; j < i; j++) {
                if (users[j].id == p->userID) {
                    users[j].num++;
                    users[j].money += p->quantity * p->price;
                    hasbefore = 1;
                    break;
                }
            }
            if (!hasbefore) {
                users[i].id = p->userID;
                users[i].num = 1;
                users[i].money = p->quantity * p->price;
                i++;
            }
        }
        p = p->next;
    }

    // 冒泡排序
    for (int m = 0; m < i - 1; m++) {
        for (int n = 0; n < i - m - 1; n++) {
            int swap = 0;
            if (users[n].money < users[n+1].money) swap = 1;
            else if (users[n].money == users[n+1].money) {
                if (users[n].num < users[n+1].num) swap = 1;
                else if (users[n].num == users[n+1].num) {
                    if (users[n].id > users[n+1].id) swap = 1;
                }
            }
            if (swap) {
                User temp = users[n];
                users[n] = users[n+1];
                users[n+1] = temp;
            }
        }
    }

    // 写入文件
    FILE *fp = fopen("summary.txt", "w");
    if (!fp) {
        perror("Failed to open summary.txt");
        return;
    }
    for (int k = 0; k < i; k++) {
        fprintf(fp, "%d %.2f %d\n", users[k].id, users[k].money, users[k].num);
    }
    fclose(fp);
}
