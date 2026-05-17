#ifndef _FLIESVIEW_H_
#define _FLIESVIEW_H_

#include <graphics.h> //图形库头文件
#include <conio.h>
#include <stdio.h>
#include <windows.h>
#include <math.h>
#include "OpenGUI.h"

int r[3][4] = {{100, 30, 380, 110}, {100, 140, 380, 220}, {100, 250, 380, 330}};
// 加密、解密、退出三个按钮的矩形参数，从左到右依次为：左边横坐标，上边纵坐标，右边横坐标，下边横坐标

typedef struct
{
	char s[300];
	//存储文件名的字符数组
	int flag;
	//文件处理方式
	char pin[8];
	//存储密码的字符数组
}Files;

int botton(int x, int y) 
// 判断鼠标在按钮矩形内部的情况
{
	if (x > r[0][0] && x < r[0][2] && y > r[0][1] && y < r[0][3])
		return 1;
		// 如果鼠标在第一个按钮内部，返回1
	if (x > r[1][0] && x < r[1][2] && y > r[1][1] && y < r[1][3])
		return 2;
		// 如果鼠标在第二个按钮内部，返回2
	if (x > r[2][0] && x < r[2][2] && y > r[2][1] && y < r[2][3])
		return 3;
		// 如果鼠标在第三个按钮内部，返回3
	return 0;
	   // 如果鼠标不在按钮内部，返回0
}

