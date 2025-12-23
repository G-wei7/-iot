#include "stm32f10x.h"                  // Device header
#include "oled.h"
#include "adcx.h"
#include "sensormodules.h"
#include "dht11.h"
#include "key.h"
#include "tim2.h"
#include "flash.h"
#include "motor.h"
#include "pwm.h"
#include "usart.h"
#include "relay.h"
#include "usart3.h"	
#include "BH1750.h"
#include "fan.h"
#include "esp8266.h"
#include "onenet.h"
#include <stdio.h>

SensorModules sensorData;			//������ģ��Ľṹ�����
SensorThresholdValue Sensorthreshold;	//��������ֵ�ṹ�����
SystemState	systemState;	//ϵͳ״̬�ṹ�����

#define FLASH_START_ADDR	0x0801f000	//д�����ʼ��ַ
#define ESP8266_ONENET_INFO		"AT+CIPSTART=\"TCP\",\"mqtts.heclouds.com\",1883\r\n"

uint8_t oledPages = 1;	//ϵͳ��ʾҳ��

typedef enum 
{
	DISPLAY_PAGE1 = 1,
	SETTINGS_PAGE
} OLED_PAGES;

/**
  * @brief  ��ʾ�˵�1�Ĺ̶�����
  * @param  ��
  * @retval ��
  */
void OLED_Menu1(void)
{
	//��ʾ���¶ȣ�  C��
	OLED_ShowChinese(1,1,0);
	OLED_ShowChinese(1,2,2);
	OLED_ShowChar(1,5,':');
	OLED_ShowChar(1,8,'C');
	
	//��ʾ��ʪ��:   %��
	OLED_ShowChinese(1,5,1);
	OLED_ShowChinese(1,6,2);
	OLED_ShowChar(1,13,':');	
	OLED_ShowChar(1,16,'%');
	
	//��ʾ������ǿ�ȣ�  Lux��
	OLED_ShowChinese(2, 1, 3);
	OLED_ShowChinese(2, 2, 4);
	OLED_ShowChinese(2, 3, 5);
	OLED_ShowChinese(2, 4, 6);	
	OLED_ShowChar(2, 9, ':');
	OLED_ShowString(2,14,"Lux");
	
	//��ʾ������Ũ�ȣ�  ppm��
	OLED_ShowChinese(3, 1, 7);
	OLED_ShowChinese(3, 2, 8);
	OLED_ShowChinese(3, 3, 9);
	OLED_ShowChinese(3, 4, 10);	
	OLED_ShowChar(3, 9, ':');
	OLED_ShowString(3,13,"ppm");
	
	//��ʾ��ϵͳģʽ����
	OLED_ShowChinese(4, 1, 11);
	OLED_ShowChinese(4, 2, 12);
	OLED_ShowChinese(4, 3, 13);
	OLED_ShowChinese(4, 4, 14);	
	OLED_ShowChar(4, 9, ':');
}

/**
  * @brief  ��ʾ�˵�1�Ĵ���������
  * @param  ��
  * @retval ��
  */
void SensorDataDisplay1(void)
{
	//��ʾ�¶�����
	OLED_ShowNum(1, 6, sensorData.temp, 2);
	
	//��ʾʪ������
	OLED_ShowNum(1, 14, sensorData.humi, 2);
	
	//��ʾ����ǿ������
	OLED_ShowNum(2, 10, sensorData.lux, 4);	
	
	//��ʾ����Ũ������
	OLED_ShowNum(3, 10, sensorData.smoke, 3);	
	
	//��ʾϵͳ״̬����
	if (!systemState.mode)
	{
		OLED_ShowChinese(4, 6, 15);
		OLED_ShowChinese(4, 7, 16);		
	}
	else
	{
		OLED_ShowChinese(4, 6, 17);
		OLED_ShowChinese(4, 7, 18);		
		
	}
}

/**
  * @brief  ��ʾϵͳ��ֵ���ý���1
  * @param  ��
  * @retval ��
  */
