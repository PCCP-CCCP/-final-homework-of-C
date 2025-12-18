#ifndef USER_H
#define USER_H

#include<stdio.h>
#include<stdbool.h>
#include<string.h>
//用户类操作比较少，使用直接遍历的查询与增减方式
// 使用 typedef 创建 user 类型
typedef struct {
    bool right_of_administration;//0 is normal,1 is administrator
    char user_name[100],pass_word[100];
} user;
//新用户
//成功返回用户ID，不成功返回-1
int new_user(const char usn[],const char pwd[],const bool roa);
//寻找用户
//成功返回用户ID，不成功返回-1
int find_user(const char usn[]);

bool inquire_roa(int user_number);

void print_user_detail();
//登录
//成功返回用户ID，不成功返回-1
int sign_in(const char usn[],const char pwd[]);
//删除用户
bool del_user(const char usn[]);
//改变权限
void change_right(const char usn[],const bool roa);

#endif