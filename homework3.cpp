#include "define&identify.h"

// 加载资源模块定义
void loadimages()
{
	  //  打开一个绘图窗口
    initgraphEx(WINDOW_WIDTH,WINDOW_HEIGHT);
	  //  加载各种图片资源
	loadimage(&pic_back,"img\\back.jpg",WINDOW_WIDTH,WINDOW_HEIGHT);
	loadimage(&pic_black,"img\\hei.png",GRID_SIZE,GRID_SIZE);
	loadimage(&pic_white,"img\\bai.png",GRID_SIZE,GRID_SIZE);
	loadimage(&pic_man,"img\\man.png",GRID_SIZE,GRID_SIZE);
	loadimage(&pic_heisheng,"img\\heisheng.png",80,50);
	loadimage(&pic_baisheng,"img\\baisheng.png",80,50);
	loadimage(&pic_heizi,"img\\heizi.png",100,70);
	loadimage(&pic_baizi,"img\\baizi.png",100,70);
	loadimage(&pic_rule,"img\\guize.png",300,400);
      //  存储棋盘棋子的数组初始化
    for(int i=0;i<=(GRID_N-1);i++)
	{
	    for(int m=0;m<=(GRID_N-1);m++)
		{
		    piece[i][m]=0;
		}
	}
	  //  存储残局棋子的数组初始化
	for(int j=0;j<=(GRID_N-1);j++)
	{
	    for(int n=0;n<=(GRID_N-1);n++)
		{
		    oldpiece[j][n]=0;
		}
	}

}

//  绘制棋盘模块定义
void drawsetting()
{
	BeginBatchDrawEx();  //  开始批量绘图（解决闪屏问题）
    putimage(0,0,&pic_back);  //  绘制棋盘
	putimage(700,330,&pic_rule);  //  绘制游戏规则介绍图片
	//  绘制棋盘
	for(int i=0;i<GRID_N;i++)
	{
	
		setlinecolor(BLACK);
		line(OFFSET_X,OFFSET_Y+i*GRID_SIZE,OFFSET_X+(GRID_N-1)*GRID_SIZE,OFFSET_Y+i*GRID_SIZE);
		line(OFFSET_X+i*GRID_SIZE,OFFSET_Y,OFFSET_X+i*GRID_SIZE,OFFSET_Y+(GRID_N-1)*GRID_SIZE);
	
	
	}
	//  绘制人物光标
	putimage(OFFSET_X+manX*GRID_SIZE-HALF_GRID,OFFSET_Y+manY*GRID_SIZE-HALF_GRID,&pic_man);
	//  绘制棋子
    for(int m=0;m<=(GRID_N-1);m++)
	{
	   for(int n=0;n<=(GRID_N-1);n++)
	   {
		   if(piece[m][n]==CH_BLACK)
		   {
		     putimage(OFFSET_X+m*GRID_SIZE-HALF_GRID,OFFSET_Y+n*GRID_SIZE-HALF_GRID,&pic_black);
		   }
		   else if(piece[m][n]==CH_WHITE)
		   {
		     putimage(OFFSET_X+m*GRID_SIZE-HALF_GRID,OFFSET_Y+n*GRID_SIZE-HALF_GRID,&pic_white);
		   }
	   
	   }
	
	}
	//  绘制执子方图片
	if(okpiece==CH_BLACK)
		  {
			  putimage(600,100,&pic_heizi);
		  }
	if(okpiece==CH_WHITE)
		  {
			  putimage(600,100,&pic_baizi);
		  }
	jinshou();
	iswin();  //  先判断禁手后判断输赢
	EndBatchDrawEx();  //  结束批量绘图，一次性将绘图元素绘制到屏幕
	
}

