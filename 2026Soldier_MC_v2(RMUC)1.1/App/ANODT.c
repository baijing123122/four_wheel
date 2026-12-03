#include "ANODT.h"
#include "usart.h"
#include "mytype.h"

u8 DataToSend[100];
u8 tbuf[100];
uint8_t rbuf;
uint8_t DataGet[60];

void ReturnMessage(u16 _id,s32 _val)
{
	u8 _cnt = 0;
	DataToSend[_cnt++] = 0xAA;
	DataToSend[_cnt++] = 0XFF;
	DataToSend[_cnt++] = 0xE2;
	DataToSend[_cnt++] = 0;
	DataToSend[_cnt++] = BYTE0(_id);
	DataToSend[_cnt++] = BYTE1(_id);	
	DataToSend[_cnt++] = BYTE0(_val);
	DataToSend[_cnt++] = BYTE1(_val);
	DataToSend[_cnt++] = BYTE2(_val);
	DataToSend[_cnt++] = BYTE3(_val);
	
	DataToSend[3] =_cnt-4;
	u8 sc = 0;
	u8 ac = 0;
	for(int i=0; i < DataToSend[3]+4; i++)
	{
		sc += DataToSend[i]; //从帧头开始，对每一字节进行求和，直到DATA区结束
		ac += sc; //每一字节的求和操作，进行一次sumcheck的累加
	}
	DataToSend[_cnt++] = sc;
	DataToSend[_cnt++] = ac;

	for(int i=0;i<_cnt;i++)
	HAL_UART_Transmit(&huart1,&DataToSend[i],1,50);
} 

void ReturnCheck(u8 _id,u8 _sc,u8 _ac)//返回检验帧
{
	u8 _cnt = 0;
	DataToSend[_cnt++] = 0xAA;
	DataToSend[_cnt++] = 0XFF;
	DataToSend[_cnt++] = 0x00;
	DataToSend[_cnt++] = 0;
	DataToSend[_cnt++] = _id;
	DataToSend[_cnt++] = _sc;	
	DataToSend[_cnt++] = _ac;

	DataToSend[3] =_cnt-4;
	u8 sc = 0;
	u8 ac = 0;
	for(int i=0; i < DataToSend[3]+4; i++)
	{
		sc += DataToSend[i]; //从帧头开始，对每一字节进行求和，直到DATA区结束
		ac += sc; //每一字节的求和操作，进行一次sumcheck的累加
	}
	DataToSend[_cnt++] = sc;
	DataToSend[_cnt++] = ac;

	for(int i=0;i<_cnt;i++)
	HAL_UART_Transmit(&huart1,&DataToSend[i],1,50);
} 

