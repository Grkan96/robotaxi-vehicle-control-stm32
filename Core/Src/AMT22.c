/*
  AMT22.c - STM32 library for ATM22 series absolute encoders by CUI Devices.
  Created by Simone Di Blasi, December 2020.
*/

#include "AMT22.h"
#include "stm32f4xx_hal.h"
/* SPI commands */

#define AMT22_NOP       0x00
#define AMT22_RESET     0x60
#define AMT22_ZERO      0x70
#define AMT22_TURN      0xA0

#define RES12           12
#define RES14           14


void delay(TIM_HandleTypeDef *timer, uint32_t delayTime){
	uint16_t wait = delayTime * 42;
	__HAL_TIM_SET_COUNTER(timer, 0);
	while(__HAL_TIM_GET_COUNTER(timer) < wait){}
}


void setCSLine (GPIO_TypeDef* encoderPort, uint16_t encoderPin, GPIO_PinState csLine)
{
	HAL_GPIO_WritePin(encoderPort, encoderPin, csLine);
}

int spiWriteRead(SPI_HandleTypeDef *hspi, uint8_t sendByte, GPIO_TypeDef* encoderPort, uint16_t encoderPin, uint8_t releaseLine, TIM_HandleTypeDef *timer)
{
  uint8_t data;
  
  //setCSLine(encoderPort, encoderPin , GPIO_PIN_RESET);
  HAL_GPIO_WritePin(encoderPort, encoderPin, GPIO_PIN_RESET);

  delay(timer, 6);
  
  HAL_SPI_TransmitReceive(hspi, &sendByte,&data, 1, 100);

  delay(timer, 6); // Tr süresi
  if(releaseLine == 1)
  {
	  HAL_GPIO_WritePin(encoderPort, encoderPin, GPIO_PIN_SET);
  }
  else
  {
	  HAL_GPIO_WritePin(encoderPort, encoderPin, GPIO_PIN_RESET);
  }
  
  //setCSLine(encoderPort, encoderPin, releaseLine);

  return data;
}



int getPositionSPI(SPI_HandleTypeDef *hspi, GPIO_TypeDef* encoderPort, uint16_t encoderPin, uint8_t resolution, TIM_HandleTypeDef *timer)
{
  int currentPosition;
  int binaryArray[16];

  currentPosition = spiWriteRead(hspi,AMT22_NOP, encoderPort, encoderPin, 0, timer) << 8;

  delay(timer, 6);

  currentPosition |= spiWriteRead(hspi,AMT22_NOP, encoderPort, encoderPin, 1, timer);

  for(int i = 0; i < 16; i++) binaryArray[i] = (0x01) & (currentPosition >> (i));

  if ((binaryArray[15] == !(binaryArray[13] ^ binaryArray[11] ^ binaryArray[9] ^ binaryArray[7] ^ binaryArray[5] ^ binaryArray[3] ^ binaryArray[1]))
          && (binaryArray[14] == !(binaryArray[12] ^ binaryArray[10] ^ binaryArray[8] ^ binaryArray[6] ^ binaryArray[4] ^ binaryArray[2] ^ binaryArray[0])))
    {
      currentPosition &= 0x3FFF;
    }
  else
  {
    currentPosition = 0xFFFF;    // error
  }

  if ((resolution == RES12) && (currentPosition != 0xFFFF)) currentPosition = currentPosition >> 2;

  return currentPosition;
}