void OLED_SetInterfacevoid(void)
{
	//��ʾ��������ֵ��
	OLED_ShowChinese(1, 2, 7);
	OLED_ShowChinese(1, 3, 8);	
	OLED_ShowChinese(1, 4, 21);
	OLED_ShowChinese(1, 5, 22);	
	OLED_ShowChar(1, 11, ':');

	//��ʾ���¶���ֵ��
	OLED_ShowChinese(2, 2, 0);
	OLED_ShowChinese(2, 3, 2);	
	OLED_ShowChinese(2, 4, 21);
	OLED_ShowChinese(2, 5, 22);	
	OLED_ShowChar(2, 11, ':');

	//��ʾ��ʪ����ֵ��
	OLED_ShowChinese(3, 2, 1);
	OLED_ShowChinese(3, 3, 2);	
	OLED_ShowChinese(3, 4, 21);
	OLED_ShowChinese(3, 5, 22);	
	OLED_ShowChar(3, 11, ':');
	
	//��ʾ��������ֵ��
	OLED_ShowChinese(4, 2, 3);
	OLED_ShowChinese(4, 3, 4);	
	OLED_ShowChinese(4, 4, 21);
	OLED_ShowChinese(4, 5, 22);	
	OLED_ShowChar(4, 11, ':');
	
	//��ʾ������ֵ��ֵ
	OLED_ShowNum(1, 12, Sensorthreshold.smokeValue, 3);
	
	//��ʾ�¶���ֵ��ֵ
	OLED_ShowNum(2, 12, Sensorthreshold.tempValue, 2);
	
	//��ʾʪ����ֵ��ֵ
	OLED_ShowNum(3, 12, Sensorthreshold.humiValue, 2);	
	
	//��ʾ������ֵ��ֵ
	OLED_ShowNum(4, 12, Sensorthreshold.luxValue, 4);
}



/**
  * @brief  ��¼��ֵ�����°�KEY1�Ĵ���
  * @param  ��
  * @retval ���ش���
  */
uint8_t SetSelection(void)
{
	static uint8_t count = 1;
	if(KeyNum == KEY_1)
	{
		KeyNum = 0;
		count++;
		if (count >= 5)
		{
			count = 1;
		}
	}
	return count;
}

/**
  * @brief  ��ʾ��ֵ�����ѡ�����
  * @param  num Ϊ��ʾ��λ��
  * @retval ��
  */
void OLED_Option(uint8_t num)
{
	switch(num)
	{
		case 1:	
			OLED_ShowChar(1,1,'>');
			OLED_ShowChar(2,1,' ');
			OLED_ShowChar(3,1,' ');
			OLED_ShowChar(4,1,' ');
			break;
		
		case 2:	
			OLED_ShowChar(1,1,' ');
			OLED_ShowChar(2,1,'>');
			OLED_ShowChar(3,1,' ');
			OLED_ShowChar(4,1,' ');
			break;
		
		case 3:	
			OLED_ShowChar(1,1,' ');
			OLED_ShowChar(2,1,' ');
			OLED_ShowChar(3,1,'>');
			OLED_ShowChar(4,1,' ');
			break;
		
		case 4:	
			OLED_ShowChar(1,1,' ');
			OLED_ShowChar(2,1,' ');
			OLED_ShowChar(3,1,' ');
			OLED_ShowChar(4,1,'>');
			break;

		default: 
			break;
	}
}

/**
  * @brief  ����ֵ����Ĵ�������ֵ�����޸�
  * @param  num Ϊ��ǰ�û���Ҫ���ĵĴ�������ֵλ��
  * @retval ��
  */
void ThresholdModification(uint8_t num)
{
	switch (num)
	{
		case 1:
			if (KeyNum == KEY_3)
			{
				KeyNum = 0;
				Sensorthreshold.smokeValue += 10;
				if (Sensorthreshold.smokeValue > 500)
				{
					Sensorthreshold.smokeValue = 0;
				}
			}
			else if (KeyNum == KEY_4)
			{
				KeyNum = 0;
				Sensorthreshold.smokeValue -= 10;
				if (Sensorthreshold.smokeValue > 500)
				{
					Sensorthreshold.smokeValue = 500;
				}				
			}
			break;
			
		case 2:
			if (KeyNum == KEY_3)
			{
				KeyNum = 0;
				Sensorthreshold.tempValue ++;
				if (Sensorthreshold.tempValue > 99)
				{
					Sensorthreshold.tempValue = 0;
				}
			}
			else if (KeyNum == KEY_4)
			{
				KeyNum = 0;
				Sensorthreshold.tempValue --;
				if (Sensorthreshold.tempValue > 99)
				{
					Sensorthreshold.tempValue = 99;
				}				
			}
			break;
			
		case 3:
			if (KeyNum == KEY_3)
			{
				KeyNum = 0;
				Sensorthreshold.humiValue ++;
				if (Sensorthreshold.humiValue > 99)
				{
					Sensorthreshold.humiValue = 0;
				}
			}
			else if (KeyNum == KEY_4)
			{
				KeyNum = 0;
				Sensorthreshold.humiValue --;
				if (Sensorthreshold.humiValue > 99)
				{
					Sensorthreshold.humiValue = 99;
				}				
			}
			break;
			
		case 4:
			if (KeyNum == KEY_3)
			{
				KeyNum = 0;
				Sensorthreshold.luxValue += 10;
				if (Sensorthreshold.luxValue > 2000)
				{
					Sensorthreshold.luxValue = 0;
				}
			}
			else if (KeyNum == KEY_4)
			{
				KeyNum = 0;
				Sensorthreshold.luxValue -= 10;
				if (Sensorthreshold.luxValue > 2000)
				{
					Sensorthreshold.luxValue = 2000;
				}				
			}
			break;
					
		default: 
			break;		
	}
}