void ANODT_Anl(void)
{
		u8 sc = 0;
		u8 ac = 0;
		//u8 _datalen = DataGet[3];
	
		for(int i=0; i < DataGet[3]+4; i++)
		{
			sc += DataGet[i]; //从帧头开始，对每一字节进行求和，直到DATA区结束
			ac += sc; //每一字节的求和操作，进行一次sumcheck的累加
		}
	//如果计算出的sumcheck和addcheck和接收到的check数据相等，代表校验通过，反之数据有误
	if(sc != DataGet[DataGet[3]+4] || ac != DataGet[DataGet[3]+5]) return; //校验不通过返回 
	if(DataGet[2]== 0xE1)//判断是否为读取帧 是则根据ID返回数据
	{
		u16 _id  = DataGet[4]+(u16)(DataGet[5]<<8);
		switch(_id)
		{
			case 0:ReturnMessage(_id,RxMassage.PidData[0].P*100);break;// i_a = *((uint32*)&RxMassage.PidData[0].P); f_b = *((float*)&i_a);
			case 1:ReturnMessage(_id,RxMassage.PidData[0].I*100);break;
			case 2:ReturnMessage(_id,RxMassage.PidData[0].D*100);break; 
			case 3:ReturnMessage(_id,RxMassage.PidData[1].P);break;
			case 4:ReturnMessage(_id,RxMassage.PidData[1].I);break;
			case 5:ReturnMessage(_id,RxMassage.PidData[1].D);break;  		
			case 6:ReturnMessage(_id,RxMassage.PidData[2].P);break;
			case 7:ReturnMessage(_id,RxMassage.PidData[2].I);break;
			case 8:ReturnMessage(_id,RxMassage.PidData[2].D);break;  		
			case 9:ReturnMessage(_id,RxMassage.PidData[3].P);break;
			case 10:ReturnMessage(_id,RxMassage.PidData[3].I);break;
			case 11:ReturnMessage(_id,RxMassage.PidData[3].D);break;  		
			
			default:{ReturnMessage(_id,0xffffffff);break;}
		}
	}
	if(DataGet[2]== 0xE2)//判断是否为写入帧 是则更新数据
	{
		u16 _id  = DataGet[4]+(u16)(DataGet[5]<<8);
		switch(_id)
		{
			case 0:{RxMassage.PidData[0].P =*(s32*)(&DataGet[6])/100.0;//((double)(*(s32*)(&DataGet[6])%100)*0.01+*(s32*)(&DataGet[6])/100)
							ReturnCheck(DataGet[2],DataGet[DataGet[3]+4],DataGet[DataGet[3]+5]);//协议规定 收到信息之后返回校验信息
							break;}
			case 1:{RxMassage.PidData[0].I = *(s32*)(&DataGet[6])/100.0;
							ReturnCheck(DataGet[2],DataGet[DataGet[3]+4],DataGet[DataGet[3]+5]);//协议规定 收到信息之后返回校验信息
							break;}
			case 2:{RxMassage.PidData[0].D = *(s32*)(&DataGet[6])/100.0;
							ReturnCheck(DataGet[2],DataGet[DataGet[3]+4],DataGet[DataGet[3]+5]);//协议规定 收到信息之后返回校验信息
							break;}
			case 3:{RxMassage.PidData[1].P = *(s32*)(&DataGet[6]);
							ReturnCheck(DataGet[2],DataGet[DataGet[3]+4],DataGet[DataGet[3]+5]);//协议规定 收到信息之后返回校验信息
							break;}
			case 4:{RxMassage.PidData[1].I = *(s32*)(&DataGet[6]);
							ReturnCheck(DataGet[2],DataGet[DataGet[3]+4],DataGet[DataGet[3]+5]);//协议规定 收到信息之后返回校验信息
							break;}
			case 5:{RxMassage.PidData[1].D = *(s32*)(&DataGet[6]);
							ReturnCheck(DataGet[2],DataGet[DataGet[3]+4],DataGet[DataGet[3]+5]);//协议规定 收到信息之后返回校验信息
							break;}
			case 6:{RxMassage.PidData[2].P = *(s32*)(&DataGet[6]);
							ReturnCheck(DataGet[2],DataGet[DataGet[3]+4],DataGet[DataGet[3]+5]);//协议规定 收到信息之后返回校验信息
							break;}
			case 7:{RxMassage.PidData[2].I = *(s32*)(&DataGet[6]);
							ReturnCheck(DataGet[2],DataGet[DataGet[3]+4],DataGet[DataGet[3]+5]);//协议规定 收到信息之后返回校验信息
							break;}
			case 8:{RxMassage.PidData[2].D = *(s32*)(&DataGet[6]);
							ReturnCheck(DataGet[2],DataGet[DataGet[3]+4],DataGet[DataGet[3]+5]);//协议规定 收到信息之后返回校验信息
							break;}
			case 9:{RxMassage.PidData[3].P = *(s32*)(&DataGet[6]);
							ReturnCheck(DataGet[2],DataGet[DataGet[3]+4],DataGet[DataGet[3]+5]);//协议规定 收到信息之后返回校验信息
							break;}
			case 10:{RxMassage.PidData[3].I = *(s32*)(&DataGet[6]);
							ReturnCheck(DataGet[2],DataGet[DataGet[3]+4],DataGet[DataGet[3]+5]);//协议规定 收到信息之后返回校验信息
							break;}
			case 11:{RxMassage.PidData[3].D = *(s32*)(&DataGet[6]);
							ReturnCheck(DataGet[2],DataGet[DataGet[3]+4],DataGet[DataGet[3]+5]);//协议规定 收到信息之后返回校验信息
							break;}
			default:break;

		}
	}

}


void ANOT_GetByte(uint8_t PData)
{
	static uint8_t _sta = 0;
	static uint8_t _datalen = 0;//协议数据长度
	static uint8_t _datacnt = 0;//已经接收到的数据长度
	
	if(_sta==0)
	{
		DataGet[0] = PData;
		_datalen = 0;
		_datacnt = 0; 
		if(PData==0xAA) _sta = 1;
	}
	else if(_sta==1)
	{
		DataGet[1] = PData;
		_sta=2;
	}
	else if(_sta==2)
	{
		DataGet[2] = PData;
		_sta=3;
	}
	else if(_sta==3)
	{
		if(PData>50)  _sta=0;
		else
		{
			_sta = 4;
			DataGet[3] = PData;
			_datalen = PData;
		}
	}
	else if(_sta==4)
	{
		DataGet[4+_datacnt++] = PData;
		if(_datacnt>=_datalen)_sta = 5;
	}
	else if(_sta==5)
	{
		DataGet[4+_datacnt++] = PData;
		_sta = 6;
	}
	else if(_sta==6)
	{
		DataGet[4+_datacnt++] = PData;
		_sta = 0;	
		ANODT_Anl();
	}
}