//  控制人物移动确定落子位置
void controlman()
{
    unsigned char c;
	while(1)
	{
		drawsetting();  //  先绘制界面内容
		c=getch();  //  从控制台上获取一个按键键值
	  switch(c)
	  {
	  //  WASD控制人物光标上下左右移动
	  case 'w':
	  case 'W':
		  if(manY>0)manY--;
		  break;
	  case 'a':
	  case 'A':
		  if(manX>0)manX--;
		  break;
	  case 's':
	  case 'S':
		  if(manY<14)manY++;
		  break;
	  case 'd':
	  case 'D':
		  if(manX<14)manX++;
		  break;
	  //  Q控制悔棋操作
	  case 'q':
		  if(okpiece==CH_BLACK)
		  {
		      okpiece=CH_WHITE;
		  }
		  else
		  {
		      okpiece=CH_BLACK;
		  }
		  if(piece[manX][manY]==okpiece)
		  {
			  
		  piece[manX][manY]=0;  //  将悔棋的棋子置为0
              
		  
		  }
		  break;
	  //  C控制保存残局
	  case 'c':
		  {
		  for(int k=0;k<=(GRID_N-1);k++)
	{
	   for(int l=0;l<=(GRID_N-1);l++)
	   {
		   oldpiece[k][l]=piece[k][l];
	   
	   }
	
	}
		  break;
		  }
	  //  V控制恢复残局
	  case 'v':
          {
		  for(int k=0;k<=(GRID_N-1);k++)
	{
	   for(int l=0;l<=(GRID_N-1);l++)
	   {
		   piece[k][l]=oldpiece[k][l];
	   
	   }
	
	}
		  break;
		  }

          break;
	  case ' ':  //  按空格键下棋
          if(piece[manX][manY]!=CH_EMPTY)
		  {
		      break;
		  }  //  不为0则不允许下棋
		  piece[manX][manY]=okpiece;//  存储当前棋子颜色

		  //  将颜色更改为下一执子方颜色
		  if(okpiece==CH_BLACK)
		  {
		      okpiece=CH_WHITE;
		  }
		  else
		  {
		      okpiece=CH_BLACK;
		  }
          break;
	  }
	}
	

}

//返回当前棋子的值，若值为1，代表黑棋胜，若值为2，代表白棋胜
void iswin()
{
	int i, j, m;
	for (i = 0; i < GRID_N; i++) {
		for (j = 0; j < GRID_N; j++) {
			if (piece[i][j] != 0)
			{
 
            //  (-)横着连成五子
		    if (j < GRID_N - 4)
				if (piece[i][j] == piece[i][j + 1] && piece[i][j] ==      
                        piece[i][j + 2]
				        && piece[i][j] == piece[i][j + 3] && piece[i][j] 
                        == piece[i][j + 4])
					m = piece[i][j];
		
 
            //  (|)竖着连
			if (i < GRID_N - 4)
				if (piece[i][j] == piece[i + 1][j] && piece[i][j] == 
                        piece[i + 2][j]
				        && piece[i][j] == piece[i + 3][j] && piece[i][j] 
                        == piece[i + 4][j])
					m = piece[i][j];
	
 
            //  (\)左斜连
			if (i < GRID_N - 4 && j < GRID_N - 4)
				if (piece[i][j] == piece[i + 1][j + 1] && piece[i][j] == 
                        piece[i + 2][j + 2]
				        && piece[i][j] == piece[i + 3][j + 3] && piece[i] 
                        [j] == piece[i + 4][j + 4])
					m = piece[i][j];
		
 
            //  (/)右斜连
			if (i < GRID_N - 4 && j > 4)                  
				if (piece[i][j] == piece[i + 1][j - 1] && piece[i][j] == 
                        piece[i + 2][j - 2]
				        && piece[i][j] == piece[i + 3][j - 3] && piece[i] 
                        [j] == piece[i + 4][j - 4])
					m = piece[i][j];
			
			}
		}
	}
    //  判断输赢并绘制输赢图片
	if(m == 1) 
	{
	    putimage(30,30,&pic_heisheng);
	}
	else if(m == 2)
	{
	   	putimage(30,30,&pic_baisheng);
	}
}

