#ifndef NetworkTransServiceLibnetHead
#define NetworkTransServiceLibnetHead



#ifdef LIBNET_EXPORTS
#define LIBNET_API __declspec(dllexport)
#else
#define LIBNET_API __declspec(dllimport)
#endif




#define MAX_FILES_NUMBER  5    /////////表示一次性发送的文件最大个数

#define Max_FullPath_Length 256         /////////表示文件发送的最大全路径长度。建议发送文件时，全路径长度不要过长。


/****************************************************************************
					 一体化五层安全防护体系下的新网络接口
****************************************************************************/


/******************************普通回调函数参数说明***************************
* (输出参数)src_ip		用户报文的来源ip地址,形如"a.b.c.d";
* (输出参数)src_entity	用户报文的来源实体标识，(当所收报文为控制报文时，此项被置为零)
* (输出参数)rx_buf		接收到的用户报文；
* (输出参数)rx_len		接收到的用户报文的长度；
* (输出参数)m_flag		接收到的用户报文的类型；
                        m_flag＝0，接收到的用户报文为短数据报文(长度小于1K)；
						m_flag＝1，接收到的用户报文为长报文(长度大于1K小于64K)或TCP报文;
						m_flag＝2，接收到的用户报文为控制报文.

 该回调与初始化函数_4908_Init配合使用
************************************************************************/
typedef short int ( __stdcall * _4908_GET_MSG)( char * src_ip,unsigned short int src_entity,
											 char *rx_buf, unsigned short int rx_len,
											 unsigned short int m_flag);






/*******************************新增回调函数******************
该回调为新增回调，多了一个参数 LocalRcvEnity: 表示本地接收的实体号，它的顺序排在参数列表的倒数第2个位置，请注意

该回调与初始化函数_4908_Init_Add 配合使用


*************************************************************/
typedef short int ( __stdcall * _4908_GET_MSG_Add)( char * src_ip,unsigned short int src_entity,
											   char *rx_buf, unsigned short int rx_len,unsigned short int LocalRcvEnity,unsigned short int m_flag);



/**************************长报文及文件同传时的回调函数参数说明*******************
*(输出参数)SrcTranIP:发送端传输服务器IP地址
*(输出参数)SrcAppIP:发送端应用IP地址
*(输出参数)SrcAppEntity:发送端应用实体号
*(输出参数)RcvGram:接收到的普通报文
*(输出参数)RcvGramLen：接收到的普通报文长度
*(输出参数)FileNum:接收到的文件个数
*(输出参数)FilePath:接收到的文件全路径的地址
*(输出参数)FilePathLen：接收到的文件全路径长度的地址
*(输出参数)m_flag：标志位
m_flag=0: 端到端传输模式，没有接收到普通报文，也没有接收到文件。也就是说，发送方这次发送的普通报文长度为0，文件个数也为0。
m_flag=1: 端到端传输模式，只接收到普通报文
m_flag=2: 端到端传输模式，只接收到文件
m_flag=3: 端到端传输模式，接收到普通报文和文件
m_flag=4: 跨越传输服务器模式，没有接收到普通报文，也没有接收到文件。也就是说，发送方这次发送的普通报文长度为0，文件个数也为0。
m_flag=5: 跨越传输服务器模式，只接收到普通报文
m_flag=6: 跨越传输服务器模式，只接收到文件
m_flag=7: 跨越传输服务器模式，接收到普通报文和文件
**********************************************************************************/
typedef short int ( __stdcall *_4908_GET_LgFile)(char *SrcTranIP,char *SrcAppIP,unsigned short SrcAppEntity,
													  char *RcvGram, unsigned short RcvGramLen,
													  unsigned char FileNum,char (*FilePath)[Max_FullPath_Length],unsigned char *FilePathLen,
													  unsigned short int m_flag); 