void ANOT_SendData1(int32_t motor1,int32_t motor2,int32_t motor3)
{
		
		int16_t _cnt = 0;
	
		tbuf[_cnt++]=0xAA;	
		tbuf[_cnt++]=0xFF;	
		tbuf[_cnt++]=0xF1;	
		tbuf[_cnt++]=12;
			
		tbuf[_cnt++]=BYTE0(motor1);
		tbuf[_cnt++]=BYTE1(motor1);
		tbuf[_cnt++]=BYTE2(motor1);
		tbuf[_cnt++]=BYTE3(motor1);
	
		tbuf[_cnt++]=BYTE0(motor2);
		tbuf[_cnt++]=BYTE1(motor2);
		tbuf[_cnt++]=BYTE2(motor2);
		tbuf[_cnt++]=BYTE3(motor2);
	
		tbuf[_cnt++]=BYTE0(motor3);
		tbuf[_cnt++]=BYTE1(motor3);
		tbuf[_cnt++]=BYTE2(motor3);
		tbuf[_cnt++]=BYTE3(motor3);
		
		u8 sumcheck = 0;
		u8 addcheck = 0;
		for(u8 i=0; i < tbuf[3]+4; i++)
		{
		sumcheck += tbuf[i]; //从帧头开始，对每一字节进行求和，直到DATA区结束
		addcheck += sumcheck; //每一字节的求和操作，进行一次sumcheck的累加
	}
//	//如果计算出的sumcheck和addcheck和接收到的check数据相等，代表校验通过，反之数据有误
//	if(sumcheck == send_buf[send_buf[3]+4] && addcheck == send_buf[send_buf[3]+5]) HAL_Delay(1);//校验通过
////	else return ; //校验失败
	tbuf[_cnt++] = sumcheck;
	tbuf[_cnt++] = addcheck;
		
	for(int i=0;i<_cnt;i++)
	HAL_UART_Transmit(&huart1,&tbuf[i],1,50);
}

void ANOT_SendData2(int32_t motor1,int32_t motor2,int32_t motor3)
{

		int16_t _cnt = 0;
	
		tbuf[_cnt++]=0xAA;	
		tbuf[_cnt++]=0xFF;	
		tbuf[_cnt++]=0xF2;	
		tbuf[_cnt++]=12;
			
		tbuf[_cnt++]=BYTE0(motor1);
		tbuf[_cnt++]=BYTE1(motor1);
		tbuf[_cnt++]=BYTE2(motor1);
		tbuf[_cnt++]=BYTE3(motor1);
	
		tbuf[_cnt++]=BYTE0(motor2);
		tbuf[_cnt++]=BYTE1(motor2);
		tbuf[_cnt++]=BYTE2(motor2);
		tbuf[_cnt++]=BYTE3(motor2);
	
		tbuf[_cnt++]=BYTE0(motor3);
		tbuf[_cnt++]=BYTE1(motor3);
		tbuf[_cnt++]=BYTE2(motor3);
		tbuf[_cnt++]=BYTE3(motor3);
		
		u8 sumcheck = 0;
		u8 addcheck = 0;
		for(u8 i=0; i < tbuf[3]+4; i++)
		{
		sumcheck += tbuf[i]; //从帧头开始，对每一字节进行求和，直到DATA区结束
		addcheck += sumcheck; //每一字节的求和操作，进行一次sumcheck的累加
	}
//	//如果计算出的sumcheck和addcheck和接收到的check数据相等，代表校验通过，反之数据有误
//	if(sumcheck == send_buf[send_buf[3]+4] && addcheck == send_buf[send_buf[3]+5]) HAL_Delay(1);//校验通过
////	else return ; //校验失败
	tbuf[_cnt++] = sumcheck;
	tbuf[_cnt++] = addcheck;
		
	for(int i=0;i<_cnt;i++)
	HAL_UART_Transmit(&huart1,&tbuf[i],1,50);
}


rxMassage  RxMassage;

