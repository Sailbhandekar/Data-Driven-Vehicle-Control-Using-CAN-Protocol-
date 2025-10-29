#include <LPC21xx.H>
#include "delay.h"
#include "can.h"
CANF txF,rxF;
int main() {
	CANF txF,rxF;
	IODIR0|=3<<0;
	Init_CAN1();
	txF.ID=2;
	txF.BFV.RTR=0;
	txF.BFV.DLC=1;
	txF.Data[0]=2;
	while(1) {
		CAN1_Rx(&rxF);
		IOPIN0^=3<<0;
		CAN1_Tx(txF);
		delay_ms(500);
	}
}
