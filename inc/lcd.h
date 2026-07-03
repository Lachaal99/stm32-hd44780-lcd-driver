/*
 * lcd.h
 *
 *  Created on: 2 Jul 2026
 *      Author: LACHAAL
 */

#ifndef INC_LCD_H_
#define INC_LCD_H_


#define BIT_MASK(n)			(~(0x03<<2*(n))) // generate a mask for the specified control bits
#define BIT_PUSH(bin,n)		((bin)<< 2*(n)) // push the needed control sequence to the position
#define CALIBRATION_MS      (180000)// for a clock cycle of 180 MHZ
#include<stdint.h>
#include<stm32f446xx.h>
typedef struct  {
	GPIO_TypeDef* GPIOx;
	uint8_t RS;
	uint8_t RW;
	uint8_t E;
	uint8_t D7;
	uint8_t D6;
	uint8_t D5;
	uint8_t D4;
}LCD_HandleTypeDef;

void LCD_Init(LCD_HandleTypeDef* lcd,GPIO_TypeDef* GPIOx, uint8_t RS, uint8_t RW, uint8_t E, uint8_t D7, uint8_t D6,uint8_t D5, uint8_t D4);
void LCD_clear(LCD_HandleTypeDef* lcd);
void LCD_SendData(LCD_HandleTypeDef* lcd,uint8_t cmd);
void LCD_SendCmd(LCD_HandleTypeDef* lcd, uint8_t cmd);
void LCD_println(LCD_HandleTypeDef* lcd ,uint8_t line, const char * string);


#endif /* INC_LCD_H_ */
