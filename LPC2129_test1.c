#include <LPC21xx.H>
#include "delay.h"
#include "can.h"
#include "adc.h"
#include "lcd.h"
#include "lcd__defines.h"
#include "ext_int.h"
u8 Gear,cnt;
CANF txF,rxF;
int main() {
	CANF txF,rxF;
	f32 eAR;
	u16 i=0;
	IODIR0|=3<<LED_BUZ;
	Int_Enable();
	InitLCD();
	Init_CAN1();
	Init_ADC();
	txF.ID=2;
	txF.BFV.RTR=0;
	txF.BFV.DLC=1;
	txF.Data[0]=2;
	CmdLCD(DSP_ON_CUR_OFF);
	while(1) {
		CmdLCD(RET_CUR_HOME);
		StrLCD("VECTOR DASH  ");
		U32LCD(i++);
		eAR=Read_ADC(CH0);
		CmdLCD(GOTO_LINE2_POS0);
		F32LCD(eAR,2);
		U32LCD(cnt);
		StrLCD(" V        ");
		Window_disp(cnt);
		CAN1_Tx(txF);
		CAN1_Rx(&rxF);
		IOPIN0^=1<<23;
		
		delay_ms(500);
	}
}
