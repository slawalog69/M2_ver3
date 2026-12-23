//###########################################################################
//
// FILE:   Example_2806xAdcSoc.c
//
// TITLE:  ADC Start of Conversion Example
//
//! \addtogroup f2806x_example_list
//! <h1> ADC Start of Conversion (adc_soc)</h1>
//! 
//! This ADC example uses ePWM1 to generate a periodic ADC SOC - ADCINT1.
//! Two channels are converted, ADCINA4 and ADCINA2.
//! 
//! \b Watch \b Variables \n
//! - Voltage1[10]    - Last 10 ADCRESULT0 values
//! - Voltage2[10]    - Last 10 ADCRESULT1 values
//! - ConversionCount - Current result number 0-9
//! - LoopCount       - Idle loop counter
//
//###########################################################################
// $TI Release: $
// $Release Date: $
// $Copyright:
// Copyright (C) 2009-2026 Texas Instruments Incorporated - http://www.ti.com/ 
// $
//###########################################################################

//
// Included Files
//
#include "DSP28x_Project.h"     // Device Headerfile and Examples Include File 
// #include "params.h"
//
// Function Prototypes
//
__interrupt void adc_isr(void);
// void Adc_Config(void);
static void App_InitAdc(void);
//
// Globals
//
Uint16 LoopCount;
Uint16 ConversionCount =0;
Uint16 Voltage1[10];
float Voltage2[10];

//
// Main
// 
void main(void)
{
    //
    // Step 1. Initialize System Control:
    // PLL, WatchDog, enable Peripheral Clocks
    // This example function is found in the F2806x_SysCtrl.c file.
    //
    InitSysCtrl();

    //
    // Step 2. Initialize GPIO:
    // This example function is found in the F2806x_Gpio.c file and
    // illustrates how to set the GPIO to it's default state.
    //
    // InitGpio();  // Skipped for this example

    //
    // Step 3. Clear all interrupts and initialize PIE vector table:
    // Disable CPU interrupts
    //
    DINT;

    //
    // Initialize the PIE control registers to their default state.
    // The default state is all PIE interrupts disabled and flags
    // are cleared.
    // This function is found in the F2806x_PieCtrl.c file.
    //
    InitPieCtrl();

    //
    // Disable CPU interrupts and clear all CPU interrupt flags:
    //
    IER = 0x0000;
    IFR = 0x0000;

    //
    // Initialize the PIE vector table with pointers to the shell Interrupt
    // Service Routines (ISR).
    // This will populate the entire table, even if the interrupt
    // is not used in this example.  This is useful for debug purposes.
    // The shell ISR routines are found in F2806x_DefaultIsr.c.
    // This function is found in F2806x_PieVect.c.
    //
    InitPieVectTable();

    //
    // Interrupts that are used in this example are re-mapped to
    // ISR functions found within this file.
    //
    EALLOW;  // This is needed to write to EALLOW protected register
    PieVectTable.ADCINT1 = &adc_isr;
    EDIS;    // This is needed to disable write to EALLOW protected registers

    //
    // Step 4. Initialize all the Device Peripherals:
    // This function is found in F2806x_InitPeripherals.c
    // InitPeripherals(); // Not required for this example
    //
    InitAdc();  // For this example, init the ADC
    AdcOffsetSelfCal();

    //
    // Step 5. User specific code, enable interrupts:
    //

    //
    // Enable ADCINT1 in PIE
    //
    PieCtrlRegs.PIEIER1.bit.INTx1 = 1; // Enable INT 1.1 in the PIE
    IER |= M_INT1; 					   // Enable CPU Interrupt 1
    EINT;          					   // Enable Global interrupt INTM
    ERTM;          					   // Enable Global realtime interrupt DBGM
//---------------------
App_InitAdc();

//----------------
    //
    // Assumes ePWM1 clock is already enabled in InitSysCtrl();
    //
    EPwm1Regs.ETSEL.bit.SOCAEN	= 1;		// Enable SOC on A group
    EPwm1Regs.ETSEL.bit.SOCASEL	= 4;		// Select SOC from CMPA on upcount
    EPwm1Regs.ETPS.bit.SOCAPRD 	= 1;		// Generate pulse on 1st event
    EPwm1Regs.CMPA.half.CMPA 	= 0x0080;	// Set compare A value
    EPwm1Regs.TBPRD 			= 0xFFFF;	// Set period for ePWM1
    EPwm1Regs.TBCTL.bit.CTRMODE	= 0;		// count up and start

    //
    // Wait for ADC interrupt
    //
    for(;;)
    {
        LoopCount++;
    }
}

