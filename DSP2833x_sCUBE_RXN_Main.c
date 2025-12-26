/*
 * main.c
 */

#include "DSP28x_Project.h"					   		// Device Headerfile and Examples Include File
#include "DSP2833x_Device.h"				   		// DSP2833x Headerfile Include File
#include "DSP2833x_Examples.h"						// DSP2833x Examples Include File
#include "DSP2833x_sCUBE_RXN_Define.h"				// sCUBE RXN 메인보드에 사용되는 변수 정의
#include "DSP2833x_sCUBE_RXN_GPIO.h"				// sCUBE RXN 메인보드 GPIO(솔레노이드/다이어프램펌프/SSR/LED)와 관련된 함수 정의
#include "DSP2833x_sCUBE_RXN_Interrupt.h"			// sCUBE RXN 메인보드 인터럽트(타이머, ADC, 시리얼)와 관련된 함수 정의
#include "DSP2833x_sCUBE_RXN_Motor.h"				// sCUBE RXN 메인보드 Motor 관련 함수
#include "DSP2833x_sCUBE_RXN_Process.h"				// sCUBE RXN 메인보드 히터 및 통신 관련 함수
#include "DSP2833x_sCUBE_RXN_Test.h"				// sCUBE RXN 메인보드 테스트용 함수
#include "DSP2833x_Xintf.h"							// sCUBE RXN 메인보드에서 82C55를 사용하기 위한 외부인터페이스 설정

void main(void)
{
	DINT;											// 인터럽트 전역 금지
	InitSysCtrl();									// 시스템의 가장 기초가 되는 클럭(Clock), PLL, 와치독(Watchdog), 그리고 주변장치 클럭을 설정
	EALLOW;											// 보호 레지스터 해제
	InitSciaGpio();									// sCUBE RXN 메인보드에서는 SCI-A 만 사용, 속도는 115200bps와 고속 통신 시 데이터가 깨지는 것을 방지하기 위한 FIFO 설정
	// InitScibGpio();								// SCI-B 비활성화
	// InitScicGpio();								// SCI-C 비활성화
	Init_Solenoid_GPIO_SETUP();
	// Init_SSR_GPIO_SETUP();
	// Init_V_Pump_GPIO_SETUP();
	EDIS;											// 보호 레지스터 잠금
	InitPieCtrl();									// PIE 모듈 초기화
	IER = 0x0000;									// 인터럽트 벡터 테이블 초기화
	IFR = 0x0000;
	InitPieVectTable();

	InitSciaGpio();									// sCUBE RXN 메인보드에서는 SCI-A 만 사용, 속도는 115200bps와 고속 통신 시 데이터가 깨지는 것을 방지하기 위한 FIFO 설정
	// InitScibGpio();								// SCI-B 비활성화
	// InitScicGpio();								// SCI-C 비활성화

	Init_Scia_Interrupt();

	EALLOW;
	// PieVectTable.ADCINT = &adc_isr;
	EDIS;
	// ADC_Interrupt_Init();
	// CPUTimer_Interrupr_Init();
	
	// InitXintf();									// Address_Data 버스를 사용한 82C55 칩을 제어

	while(1)
	{
		// PC 명령 대기 대신 테스트 모드로 진입하고 싶을 때 사용
		Run_Full_GPIO_Sequence_Test();

		// 만약 특정 조건(예: 특정 Mode)에서만 실행하고 싶다면 아래와 같이 작성하십시오.
		/*
		if(Mode == 99) {
			Run_Full_GPIO_Sequence_Test();
			Mode = 0;
		}
		*/

		// DELAY_US(1); // 루프 지연
	}
}
