#ifndef BOOK_H
#define BOOK_H
#include"splay.h"
#include"hash.h"
#include"book_compare.h"
#include<stdio.h>

typedef struct {
    // 四个Splay树索引，支持不同排序方式
    SplayTree* hash_index;      // 按哈希值索引（主索引）
    SplayTree* love_index;      // 按点赞数排序
    SplayTree* view_index;      // 按阅读量排序
    int total;
} BookManager;

//图书管理器创建和销毁
BookManager* book_manager_create();

void book_manager_destroy(BookManager* manager);

//图书操作
// 添加图书到所有索引
void book_manager_add(BookManager* manager,book* new_book);

// 通过哈希值删除图书
void book_manager_remove(BookManager* manager,PLL hash);

// 更新图书信息（需要重新索引）
void book_manager_update(BookManager* manager,PLL hash,int love_delta,int view_delta);

//查询操作
// 通过哈希值查找
book* book_manager_find(BookManager* manager,PLL hash);

#endif