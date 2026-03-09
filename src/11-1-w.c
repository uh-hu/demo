#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAX_NAME_LENGTH 50

// 商品类型
enum ProductType {
    DRINK,
    SNACK,
    INSTANTFOOD,
    CANDY,
    OTHER
};

// 支付状态
enum PaymentStatus {
    SUCCESS,
    FAILED,
    PENDING
};

// 交易记录
typedef struct RecordItem {
    int userID;
    enum ProductType productType;
    char productName[MAX_NAME_LENGTH];
    float price;
    int quantity;
    enum PaymentStatus paymentStatus;
    struct tm purchaseTime;
    struct RecordItem* next;
} RecordItem;

/* ---------- 辅助函数 ---------- */

// 支付状态字符串 → 枚举
enum PaymentStatus getPaymentStatus(const char* statusStr) {
    if (strcmp(statusStr, "Success") == 0) return SUCCESS;
    if (strcmp(statusStr, "Failed") == 0) return FAILED;
    return PENDING;
}

// 商品类型字符串 → 枚举
enum ProductType getProductType(const char* typeStr) {
    if (strcmp(typeStr, "DRINK") == 0) return DRINK;
    if (strcmp(typeStr, "SNACK") == 0) return SNACK;
    if (strcmp(typeStr, "INSTANTFOOD") == 0) return INSTANTFOOD;
    if (strcmp(typeStr, "CANDY") == 0) return CANDY;
    return OTHER;
}

// 时间字符串 → struct tm
struct tm parseTimeString(const char* timeStr) {
    struct tm tm_time = {0};
    sscanf(timeStr, "%d-%d-%d %d:%d:%d",
           &tm_time.tm_year, &tm_time.tm_mon, &tm_time.tm_mday,
           &tm_time.tm_hour, &tm_time.tm_min, &tm_time.tm_sec);
    tm_time.tm_year -= 1900;
    tm_time.tm_mon -= 1;
    tm_time.tm_isdst = -1;
    return tm_time;
}

/* ---------- 核心函数 ---------- */

RecordItem* readRecordItemsFromFile(void) {
    FILE* fp = fopen("record.txt", "r");
    if (!fp) {
        return NULL;
    }

    char line[256];
    RecordItem* head = NULL;

    int totalQuantity = 0;
    int first = 1;
    struct tm earliest, latest;

    while (fgets(line, sizeof(line), fp)) {
        RecordItem* node = (RecordItem*)malloc(sizeof(RecordItem));
        if (!node) break;

        char typeStr[32];
        char statusStr[32];
        char timeStr[64];

        sscanf(line,
               "%d, %[^,], %[^,], %f, %d, %[^,], %[^\n]",
               &node->userID,
               node->productName,
               typeStr,
               &node->price,
               &node->quantity,
               statusStr,
               timeStr);

        node->productType = getProductType(typeStr);
        node->paymentStatus = getPaymentStatus(statusStr);
        node->purchaseTime = parseTimeString(timeStr);

        // 统计销售数量
        totalQuantity += node->quantity;

        // 初始化最早/最晚时间
        if (first) {
            earliest = latest = node->purchaseTime;
            first = 0;
        } else {
            time_t t = mktime(&node->purchaseTime);
            if (difftime(t, mktime(&earliest)) < 0)
                earliest = node->purchaseTime;
            if (difftime(t, mktime(&latest)) > 0)
                latest = node->purchaseTime;
        }

        // 头插法（保证头是最晚交易）
        node->next = head;
        head = node;
    }

    fclose(fp);

/* 如果没有任何记录 */
if (head == NULL) {
    printf("0\n");
    return NULL;
}

/* 有记录才输出时间 */
printf("%d\n", totalQuantity);
printf("%04d-%02d-%02d %02d:%02d:%02d\n",
       latest.tm_year + 1900, latest.tm_mon + 1, latest.tm_mday,
       latest.tm_hour, latest.tm_min, latest.tm_sec);
printf("%04d-%02d-%02d %02d:%02d:%02d\n",
       earliest.tm_year + 1900, earliest.tm_mon + 1, earliest.tm_mday,
       earliest.tm_hour, earliest.tm_min, earliest.tm_sec);

return head;}