int getTurnSPI(SPI_HandleTypeDef *hspi, GPIO_TypeDef* encoderPort, uint16_t encoderPin, uint8_t resolution, TIM_HandleTypeDef *timer)
{  // 0x00(1) 0xA0(2) 0x00(3) 0x00(4)    ilk 2 byte da açıyı döndürür. son iki bytda tur değeri
   // bir yönde 5 tur giderse bi tur geri gelirken 14. bit aynıdır.
   // güc kesilip tekrar verildiğinde tur değerini sıfırlar.(power cyles)
	int currentPosition;
	int TurnNumber;
	int binaryArray[16];

    currentPosition = spiWriteRead(hspi,AMT22_NOP, encoderPort, encoderPin, 0, timer) << 8;   // 1
    delay(timer, 6);
    currentPosition |= spiWriteRead(hspi,AMT22_TURN                                           // 2
    		, encoderPort, encoderPin, 0, timer);
    delay(timer, 6);

    TurnNumber = spiWriteRead(hspi,AMT22_NOP, encoderPort, encoderPin, 0, timer) << 8;         // 3
    delay(timer, 6);
    TurnNumber |= spiWriteRead(hspi,AMT22_NOP, encoderPort, encoderPin, 1, timer);             // 4

   for(int i = 0; i < 16; i++) binaryArray[i] = (0x01) & (TurnNumber >> (i));

    if ((binaryArray[15] == !(binaryArray[13] ^ binaryArray[11] ^ binaryArray[9] ^ binaryArray[7] ^ binaryArray[5] ^ binaryArray[3] ^ binaryArray[1]))
             && (binaryArray[14] == !(binaryArray[12] ^ binaryArray[10] ^ binaryArray[8] ^ binaryArray[6] ^ binaryArray[4] ^ binaryArray[2] ^ binaryArray[0])))
       {
         TurnNumber &= 0x3FFF;
       }
    else
     {
       TurnNumber = 0xFFFF;    // error
     }
    (void)currentPosition;   // position bytes are clocked out but only the turn count is used
    if( (TurnNumber>>13) == 1 )
    {
    	   TurnNumber &= 0x1FFF;
    }


    //currentPosition &= 0x3FFF;

// 1 ise saat yönü
  //  if((TurnNumber>>13) == 1)
   // currentPosition = currentPosition >> 2;
   // if ((resolution == RES12) && (TurnNumber != 0xFFFF)) TurnNumber = TurnNumber >> 2;

    return  TurnNumber;
}

void resetAMT22(SPI_HandleTypeDef *hspi, GPIO_TypeDef* encoderPort, uint16_t encoderPin, TIM_HandleTypeDef *timer)
{
	spiWriteRead(hspi,AMT22_NOP, encoderPort, encoderPin, 0, timer); // 0x00
    delay(timer, 10);
    spiWriteRead(hspi, AMT22_RESET, encoderPort, encoderPin, 1, timer); // 0x60
    delay(timer, 20);
}

void Set_Point(SPI_HandleTypeDef *hspi, GPIO_TypeDef* encoderPort, uint16_t encoderPin, TIM_HandleTypeDef *timer)
{
	spiWriteRead(hspi,AMT22_NOP, encoderPort, encoderPin, 0, timer); // 0x00
	delay(timer, 10);
    spiWriteRead(hspi, AMT22_ZERO, encoderPort, encoderPin, 1, timer); // 0x70
    delay(timer, 20);
}

float angle_function(SPI_HandleTypeDef *hspi, GPIO_TypeDef* encoderPort, uint16_t encoderPin, uint8_t resolution, TIM_HandleTypeDef *timer)         // single_turn
{
	static float last_valid_angle = 0.0f;
	int _value = getPositionSPI(hspi, encoderPort, encoderPin, resolution, timer);
	if (_value == 0xFFFF)		// checksum error: keep the last valid reading
	{
		return last_valid_angle;
	}
	float read_angle = (float)_value / ((resolution == RES12) ? 11.377f : 45.511f);	// counts per degree
	if (read_angle > 180.0f) read_angle -= 360.0f;
	last_valid_angle = read_angle;
	return read_angle;
}

int encoder_reset(SPI_HandleTypeDef *hspi, GPIO_TypeDef* encoderPort, uint16_t encoderPin, uint8_t resolution, TIM_HandleTypeDef *timer)
{
	while(angle_function(hspi, encoderPort , encoderPin , resolution ,timer)  != 0)
	{
	 Set_Point(hspi, encoderPort , encoderPin , timer);
	 HAL_Delay(100);
	}
	return 1;
}
