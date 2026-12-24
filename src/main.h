

//###########################################################################

#ifndef MAIN_HEAD_H
#define MAIN_HEAD_H

#include "F2806x_Device.h" 
#ifdef __cplusplus
extern "C" {
#endif

// Function Prototypes
//
__interrupt void adc_isr(void);
// void Adc_Config(void);
void App_InitAdc(void);
void DBG_Gpio_setup(void);
void blink_dbg();
__interrupt void adc_isr(void);


#ifdef __cplusplus
}
#endif /* extern "C" */

#endif  // end of MAIN_HEAD_H definition