/******************************初始化应用实体*****************************
* (输入参数)user_id		    用户的实体标识(定义见《实时信息交换格式约定》)；
* (输入参数)callback_func	处理用户报文的回调函数的地址；
* (输入参数)SrcAPPSerIp  	只有在一体化五层安全防护下,需要此参数,此参数为本地传输服务器的地址；
返回值定义格式:
	0    初始化成功；
	13   初始化失败,失败原因:实体号不能为零；
	11   初始化失败,失败原因:回调函数的地址不能为空；
	12   初始化失败,失败原因:与网络守护进程无法通信或者网络守护进程没有创建成功;
	4    初始化失败,失败原因:一个应用程序最多能够初始化10个实体号;

说明:实体号user_id不要超过65535,否则会被截断

     该函数对应的回调为 _4908_GET_MSG
     
     _4908_Init与_4908_Init_Add，二者只能选用一个，不能同时使用
************************************************************************/
extern "C" LIBNET_API
short int _4908_Init(unsigned short int user_id,_4908_GET_MSG callback_func,
					 char * SrcAPPSerIp=NULL);




/************************新增初始化应用实体****************************************
该函数对应的回调为 _4908_GET_MSG_Add

_4908_Init与_4908_Init_Add，二者只能用一个，不能同时使用
*************************************************************************/
extern "C" LIBNET_API
short int _4908_Init_Add(unsigned short int user_id,_4908_GET_MSG_Add callback_func_add,
					 char * SrcAPPSerIp=NULL);



/*********************文件及长报文同传时的初始化************************************************
*(输入参数)user_id: 用户实体号
*(输入参数)callback_func: 长报文及文件同传时的回调函数
返回值：
    0  初始化成功
	1  实体没有调用_4908_Init进行初始化
	2  回调函数地址callback_func为NULL

说明:应用实体user_id如果要调用_4908_Init_LgFile的话，其(user_id)必须先完成_4908_Init的调用。
************************************************************************************************/
extern "C" LIBNET_API
short int _4908_Init_LgFile(unsigned short int user_id,_4908_GET_LgFile callback_func);
					 

/*******************************************************************************
函数功能：退出关闭 
user_id			(输入参数)		用户的实体标识(定义见《实时信息交换格式约定》)；
返回值定义格式:
	0    关闭成功;
	1    关闭失败	  
*******************************************************************************/
extern "C" LIBNET_API
short int _4908_Close(unsigned short int user_id);




/*******************************************************************************
说明:此条注释为旧版本
函数性质：共用函数
端口号：4001
函数功能：发送实时4908数据报文
* destIP		(输入参数)		端到端模式下，destIP为目的应用地址;
								跨越传输服务其模式下，destIP为目的传输服务器的地址。
  entity		(输入参数)		目的端实体标识符。
* buf			(输入参数)		包含用户报文的缓冲区的指针。
  buflen		(输入参数)		以字节为单位的用户报文长度。
  m_flag        (输入参数)		高字节表示是否需要应答:
									HIBYTE(m_flag)=0,无需应答;
									HIBYTE(m_flag)=1,需要应答.
								低字节表示传输模式:
									LOBYTE(m_flag)=0,端对端传输模式;
									LOBYTE(m_flag)=1,需要传输服务器进行转发的模式.
返回值定义格式:
	0    发送数据报文成功;
	5    发送数据报文失败,失败原因:数据报文发送缓冲区已满；
	30   发送数据报文失败,失败原因:初始化失败或者尚未初始化。

说明: a) buflen长度取值范围为1~65535，超出65535将会被截断，请注意判断；
      b) 跨传输服务器模式下需要用户自己根据GJB4908A标准完成用户区的打包工作。
*******************************************************************************/




