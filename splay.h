#ifndef SPLAY_H
#define SPLAY_H

#include<stddef.h>
#include<stdbool.h>
#include<stdio.h>
#include<stdlib.h>
/* ==================== 类型定义 ==================== */
// 不透明类型，隐藏内部实现
typedef struct SplayNode SplayNode;
typedef struct SplayTree SplayTree;

// 比较函数类型：返回负值(a<b)，0(a==b)，正值(a>b)
typedef int(*CompareFunc)(const void* a, const void* b);

// 数据释放函数类型（可选）
typedef void(*FreeDataFunc)(void* data);

typedef void(*PrintFunc)(void* data);

/*核心API*/
//创建，返回一个splay树的指针
SplayTree* splay_create(CompareFunc compare_func,FreeDataFunc free_func,PrintFunc print_func);
//删除，销毁一个splay树
void splay_destroy(SplayTree* tree);

/*修改操作*/
//插入数据
bool splay_insert(SplayTree* tree, void* data);
//删除数据
bool splay_delete(SplayTree* tree, void* key);
//查找是否存在
void* splay_find(SplayTree* tree, void* key);

/*查询操作*/
//查询第K大，返回一个指针
void* splay_kth(SplayTree* tree, int k);
//查询排名，返回一个排名
int splay_rank(SplayTree* tree, void* key);

void dfs(SplayNode* now,PrintFunc print);

bool middle_order_dfs(SplayTree* tree);

#endif // SPLAY_H