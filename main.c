#include<stdio.h>
#include<string.h>
#include<math.h>
#include<stdlib.h>
#include<conio.h>
#include<Windows.h>
#include<stdbool.h>
void about_game();
void help_display();
void function();
void teach();
void help();
void menu_display();
void menu();
bool esc();
bool esc(){//only can be directly used in leaf function
    printf("按下ESC键以返回\n");
    char ch;
    while(true){
        if (_kbhit()){//如果有按键按下，则_kbhit()函数返回真
            ch=_getch();//使用_getch()函数获取按下的键值
            if (ch==27){
                return true;
            }//当按下ESC时循环，ESC键的键值时27.
        }
    }
}
void about_game(){//leaf function
    Sleep(200);
    system("cls");
    printf(
        "游戏名称:空战英豪\n"
        "游戏版本:1.0.0\n"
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
        "2.玩法说明\n"
        "请输入序号选择要进入的页面,按下其他键返回主菜单:"
    );
}
void function(){//leaf function
    printf("本游戏可以在二维层面简单模拟现代空战基本逻辑,提供基础教学.玩家可以操纵自己的飞机机动规避并发射导弹与人机对抗,收获经验以升级装备.\n");
    if(esc()){
        return;
    }
}
void teach(){//leaf function
    printf(
        "移动控制：本游戏共有两种单位:飞机与导弹.其中导弹的移动逻辑已经由代码敲定,而玩家可以操纵飞机向周围的8个格子移动.移动控制方式位WASD,W向上，A向右，对角线移动则由两个方向的按键自由组合。\n"
        "雷达控制：飞机配备有雷达，雷达有最大扫描距离和雷达扫描扇区.\n"
        "导弹控制：导弹有最大离轴角发射角，在发射角内才能自动锁定目标，在输入移动方向的字符串后加上一个'm'或者'M'代表发射导弹,导弹会自动跟踪目标."
        "判定：两个单位在同一位置判定为相撞，离开地图判定消失，只有在玩家存活且摧毁敌机的情况下才算作是任务成功。"
        "界面显示：'E'代表敌人,'P'代表玩家，'e'代表敌方导弹，'p'代表玩家导弹.只有在雷达扫描范围的单位才会被显示在显示屏上，其余地区均显示为'?'.\n"
    );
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
void old_game(){

}
void new_game(){

}
void menu_display(){//display function
    Sleep(200);
    system("cls");
    printf("欢迎来到《空战英豪》！\n\n");
    printf("菜单\n");
    printf("----------\n");
    printf("1.关于游戏\n");
    printf("2.游玩帮助\n");
    printf("3.读取存档\n");
    printf("4.新建游戏\n");
    printf("----------\n");
    printf("请输入序号选择要进入的页面,按下其他键退出游戏:");
}
void menu(){//root function
    while(true){
        menu_display();
        char opt;
        scanf(" %c",&opt);
        switch (opt)
        {
            case '1':
                about_game();
                break;
            case '2':
                help();
                break;
            case '3':
                old_game();
                break;
            case '4':
                new_game();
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
    menu();
    printf("感谢您的游玩!\n");
    system("cls");
}