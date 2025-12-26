#ifndef RXN_TEST_H
#define RXN_TEST_H

#include "DSP28x_Project.h"

// 테스트할 GPIO 번호 배열 정의
static Uint16 Gpio_Test_List_A[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
static Uint16 Gpio_Test_List_B[] = {48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 61};

/**
 * @brief 모든 주요 GPIO를 1초 간격으로 순차 점멸 테스트하는 함수
 */
void Run_Full_GPIO_Sequence_Test(void)
{
    Uint16 i;

    // --- [Part 1] Group A 핀 테스트 (GPIO 0 ~ 11) ---
    for(i = 0; i < 12; i++)
    {
        // 해당 핀 켜기 (SET)
        GpioDataRegs.GPASET.all = (1L << Gpio_Test_List_A[i]);
        DELAY_US(1000000L); // 1초 대기

        // 해당 핀 끄기 (CLEAR)
        GpioDataRegs.GPACLEAR.all = (1L << Gpio_Test_List_A[i]);
        DELAY_US(100000L);  // 짧은 구분 지연 (0.1초)
    }

    // --- [Part 2] Group B 핀 테스트 (GPIO 48 ~ 61) ---
    for(i = 0; i < 13; i++)
    {
        // Group B는 32번 비트부터 시작하므로 인덱스 조정
        Uint16 bit_pos = Gpio_Test_List_B[i] - 32;

        // 해당 핀 켜기 (SET)
        GpioDataRegs.GPBSET.all = (1L << bit_pos);
        DELAY_US(1000000L); // 1초 대기

        // 해당 핀 끄기 (CLEAR)
        GpioDataRegs.GPBCLEAR.all = (1L << bit_pos);
        DELAY_US(100000L);
    }
}

#endif
