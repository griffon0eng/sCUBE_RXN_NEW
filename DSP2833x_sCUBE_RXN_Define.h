//###########################################################################
//
// FILE:	DSP2833x_sCUBE_RXN_Define.h
// Comment : 프로그램에 사용 될 변수 선언
//
//###########################################################################

#ifdef __cplusplus
extern "C" {
#endif

#define SCI_BUF_SIZE 256  // 버퍼 크기 (2의 거듭제곱이 연산에 유리함)

typedef struct {
    unsigned char buffer[SCI_BUF_SIZE];
    Uint16 head;  // 데이터를 넣는 위치 (Producer)
    Uint16 tail;  // 데이터를 빼는 위치 (Consumer)
} SciRingBuffer;

extern SciRingBuffer SciRxBuf;
extern SciRingBuffer SciTxBuf;
