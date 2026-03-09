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

float calculateDiscount(const struct RecordItem *historyRecords,
                        const int userId,
                        const struct tm *purchaseTime,
                        const struct RecordItem *currentCart) {
    float totalPrice = 0.0;
    const struct RecordItem* p = currentCart;
    while (p) {
        totalPrice += p->price * p->quantity;
        p = p->next;
    }

    // 首单优惠 
    int isFirstOrder = 1;
    const struct RecordItem* h = historyRecords;
    while (h) {
        if (h->userID == userId && h->paymentStatus == SUCCESS) {
            isFirstOrder = 0;
            break;
        }
        h = h->next;
    }

    // 早鸟优惠 
    int countToday = 0;
    h = historyRecords;
    while (h) {
        if (h->paymentStatus == SUCCESS &&
            h->purchaseTime.tm_year == purchaseTime->tm_year &&
            h->purchaseTime.tm_mon  == purchaseTime->tm_mon &&
            h->purchaseTime.tm_mday == purchaseTime->tm_mday) {
            countToday++;
        }
        h = h->next;
    }
    int isEarlyBird = (countToday < 5);

    // 满额优惠 
    float priceFull = totalPrice;
    if (totalPrice >= 50) {
        priceFull -= ((int)(totalPrice / 50)) * 10;
    }

    //  组合优惠A 
    int hasDrink = 0, hasSnack = 0;
    p = currentCart;
    while (p) {
        if (p->productType == DRINK) hasDrink = 1;
        if (p->productType == SNACK) hasSnack = 1;
        p = p->next;
    }
    int applyComboA = (hasDrink && hasSnack);

    //  组合优惠B 
    int hasJuice = 0, hasInstant = 0;
    p = currentCart;
    while (p) {
        if (strcmp(p->productName, "Juice") == 0) hasJuice = 1;
        if (p->productType == INSTANTFOOD) hasInstant = 1;
        p = p->next;
    }
    int applyComboB = (hasJuice && hasInstant);

    // 计算每种策略折后价格
    float priceFirst = isFirstOrder ? totalPrice * 0.85 : totalPrice;
    float priceEarly = isEarlyBird ? totalPrice * 0.90 : totalPrice;
    float priceA     = applyComboA ? totalPrice * 0.95 : totalPrice;
    float priceB     = applyComboB ? totalPrice * 0.90 : totalPrice;

    //  返回最优价格 
    float minPrice = priceFirst;
    if (priceEarly < minPrice) minPrice = priceEarly;
    if (priceFull  < minPrice) minPrice = priceFull;
    if (priceA     < minPrice) minPrice = priceA;
    if (priceB     < minPrice) minPrice = priceB;

    return minPrice;
}
