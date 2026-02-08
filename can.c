#include <LPC21xx.H>
#include "can.h"
#include "led.h"

#define CAN1_PINSEL 	(1<<18)|(1<<20)
#define CAN2_PINSEL 	(1<<14)|(1<<16)
#define CAN_CLK_VAL 	 0x0020000B
#define ONE_BYTE_CAN  (1<<16)
#define BUFFER_SEL 		(1<<5)
#define TCS1					(1<<3)
#define TBS1					(1<<2)
#define RBS1					(1<<0)
#define RRB						(1<<2)
#define TR						(1<<0)
#define ACCBP					(1<<1)


int onemSecond = 540;
int iLoopCtr;

void Delay(int nDesiredValue){
	int ourTime = onemSecond * nDesiredValue;
	for(iLoopCtr=0; iLoopCtr<ourTime; iLoopCtr++){}
}

void Can1_InitAsTx(void) {
    PINSEL1 |= CAN1_PINSEL; // ustawienie pinów do pracy z CAN
    C1MOD = 1; // odblokowujemy zapis do rejestrow
    C1BTR = CAN_CLK_VAL; // 1D daje CAN clk clkPeri/30 czyli 500k, pozostale wartosci to defaulty
		C1TFI1 = ONE_BYTE_CAN;	// liczba bitów do transmisji (1 byte)
    C1MOD = 0;	// blokujemy zapis do rejestrow
}

void Can2_InitAsRx(void) {
    PINSEL1 |= CAN2_PINSEL; // ustawienie pinów do pracy z CAN
    C2MOD = 1; // odblokowujemy zapis do rejestrow
	  AFMR = ACCBP; // Acceptance Filter akceptuje wszystkie komunikaty niezaleznie od ID w komunikacie
    C2BTR = CAN_CLK_VAL; // 1D daje CAN clk clkPeri/30 czyli 500k, pozostale wartosci to defaulty 
		C2CMR = TR; // odblokowanie bufora odbiornika 
    C2MOD = 0; // blokujemy zapis do rejestrow
}

void Can1_SendByte(unsigned char ucData) {
    C1TDA1 = ucData; // Zapisujemy bajt do wyslania
    C1CMR = TR | BUFFER_SEL; // Transmission Request
    while ((C1SR & TCS1) == 0) {
			Delay(100);
		}
}

unsigned char ucCan1_TxFree(void) {
    return (C1SR & TBS1) ? 1 : 0;
}

unsigned char ucCan2_RxReady(void) {
    return (C2SR & RBS1) ? 1 : 0;
}

unsigned char ucCan2_ReceiveByte(void) {
    unsigned char data = (unsigned char)C2RDA;
    C2CMR = RRB;
    return data;
}

void Led_ShowByte(unsigned char ucReceivedByte) {
	NumberToLed(ucReceivedByte);
}

