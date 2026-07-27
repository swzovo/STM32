#include "main.h"//主函数头文件

int main(void) 
{	
	SYS_Init();//系统初始化总函数
	while(1)   //主循环
	{
		MPU_Read();    //MPU6050数据读取
		DATA_Report(); //MPU6050数据上报
	}
}
/**
  * @brief  系统初始化总函数
  * @param  无
  * @retval 无
  */
void SYS_Init(void)
{
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);  //中断优先级分组函数
	delay_init();	    							 //延时函数初始化	  
	uart_init(115200);	 	                         //串口初始化为115200
//	LED_Init();		                               	 //初始化与LED连接的硬件接口
	OLED_Init();									 //OLED初始化
	MPU_Init();	                                     //初始化MPU6050
	while(mpu_dmp_init())                            //初始化mpu_dmp库
 	{
		OLED_ShowString(1,1,"Failed");			 //显示字符串
		OLED_Clear();                              //刷新显存
		LED1 = !LED1;delay_ms(50);LED1 = !LED1;     //LED闪烁指示
		printf("Initialization failed！\r\n");		//串口初始化失败上报
		OLED_ShowString(1,1,"      ");          //显示字符串
		OLED_Clear();								//刷新显存
	}
	printf("Initialization successed！\r\n");		//串口初始化成功上报
	OLED_ShowString(2,1,"  OK!");				//显示字符串
	OLED_Clear();									//刷新显存
	delay_ms(999);									//延时初界面显示
	mpu6050.flag = 0;                               //采集成功标志位初始化
	mpu6050.speed = 0;								//上报速度初始化
}
/**
  * @brief  MPU6050数据读取函数
  * @param  无
  * @retval 无
  */
void MPU_Read(void)
{
	
	if(mpu_dmp_get_data(&pitch,&roll,&yaw)==0)//dmp处理得到数据，对返回值进行判断
	{ 
		temp=MPU_Get_Temperature();	                //得到温度值
		MPU_Get_Accelerometer(&aacx,&aacy,&aacz);	//得到加速度传感器数据
		MPU_Get_Gyroscope(&gyrox,&gyroy,&gyroz);	//得到陀螺仪数据
		mpu6050.speed++;                            //上报速度自加
		if(mpu6050.speed == 4)						//上报速度阈值设置
		{
			mpu6050.flag = 1;						//采集成功标志位设置为有效
			mpu6050.speed = 0;						//上报速度归零
		}	
	}
	else 											//采集不成功										
	{
		mpu6050.flag = 0;							//采集成功标志位设置为无效
	}	
}
/**
  * @brief  MPU6050数据上报
  * @param  无
  * @retval 无
  */
void DATA_Report(void)
{
    if (mpu6050.flag == 1) // 采集成功时
    {
        // 处理并报告 yaw 值
        temp = yaw * 10;
        if (temp < 0) {
            sprintf((char *)tmp_buf, "Yaw:-%d.%d", -temp / 10, -temp % 10); // 顺时针旋转为负
        } 
		else 
		{
            sprintf((char *)tmp_buf, "Yaw:%d.%d", temp / 10, temp % 10); // 逆时针旋转为正
        }
        OLED_ShowString(3, 1, (u8 *)tmp_buf); // 在OLED上显示yaw值
        OLED_Clear(); // 刷新OLED显示
//        printf("yaw:%d.%d\r\n", temp / 10, abs(temp % 10)); // 通过串口输出带符号的yaw

        mpu6050.flag = 0; // 重置采集成功标志位
    }
    else 
	{
        ; // 防卡死
    }
}
