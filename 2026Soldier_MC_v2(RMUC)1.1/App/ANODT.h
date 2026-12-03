#ifndef ANODT_h
#define ANODT_h

#include "main.h"

#define UpperControl    0//0不使用上位机调参模式  1使用上位机调参

#define BYTE0(dwTemp)  (*(char*)(&dwTemp))
#define BYTE1(dwTemp)  (*((char*)(&dwTemp) + 1))
#define BYTE2(dwTemp)  (*((char*)(&dwTemp) + 2))
#define BYTE3(dwTemp)  (*((char*)(&dwTemp) + 3))

typedef struct 
{
	double P;
	float I;
	double D;
}pidData;
typedef struct 
{	
	int8_t   LEN;
	int32_t  FLAG;
	pidData  PidData[5];
}rxMassage;

extern rxMassage  RxMassage;
void ANOT_SendData1(int32_t motor1,int32_t motor2,int32_t motor3);
void ANOT_SendData2(int32_t motor1,int32_t motor2,int32_t motor3);
extern void ANOT_GetByte(uint8_t PData);
extern  uint8_t rbuf;

#endif



