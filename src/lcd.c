/*
 * lcd.c
 *
 *  Created on: 2 Jul 2026
 *      Author: LACHAAL
 */
#include "lcd.h"

static void delay(uint16_t clock_cycles) {
	while (clock_cycles--)
		__asm__ volatile("nop");
}

static void delay_ms(uint32_t time_ms){
	uint32_t cycles = time_ms * CALIBRATION_MS;
	while(cycles--){
		__asm__ volatile("nop");
	}
}

static void LCD_PulseEnable(LCD_HandleTypeDef *lcd) {
	lcd->GPIOx->BSRR = (1 << lcd->E);
	delay(100);
	lcd->GPIOx->BSRR = (1 << (lcd->E + 16));
	delay(100);
}


static void LCD_ReadBusy(LCD_HandleTypeDef *lcd) {
	// change the data pins to input mode
	//D7 - D4
	lcd->GPIOx->MODER &= (BIT_MASK(lcd->D7)) & (BIT_MASK(lcd->D6))
			& (BIT_MASK(lcd->D5)) & (BIT_MASK(lcd->D4));
	uint8_t state = 1;
	// set rs and rw to read
	lcd->GPIOx->BSRR = (1 << (lcd->RS + 16)) | (1 << lcd->RW);
	delay(10);

	while (state) {
		lcd->GPIOx->BSRR = (1 << lcd->E);
		delay(100);
		state = !!(lcd->GPIOx->IDR & 1 << lcd->D7);
		lcd->GPIOx->BSRR = (1 << (lcd->E + 16));
		delay(100);
		//max_ticks--;
		//perform the other read enable without storing anything just to clear things
		LCD_PulseEnable(lcd);
	}
	//reset the data pins to output
	//the MODER register contains 00 for each pin
	lcd->GPIOx->MODER |= (0x01 << (lcd->D7 * 2)) | (0x01 << (lcd->D6 * 2))
			| (0x01 << (lcd->D5 * 2)) | (0x01 << (lcd->D4 * 2));
}


static void LCD_SendNibble(LCD_HandleTypeDef *lcd, uint8_t cmd) {
	// set all bits to 0
	lcd->GPIOx->BSRR = (1 << (lcd->D7 + 16)) | (1 << (lcd->D6 + 16))
			| (1 << (lcd->D5 + 16)) | (1 << (lcd->D4 + 16));
	uint32_t set_mask = 0;
	if (cmd & 0x08)
		set_mask |= (1 << lcd->D7);
	if (cmd & 0x04)
		set_mask |= (1 << lcd->D6);
	if (cmd & 0x02)
		set_mask |= (1 << lcd->D5);
	if (cmd & 0x01)
		set_mask |= (1 << lcd->D4);
	lcd->GPIOx->BSRR = set_mask;
	LCD_PulseEnable(lcd);
}

void LCD_SendCmd(LCD_HandleTypeDef *lcd, uint8_t cmd) {
	// RS=0 and RW= 0
	lcd->GPIOx->BSRR = (1 <<(16 + lcd->RW)) | (1 << (16 + lcd->RS));
	uint8_t first_nibble = (cmd >> 4 & 0x0F);
	uint8_t second_nibble = (0x0f & cmd);
	LCD_SendNibble(lcd, first_nibble);
	LCD_SendNibble(lcd, second_nibble);
	LCD_ReadBusy(lcd);

}

void LCD_SendData(LCD_HandleTypeDef * lcd , uint8_t cmd){
	// RS=1 and RW= 0
	lcd->GPIOx->BSRR = (1 <<(16 + lcd->RW)) | (1 <<  lcd->RS);
	uint8_t first_nibble = (cmd >> 4 & 0x0F);
	uint8_t second_nibble = (0x0f & cmd);
	LCD_SendNibble(lcd, first_nibble);
	LCD_SendNibble(lcd, second_nibble);
	LCD_ReadBusy(lcd);
}

void LCD_println(LCD_HandleTypeDef* lcd ,uint8_t line, const char * string){
	if(line == 0 ){
		// set the cursor to the first line
		LCD_SendCmd(lcd, 0x80);
		while( *string != '\0'){
			LCD_SendData(lcd,*string);
			string++;
		}
	}
	else {
		// set the cursor to the first line
		LCD_SendCmd(lcd, 0xC0);
		while( *string != '\0'){
			LCD_SendData(lcd,*string);
			string++;
		}

	}
}

void LCD_Init(LCD_HandleTypeDef *lcd, GPIO_TypeDef *GPIOx, uint8_t RS,
		uint8_t RW, uint8_t E, uint8_t D7, uint8_t D6, uint8_t D5, uint8_t D4) {
	lcd->GPIOx = GPIOx;
	lcd->RS = RS;
	lcd->RW = RW;
	lcd->E = E;
	lcd->D7 = D7;
	lcd->D6 = D6;
	lcd->D5 = D5;
	lcd->D4 = D4;
	// initialization sequence
	// set the rs and rw to zeor always
	delay_ms(50);
	lcd->GPIOx->BSRR = (1 << (lcd->RS + 16)) | (1 << (lcd->RW + 16));
	// force 8bit mode reset
	//1. first hard reset
	LCD_SendNibble(lcd, 0x03);
	delay_ms(5);
	// 2. second hard reset
	LCD_SendNibble(lcd, 0x03);
	delay_ms(1);
	//3. third reset
	LCD_SendNibble(lcd, 0x03);
	delay_ms(1);
	// set in 4 bit mode
	LCD_SendNibble(lcd, 0x02);
	delay_ms(1);

	// Function Set: 4-bit mode, 2-line display, 5x8 font character map
	LCD_SendCmd(lcd, 0x28);
	LCD_SendCmd(lcd, 0x08);
	LCD_SendCmd(lcd,0x01); //clear screen
	LCD_SendCmd(lcd, 0x06);//set automatic right shift
	//Display Control: Display ON, Cursor OFF, Blink OFF
	LCD_SendCmd(lcd, 0x0E);

	delay_ms(1);
	LCD_println(lcd, 0, "Init success !!");
	LCD_println(lcd, 1, "waiting for orders");



}



