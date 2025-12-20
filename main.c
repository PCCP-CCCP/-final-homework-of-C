#include<stdio.h>
#include<string.h>
#include<math.h>
#include<stdlib.h>
#include<conio.h>
#include<Windows.h>
#include<stdbool.h>
#include"user.h"
#include"book.h"
#include"hash.h"
static BookManager* sys;
static int root;
bool esc();
void about_system();
void help_display();
void function();
void teach();
void help();
void borrow();
void give_back();
void view_display();
void view();
void reader_dispaly();
void reader();
void add_book();
void delete_book();
void add_administrator();
void delete_user();
void administrator_display();
void administrator(int num);
void old_display();
void old();
void add_reader();
void menu_display();
void open();
void save();
void menu();
bool esc(){//only can be directly used in leaf function
    printf("按下ESC键以返回，或按其他键继续...\n");
    char ch;
    //清空输入缓冲区
    while(_kbhit()){
        _getch();
    }
    ch=_getch();  //等待按键
    if(ch==27){  //ESC键
        //清空可能存在的其他按键
        while(_kbhit()){
            _getch();
        }
        return true;
    }
    //清空输入缓冲区
    while(_kbhit()){
        _getch();
    }
    return false;
}
void about_system(){//leaf function
    Sleep(200);
    system("cls");
    printf(
        "软件名称:图书馆管理系统\n"
        "版本:1.0.0\n"
        "开发时间:2025/11/28至今\n"
        "开发者:南昌大学软件学院软件工程2510班,游理皓,8002125310\n"
        "版权所有,盗仿必究\n\n"
    );
    if(esc()){
        return;
    }
}
void help_display(){//display function 
    Sleep(200);
    system("cls");
    printf(
        "1.功能说明\n"
        "2.使用说明\n"
        "请输入序号选择要进入的页面,按下其他键返回主菜单:"
    );
}
void function(){//leaf function
    printf("本程序用于管理图书馆电子系统，可以从图书列表中导入默认图书、上架新书，以及读者借阅、归还等。\n");
    if(esc()){
        return;
    }
}
void teach(){//leaf function
    printf("无需教学！");
    if(esc()){
        return;
    }
}
void help(){//middile function
    while(true){
        help_display();
        char opt;
        scanf(" %c",&opt);
        switch (opt)
        {
            case '1':
                function();
                break;
            case '2':
                teach();
                break;
            default:
                if(esc()){
                    return;
                }
                break;
        }
    }
}
void borrow(){
    Sleep(200);
    system("cls");
    printf("请输入书籍名称：\n");
    char name[100];
    scanf(" %s",name);
    PLL search_key=hash(name);
    book* found=book_manager_find(sys,search_key);
    ///test
    print_book(found);
    ///
    if(!found){
        printf("图书不存在！\n");
    }
    else if(!(found->on_line)){
        printf("图书已外借！\n");
    }
    else{
        book_manager_update(sys,hash(name),0,1);
        printf("借阅成功！\n");
    }
    if(esc()){
        return;
    }
}
void give_back(){
    Sleep(200);
    system("cls");
    printf("请输入书籍名称：\n");
    char name[100];
    scanf(" %s",name);
    PLL search_key=hash(name);
    book* found=book_manager_find(sys,search_key);
    if(!found){
        printf("图书不存在！\n");
    }
    else if(found->on_line){
        printf("图书已在馆！\n");
    }
    else{
        printf("读完这本书，你喜欢它吗？（0代表不喜欢，1代表喜欢）\n");
        int love_delta;
        scanf("%d",&love_delta);
        book_manager_update(sys,hash(name),love_delta,0);
        printf("归还成功！\n");
    }
    if(esc()){
        return;
    }
}
void view_default(SplayTree* splay_tree){
    int page=1;
    while(true){
        Sleep(200);
        system("cls");
        printf("Page %d:\n",page);
        for(int i=(page-1)*20+1;i<=page*20;i++){
            book* found;
            found=splay_kth(splay_tree,i);
            if(!found){
                break;
            }
            real_print_book(found);
        }
        printf("按<上一页,按>下一页,按其他键返回:");
        char opt;
        scanf(" %c",&opt);
        switch (opt)
        {
            case '<':
                if(page==1){
                    printf("已经是第一页了！\n");
                    Sleep(2000);
                }
                else{
                    --page;
                }
                break;
            case '>':
                if(page*20>=sys->total){
                    printf("已经是最后一页了！\n");
                    Sleep(2000);
                }
                else{
                    ++page;
                }
                break;
            default:
                if(esc()){
                    return;
                }
                break;
        }
    }
}
void view_display(){
    Sleep(200);
    system("cls");
    printf("1.按默认排序查看\n");
    printf("2.按阅读数量查看\n");
    printf("3.按点赞数量查看\n");
    printf("请输入序号选择要进入的页面,按下其他键退出系统:");
}
void view(){
    while(true){
        view_display();
        char opt;
        scanf(" %c",&opt);
        switch (opt)
        {
            case '1':
                view_default(sys->hash_index);
                break;
            case '2':
                view_default(sys->view_index);
                break;
            case '3':
                view_default(sys->love_index);
                break;
            default:
                if(esc()){
                    return;
                }
                break;
        }
    }
}
void reader_display(){//display function
    Sleep(200);
    system("cls");
    printf("1.借阅书籍\n");
    printf("2.归还书籍\n");
    printf("3.查看所有馆藏书籍\n");
    printf("请输入序号选择要进入的页面,按下其他键退出系统:");
}
void reader(){//middle function
    while(true){
        reader_display();
        char opt;
        scanf(" %c",&opt);
        switch (opt)
        {
            case '1':
                borrow();
                ///test
                printf("borrow returned\n");
                ///
                break;
            case '2':
                give_back();
                break;
            case '3':
                view();
                break;
            default:
                if(esc()){
                    return;
                }
                break;
        }
    }
}
void add_book(){
    Sleep(200);
    system("cls");
    book new_book;
    printf("请输入书名（仅支持英文）:");
    scanf(" %s",new_book.name);
    new_book.on_line=true;
    new_book.hash_number=hash(new_book.name);
    new_book.love_number=new_book.view_number=0;
    book_manager_add(sys,&new_book);
    if(esc()){
        return;
    }
}
void delete_book(){
    Sleep(200);
    system("cls");
    char name[100];
    printf("请输入书名（仅支持英文）:");
    scanf(" %s",name);
    PLL hash_number=hash(name);
    book_manager_remove(sys,hash_number);
    if(esc()){
        return;
    }
}
void add_administrator(){
    Sleep(200);
    system("cls");
    char user_name[100],pass_word[100],roa;
    printf("输入用户名(不超过100个字符的无空白字符串):");
    scanf(" %s",&user_name);
    int user_number=find_user(user_name);
    if(user_number==root){
        printf("不能修改超级管理员!\n");
    }
    else if(user_number>=0){
        printf("请输入目标新权限（0是普通读者，1是管理员）：\n");
        scanf(" %c",&roa);
        if(roa=='0'){
            change_right(user_name,false);
        }
        else{
            change_right(user_name,true);
        }
    }
    else{
        printf("正在新建账号，是否继续?(Y/y继续)\n");
        scanf(" %c",&roa);
        if(roa!='Y'&&roa!='y'){
            return;
        }
        printf("输入密码(不超过100个字符的无空白字符串):");
        scanf(" %s",&pass_word);
        new_user(user_name,pass_word,1);
    }
    if(esc()){
        return;
    }
}
void delete_user(){
    Sleep(200);
    system("cls");
    char user_name[100],roa;
    printf("输入用户名(不超过100个字符的无空白字符串):");
    scanf(" %s",&user_name);
    int user_number=find_user(user_name);
    if(user_number==root){
        printf("不能修改超级管理员!\n");
    }
    else if(user_number<=0){
        printf("该昵称不存在!\n");
    }
    else{
        del_user(user_name);
        printf("删除成功！\n");
    }
    if(esc()){
        return;
    }
}
void administrator_display(){//display function
    Sleep(200);
    system("cls");
    printf("1.增加书籍\n");
    printf("2.删除书籍\n");
    printf("3.新建管理员账号与权限修改\n");
    printf("4.删除账户");
    printf("请输入序号选择要进入的页面,按下其他键退出系统:");
}
void administrator(int num){//middle function
    while(true){
        administrator_display();
        char opt;
        scanf(" %c",&opt);
        switch (opt)
        {
            case '1':
                add_book();
                break;
            case '2':
                delete_book();
                break;
            case '3':
                if(num==root){
                    add_administrator();
                }
                else{
                    printf("权限不足!\n");
                }
                break;
            case '4':
                delete_user();
            default:
                if(esc()){
                    return;
                }
                break;
        }
    }
}
void old_display(){
    Sleep(200);
    system("cls");
    printf("1.读者操作\n");
    printf("2.管理员操作\n");
    printf("注意：只有管理员账号才可以进行管理员操作\n");
    printf("请输入序号选择要进入的页面,按下其他键退出系统:");
}
void old(){
    char nam[100],pwd[100];
    printf("请输入用户名:\n");
    scanf(" %s",nam);
    printf("请输入密码:\n");
    scanf(" %s",pwd);
    int num=sign_in(nam,pwd);
    if(num<0){
        return;
    }
    while(true){
        old_display();
        char opt;
        scanf(" %c",&opt);
        switch (opt)
        {
            case '1':
                reader();
                break;
            case '2':
                if(inquire_roa(num)){
                    administrator(num);
                }
                else{
                    printf("权限不足!\n");
                }
                break;
            default:
                if(esc()){
                    return;
                }
                break;
        }
    }
}
void add_reader(){
    char user_name[100],pass_word[100],roa;
    printf("输入用户名(不超过100个字符的无空白字符串):");
    scanf(" %s",&user_name);
    if(find_user(user_name)>=0){
        printf("该昵称已存在!\n");
    }
    else{
        printf("输入密码(不超过100个字符的无空白字符串):");
        scanf(" %s",&pass_word);
        new_user(user_name,pass_word,0);
    }
    if(esc()){
        return;
    }
}
void open(){//no problem,insert correctly;
    int tot;
    sys=book_manager_create();
    char name[100],on_line[100];
    int view_number,love_number;
    book new_book;
    // 读取图书信息
    FILE* book_file=fopen("book_information.txt","r");
    fscanf(book_file,"%d",&tot);
    for(int i=0;i<tot;i++){
        char name[100],on_line[100];
        int view_number,love_number;
        book new_book;
        fscanf(book_file," %s %d %d %s",name,&view_number,&love_number,on_line);
        strcpy(new_book.name, name);  // 复制书名
        new_book.hash_number=hash(name);
        new_book.love_number=love_number;
        new_book.view_number=view_number;
        new_book.on_line=(strcmp(on_line,"on_line")==0);
        book_manager_add(sys,&new_book);
    }
    fclose(book_file);
    FILE* user_file=fopen("user_information.txt","r");
    char usn[100],pwd[100];
    int roa;
    fscanf(user_file,"%d",&tot);
    for(int i=0;i<tot;i++){
        fscanf(user_file," %s %s %d",usn,pwd,&roa);
        new_user(usn,pwd,roa?true:false);
    }
    fclose(user_file);
    root=find_user("super_admin");
}
void save(){
    if(freopen("book_information.txt","w",stdout)!=NULL){
        //现在库函数的输出会追加到文件
        printf("%d\n",sys->total);
        middle_order_dfs(sys->hash_index);
        //恢复stdout（在Windows上需要特殊处理）
        freopen("CON","w",stdout); //Windows恢复控制台
    }
    if(freopen("user_information.txt","w",stdout)!=NULL){
        //现在库函数的输出会追加到文件
        print_user_detail();
        //恢复stdout（在Windows上需要特殊处理）
        freopen("CON","w",stdout); //Windows恢复控制台
    }
    book_manager_destroy(sys);
}
void menu_display(){//display function
    Sleep(200);
    system("cls");
    printf("欢迎使用图书馆管理系统\n\n");
    printf("菜单\n");
    printf("---------------\n");
    printf("1.关于系统\n");
    printf("2.使用帮助\n");
    printf("3.账号登录\n");
    printf("4.新建账号\n");
    printf("---------------\n");
    printf("注意：只有先登录超级管理员账号才可以创建新的管理员账号，超级管理员账号请联系有关部门获取。\n");
    printf("请输入序号选择要进入的页面,按下其他键退出系统:\n");
}
void menu(){//root function
    while(true){
        menu_display();
        char opt;
        scanf(" %c",&opt);
        switch (opt)
        {
            case '1':
                about_system();
                break;
            case '2':
                help();
                break;
            case '3':
                old();
                break;
            case '4':
                add_reader();
                break;
            default:
                if(esc()){
                    return;
                }
                break;
        }
    }
}
int main(){
    open();
    menu();
    printf("感谢您的使用!\n");
    system("cls");
    save();
}