
//
// Included Files
//
#include "DSP28x_Project.h"     // Device Headerfile and Examples Include File 
#include "main.h"
 #include "params.h"



//------------------------------------------------------------------------------
ERRORS App_InitAdc(void)
{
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
    
//==============================
    // // setup EOC1 to trigger ADCINT1 to fire
    // //
    // AdcRegs.INTSEL1N2.bit.INT1SEL 	= 1;
    // AdcRegs.ADCSOC0CTL.bit.CHSEL 	= 4;  // set SOC0 channel select to ADCINA4
    // // AdcRegs.ADCSOC1CTL.bit.CHSEL 	= 2;  // set SOC1 channel select to ADCINA2
    // AdcRegs.ADCSOC1CTL.bit.CHSEL 	= 1;  // set SOC1 channel select to ADCINA1
    // //
    // // set SOC0 start trigger on EPWM1A, due to round-robin SOC0 converts
    // // first then SOC1
    // //
    // AdcRegs.ADCSOC0CTL.bit.TRIGSEL 	= 5;
    // //
    // // set SOC1 start trigger on EPWM1A, due to round-robin SOC0 converts 
    // // first then SOC1
    // //
    // AdcRegs.ADCSOC1CTL.bit.TRIGSEL 	= 5;
    // //
    // // set SOC0 S/H Window to 7 ADC Clock Cycles, (6 ACQPS plus 1)
    // //
    // AdcRegs.ADCSOC0CTL.bit.ACQPS 	= 6;
    // //
    // // set SOC1 S/H Window to 7 ADC Clock Cycles, (6 ACQPS plus 1)
    // //    
    // AdcRegs.ADCSOC1CTL.bit.ACQPS 	= 6;

//==================================

    // Каналы, триггер (5 = ePWM1 SOCA) и окно выборки
    AdcRegs.ADCSOC0CTL.bit.CHSEL  = 8;         // ADCINB0 — ток фазы C
    AdcRegs.ADCSOC0CTL.bit.TRIGSEL = 5;
    AdcRegs.ADCSOC0CTL.bit.ACQPS  = ADC_ACQPS;

    AdcRegs.ADCSOC1CTL.bit.CHSEL  = 9;         // ADCINB1 — ток фазы B
    AdcRegs.ADCSOC1CTL.bit.TRIGSEL = 5;
    AdcRegs.ADCSOC1CTL.bit.ACQPS  = ADC_ACQPS;

    AdcRegs.ADCSOC2CTL.bit.CHSEL  = 10;         // ADCINB2 - ACSEL_sw
    AdcRegs.ADCSOC2CTL.bit.TRIGSEL = 5;
    AdcRegs.ADCSOC2CTL.bit.ACQPS  = ADC_ACQPS;

    AdcRegs.ADCSOC3CTL.bit.CHSEL  = 11;         // ADCINB3 - HV_VOLT
    AdcRegs.ADCSOC3CTL.bit.TRIGSEL = 5;
    AdcRegs.ADCSOC3CTL.bit.ACQPS  = ADC_ACQPS;

    AdcRegs.ADCSOC4CTL.bit.CHSEL  = 12;         // ADCINB4 - температура мотора
    AdcRegs.ADCSOC4CTL.bit.TRIGSEL = 5;
    AdcRegs.ADCSOC4CTL.bit.ACQPS  = ADC_ACQPS;

    AdcRegs.ADCSOC5CTL.bit.CHSEL  = 13;         // ADCINB5 - SwON
    AdcRegs.ADCSOC5CTL.bit.TRIGSEL = 5;
    AdcRegs.ADCSOC5CTL.bit.ACQPS  = ADC_ACQPS;

    AdcRegs.ADCSOC6CTL.bit.CHSEL  = 14;         // ADCINB6 -  COS resolver
    AdcRegs.ADCSOC6CTL.bit.TRIGSEL = 5;
    AdcRegs.ADCSOC6CTL.bit.ACQPS  = ADC_ACQPS;

    AdcRegs.ADCSOC7CTL.bit.CHSEL  = 15;         // ADCINB7 -  Sin resolver
    AdcRegs.ADCSOC7CTL.bit.TRIGSEL = 5;
    AdcRegs.ADCSOC7CTL.bit.ACQPS  = ADC_ACQPS;

    AdcRegs.ADCSOC8CTL.bit.CHSEL  = 1;         // ADCINA1 —  ACSEL_Val
    AdcRegs.ADCSOC8CTL.bit.TRIGSEL = 5;
    AdcRegs.ADCSOC8CTL.bit.ACQPS  = ADC_ACQPS;

    AdcRegs.ADCSOC9CTL.bit.CHSEL  = 3;         // ADCINA3 —  +NTC_A
    AdcRegs.ADCSOC9CTL.bit.TRIGSEL = 5;
    AdcRegs.ADCSOC9CTL.bit.ACQPS  = ADC_ACQPS;

    AdcRegs.ADCSOC10CTL.bit.CHSEL  = 4;         // ADCINA4 —  +NTC_B
    AdcRegs.ADCSOC10CTL.bit.TRIGSEL = 5;
    AdcRegs.ADCSOC10CTL.bit.ACQPS  = ADC_ACQPS;

    AdcRegs.ADCSOC11CTL.bit.CHSEL  = 5;         // ADCINA5 —  +NTC_C
    AdcRegs.ADCSOC11CTL.bit.TRIGSEL = 5;
    AdcRegs.ADCSOC11CTL.bit.ACQPS  = ADC_ACQPS;

    // ADCINT1 по завершении последнего канала (EOC11)
    AdcRegs.INTSEL1N2.bit.INT1SEL   = 11;
    AdcRegs.INTSEL1N2.bit.INT1E     = 1;
    AdcRegs.INTSEL1N2.bit.INT1CONT  = 0;       // требуем сброс флага в ISR
    AdcRegs.ADCINTFLGCLR.bit.ADCINT1 = 1;

//================================
    EDIS;
return NO_ERR;
}

Uint16 ConversionCount =0;
Uint16 Voltage1[10];
float Voltage2[10];

//
// adc_isr - 
//
static Uint16 tCnt =100;
__interrupt void
adc_isr(void)
{
    Voltage1[ConversionCount] = AdcResult.ADCRESULT0;
    Voltage2[ConversionCount] = ((float)AdcResult.ADCRESULT8 * 3.3f)  /4096.0f;
    
    //
    // If 20 conversions have been logged, start over
    //
    if(++ConversionCount > 9)ConversionCount = 0;
    // if(ConversionCount == 9)
    // {        
    // }
    // else
    // {
    //     ConversionCount++;
    // }
    //
    // Clear ADCINT1 flag reinitialize for next SOC
    //
    AdcRegs.ADCINTFLGCLR.bit.ADCINT1 = 1;
    
    PieCtrlRegs.PIEACK.all = PIEACK_GROUP1;   // Acknowledge interrupt to PIE
    if(tCnt)tCnt--; else{
blink_dbg(); tCnt =100;
    }
    return;
}

