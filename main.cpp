#include <QApplication>
#include "mainwindow.h"
#include <iostream>
#include <gts.h>
#include <string>
#include <thread>
#include <bitset>
#include <mutex>
#include <atomic>
// #include "stdafx.h" 

#include <cstdint>
#include <windows.h>
#include <conio.h>
short sRtn;
short Axes;
std::bitset<32> homeState;
std::mutex counter_mutex;
std::atomic<bool> running{true};
uint64_t inc = 0;



void keyBoardMonitor()
{
	bool lastState = false;
	while (running)
	{
		bool currentState = (GetAsyncKeyState(VK_UP) &0x8000) != 0;
		if (currentState and !lastState)
		{
			std::cout << "UP_key pressed\n";

		}
		else if ((GetAsyncKeyState(VK_DOWN) &0x8000) != 0)
		{
			move2(1,10,10);
		}
		lastState = currentState;
		Sleep(10);
		
	}



}

void pDebug(const char*m,short error)
{
	if (error)
	{
		std::cout << m << "-> " << error << std::endl;
	}
	else if (error == 0)
	{
		std::cout << m << "-> completed\n";
	}


}
void commandhandler(const char*m, short error)
{
	if (error)
	{
		std::cout << m << "-> " << error << std::endl;
	}
	else if (error == 0)
	{
		std::cout << m << "-> completed\n";
	}

}
short move(uint8_t AXIS,long step,long speed)
{

	if (AXIS == 0)
	{
		std::cout << "Invalid Axis\n";
		return 1;
	}
	TTrapPrm trap; 
	long sts; 
	double prfPos; 
	long pos;

	if (AXIS >= 3) 
	{
		sRtn = GT_LmtsOff(AXIS,1); 
		commandhandler("GT_LmtsOff", sRtn); 
	}
	else if ((AXIS == 1 or AXIS == 2))
	{
		sRtn = GT_LmtsOn(AXIS); 
		commandhandler("GT_LmtsOn", sRtn); 
	}
	// 清除各轴的报警和限位 
	sRtn = GT_ClrSts(AXIS); 
	commandhandler("GT_ClrSts", sRtn); 
	// 伺服使能 
	sRtn = GT_AxisOn(AXIS); 
	commandhandler("GT_AxisOn", sRtn); 
	// 位置清零 
	// sRtn = GT_ZeroPos(AXIS); 
	// commandhandler("GT_ZeroPos", sRtn); 
	// AXIS轴规划位置清零 
	// sRtn = GT_SetPrfPos(AXIS, 0); 
	// commandhandler("GT_SetPrfPos", sRtn); 
	// 将 AXIS 轴设为点位模式 
	sRtn = GT_PrfTrap(AXIS); 
	commandhandler("GT_PrfTrap", sRtn); 
	// 读取点位运动参数(需要读取所有运动参数到上位机变量) 
	sRtn = GT_GetTrapPrm(AXIS, &trap); 
	commandhandler("GT_GetTrapPrm", sRtn); 

	trap.acc = 0.25; 
	trap.dec = 0.125; 
	trap.smoothTime = 25; 
	// 设置点位运动参数 
	sRtn = GT_SetTrapPrm(AXIS, &trap); 
	commandhandler("GT_SetTrapPrm", sRtn); 
	// 设置AXIS 轴的目标位置 
	sRtn = GT_SetPos(AXIS, step); 
	commandhandler("GT_SetPos", sRtn); 
	// 设置AXIS轴的目标速度 
	sRtn = GT_SetVel(AXIS, speed); 
	commandhandler("GT_SetVel", sRtn); 
	// 启动AXIS轴的运动 
	sRtn = GT_Update(1<<(AXIS-1)); 
	commandhandler("GT_Update", sRtn); 
	do 
	{ 
	// 读取AXIS轴的状态 
	sRtn = GT_GetSts(AXIS, &sts); 
	// 读取AXIS轴的规划位置 
	sRtn = GT_GetPrfPos(AXIS, &prfPos); 
	printf("sts=0x%-10lxprfPos=%-10.1lf\n", sts, prfPos); 
	}while(sts&0x400); // 等待AXIS轴规划停止 
	return 0;

}
short move2(uint8_t AXIS,long step,long speed)
{

	if (AXIS == 0)
	{
		std::cout << "Invalid Axis\n";
		return 1;
	}
	TJogPrm  tjog;
	long sts; 
	double prfPos; 
	long pos;

	if (AXIS >= 3) 
	{
		sRtn = GT_LmtsOff(AXIS,1); 
		commandhandler("GT_LmtsOff", sRtn); 
	}
	else if ((AXIS == 1 or AXIS == 2))
	{
		sRtn = GT_LmtsOn(AXIS); 
		commandhandler("GT_LmtsOn", sRtn); 
	}
	// 清除各轴的报警和限位 
	sRtn = GT_ClrSts(AXIS); 
	commandhandler("GT_ClrSts", sRtn); 
	// 伺服使能 
	sRtn = GT_AxisOn(AXIS); 
	commandhandler("GT_AxisOn", sRtn); 
	// 位置清零 
	// sRtn = GT_ZeroPos(AXIS); 
	// commandhandler("GT_ZeroPos", sRtn); 
	// AXIS轴规划位置清零 
	// sRtn = GT_SetPrfPos(AXIS, 0); 
	// commandhandler("GT_SetPrfPos", sRtn); 
	// 将 AXIS 轴设为点位模式 
	sRtn = GT_PrfTrap(AXIS); 
	commandhandler("GT_PrfTrap", sRtn); 
	// 读取点位运动参数(需要读取所有运动参数到上位机变量) 
	sRtn = GT_GetJogPrm(AXIS, &tjog); 
	commandhandler("GT_GetTrapPrm", sRtn); 

	tjog.acc = 0.25; 
	tjog.dec = 0.125; 
	tjog.smooth = 25; 
	// 设置点位运动参数 
	sRtn = GT_SetJogPrm(AXIS, &tjog); 
	commandhandler("GT_SetTrapPrm", sRtn); 
	// 设置AXIS 轴的目标位置 
	sRtn = GT_SetPos(AXIS, step); 
	commandhandler("GT_SetPos", sRtn); 
	// 设置AXIS轴的目标速度 
	sRtn = GT_SetVel(AXIS, speed); 
	commandhandler("GT_SetVel", sRtn); 
	// 启动AXIS轴的运动 
	sRtn = GT_Update(1<<(AXIS-1)); 
	commandhandler("GT_Update", sRtn); 
	do 
	{ 
	// 读取AXIS轴的状态 
	sRtn = GT_GetSts(AXIS, &sts); 
	// 读取AXIS轴的规划位置 
	sRtn = GT_GetPrfPos(AXIS, &prfPos); 
	printf("sts=0x%-10lxprfPos=%-10.1lf\n", sts, prfPos); 
	}while(sts&0x400); // 等待AXIS轴规划停止 
	return 0;

}
int t(uint8_t gAxis)
{
	// std::cout << static_cast<unsigned int>(gAxis) << std::endl;
	if (gAxis == 0)
	{
		std::cout << "Invalid axis\n";
		return 1;
	}
	return 0;
}

