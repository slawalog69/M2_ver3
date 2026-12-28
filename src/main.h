

//###########################################################################

#ifndef MAIN_HEAD_H
#define MAIN_HEAD_H

#include "F2806x_Device.h" 
#include "math.h" 
#ifdef __cplusplus
extern "C" {
#endif

#define HOLD_EN() GpioDataRegs.GPBSET.bit.GPIO50 = 1;  // удерживаем питание
#define HOLD_OFF() GpioDataRegs.GPBCLEAR.bit.GPIO50 = 1; //не удерживаем питание

typedef enum {NO_ERR=0, ERR_STD=1,ERR_ADC=2,ERR_GPIO=4,ALL_ERR=0x80}ERRORS;
// Function Prototypes
//
__interrupt void adc_isr(void);
// void Adc_Config(void);
ERRORS App_InitAdc(void);
void DBG_Gpio_setup(void);
void blink_dbg();
__interrupt void adc_isr(void);
ERRORS App_InitGpio(void);







#ifdef __cplusplus
}
#endif /* extern "C" */

#endif  // end of MAIN_HEAD_H definition

