#ifdef PLANE_C_INCLUDED
#define PLANE_C_INCLUDED
#include<stdio.h>
#include<string.h>
#include<math.h>
#include<stdlib.h>
const int dx[10]={0,1,1,1,0,-1,-1,-1};
const int dy[10]={1,1,0,-1,-1,-1,0,1};
struct missile{
    int x,y;
    int velocity,previous,missile_number,missile_type,range,moba,scan_sector;
    //速度velocity,先前方向previous,剩余导弹量missile_number,导弹类型missile_type
    //探测距离range,最大离轴角moba,扫描扇区scan_sector
    
    
};
void missile_move(missile me,plane){
        
}
#endif