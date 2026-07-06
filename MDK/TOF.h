#ifndef __TOF_H
#define __TOF_H

#include "headfile.h"

#define HEADER 0xAA							/* 起始符 */
#define device_address 0x00     /* 设备地址 */
#define chunk_offset 0x00       /* 偏移地址命令 */
#define PACK_GET_DISTANCE 0x02 	/* 获取测量数据命令 */
#define PACK_RESET_SYSTEM 0x0D 	/* 复位命令 */
#define PACK_STOP 0x0F 				  /* 停止测量数据传输命令 */
#define PACK_ACK 0x10           /* 应答码命令 */
#define PACK_VERSION 0x14       /* 获取传感器信息命令 */



extern uint16 receive_cnt;
extern uint8 confidence;
extern uint16 distance,noise,reftof;
extern uint32 peak,intg;


typedef struct {
	int16 distance;  						/* 距离数据：测量目标距离单位 mm */
	uint16 noise;		 						/* 环境噪声：当前测量环境下的外部环境噪声，越大说明噪声越大 */
	uint32 peak;								/* 接收强度信息：测量目标反射回的光强度 */
	uint8 confidence;						/* 置信度：由环境噪声和接收强度信息融合后的测量点的可信度 */
	uint32 intg;     						/* 积分次数：当前传感器测量的积分次数 */
	int16 reftof;   						/* 温度表征值：测量芯片内部温度变化表征值，只是一个温度变化量无法与真实温度对应 */
}LidarPointTypedef;

struct AckResultData{
	uint8 ack_cmd_id;						/* 答复的命令 id */
	uint8 result; 							/* 1表示成功,0表示失败 */
};

struct LiManuConfig
{
	uint32 version; 						/* 软件版本号 */
	uint32 hardware_version; 		/* 硬件版本号 */
	uint32 manufacture_date; 		/* 生产日期 */
	uint32 manufacture_time; 		/* 生产时间 */
	uint32 id1; 								/* 设备 id1 */
	uint32 id2; 								/* 设备 id2 */
	uint32 id3; 								/* 设备 id3 */
	uint8 sn[8]; 								/* sn */
	uint16 pitch_angle[4]; 			/* 角度信息 */
	uint16 blind_area[2]; 			/* 盲区信息 */
	uint32 frequence; 					/* 数据点频 */
};



void Data_Handler(void);
void Tof_Handler(uint8 temp_data);
#endif
