//#############################################################################
//
// FILE:   F28P550_EVM_DEMO02_CPUTIMER.c
//
//! \addtogroup driver_example_list
//! <h1>CPU Timer Dual-Interrupt LED Demo</h1>
//!
//! Timer0 toggles LED2; Timer1 samples KEY4 to select fast or slow flashing.
//!
//
//#############################################################################
//
//
// 
// C2000Ware v26.01.00.00
//
// Copyright (C) 2024 Texas Instruments Incorporated - http://www.ti.com
//
// Redistribution and use in source and binary forms, with or without 
// modification, are permitted provided that the following conditions 
// are met:
// 
//   Redistributions of source code must retain the above copyright 
//   notice, this list of conditions and the following disclaimer.
// 
//   Redistributions in binary form must reproduce the above copyright
//   notice, this list of conditions and the following disclaimer in the 
//   documentation and/or other materials provided with the   
//   distribution.
// 
//   Neither the name of Texas Instruments Incorporated nor the names of
//   its contributors may be used to endorse or promote products derived
//   from this software without specific prior written permission.
// 
// THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS 
// "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT 
// LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
// A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT 
// OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, 
// SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT 
// LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
// DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
// THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT 
// (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE 
// OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
// $
//#############################################################################


#include "driverlib.h"
#include "device.h"
#include "board.h"
#include "c2000ware_libraries.h"


//
// 常量：与 SysConfig 中 CPUTIMER 的 timerPeriod 对应（SYSCLK = 150 MHz）。
//   Timer0：7,500,000 次计数 = 50 ms；Timer1：1,500,000 次计数 = 10 ms。
//
#define SLOW_MODE_DIVIDER    20U   // 慢闪分频：20 次 50 ms = 1 秒翻转一次

//
// 闪烁模式（uint16_t：C28x 单条指令即可读写的类型）
//
#define LED_MODE_FAST        0U    // 松开 KEY4：快闪 10 Hz（50ms 亮 + 50ms 灭）
#define LED_MODE_SLOW        1U    // 按住 KEY4：慢闪 0.5 Hz（1s 亮 + 1s 灭）

//
// 两个中断共享的状态：Timer1 写、Timer0 读
//
volatile uint16_t g_ledMode = LED_MODE_FAST;

//
// Timer0 专属的分频计数：慢闪时累计 50 ms 中断次数
//
volatile uint16_t g_ledDivider = 0U;

//
// cpuTimer0ISR —— 每 50 ms 中断一次，负责翻转 LED2（GPIO11，低电平亮）
//
__interrupt void cpuTimer0ISR(void)
{
    //
    // 快闪：每个 50 ms 中断都翻转；慢闪：累计 20 次（=1 秒）才翻转一次。
    //
    if((g_ledMode == LED_MODE_FAST) || (++g_ledDivider >= SLOW_MODE_DIVIDER))
    {
        g_ledDivider = 0U;
        GPIO_togglePin(myGPIOOutput0);
    }

    //
    // 应答 PIE 组 1，允许接收下一次 Timer0 中断
    //
    Interrupt_clearACKGroup(INTERRUPT_ACK_GROUP1);
}

//
// cpuTimer1ISR —— 每 10 ms 中断一次，负责采样 KEY4（GPIO68，低有效）并更新模式
//
__interrupt void cpuTimer1ISR(void)
{
    //
    // KEY4 按下读 0、松开读 1（外部上拉）。据此得到期望的闪烁模式。
    //
    uint16_t newMode = (GPIO_readPin(myGPIOInput0) == 0U) ? LED_MODE_SLOW :
                                                             LED_MODE_FAST;

    //
    // 仅在模式发生变化时才重置分频计数。持续按住时 Timer1 会反复读到“按下”，
    // 若每次都清零，慢闪将永远等不到第 20 次中断。
    //
    if(newMode != g_ledMode)
    {
        g_ledMode    = newMode;
        g_ledDivider = 0U;
    }

    //
    // Timer1 走 CPU INT13 直连，无需 PIE 应答。
    //
}

//
// Main
//
void main(void)
{
    //
    // Initialize device clock and peripherals
    //
    Device_init();
    //
    // Disable pin locks and enable internal pull-ups.
    //
    Device_initGPIO();
    //
    // Initialize PIE and clear PIE registers. Disables CPU interrupts.
    //
    Interrupt_initModule();
    //
    // Initialize the PIE vector table with pointers to the shell Interrupt
    // Service Routines (ISR).
    //
    Interrupt_initVectorTable();
    //
    // PinMux and Peripheral Initialization
    //
    Board_init();
    //
    // C2000Ware Library initialization
    //
    C2000Ware_libraries_init();
    //
    // Enable Global Interrupt (INTM) and real time interrupt (DBGM)
    //
    EINT;
    ERTM;

    //
    // 所有业务都在定时器中断中完成，主循环保持为空。
    //
    while(1)
    {
    }
}

//
// End of File
//
