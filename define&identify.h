#include <conio.h>
#include "EasyXPng.h"

//  常量定义
#define  WINDOW_WIDTH  1024  //  窗口宽度
#define  WINDOW_HEIGHT  768  //  窗口高度

#define  GRID_N  15  //  棋盘格子数
#define  GRID_SIZE  30    //  棋盘格子大小
#define  HALF_GRID  15  //  棋盘半格大小

#define  OFFSET_X  100  //  X轴偏移量
#define  OFFSET_Y  100  //  Y轴偏移量

#define  CH_EMPTY  0  //  0代表棋盘上无棋子
#define  CH_BLACK  1  //  1代表黑棋子
#define  CH_WHITE  2  //  2代表白棋子

//  图片变量定义
IMAGE  pic_back;  //  背景图片
IMAGE_PNG  pic_black;  //  黑棋图片
IMAGE_PNG  pic_white;  //  白棋图片
IMAGE_PNG  pic_man;  //  人物图片代表光标
IMAGE_PNG  pic_heisheng;  //  黑棋胜图片
IMAGE_PNG  pic_baisheng;  //  白棋胜图片
IMAGE_PNG  pic_heizi;  //  黑方执子图片
IMAGE_PNG  pic_baizi;  //  白方执子图片
IMAGE_PNG  pic_rule;  //  游戏规则介绍图片

//  核心数据
int  manX = 7;
int  manY = 7;  //  人物坐标（格子数）

int  piece[GRID_N][GRID_N];  //  用二维数组存储棋盘上的棋子
int  oldpiece[GRID_N][GRID_N];  //  设置一个新的二维数组存储残局棋子
int  okpiece = CH_BLACK;  //  初始化为黑棋先行

//功能模块函数声明
void loadimages();  //  加载资源模块声明
void drawsetting();  //  绘制界面模块声明
void controlman();  //  移动光标
void iswin();  //  判断输赢
void jinshou();  //  判断禁手