/**
  * @brief  ��ȡ����ģ������
  * @param  ��
  * @retval ��
  */
void SNR8016(void)
{
	if (Usart3_RxFlag == 1)
	{
		Usart3_RxFlag = 0;
		switch (Usart3_RxPacket[3])
		{
			/*���ƿ��ص�*/
			case 1:
				if (!systemState.mode)
				{
					if (Usart3_RxPacket[4])
					{
						ledluminance.ledDutyRatio = 100;
						
						TIM_SetCompare2(TIM1, ledluminance.ledDutyRatio);	//��������	
					}
					else
					{
						ledluminance.ledDutyRatio = 0;
						
						TIM_SetCompare2(TIM1, ledluminance.ledDutyRatio);					
					}
				}
				break;
				
			/*���ƿ��ط���*/
			case 2:
				if (!systemState.mode)
				{
					if (Usart3_RxPacket[4])
					{
						fanluminance.FanDutyRatio = 100;
						
						TIM_SetCompare3(TIM1, fanluminance.FanDutyRatio);	//���÷���
					}
					else
					{
						fanluminance.FanDutyRatio = 0;
						
						TIM_SetCompare3(TIM1, fanluminance.FanDutyRatio);				
					}
				}
				break;
				
			/*���ƴ�������*/
			case 3:
				if (!systemState.mode)
				{
					if (Usart3_RxPacket[4])
					{
						systemState.motorCommand.motorLocation = motorLocation_ON;
						systemState.motorCommand.motorAnterogradeFlag = SET;
						
					}
					else
					{
							systemState.motorCommand.motorLocation = motorLocation_OFF;
							systemState.motorCommand.motorReversalFlag = SET;
							
					}				
				}				
				break;
			
			/*����ϵͳģʽ*/
			case 4:
				if (Usart3_RxPacket[4])
				{
					systemState.mode = 1;
					
					Buzzer_OFF();	//�������ر�
					
					Relay_OFF();	//��ʪ���ر�
					
					
					systemState.motorCommand.motorLocation = motorLocation_OFF;
						
					
					fanluminance.FanDutyRatio = RESET;
					
					TIM_SetCompare3(TIM1, fanluminance.FanDutyRatio);	//���÷���	
					
					ledluminance.ledDutyRatio = RESET;
					
					TIM_SetCompare2(TIM1, ledluminance.ledDutyRatio);	//��������
							
				}
				else
				{
					systemState.mode = 0;
					
					Buzzer_OFF();	//�������ر�
					
					Relay_OFF();	//��ʪ���ر�
					
					
					systemState.motorCommand.motorLocation = motorLocation_OFF;
						
					
					fanluminance.FanDutyRatio = RESET;
					
					TIM_SetCompare3(TIM1, fanluminance.FanDutyRatio);//���÷���	
					
					ledluminance.ledDutyRatio = RESET;
					
					TIM_SetCompare2(TIM1, ledluminance.ledDutyRatio);//��������	
				}
				break;	

			/*����LED���ȵȼ�*/
			case 5:
				switch (Usart3_RxPacket[4])
				{
					case 0:
						ledluminance.ledDutyRatio = 0;
						
						TIM_SetCompare2(TIM1, ledluminance.ledDutyRatio);	//��������	
						break;
						
					case 1:
						ledluminance.ledDutyRatio = 10;
						
						TIM_SetCompare2(TIM1, ledluminance.ledDutyRatio);	
						break;

					case 2:
						ledluminance.ledDutyRatio = 20;
						
						TIM_SetCompare2(TIM1, ledluminance.ledDutyRatio);							
						break;

					case 3:
						ledluminance.ledDutyRatio = 30;
						
						TIM_SetCompare2(TIM1, ledluminance.ledDutyRatio);							
						break;

					case 4:
						ledluminance.ledDutyRatio = 40;
						
						TIM_SetCompare2(TIM1, ledluminance.ledDutyRatio);		   				
						break;

					case 5:
						ledluminance.ledDutyRatio = 50;
						
						TIM_SetCompare2(TIM1, ledluminance.ledDutyRatio);		   				
						break;

					case 6:
						ledluminance.ledDutyRatio = 60;
						
						TIM_SetCompare2(TIM1, ledluminance.ledDutyRatio);			   				
						break;

					case 7:
						ledluminance.ledDutyRatio = 70;
						
						TIM_SetCompare2(TIM1, ledluminance.ledDutyRatio);								
						break;

					case 8:
						ledluminance.ledDutyRatio = 80;
						
						TIM_SetCompare2(TIM1, ledluminance.ledDutyRatio);							
						break;

					case 9:
						ledluminance.ledDutyRatio = 90;
						
						TIM_SetCompare2(TIM1, ledluminance.ledDutyRatio);							
						break;

					case 10:
						ledluminance.ledDutyRatio = 100;
						
						TIM_SetCompare2(TIM1, ledluminance.ledDutyRatio);						
						break;

					default:
						break;
				}

				break;
				
			/*���Ʒ��ٵȼ�*/
			case 6:
				if (!systemState.mode)
				{
					switch (Usart3_RxPacket[4])
					{
						case 0:
							fanluminance.FanDutyRatio = 0;
							
							TIM_SetCompare3(TIM1, fanluminance.FanDutyRatio);	//���÷���		

							break;
							
						case 1:
							fanluminance.FanDutyRatio = 15;
							
							TIM_SetCompare3(TIM1, fanluminance.FanDutyRatio);
						
							break;

						case 2:
							fanluminance.FanDutyRatio = 20;
							
							TIM_SetCompare3(TIM1, fanluminance.FanDutyRatio);
						
							break;

						case 3:
							fanluminance.FanDutyRatio = 30;
							
							TIM_SetCompare3(TIM1, fanluminance.FanDutyRatio);
						
							break;

						case 4:
							fanluminance.FanDutyRatio = 40;
							
							TIM_SetCompare3(TIM1, fanluminance.FanDutyRatio);
						
							break;

						case 5:
							fanluminance.FanDutyRatio = 50;
							
							TIM_SetCompare3(TIM1, fanluminance.FanDutyRatio);
						
							break;

						case 6:
							fanluminance.FanDutyRatio = 60;
							
							TIM_SetCompare3(TIM1, fanluminance.FanDutyRatio);
						
							break;

						case 7:
							fanluminance.FanDutyRatio = 70;
							
							TIM_SetCompare3(TIM1, fanluminance.FanDutyRatio);
						
							break;

						case 8:
							fanluminance.FanDutyRatio = 80;
							
							TIM_SetCompare3(TIM1, fanluminance.FanDutyRatio);
						
							break;

						case 9:
							fanluminance.FanDutyRatio = 90;
							
							TIM_SetCompare3(TIM1, fanluminance.FanDutyRatio);
						
							break;

						case 10:
							fanluminance.FanDutyRatio = 100;
							
							TIM_SetCompare3(TIM1, fanluminance.FanDutyRatio);	
						
							break;

						default:
							break;
					}
				}
				break;
		
			/*���Ƽ�ʪ������*/
			case 7:
				if (!systemState.mode)
				{
					if (Usart3_RxPacket[4])
					{
						Relay_ON();	//��ʪ������
						
						
					}
					else
					{
						Relay_OFF();	//��ʪ���ر�
						
						
					}				
				}				
				break;
				
			default:
				break;
		}
	}
}