//------------------------------------------------------------------------------
static void App_InitAdc(void)
{

    LoopCount = 0;
    ConversionCount = 0;

    //
    // Configure ADC
    //
    EALLOW;
    AdcRegs.ADCCTL2.bit.ADCNONOVERLAP = 1; // Enable non-overlap mode
    
    //
    // ADCINT1 trips after AdcResults latch
    //
    AdcRegs.ADCCTL1.bit.INTPULSEPOS	= 1;
    
    AdcRegs.INTSEL1N2.bit.INT1E     = 1;  // Enabled ADCINT1
    AdcRegs.INTSEL1N2.bit.INT1CONT  = 0;  // Disable ADCINT1 Continuous mode
    
    //
    // setup EOC1 to trigger ADCINT1 to fire
    //
    AdcRegs.INTSEL1N2.bit.INT1SEL 	= 1;
    
    AdcRegs.ADCSOC0CTL.bit.CHSEL 	= 4;  // set SOC0 channel select to ADCINA4
    // AdcRegs.ADCSOC1CTL.bit.CHSEL 	= 2;  // set SOC1 channel select to ADCINA2
    AdcRegs.ADCSOC1CTL.bit.CHSEL 	= 1;  // set SOC1 channel select to ADCINA1
    
    //
    // set SOC0 start trigger on EPWM1A, due to round-robin SOC0 converts
    // first then SOC1
    //
    AdcRegs.ADCSOC0CTL.bit.TRIGSEL 	= 5;
    
    //
    // set SOC1 start trigger on EPWM1A, due to round-robin SOC0 converts 
    // first then SOC1
    //
    AdcRegs.ADCSOC1CTL.bit.TRIGSEL 	= 5;
    
    //
    // set SOC0 S/H Window to 7 ADC Clock Cycles, (6 ACQPS plus 1)
    //
    AdcRegs.ADCSOC0CTL.bit.ACQPS 	= 6;
    
    //
    // set SOC1 S/H Window to 7 ADC Clock Cycles, (6 ACQPS plus 1)
    //    
    AdcRegs.ADCSOC1CTL.bit.ACQPS 	= 6;

//==================================

    // Каналы, триггер (5 = ePWM1 SOCA) и окно выборки
    // AdcRegs.ADCSOC0CTL.bit.CHSEL  = 8;         // ADCINB0 — ток фазы C
    // AdcRegs.ADCSOC0CTL.bit.TRIGSEL = 5;
    // AdcRegs.ADCSOC0CTL.bit.ACQPS  = ADC_ACQPS;

    // AdcRegs.ADCSOC1CTL.bit.CHSEL  = 9;         // ADCINB1 — ток фазы B
    // AdcRegs.ADCSOC1CTL.bit.TRIGSEL = 5;
    // AdcRegs.ADCSOC1CTL.bit.ACQPS  = ADC_ACQPS;

    // AdcRegs.ADCSOC2CTL.bit.CHSEL  = 10;         // ADCINB2 - ACSEL_sw
    // AdcRegs.ADCSOC2CTL.bit.TRIGSEL = 5;
    // AdcRegs.ADCSOC2CTL.bit.ACQPS  = ADC_ACQPS;

    // AdcRegs.ADCSOC3CTL.bit.CHSEL  = 11;         // ADCINB3 - HV_VOLT
    // AdcRegs.ADCSOC3CTL.bit.TRIGSEL = 5;
    // AdcRegs.ADCSOC3CTL.bit.ACQPS  = ADC_ACQPS;

    // AdcRegs.ADCSOC4CTL.bit.CHSEL  = 12;         // ADCINB4 - температура мотора
    // AdcRegs.ADCSOC4CTL.bit.TRIGSEL = 5;
    // AdcRegs.ADCSOC4CTL.bit.ACQPS  = ADC_ACQPS;

    // AdcRegs.ADCSOC5CTL.bit.CHSEL  = 13;         // ADCINB5 - SwON
    // AdcRegs.ADCSOC5CTL.bit.TRIGSEL = 5;
    // AdcRegs.ADCSOC5CTL.bit.ACQPS  = ADC_ACQPS;

    // AdcRegs.ADCSOC6CTL.bit.CHSEL  = 14;         // ADCINB6 -  COS resolver
    // AdcRegs.ADCSOC6CTL.bit.TRIGSEL = 5;
    // AdcRegs.ADCSOC6CTL.bit.ACQPS  = ADC_ACQPS;

    // AdcRegs.ADCSOC7CTL.bit.CHSEL  = 15;         // ADCINB7 -  Sin resolver
    // AdcRegs.ADCSOC7CTL.bit.TRIGSEL = 5;
    // AdcRegs.ADCSOC7CTL.bit.ACQPS  = ADC_ACQPS;

    // AdcRegs.ADCSOC8CTL.bit.CHSEL  = 1;         // ADCINA1 —  ACSEL_Val
    // AdcRegs.ADCSOC8CTL.bit.TRIGSEL = 5;
    // AdcRegs.ADCSOC8CTL.bit.ACQPS  = ADC_ACQPS;

    // AdcRegs.ADCSOC9CTL.bit.CHSEL  = 3;         // ADCINA3 —  +NTC_A
    // AdcRegs.ADCSOC9CTL.bit.TRIGSEL = 5;
    // AdcRegs.ADCSOC9CTL.bit.ACQPS  = ADC_ACQPS;

    // AdcRegs.ADCSOC10CTL.bit.CHSEL  = 4;         // ADCINA4 —  +NTC_B
    // AdcRegs.ADCSOC10CTL.bit.TRIGSEL = 5;
    // AdcRegs.ADCSOC10CTL.bit.ACQPS  = ADC_ACQPS;

    // AdcRegs.ADCSOC11CTL.bit.CHSEL  = 5;         // ADCINA5 —  +NTC_C
    // AdcRegs.ADCSOC11CTL.bit.TRIGSEL = 5;
    // AdcRegs.ADCSOC11CTL.bit.ACQPS  = ADC_ACQPS;

    // // ADCINT1 по завершении последнего канала (EOC11)
    // AdcRegs.INTSEL1N2.bit.INT1SEL   = 11;
    // AdcRegs.INTSEL1N2.bit.INT1E     = 1;
    // AdcRegs.INTSEL1N2.bit.INT1CONT  = 0;       // требуем сброс флага в ISR
    // AdcRegs.ADCINTFLGCLR.bit.ADCINT1 = 1;

//================================
    EDIS;

}
//
// adc_isr - 
//
__interrupt void
adc_isr(void)
{
    Voltage1[ConversionCount] = AdcResult.ADCRESULT0;
    Voltage2[ConversionCount] = ((float)AdcResult.ADCRESULT1 * 3.3f)  /4096.0f;
    
    //
    // If 20 conversions have been logged, start over
    //
    if(ConversionCount == 9)
    {
        ConversionCount = 0;
    }
    else
    {
        ConversionCount++;
    }

    //
    // Clear ADCINT1 flag reinitialize for next SOC
    //
    AdcRegs.ADCINTFLGCLR.bit.ADCINT1 = 1;
    
    PieCtrlRegs.PIEACK.all = PIEACK_GROUP1;   // Acknowledge interrupt to PIE

    return;
}

//
// End of File
//