/*******************************************************************************
说明: 以此注释为准
函数性质：共用函数
端口号：4001
函数功能：发送实时4908数据报文
* destIP		(输入参数)		端到端模式下，destIP为目的应用地址;
								跨越传输服务其模式下，destIP为目的传输服务器的地址。
  entity		(输入参数)		目的端实体标识符。
* buf			(输入参数)		包含用户报文的缓冲区的指针。
  buflen		(输入参数)		以字节为单位的用户报文长度。
  m_flag        (输入参数)		高字节表示是否需要应答以及是否需要分组:
									HIBYTE(m_flag)=0,  报文长度<=1024字节 (不分组), 无需应答,
									HIBYTE(m_flag)=1,  报文长度<=1024字节 (不分组), 需要应答

									HIBYTE(m_flag)=2,  报文长度 >1024字节 且 <= (29*1024) 字节 (不分组), 无需应答  考虑LOBYTE(m_flag)的影响

									HIBYTE(m_flag)=3,  报文长度 >1024字节 (分组),   无需应答  此时不考虑LOBYTE(m_flag)的影响
                                    HIBYTE(m_flag)=4,  报文长度 >1024字节 (分组),   需要应答  此时不考虑LOBYTE(m_flag)的影响
							
							  低字节表示传输模式:
									LOBYTE(m_flag)=0,端对端传输模式;
									LOBYTE(m_flag)=1,需要传输服务器进行转发的模式.
返回值定义格式:
	0    发送数据报文成功;
	5    发送数据报文失败,失败原因:数据报文发送缓冲区已满；
	30   发送数据报文失败,失败原因:初始化失败或者尚未初始化。

说明: a) buflen长度取值范围为1~65535，超出65535将会被截断，请注意判断；
      b) 跨传输服务器模式下需要用户自己根据GJB4908A标准完成用户区的打包工作。
*******************************************************************************/
extern "C" _declspec(dllexport)
unsigned short _4908_DSend_Data(char * destIP,unsigned short dst_entity,char* buf,
								unsigned short buflen,unsigned short int m_flag=0);





/*******************************************************************************
函数性质：共用函数
端口号：4002
函数功能：发送控制报文
* destIP		(输入参数)		m_flag＝0，destIP为目的应用地址;
								m_flag＝1，destIP为目的传输服务器的地址。
  entity		(输入参数)		目的端实体标识符。该参数预留。
* buf			(输入参数)		包含用户报文的缓冲区的指针。
  buflen		(输入参数)		以字节为单位的用户报文长度。
  m_flag        (输入参数)		表示传输模式:
									(m_flag)=0,端对端传输模式;
									(m_flag)=1,需要传输服务器进行转发的模式.
返回值定义格式
	0    发送位置控制报文成功;
	10   发送位置控制报文失败,失败原因:发送报文的长度不能大于1K；
	6    发送位置控制报文失败,失败原因:位置报文发送缓冲区已满；
	30   发送位置控制报文失败,失败原因:初始化失败或者尚未初始化。 
	36   发送位置报文失败，位置报文所填写的发送方实体号未完成初始化工作

说明: a)位置报文需要用户依据GJB4908协议完成报文的打包，且所填写的发送方实体号
        必须是已经完成初始化工作；
      b)位置报文属于控制报文，主要用于探测目的方是否在线；
	  c)位置报文会被投递给接收席位上的所有应用实体。
*******************************************************************************/
extern "C" _declspec(dllexport)
unsigned short _4908_DSend_Position(char * destIP,unsigned short dst_entity,char* buf,
									unsigned short buflen,unsigned short int m_flag=0);





/*******************************************************************************
函数性质：实时分发专用函数
端口号：4003
函数功能：发送显示报文
* destIP		(输入参数)		目的应用地址;
								
  entity		(输入参数)		目的端实体标识符。该参数预留。
* buf			(输入参数)		包含用户报文的缓冲区的指针。
  buflen		(输入参数)		以字节为单位的用户报文长度。
  m_flag        (输入参数)		置为零
								
返回值定义格式:
	0    发送显示报文成功;
	10   发送显示报文失败,失败原因:发送报文的长度不能大于1K；
	7    发送显示报文失败,失败原因:显示报文发送缓冲区已满；
	30   发送显示报文失败,失败原因:初始化失败或者尚未初始化。 

说明：显示报文属于控制报文，分发服务专用。它会被投递给接收席位上的所有应用实体。
*******************************************************************************/
extern "C" _declspec(dllexport)
unsigned short _4908_DSend_Show(char * destIP,unsigned short dst_entity,char* buf,
								unsigned short buflen,unsigned short int m_flag=0);