short goHome(uint8_t gAxis)
{
	if (gAxis == 0)
	{
		std::cout << "Error code (1) -> Invalid Axis\n";
		return 1;
	}
	double prfPos;
  	THomeStatus tHomeSts; 
  	sRtn = GT_AlarmOff(gAxis); 
	commandhandler("GT_AlarmOff", sRtn); 
 
 	sRtn = GT_LmtsOn(gAxis,1);  
	commandhandler("GT_LmtsOn", sRtn);




	unsigned short sValue; 
	// 初始化使所有位都为0 
	sValue = 0; 
	sValue |= 0 << 1; 
	sValue |= 0 << 3; 
	sValue |= 1 << 5; 
	sValue |= 1 << 7; 
	sValue |= 1 << 9; 
	sValue |= 1 << 11; 
  	sRtn = GT_LmtSns(sValue);        //限位为低电平触发（按实际情况设置） 
      	commandhandler("GT_LmtSns", sRtn);
 
  	sRtn = GT_ClrSts(gAxis); 
	commandhandler("GT_ClrSts", sRtn);
  	sRtn = GT_ZeroPos(gAxis); 
	commandhandler("GT_ZeroPos", sRtn);
  	sRtn = GT_AxisOn(gAxis);      //必须使能轴 
	commandhandler("GT_AxisOn", sRtn);
  	//设置Smart Home回原点参数 
  	THomePrm tHomePrm; 
  	sRtn = GT_GetHomePrm(gAxis,&tHomePrm); 
	commandhandler("GT_GetHomePrm", sRtn);
  	tHomePrm.mode = 10; 
  	tHomePrm.moveDir = -1; 
 	tHomePrm.indexDir = -1; 
  	tHomePrm.edge = 1;  
 	tHomePrm.velHigh = 3; 
  	tHomePrm.velLow = 1; 
  	tHomePrm.acc = 0.1; 
  	tHomePrm.dec = 0.1; 
  	tHomePrm.searchHomeDistance = 200000; 
  	tHomePrm.searchIndexDistance = 30000; 
  	tHomePrm.escapeStep = 300; 
	if (gAxis >= 3)
		tHomePrm.homeOffset = 0;
	else
		tHomePrm.homeOffset = 100;
	
 
	sRtn = GT_GoHome(gAxis,&tHomePrm); 
	commandhandler("GT_GoHome", sRtn);         
	do 
	{ 
	//启动 Smart Home 回原点 
	sRtn = GT_GetHomeStatus(gAxis,&tHomeSts);  //获取回原点状态 
	// commandhandler("GT_GetHomeStatus", sRtn); 
	} while(tHomeSts.run);     

  	sRtn = GT_ZeroPos(gAxis); 
	commandhandler("GT_ZeroPos", sRtn);
	sRtn = GT_GetPrfPos(gAxis,&prfPos);
	commandhandler("GT_GetPrfPos",sRtn);

	if (gAxis >= 3)
	{
		move(gAxis,-300,25);
		sRtn = GT_GetPrfPos(gAxis,&prfPos);
		commandhandler("GT_GetPrfPos",sRtn);
		std::cout << "Axis-> " << static_cast<unsigned int>(gAxis) << " Position -> " << prfPos << std::endl;
	}
	else if (gAxis == 1 or gAxis == 2)
	{
		sRtn = GT_GetPrfPos(gAxis,&prfPos);
		commandhandler("GT_GetPrfPos",sRtn);
		std::cout << "Axis-> " << static_cast<unsigned int>(gAxis) << " Position -> " << prfPos << std::endl;
	}

	return 0;
}

