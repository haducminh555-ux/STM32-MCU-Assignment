/*
 * button.c
 *
 *  Created on: Nov 12, 2026
 *      Author: Win
 */

/*
 * button.c
 * Chong rung theo logic keyReg0 / keyReg1 / keyReg2 / keyReg3 cua bai truoc,
 * mo rong cho 4 nut bang mang.
 *
 * getKeyInput() la mot task cua scheduler, duoc SCH_Add_Task() trong main
 * goi moi 1 tick (TICK_MS = 10ms). Thoi gian giu nut duoc tinh bang ms thuc.
 */
#include "button.h"
#include "scheduler.h"
#include "main.h"
#include "global.h"

uint16_t buttonPin[4] = {GPIO_PIN_8, GPIO_PIN_9, GPIO_PIN_7, GPIO_PIN_6};
GPIO_TypeDef *buttonPort[4] = {GPIOA, GPIOA, GPIOC, GPIOB};

/* 3 lan doc gan nhat (1 = nha, 0 = nhan) */
int keyReg0[4] = {1, 1, 1, 1};
int keyReg1[4] = {1, 1, 1, 1};
int keyReg2[4] = {1, 1, 1, 1};
/* trang thai on dinh truoc do */
int keyReg3[4] = {1, 1, 1, 1};

/* thoi gian con lai (ms) truoc khi tu lap lai khi giu nut */
int timerforkeypress[4] = {1000, 1000, 1000, 1000};

int buttonFlag[4] = {0, 0, 0, 0};

void getKeyInput(void){
	/* khoang thoi gian thuc giua 2 lan goi ham nay (ms) = 1 tick */
	const int step = TICK_MS;

	for(int i = 0; i < 4; i++){
		keyReg0[i] = keyReg1[i];
		keyReg1[i] = keyReg2[i];
		keyReg2[i] = HAL_GPIO_ReadPin(buttonPort[i], buttonPin[i]);

		/* 3 lan doc lien tiep giong nhau thi moi nhan */
		if((keyReg0[i] == keyReg1[i]) && (keyReg1[i] == keyReg2[i])){
			if(keyReg3[i] != keyReg2[i]){
				keyReg3[i] = keyReg2[i];
				if(keyReg2[i] == 0){            /* vua nhan xuong */
					buttonFlag[i] = 1;
					timerforkeypress[i] = 1000; /* giu 1 giay roi moi tu lap lai */
				}
			}else{
				if(keyReg2[i] == 0){            /* dang giu nut */
					timerforkeypress[i] -= step;
					if(timerforkeypress[i] <= 0){
						if((i == 1 || i == 3) && mode >= MODE_SET_RED && mode <= MODE_SET_GREEN)
                            buttonFlag[i] = 1; /* Chi tang khi chinh; NEXT khong lap */
						timerforkeypress[i] = 250;      /* lap lai moi 0.5 giay */
					}
				}
			}
		}
	}
}