Files View()
{
	Files Geo;
	int i, event = 0;
	//初始化文件数据
	Geo.flag=0;
	//初始化文件处理方式
	short win_width, win_height; 
	// 定义窗口的宽度和高度
	win_width = 480;
	win_height = 360;
	initgraph(win_width, win_height, EW_SHOWCONSOLE); 
	// 初始化窗口（黑屏）

	for (i = 0; i < 256; i += 5)					  
	// 逐渐变色的开启动画
	{
		setbkcolor(RGB(i, i, i));
		// 设置背景颜色
		cleardevice();
		// 清空窗口
		Sleep(3);
		// 延时3毫秒
	}

	RECT R1 = {r[0][0], r[0][1], r[0][2], r[0][3]};					   // 矩形指针R1
	RECT R2 = {r[1][0], r[1][1], r[1][2], r[1][3]};					   // 矩形指针R2
	RECT R3 = {r[2][0], r[2][1], r[2][2], r[2][3]};					   // 矩形指针R3
	LOGFONT f;														   // 字体样式指针
	gettextstyle(&f);												   // 获取字体样式
	strcpy(f.lfFaceName, _T("宋体"));								   // 设置字体为宋体
	f.lfQuality = ANTIALIASED_QUALITY;								   // 设置输出效果为抗锯齿
	settextstyle(&f);												   // 设置字体样式
	settextcolor(BLUE);												   // 定义颜色常量
	
	drawtext("加密文件(仅限英文名)", &R1, DT_CENTER | DT_VCENTER | DT_SINGLELINE); 
	// 在矩形区域R1内输入文字，水平居中，垂直居中，单行显示
	drawtext("解密文件(仅限英文名)", &R2, DT_CENTER | DT_VCENTER | DT_SINGLELINE); 
	// 在矩形区域R2内输入文字，水平居中，垂直居中，单行显示
	drawtext("退出程序", &R3, DT_CENTER | DT_VCENTER | DT_SINGLELINE); 
	// 在矩形区域R3内输入文字，水平居中，垂直居中，单行显示
	setlinecolor(BLUE);
	// 设置线条颜色
	rectangle(r[0][0], r[0][1], r[0][2], r[0][3]);
	// 画矩形（X1,Y1,X2,Y2），加密
	rectangle(r[1][0], r[1][1], r[1][2], r[1][3]);
	// 画矩形（X1,Y1,X2,Y2），解密
	rectangle(r[2][0], r[2][1], r[2][2], r[2][3]);
	// 画矩形（X1,Y1,X2,Y2），退出
	
	MOUSEMSG m; // 鼠标相关结构体

	while (true)
	// 无限循环，直到点击退出按钮或进行完成操作
	{
		m = GetMouseMsg(); 
		// 获取鼠标信息
		switch (m.uMsg)	   // 鼠标信息作为参数
		{
		case WM_MOUSEMOVE:	 
			// 鼠标移动参数
			setrop2(R2_NOT); 
			// 与背景色为相反色
			if (botton(m.x, m.y) != 0)
			// 如果鼠标在按钮内部，变色
			{
				if (event != botton(m.x, m.y))
				// 上次触发的按钮未被修正为原来的颜色
				{
					event = botton(m.x, m.y);														  
					 // 记录这一次触发的按钮
					fillrectangle(r[event - 1][0], r[event - 1][1], r[event - 1][2], r[event - 1][3]); 
					// 有框填充矩形变色（X1,Y1,X2,Y2）
				}
			}
			else
			{
				if (event != 0) 
				// 上次触发的按钮未被修正为原来的颜色
				{
					fillrectangle(r[event - 1][0], r[event - 1][1], r[event - 1][2], r[event - 1][3]); 
					// 两次同或变为原来颜色
					event = 0;
				}
			}
			break;
		case WM_LBUTTONDOWN:
			// 鼠标左键按下
			setrop2(R2_NOT); 
			// 与背景色为相反色
			switch (botton(m.x, m.y))
			// 判断鼠标在按钮内部的情况
			{
			case 1:
			//加密
				strcpy(Geo.s, GetFlies());
				// 弹出输入框，输入文件地址
				InputBox(Geo.pin, 10, "请输入8位数字密码",NULL,NULL,0,0,true);
				// 弹出输入框，输入密码
				FlushMouseMsgBuffer(); 
				// 单击事件后清空鼠标消息
				Geo.flag=1;
				break;
			case 2:
			//解密
				strcpy(Geo.s, GetFlies());
				// 弹出输入框，输入文件地址
				InputBox(Geo.pin, 10, "请输入8位数字密码",NULL,NULL,0,0,true);
				// 弹出输入框，输入密码
				FlushMouseMsgBuffer();
				// 单击事件后清空鼠标消息
				Geo.flag=2;
				break;
			case 3:
			//退出
				closegraph();
				Geo.flag=0;
				exit(0);
			default:
			//其他情况
				FlushMouseMsgBuffer();
				// 单击事件后清空鼠标消息
				Geo.flag=0;
				break;
			}	
			break;
		}
		if(Geo.flag!=0)
		{
			break;
			//如果文件处理方式不为0，即进行操作后，跳出循环
		}
	}

	if(Geo.flag==1&&strlen(Geo.s)!=0&&strlen(Geo.pin)!=0)
	//如果文件处理方式为1，即加密文件
	{
		cleardevice();
		//清空窗口
		drawtext("加密成功", &R2, DT_CENTER | DT_VCENTER | DT_SINGLELINE); 
		// 在矩形区域R2内输入文字，水平居中，垂直居中，单行显示
		Sleep(1500);
		//延时1.5秒
		closegraph();
		//关闭窗口
	}

	if(Geo.flag==2&&strlen(Geo.s)!=0&&strlen(Geo.pin)!=0)
	//如果文件处理方式为2，即解密文件
	{
		cleardevice();
		//清空窗口
		drawtext("解密成功", &R2, DT_CENTER | DT_VCENTER | DT_SINGLELINE); 
		// 在矩形区域R2内输入文字，水平居中，垂直居中，单行显示
		Sleep(1500);
		//延时1.5秒
		closegraph();
		//关闭窗口
	}

	if((Geo.flag==0)||(strlen(Geo.s)==0)||(strlen(Geo.pin)==0))
	//如果未输入文件地址或未输入密码或未选择操作
	{
		cleardevice();
		//清空窗口
		drawtext("操作失败，输入数据存在问题", &R2, DT_CENTER | DT_VCENTER | DT_SINGLELINE); 
		// 在矩形区域R2内输入文字，水平居中，垂直居中，单行显示
		Sleep(1500);
		//延时1.5秒
		closegraph();
		//关闭窗口
		exit(0);
		//退出程序
	}

	return Geo;
	//返回文件数据
}

#endif