/*******************************************************************************
函数性质：实时分发专用函数
端口号：4004
函数功能：发送存储报文
* destIP		(输入参数)		destIP为目的应用地址;
								
  entity		(输入参数)		目的端实体标识符。
* buf			(输入参数)		包含用户报文的缓冲区的指针。
  buflen		(输入参数)		以字节为单位的用户报文长度。
  m_flag        (输入参数)		置为零
								
  返回值定义格式:
	0    发送存储报文成功;
	10   发送存储报文失败,失败原因:发送报文的长度过长；
	8    发送存储报文失败,失败原因:存储报文发送缓冲区已满；
	30   发送存储报文失败,失败原因:初始化失败或者尚未初始化。 

说明:存储报文是分发服务专用
*******************************************************************************/
extern "C" _declspec(dllexport)
unsigned short _4908_DSend_Store(char * destIP,unsigned short dst_entity,char* buf,
								 unsigned short buflen,unsigned short int m_flag=0);



/*********************端到端模式长报文的发送接口********************************
端口号：50000
函数功能：发送长报文
* destIP		(输入参数)		destIP为目的应用地址;					
  entity		(输入参数)		目的端实体标识符。
* buf			(输入参数)		包含用户报文的缓冲区的指针。
  buflen		(输入参数)		以字节为单位的用户报文长度。
  m_flag        (输入参数)		只能取为0(零),表示端到端模式
返回值定义格式:
	0    发送长报文成功;
	30   发送长报文失败,失败原因:初始化失败或者尚未初始化。
	10   发送报文长度过长

说明: a)单独发送长报文的长度buflen请限制在65505字节内。
      b)本接口为端到端发送接口，跨传输服务器模式请用接口NetGramFileSend
*******************************************************************************/
//一体化构件电磁发送接口 added:zhw
extern "C" __declspec(dllexport)
short int DC_NetSendMsg(char * destIP,unsigned short int dst_entity,char *buf, 
						unsigned short int buflen,unsigned short int m_flag=0);


/*********************文件及长报文同传时的发送接口(包括端到端模式和跨越传输服务器2种模式)***********
端口号: 50000
src_app_entity: 发送端应用的实体号
dest_trans_ip:  接收方传输服务器IP地址。端到端模式下，此项置为NULL
dest_app_ip: 接收方应用服务器IP地址
dst_app_entity:接收方应用的实体号
GramBuf: 发送的普通报文
GramBufLen: 发送的普通报文的长度
FilesCount:发送的文件个数
FilesName:发送的文件全路径数组
FilesNameLen:发送的文件全路径长度的数组
m_flag: 表示传输模式
   m_flag=0: 端到端传输模式
   m_flag=1: 跨越传输服服务器模式

返回值定义格式:
    0   发送成功
	39  目的IP地址为空
	40  跨越传输服务器模式下，目的传输服务器地址为NULL，或目的应用地址为NULL,或未初始化本地的传输服务器地址
	41  m_flg填写错误
	37  文件发送个数超过5个
	10  长报文发送长度过长
	30  实体未初始化
	42  录入的某个文件全路径为NULL
	38  录入的某个文件不存在或大小超过128M
	44  录入的某个文件长度地址为NULL
	43  当文件个数不为零时，文件组全路径或文件组长度地址为NULL
	2   发送缓冲区已满

 说明: a) 该接口既可用于端到端模式，也可以用于跨传输服务器模式；
       b) 单独一次发送的文件个数FilesCount不能超过5个。
*****************************************************************************************************/
extern "C" __declspec(dllexport)
short int NetGramFileSend(unsigned short src_app_entity,
						  char *dest_trans_ip,char *dest_app_ip,unsigned short dst_app_entity,
						  char *GramBuf,unsigned short GramBufLen, 
						  unsigned char FilesCount,char *FilesName[MAX_FILES_NUMBER],unsigned char FilesNameLen[MAX_FILES_NUMBER], 
						  unsigned short int m_flag=0);

						  
