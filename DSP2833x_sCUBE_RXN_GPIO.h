//###########################################################################
//
// FILE:	DSP2833x_sCUBE_RXN_GPIO.h
//
//###########################################################################

#ifdef __cplusplus
extern "C" {
#endif

#include "DSP2833x_sCUBE_RXN_Define.h"

void Init_Solenoid_GPIO_SETUP(void);								// sCUBE RXN 보드 GPIO에 연결된 Solenoid 초기화


void Init_Solenoid_GPIO_SETUP(void)
{
	// 1. 하드웨어 보호 해제
	EALLOW;

	// --- [1단계] 기능 설정: 모두 일반 GPIO 모드로 설정 ---
	GpioCtrlRegs.GPAMUX1.bit.GPIO6 = 0;   							// Sol_01
	GpioCtrlRegs.GPAMUX1.bit.GPIO7 = 0;   							// Sol_02
	GpioCtrlRegs.GPAMUX1.bit.GPIO8 = 0;   							// Sol_03
	GpioCtrlRegs.GPAMUX1.bit.GPIO9 = 0;   							// Sol_04
	GpioCtrlRegs.GPAMUX1.bit.GPIO10 = 0;   							// Sol_05
	GpioCtrlRegs.GPAMUX1.bit.GPIO11 = 0;   							// Sol_06

	GpioCtrlRegs.GPBMUX2.bit.GPIO50 = 0;   							// Sol_07
	GpioCtrlRegs.GPBMUX2.bit.GPIO51 = 0;   							// Sol_08
	GpioCtrlRegs.GPBMUX2.bit.GPIO52 = 0;   							// Sol_09
	GpioCtrlRegs.GPBMUX2.bit.GPIO53 = 0;   							// Sol_10
	GpioCtrlRegs.GPBMUX2.bit.GPIO54 = 0;   							// Sol_11
	GpioCtrlRegs.GPBMUX2.bit.GPIO55 = 0;   							// Sol_12
	GpioCtrlRegs.GPBMUX2.bit.GPIO56 = 0;   							// Sol_13
	GpioCtrlRegs.GPBMUX2.bit.GPIO57 = 0;   							// Sol_14
	GpioCtrlRegs.GPBMUX2.bit.GPIO58 = 0;   							// Sol_15
	GpioCtrlRegs.GPBMUX2.bit.GPIO59 = 0;   							// Sol_16

	GpioCtrlRegs.GPBMUX2.bit.GPIO61 = 0;   							// 8255 RESET
	GpioCtrlRegs.GPBMUX2.bit.GPIO48 = 0;   							// STATE LED
	GpioCtrlRegs.GPBMUX2.bit.GPIO49 = 0;   							// POWER LED

	// --- [2단계] 안전 장치: 방향 설정 전 출력값 미리 0으로 청소 ---
	// 출력으로 전환되는 순간 장비가 튀는 것을 방지합니다.
	GpioDataRegs.GPACLEAR.all = 0x0FC0;       						// GPIO 6~11 Clear
	GpioDataRegs.GPBCLEAR.all = 0x30FC0000;  						// GPIO 48, 49, 50~59, 61 Clear

	// --- [3단계] 방향 설정: 모두 출력(Output)으로 설정 ---
	GpioCtrlRegs.GPADIR.bit.GPIO6 = 1;   							// Sol_01
	GpioCtrlRegs.GPADIR.bit.GPIO7 = 1;   							// Sol_02
	GpioCtrlRegs.GPADIR.bit.GPIO8 = 1;   							// Sol_03
	GpioCtrlRegs.GPADIR.bit.GPIO9 = 1;   							// Sol_04
	GpioCtrlRegs.GPADIR.bit.GPIO10 = 1;   							// Sol_05
	GpioCtrlRegs.GPADIR.bit.GPIO11 = 1;   							// Sol_06

	GpioCtrlRegs.GPBDIR.bit.GPIO50 = 1;   							// Sol_07
	GpioCtrlRegs.GPBDIR.bit.GPIO51 = 1;   							// Sol_08
	GpioCtrlRegs.GPBDIR.bit.GPIO52 = 1;   							// Sol_09
	GpioCtrlRegs.GPBDIR.bit.GPIO53 = 1;   							// Sol_10
	GpioCtrlRegs.GPBDIR.bit.GPIO54 = 1;   							// Sol_11
	GpioCtrlRegs.GPBDIR.bit.GPIO55 = 1;   							// Sol_12
	GpioCtrlRegs.GPBDIR.bit.GPIO56 = 1;   							// Sol_13
	GpioCtrlRegs.GPBDIR.bit.GPIO57 = 1;   							// Sol_14
	GpioCtrlRegs.GPBDIR.bit.GPIO58 = 1;   							// Sol_15
	GpioCtrlRegs.GPBDIR.bit.GPIO59 = 1;   							// Sol_16

	GpioCtrlRegs.GPBDIR.bit.GPIO61 = 1;   							// 8255 RESET
	GpioCtrlRegs.GPBDIR.bit.GPIO48 = 1;   							// STATE LED
	GpioCtrlRegs.GPBDIR.bit.GPIO49 = 1;   							// POWER LED

	// 4. 하드웨어 다시 잠금
	EDIS;
}
