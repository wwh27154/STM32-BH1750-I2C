#ifndef __BH1750_H
#define __BH1750_H
#include "sys.h"
#include "delay.h"

// BH1750 I2C从机地址配置与计算注释（依据BH1750数据手册文档4）
/*****************************************************************************************
* 1. 从机地址基础值来源（手册核心规则）
*    - 手册定义：BH1750有2种7位基础从机地址，由ADDR引脚电平决定
*      - ADDR引脚接低电平（ADDR='L'，≤0.3VCC）：基础地址 = 0x23（二进制0100011）
*      - ADDR引脚接高电平（ADDR='H'，≥0.7VCC）：基础地址 = 0x5C（二进制1011100）
*    - 代码配置：当前选择ADDR='L'，故基础地址为0x23
*****************************************************************************************/

/***************根据自己需求更改****************/
//BH1750引脚宏定义
#define      BH1750_GPIO_CLK                	RCC_APB2Periph_GPIOB
#define      BH1750_GPIO_PORT                 	GPIOB
#define      BH1750_SCL_GPIO_PIN            	GPIO_Pin_13
#define      BH1750_SDA_GPIO_PIN               	GPIO_Pin_12

#define IIC_SCL    PBout(13) //SCL
#define IIC_SDA    PBout(12) //SDA	 
#define READ_SDA   PBin(12)  //输入SDA 
#define ADDR 0x23//0100011 7位基础从机地址（对应ADDR='L'，手册定义的ADDR='L'时基础地址）
#define uchar unsigned char 
/*********************END**********************/


/*****************************************************************************************
* 2. I2C地址格式规则（手册要求）
*    - I2C通信需8位地址帧：前7位=基础从机地址，第8位=读写方向位
*    - 方向位规则：0=写操作（主机向从机发数据），1=读操作（主机从从机读数据）
*    - 计算逻辑：最终8位地址 = （7位基础地址 << 1） + 方向位
*****************************************************************************************/
// 写操作地址（BHAddWrite）计算：基础地址0x23左移1位（占前7位） + 写方向位0
// 计算过程：(0x23 << 1) + 0 = 0x46（二进制1000110），符合手册ADDR='L'时写地址规则
#define BHAddWrite     0x46      //从机地址+最后写方向位
// 读操作地址（BHAddRead）计算：基础地址0x23左移1位（占前7位） + 读方向位1
// 计算过程：(0x23 << 1) + 1 = 0x47（二进制1000111），符合手册ADDR='L'时读地址规则
#define BHAddRead      0x47      //从机地址+最后读方向位
/*****************************************************************************************
* 3. 备用配置（若需ADDR='H'，参考手册规则）
*    - 若ADDR引脚接高电平（ADDR='H'），需按以下地址配置，与手册ADDR='H'规则匹配
*    - 写操作地址：(0x5C << 1) + 0 = 0xB8（手册ADDR='H'写地址）
*    - 读操作地址：(0x5C << 1) + 1 = 0xB9（手册ADDR='H'读地址）
*****************************************************************************************/
// #define BHAddWrite     0xB8    // 备用：ADDR='H'时写地址（手册定义0x5C基础地址计算）
// #define BHAddRead      0xB9    // 备用：ADDR='H'时读地址（手册定义0x5C基础地址计算）


#define BHPowDown      0x00      //关闭模块
#define BHPowOn        0x01      //打开模块等待测量指令
#define BHReset        0x07      //重置数据寄存器值在PowerOn模式下有效
#define BHModeH1       0x10      //高分辨率 单位1lx 测量时间120ms
#define BHModeH2       0x11      //高分辨率模式2 单位0.5lx 测量时间120ms
#define BHModeL        0x13      //低分辨率 单位4lx 测量时间16ms
#define BHSigModeH     0x20      //一次高分辨率 测量 测量后模块转到 PowerDown模式
#define BHSigModeH2    0x21      //同上类似
#define BHSigModeL     0x23      // 上类似

void Single_Write_BH1750(uchar REG_Address);
void BH1750_Init(void);
void bh_data_send(u8 command);
u16 bh_data_read(void);

//IIC所有操作函数
void BH1750_IIC_Init(void);                //初始化IIC的IO口				 
void BH1750_IIC_Start(void);				//发送IIC开始信号
void BH1750_IIC_Stop(void);	  			//发送IIC停止信号
void BH1750_IIC_Send_Byte(u8 txd);			//IIC发送一个字节
u8 BH1750_IIC_Read_Byte(unsigned char ack);//IIC读取一个字节
u8 BH1750_IIC_Wait_Ack(void); 				//IIC等待ACK信号
void BH1750_IIC_Ack(void);					//IIC发送ACK信号
void BH1750_IIC_NAck(void);				//IIC不发送ACK信号

void BH1750_IIC_Write_One_Byte(u8 daddr,u8 addr,u8 data);
u8 BH1750_IIC_Read_One_Byte(u8 daddr,u8 addr);	

#endif
