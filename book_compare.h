// book_compare.h
#ifndef BOOK_COMPARE_H
#define BOOK_COMPARE_H

#include"hash.h"
#include<stdlib.h>
#include<stdbool.h>
#include<stdio.h>

typedef struct {
    PLL hash_number;        // 双哈希值
    bool on_line;           // 在线状态
    char name[100];         // 书名
    int love_number;        // 点赞数
    int view_number;        // 阅读量
} book;

// 按hash_number排序（主要索引）
int compare_book_by_hash(const void* a, const void* b);

//按点赞数比较
int compare_book_by_love(const void* a, const void* b);

//按阅读量比较
int compare_book_by_view(const void* a, const void* b);

//按名字比较
int compare_book_by_name(const void* a, const void* b);

//数据释放函数
void free_book(void* data);

//打印函数
void real_print_book(book* bk);
void print_book(void* data);

#endif // BOOK_COMPARE_H