/* 版本说明
VERSION 2.4.3
在2.0版本的基础上修改，使同一台计算机的机器码统一
在2.2版本的基础上修改，增加了返回值“3”，未输入构件信息
在2.4版本的基础上修改，完善了获取机器特征值部分代码，win7下使用如有问题请在administrator用户下注册和使用, 
     增加试用期功能，若某构件标识尚未注册，在控制台运行 wreg.exe -try [构件标识]， 可对指定构件标识授权30天
*/
/*函数说明 
*/
#ifndef __REGLIB_H__
#define __REGLIB_H__

#define REGSTATE_SYS_TIME_BACK_DETECTED (-1)
#define REGSTATE_UNREG                   (0)
#define REGSTATE_REGED                   (1)
#define REGSTATE_PERMANENT               (2)
#define REGSTATE_INVALID_COMPONENT       (3)
#ifdef _WIN32

#pragma comment(lib, "netapi32.lib")
#ifdef _DEBUG

#pragma comment(lib, "reglib_d.lib")
#else
#pragma comment(lib, "reglib.lib")
#endif

#endif
#ifdef __cplusplus
extern "C" {
#endif 

/************************************************
函 数 名：GetCompRegState
功    能：获取注册状态和剩余授权天数
参    数：变量名         变量类型   I/O     描述
		  pComponentName  char*            应用调用时传入的构件信息字符串，建议用各专业的“实体号”，不可为空
          nRemainDays     int*             接收剩余授权天数的地址

返 回 值：2 永久授权； 1 已注册，nRemainDays表示剩余授权天数； 0 未注册； -1 检测到系统时间倒退；3 未输入构件信息
备    注：
更改描述：
************************************************/	
int GetCompRegState(char* pComponentName, int* pRemainDays);

/************************************************************************
 应用二次开发例子      
 
 #define MY_PROCESS "1001"
 int main(int arc, char* argv[])
 {
	 int nReg;
	 int nRemainDays;
	 nReg = GetCompRegState(MY_PROCESS, &nRemainDays);
	 switch(nReg)
	 {
	 case REGSTATE_INVALID_COMPONENT://未输入构件标识, nRemainDays的值无意义
		 printf("调用注册构件有误, 未输入构件标识，现在退出\n");
		 return 0;
		 break;
		 
	 case REGSTATE_PERMANENT://该构件已经永久授权
		 printf("构件%s 已授权\n", MY_PROCESS);
		 break;
		 
	 case REGSTATE_REGED:
		 if (nRemainDays > 0)//该构件已授权，当前时间在授权期限内，还能使用nRemainDays天
		 {
			 printf("构件%s 已授权\n", MY_PROCESS);
		 }
		 else//该构件已授权，但是当前时间已经超出授权期限
		 {
			 printf("构件%s 的授权期限已到，请联系构件供应方，现在退出\n", MY_PROCESS);
			 return 0;
		 }
		 break;
		 
	 case REGSTATE_UNREG://未授权
		 printf("构件%s 未授权，请联系构件供应方，现在退出\n", MY_PROCESS);
		 return 0;
		 
	 case REGSTATE_SYS_TIME_BACK_DETECTED://系统时间倒退
		 printf("检测到系统时间错误，请校正系统时间后重新启动构件%s, 现在退出\n", MY_PROCESS);
		 return 0;
		 break;
		 
	 default:
    	 break; 
	 }
	 return 1;
 }
************************************************************************/
	
#ifdef __cplusplus
}
#endif   //cplusplus


#endif