void tAxis1()
{
	move(1,60000,25);
	
}
void tAxis2()
{
	move(2,40000,25);
	
}
void hAxis1()
{
	goHome(1);
	for (int i = 0; i <= 100; i++)
	{
		std::lock_guard<std::mutex> lock(counter_mutex);
		inc++;

	}
}
void hAxis2()
{
	goHome(2);
	for (int i = 0; i <= 100; i++)
	{
		std::lock_guard<std::mutex> lock(counter_mutex);
		inc++;

	}
	// while(1)
	// {
	// 	if (homeState.test(0))
	// 	{
	// 		std::cout << "In thread hAxis2\n";
	// 		break;
	// 	}
	// }
}
void init()
{
    
	sRtn = GT_Open();
	pDebug("GT_Open",sRtn);
	sRtn = GT_Reset();
	pDebug("GT_Reset",sRtn);

	sRtn = GT_SetCardNo(0);
	pDebug("GT_SetCardNo",sRtn);
	short num;
	sRtn = GT_GetCardNo(&num);
	pDebug("GT_GetCardNo",sRtn);
	sRtn = GT_LoadConfig((char*)"C:\\Users\\Administrator\\Documents\\qt6_6\\gts\\src\\GTS800-KINCOTO.cfg");
	pDebug("GT_LoadConfig",sRtn);

 
	std::cout << "card number-> " << num << std::endl;
}

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    init();
    MainWindow w;
    
    w.show();

    return a.exec();
}
