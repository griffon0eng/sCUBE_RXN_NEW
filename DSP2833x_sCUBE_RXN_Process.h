//###########################################################################
//
// FILE:	DSP2833x_sCUBE_RXN_Process.h
//
//###########################################################################

#ifdef __cplusplus
extern "C" {
#endif

#include "DSP28x_Project.h"					   		// Device Headerfile and Examples Include File
#include "DSP2833x_Device.h"				   		// DSP2833x Headerfile Include File
#include "DSP2833x_Examples.h"						// DSP2833x Examples Include File
#include "DSP2833x_sCUBE_RXN_Define.h"				// sCUBE RXN 메인보드에 사용되는 변수 정의

void scia_Tx_Async(char data);
char scia_Rx_Async(unsigned char* data);
void string_Tx_Async(const char *msg);

typedef struct {
    unsigned char buffer[SCI_BUF_SIZE];
    Uint16 head;  // 데이터를 넣는 위치 (Producer)
    Uint16 tail;  // 데이터를 빼는 위치 (Consumer)
} SciRingBuffer;

SciRingBuffer SciRxBuf;
SciRingBuffer SciTxBuf;

// 버퍼에 데이터 넣기
Uint16 RingBuf_Put(SciRingBuffer* rb, unsigned char data) {
    Uint16 next = (rb->head + 1) % SCI_BUF_SIZE;
    if (next == rb->tail) return 0; // 버퍼 가득 참 (Full)
    rb->buffer[rb->head] = data;
    rb->head = next;
    return 1;
}

// 버퍼에서 데이터 빼기
Uint16 RingBuf_Get(SciRingBuffer* rb, unsigned char* data) {
    if (rb->head == rb->tail) return 0; // 버퍼 비어 있음 (Empty)
    *data = rb->buffer[rb->tail];
    rb->tail = (rb->tail + 1) % SCI_BUF_SIZE;
    return 1;
}

void scia_Tx_Async(char data) {
    // 버퍼에 넣고 송신 인터럽트가 처리하게 함
    if(!RingBuf_Put(&SciTxBuf, data)) {
        // 버퍼 오버플로우 시 처리 로직 (생략 가능)
    }
    // 만약 송신 FIFO 인터럽트가 꺼져있다면 여기서 한 번 트리거 해줄 수 있음
}

void string_Tx_Async(const char *msg) {
    while(*msg) {
        scia_Tx_Async(*msg++);
    }
}

char scia_Rx_Async(unsigned char* data) {
    return RingBuf_Get(&SciRxBuf, data); // 있으면 1, 없으면 0 반환 (Non-blocking)
}