//黑棋禁手判断
void jinshou()
{
	int i, j, m , sansan;
	sansan = 0;
	//  遍历棋盘每个合法位置寻找禁手情况
	for (i = 0; i < GRID_N; i++) {
		for (j = 0; j < GRID_N; j++) {
			if (piece[i][j] == CH_BLACK)
			{
            //长连
            //  (-)横着连
			if (j < GRID_N - 5)
				if (piece[i][j] == piece[i][j + 1] && piece[i][j] ==      
                        piece[i][j + 2]
				        && piece[i][j] == piece[i][j + 4] && piece[i][j] 
                        == piece[i][j + 5])
					m = piece[i][j];
			if (j < GRID_N - 5)
				if (piece[i][j] == piece[i][j + 1] && piece[i][j] ==      
                        piece[i][j + 3]
				        && piece[i][j] == piece[i][j + 4] && piece[i][j] 
                        == piece[i][j + 5])
					m = piece[i][j];
 
 
            //  (|)竖着连
			if (i < GRID_N - 5)
				if (piece[i][j] == piece[i + 1][j] && piece[i][j] == 
                        piece[i + 2][j]
				        && piece[i][j] == piece[i + 4][j] && piece[i][j] 
                        == piece[i + 5][j])
					m = piece[i][j];
			if (i < GRID_N - 5)
				if (piece[i][j] == piece[i + 1][j] && piece[i][j] == 
                        piece[i + 3][j]
				        && piece[i][j] == piece[i + 4][j] && piece[i][j] 
                        == piece[i + 5][j])
					m = piece[i][j];
 
            //  (\)左斜连
			if (i < GRID_N - 5 && j < GRID_N - 5)
				if (piece[i][j] == piece[i + 1][j + 1] && piece[i][j] == 
                        piece[i + 2][j + 2]
				        && piece[i][j] == piece[i + 4][j + 4] && piece[i] 
                        [j] == piece[i + 5][j + 5])
					m = piece[i][j];
			if (i < GRID_N - 5 && j < GRID_N - 5)
				if (piece[i][j] == piece[i + 1][j + 1] && piece[i][j] == 
                        piece[i + 3][j + 3]
				        && piece[i][j] == piece[i + 4][j + 4] && piece[i] 
                        [j] == piece[i + 5][j + 5])
					m = piece[i][j];
 
            //  (/)右斜连
			if (i < GRID_N - 5 && j > 5)                  
				if (piece[i][j] == piece[i + 1][j - 1] && piece[i][j] == 
                        piece[i + 2][j - 2]
				        && piece[i][j] == piece[i + 4][j - 4] && piece[i] 
                        [j] == piece[i + 5][j - 5])
					m = piece[i][j];
			if (i < GRID_N - 5 && j > 5)                  
				if (piece[i][j] == piece[i + 1][j - 1] && piece[i][j] == 
                        piece[i + 3][j - 3]
				        && piece[i][j] == piece[i + 4][j - 4] && piece[i] 
                        [j] == piece[i + 5][j - 5])
					m = piece[i][j];
			}

			//  三三
			if(piece[i][j] == CH_BLACK && i>1 && i<13 && j>1 && j <13)
			{
				if(piece[i-1][j] == piece[i][j] && piece[i-2][j] == piece[i][j]){sansan++;}
				if(piece[i+1][j] == piece[i][j] && piece[i+2][j] == piece[i][j]){sansan++;}
				if(piece[i][j+1] == piece[i][j] && piece[i][j+2] == piece[i][j]){sansan++;}
				if(piece[i][j-1] == piece[i][j] && piece[i][j-2] == piece[i][j]){sansan++;}
				if(piece[i-1][j-1] == piece[i][j] && piece[i-2][j-2] == piece[i][j]){sansan++;}
				if(piece[i+1][j+1] == piece[i][j] && piece[i+2][j+2] == piece[i][j]){sansan++;}
				if(piece[i-1][j+1] == piece[i][j] && piece[i-2][j+2] == piece[i][j]){sansan++;}
				if(piece[i+1][j-1] == piece[i][j] && piece[i+2][j-2] == piece[i][j]){sansan++;}
				if(sansan >= 2) 
				{
	               putimage(30,30,&pic_baisheng);
				}
				else{sansan = 0;}
			 
			}

	if(m == 1) 
	{
	    putimage(30,30,&pic_baisheng);
	}
	
		}
	}
}


void main()
{
    //  先加载资源再进行游戏
	loadimages();
	controlman();
	getch();

}