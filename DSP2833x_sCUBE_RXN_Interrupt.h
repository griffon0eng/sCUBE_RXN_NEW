//###########################################################################
//
// FILE:	DSP2833x_sCUBE_RXN_Interurupt.h
//
//###########################################################################

#ifdef __cplusplus
extern "C" {
#endif

#include "DSP28x_Project.h"					   		// Device Headerfile and Examples Include File
#include "DSP2833x_Device.h"				   		// DSP2833x Headerfile Include File
#include "DSP2833x_Examples.h"						// DSP2833x Examples Include File
#include "DSP2833x_sCUBE_RXN_Define.h"				// sCUBE RXN 메인보드에 사용되는 변수 정의

// 수신 인터럽트 (PC -> DSP)
interrupt void sciaRxFifoIsr(void) {
    while(SciaRegs.SCIFFRX.bit.RXFFST != 0) { // FIFO에 데이터가 있으면
        RingBuf_Put(&SciRxBuf, SciaRegs.SCIRXBUF.bit.RXDT);
    }
    SciaRegs.SCIFFRX.bit.RXFFINTCLR = 1;    // 인터럽트 플래그 클리어
    PieCtrlRegs.PIEACK.all = PIEACK_GROUP9; // ACK
}

// 송신 인터럽트 (DSP -> PC)
interrupt void sciaTxFifoIsr(void) {
    unsigned char data;
    // FIFO가 비어있고 버퍼에 보낼 데이터가 있다면 채워넣음
    while(SciaRegs.SCIFFTX.bit.TXFFST < 16 && RingBuf_Get(&SciTxBuf, &data)) {
        SciaRegs.SCITXBUF = data;
    }
    SciaRegs.SCIFFTX.bit.TXFFINTCLR = 1;
    PieCtrlRegs.PIEACK.all = PIEACK_GROUP9;
}


void Init_Scia_Interrupt(void)
{
    EALLOW;  // 보호 레지스터 해제

    // 1. PIE 벡터 테이블에 ISR 주소 등록
    // 앞서 만든 링 버퍼 기반 ISR 함수 이름을 연결합니다.
    PieVectTable.SCIRXINTA = &sciaRxFifoIsr;
    PieVectTable.SCITXINTA = &sciaTxFifoIsr;

    // 2. SCI-A FIFO 인터럽트 활성화 설정
    SciaRegs.SCIFFTX.bit.TXFFIENA = 1;    // 송신 FIFO 인터럽트 활성화
    SciaRegs.SCIFFTX.bit.TXFFIL = 0;      // FIFO가 비었을 때(0개) 인터럽트 발생

    SciaRegs.SCIFFRX.bit.RXFFIENA = 1;    // 수신 FIFO 인터럽트 활성화
    SciaRegs.SCIFFRX.bit.RXFFIL = 1;      // 1바이트만 들어와도 인터럽트 발생

    // 3. PIE 그룹 9의 1번(RXA), 2번(TXA) 인터럽트 채널 개방
    PieCtrlRegs.PIEIER9.bit.INTx1 = 1;    // SCIRXINTA 활성화
    PieCtrlRegs.PIEIER9.bit.INTx2 = 1;    // SCITXINTA 활성화

    // 4. CPU 인터럽트 라인(IER) 중 그룹 9번 활성화
    IER |= M_INT9;

    EDIS;    // 보호 레지스터 잠금
}