/*******************************************************************************
函数性质：实时分发专用函数
函数功能：注册实体默认接收的格式类型
  entity		(输入参数)		实体标识符。
  type			(输入参数)		注册该实体默认接收的格式类型。
  
返回值定义格式:
	0    注册成功;
	31   注册失败。
	
说明:当接收方注册了格式类型后，发送方只要指定报文格式类型，即便不指明接收实体号，
     接收方依然可以收到与注册格式类型相匹配的报文。
*******************************************************************************/
extern "C" __declspec(dllexport)
short int AddFormatTypes(unsigned short int entity,char type);


/*******************************************************************************
函数性质：实时分发专用函数
函数功能：删除实体默认接收的格式类型
  entity		(输入参数)		实体标识符。
  type			(输入参数)		删除该实体默认接收的格式类型。
  
返回值定义格式:
	0    删除成功;
	32   删除失败。 
*******************************************************************************/
extern "C" __declspec(dllexport)
short int DelFormatTypes(unsigned short int entity,char type);

/*******************************************************************************
函数功能：当单个应用需要初始化多个实体号的时候，需要填入源端实体号，发送数据报文
*******************************************************************************/
extern "C" _declspec(dllexport)
unsigned short _4908_DSend_Data_Ex(unsigned short src_entity,char * destIP,
								   unsigned short dst_entity,char* buf,
								   unsigned short buflen,unsigned short m_flag=0);

/*******************************************************************************
函数功能：当单个应用需要初始化多个实体号的时候，需要填入源端实体号，发送控制报文
*******************************************************************************/
extern "C" _declspec(dllexport)
unsigned short _4908_DSend_Position_Ex(unsigned short src_entity,char * destIP,
									   unsigned short dst_entity,char* buf,
									   unsigned short buflen,unsigned short m_flag=0);

/*******************************************************************************
函数功能：当单个应用需要初始化多个实体号的时候，需要填入源端实体号，发送显示报文
*******************************************************************************/
extern "C" _declspec(dllexport)
unsigned short _4908_DSend_Show_Ex(unsigned short src_entity,char * destIP,
								   unsigned short dst_entity,char* buf,
								   unsigned short buflen,unsigned short m_flag=0);

/*******************************************************************************
函数功能：当单个应用需要初始化多个实体号的时候，需要填入源端实体号，发送存储报文
*******************************************************************************/
extern "C" _declspec(dllexport)
unsigned short _4908_DSend_Store_Ex(unsigned short src_entity,char * destIP,
									unsigned short dst_entity,char* buf,
									unsigned short buflen,unsigned short m_flag=0);
/*******************************************************************************
函数功能：为少数报文提供优先传输的功能，不建议被经常使用
*******************************************************************************/
extern "C" _declspec(dllexport)
unsigned short _4908_DSend_High(unsigned short src_entity,char * ip_addr,
								unsigned short dst_entity,char* tx_buf,
								unsigned short msg_len,unsigned short int m_flag=0);


///for send to kj
extern "C" _declspec(dllexport)
unsigned short _4908_DSend_Data_Kj(char * destIP, unsigned short us_dstSysNum, unsigned short us_dstHostNum,unsigned short dst_entity,
	char* buf, unsigned short buflen,unsigned short int m_flag=0);

///for send to kj
extern "C" _declspec(dllexport)
unsigned short _4908_DSend_Data_Ex_Kj(unsigned short src_entity, char * destIP, unsigned short us_dstSysNum, unsigned short us_dstHostNum,	unsigned short dst_entity,
	char* buf, unsigned short buflen,unsigned short m_flag=0);


#endif

