/**
  * @brief  ����������ɨ��
  * @param  ��
  * @retval ��
  */
void SensorScan(void)
{
	DHT11_Read_Data(&sensorData.humi, &sensorData.temp);
	Get_Average_MQ2_PPM(&sensorData.smoke);
	sensorData.lux = (uint16_t)bh_data_read();
}


int main(void)
{
	OLED_Init();
	DHT11_Init();
	Key_Init();
	MOTOR_Init();
	Buzzer_Init();
	Relay_Init();
	BH1750_Init();
	LED_Init();
	Fan_Init();
	
	ADCX_Init();
	Timer2_Init(9, 14398);
	Usart2_Init(115200);		//����2������ESP8266��
	Usart1_Init(115200);
	Uart3_Init();
	PWM_Init(100 - 1, 720 - 1);
	
	
	ESP8266_Init();
	
	printf("Connect MQTTs Server...\r\n");
	OLED_Clear(); OLED_ShowString(1,1,"Connect MQTTs Server...");
	while(ESP8266_SendCmd(ESP8266_ONENET_INFO, "CONNECT"))
		Delay_ms(500);
	
	printf("Connect MQTT Server Success\r\n");
	OLED_ShowString(1,4,"Connect MQTT Server Success"); Delay_ms(500);
	
	OLED_Clear(); OLED_ShowString(1,1,"Device login ...");
	while(OneNet_DevLink())			//����OneNET
	{
		ESP8266_SendCmd(ESP8266_ONENET_INFO, "CONNECT");
		Delay_ms(500);
	}
	
	  OneNET_Subscribe();
	
	Sensorthreshold.tempValue = FLASH_R(FLASH_START_ADDR);	//��ָ��ҳ�ĵ�ַ��FLASH
	Sensorthreshold.humiValue = FLASH_R(FLASH_START_ADDR+2);	//��ָ��ҳ�ĵ�ַ��FLASH
	Sensorthreshold.luxValue = FLASH_R(FLASH_START_ADDR+4);	//��ָ��ҳ�ĵ�ַ��FLASH
	Sensorthreshold.smokeValue = FLASH_R(FLASH_START_ADDR+6);	//��ָ��ҳ�ĵ�ַ��FLASH
	Sensorthreshold.flameValue = FLASH_R(FLASH_START_ADDR+8);	//��ָ��ҳ�ĵ�ַ��FLASH
	

	Delay_ms(1000);

	while (1)
	{
			
		SensorScan();	//��ȡ����������
		
		switch (oledPages)
		{
			case DISPLAY_PAGE1:
				OLED_Menu1();	//��ʾ��ҳ��1�̶���Ϣ
				SensorDataDisplay1();//��ʾ������1����
			
				/* �ֶ�ģʽ�°�������ִ���������� */
				if (!systemState.mode)
				{
					LED_PWM_KEY();	//LED��������
					Fan_PWM_KEY();	//���Ȱ�������
					
					/* �������Ʋ������������ */
					if(KeyNum == KEY_4 && systemState.motorCommand.motorLocation == motorLocation_OFF)
					{
						KeyNum = 0;
						systemState.motorCommand.motorAnterogradeFlag = 1;
					}
					else if ((KeyNum == KEY_4 && systemState.motorCommand.motorLocation == motorLocation_ON))
					{
						KeyNum = 0;
						systemState.motorCommand.motorReversalFlag = 1;
					}
				}
			
				/*��������ʱ�л�ģʽ*/
				if (KeyNum == KEY_1)
				{
					KeyNum = 0;
					systemState.mode = !systemState.mode;
					if (!systemState.mode)
					{
						Buzzer_OFF();
						Relay_OFF();
					}
				}
				
				/*��������ʱ������ֵ��ƽ���*/
				if (KeyNum == KEY_Long1)
				{
					KeyNum = 0;
					oledPages = SETTINGS_PAGE;
					OLED_Clear();
				}
				
				SNR8016();	//��������
				MotorOperation();	//�����������
				break;
				
			case SETTINGS_PAGE:
				
				OLED_Option(SetSelection());	//ʵ����ֵ����ҳ���ѡ����
				OLED_SetInterfacevoid();	//��ʾ��ֵ���ý���1�Ĺ̶�����
				ThresholdModification(SetSelection());	//ʵ����ֵ���ڹ���	
			
				//�ж��Ƿ��˳���ֵ���ý���
				if (KeyNum == KEY_2)
				{
					KeyNum = 0;
					oledPages = DISPLAY_PAGE1;
					OLED_Clear();	
					
					//�洢�޸ĵĴ�������ֵ��flash��	
					FLASH_W(FLASH_START_ADDR, Sensorthreshold.tempValue,Sensorthreshold.humiValue,
					Sensorthreshold.luxValue, Sensorthreshold.smokeValue, Sensorthreshold.flameValue);
				}
				break;
			default: break;
		}
			//�ϴ�onenet��ƽ̨
			 OneNet_SendData();
			

	}
}
