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

// 商品库存结构
struct Product {
    char name[MAX_NAME_LENGTH]; // 商品名称
    enum ProductType type; // 商品类型
    float purchasePrice; // 进货单价
    float salePrice; // 销售单价
    int stock; // 库存数量
    int maxStock; // 最大库存容量
    int minStock; // 最小库存阈值（触发补货）
    struct Product* next;
};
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


/*
 * 根据购物车更新库存
 * 
 * 遍历购物车商品，减少库存数量，并在控制台输出更新的商品现有现库数量
 * 
 * @param currentCart 购物车链表头指针
 * @param currentInventory 商品库存链表头指针，基于购物车购买的商品，更新商品库存。
 */
void updateInventory(const struct RecordItem *currentCart,
                     struct Product *currentInventory){
    const struct RecordItem* p = currentCart;

    while (p){
        if (p->paymentStatus==SUCCESS){
            struct Product *h=currentInventory;
            while(h){
                if(strcmp(h->name,p->productName)==0){
                    h->stock-=p->quantity;
                    printf("%s %d\n",h->name,h->stock);
                    break;
                }
                h=h->next;
            }
        }
        p=p->next;
    }




 }