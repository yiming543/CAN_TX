/**
  Generated Main Source File

  Company:
    Microchip Technology Inc.

  File Name:
    main.c

  Summary:
    This is the main file generated using PIC10 / PIC12 / PIC16 / PIC18 MCUs

  Description:
    This header file provides implementations for driver APIs for all modules
  selected in the GUI. Generation Information : Product Revision  :  PIC10 /
  PIC12 / PIC16 / PIC18 MCUs - 1.81.8 Device            :  PIC18F26Q84 Driver
  Version    :  2.00
 */

// 20260408 CAN_TX_V01 CRC32:282F9E91
// CAN點燈器初版，依HD763送出 DRL/POS/LOBEAM/HIBEAM信號.

// 20260420 CAN_TX_V02 CRC:BA00872B
// Clear_No_Call_Warning
//FOSC=32M,Fcan=32M
//CAN baudrate=125Kbps
//TQ=32,sample Point=75%
//CAN_init(1,1,23,8))

#include "mcc_generated_files/mcc.h"

#define SW1 SW1_GetValue()
#define SW2 SW2_GetValue()
#define SW3 SW3_GetValue()
#define SW4 SW4_GetValue()
#define SW5 SW5_GetValue()
#define SW6 SW6_GetValue()
#define LED1 LED6_LAT
#define LED2 LED5_LAT
#define LED3 LED4_LAT
#define LED4 LED3_LAT
#define LED5 LED2_LAT
#define LED6 LED1_LAT
#define STBY STBY_LAT

// 消除未呼叫警告，用來假裝有用到這些外部函式（MCC自動產生）

void Clear_No_Call_Warning(void) {
    unsigned char i = 0;
    if (i == 1) {
        PIN_MANAGER_IOC();
    } else if (i == 2) {
        CAN1_IsBusOff();
        CAN1_IsRxErrorPassive();
        CAN1_IsRxErrorWarning();
        CAN1_IsRxErrorActive();
        CAN1_IsTxErrorPassive();
        CAN1_IsTxErrorWarning();
        CAN1_IsTxErrorActive();
        CAN1_Sleep();

    } // 其他分支（預留未來擴充）
}

/*
                         Main application
 */
int main(void) {
    // Initialize the device
    SYSTEM_Initialize();

    // If using interrupts in PIC18 High/Low Priority Mode you need to enable the
    // Global High and Low Interrupts If using interrupts in PIC Mid-Range
    // Compatibility Mode you need to enable the Global Interrupts Use the
    // following macros to:

    // Enable the Global Interrupts
    // INTERRUPT_GlobalInterruptEnable();

    // Disable the Global Interrupts
    // INTERRUPT_GlobalInterruptDisable();
    Clear_No_Call_Warning();
    
    while (1) {
        CAN_MSG_OBJ msg;
        uint8_t data[8] = {0, 0, 0, 0, 0, 0, 0, 0};

        // 按下SW1~SW6，LED1~LED6亮起
        LED1 = !SW1;
        LED2 = !SW2;
        LED3 = !SW3;
        LED4 = !SW4;
        LED5 = !SW5;
        LED6 = !SW6;

        // 如果SW1按下，則data[1] |= 0x02,否則data[1] &= ~0x02
        if (!SW1) {
            data[1] |= 0x02;
        } else {
            data[1] &= ~0x02;
        }

        // 如果SW2按下，則data[0] |= 0xC0,否則data[0] &= ~0xC0
        if (!SW2) {
            data[0] |= 0xC0;
            data[1] |= 0xC0;
        } else {
            data[0] &= ~0xC0;
            data[1] &= ~0xC0;
        }

        // 如果SW3按下，則data[0] |= 0x01,否則data[0] &= ~0x01
        if (!SW3) {
            data[0] |= 0x01;
        } else {
            data[0] &= ~0x01;
        }

        // 如果SW4按下，則data[0] |= 0x02,否則data[0] &= ~0x02
        if (!SW4) {
            data[0] |= 0x02;
        } else {
            data[0] &= ~0x02;
        }

        // SW6 test STBY
        if (!SW6) {
            STBY = 1;
        } else {
            STBY = 0;
        }

        // 如果目前CAN1不在Normal mode，則切換到Configuration mode，再切換到Normal
        // mode
        if (CAN_NORMAL_2_0_MODE != CAN1_OperationModeGet()) {
            CAN1_OperationModeSet(CAN_CONFIGURATION_MODE);
            CAN1_OperationModeSet(CAN_NORMAL_2_0_MODE);
        }

        // 設定CAN訊息內容
        msg.msgId = 0x0AF81111;
        msg.field.formatType = CAN_2_0_FORMAT;
        msg.field.brs = CAN_NON_BRS_MODE;
        msg.field.frameType = CAN_FRAME_DATA;
        msg.field.idType = CAN_FRAME_EXT;
        msg.field.dlc = DLC_8;
        msg.data = data;

        // 如果CAN1的TX FIFO1有空位，則送出CAN訊息
        if (CAN_TX_FIFO_AVAILABLE ==
                (CAN1_TransmitFIFOStatusGet(CAN1_TX_FIFO1) & CAN_TX_FIFO_AVAILABLE)) {
            CAN1_Transmit(CAN1_TX_FIFO1, &msg);
        }

        // 每100ms送出一次CAN訊息
        __delay_ms(100);
    }
    return 0;
}
/**
 End of File
 */