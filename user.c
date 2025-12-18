#include "user.h"

static user users[1000000];
static bool flag[1000000];
static int user_total;

int new_user(const char usn[],const char pwd[],const bool roa){
    for(int i=1;i<=user_total+1;i++){
        if(!flag[i]){
            strcpy(users[i].user_name,usn);//复制
            strcpy(users[i].pass_word,pwd);
            users[i].right_of_administration=roa;
            flag[i]=true;
            if(i==user_total+1){//如果之前没有空位就要增加最后的标识
                ++user_total;
            }
            return i;
        }
    }
    return -1;
}

int find_user(const char usn[]){
    for(int i=1;i<=user_total+1;i++){
        if(!strcmp(users[i].user_name,usn)){
            return i;//返回用户ID
        }
    }
    return -1;
}

bool inquire_roa(int user_number){
    return users[user_number].right_of_administration;
}

void print_user_detail(){
    int cnt=0;
    for(int i=1;i<=user_total;i++){
        if(flag[i]){
            cnt++;
        }
    }
    printf("%d\n",cnt);
    for(int i=1;i<=user_total;i++){
        if(flag[i]){
            printf("%s %s %d\n",users[i].user_name,users[i].pass_word,users[i].right_of_administration?1:0);
        }
    }
}

int sign_in(const char usn[],const char pwd[]){
    int num=find_user(usn);
    if(num<0){
        printf("用户不存在!\n");
        return -1;
    }
    if(!strcmp(users[num].pass_word,pwd)){
        printf("登录成功!\n");
        return num;
    }
    printf("密码错误！\n");
    return -1;
}

bool del_user(const char usn[]){
    int num=find_user(usn);
    if(num<0){
        printf("用户不存在!\n");
        return 0;
    }
    flag[num]=false;
    strcpy(users[num].user_name,"");
    return 1;
}

void change_right(const char usn[],const bool roa){
    int num=find_user(usn);
    if(num<0){
        printf("No such user!Plese create this user at first!\n");
        return;
    }
    users[num].right_of_administration=(!users[num].right_of_administration);
    if(users[num].right_of_administration){
        printf("The user's right have changed to administration.\n");
    }
    else{
        printf("The user's right have changed to normal.\n");
    }
    return;
}