



//
// Included Files
//
#include "DSP28x_Project.h"     // Device Headerfile and Examples Include File 
 #include "params.h"

 #define TOGGLE_PIN_A(PIN) GpioDataRegs.GPATOGGLE.bit.CONCAT(GPIO,PIN) = 1
 #define TOGGLE_PIN_B(PIN) GpioDataRegs.GPBTOGGLE.bit.CONCAT(GPIO,PIN) = 1

 
//#########################
// Enable GPIO outputs on GPIO20,23,24,42  ,
//   (J20 1pin - gpio24,
//   2pin - gpio23,
//   3pin - gpio20
//   B1 -  gpio42)
//#############################
void DBG_Gpio_setup(void) {

  EALLOW;

  GpioCtrlRegs.GPAPUD.bit.GPIO20 = 0;  // Enable pullup on  GPIO20
  GpioDataRegs.GPASET.bit.GPIO20 = 1;  // Load output latch
  GpioCtrlRegs.GPAMUX2.bit.GPIO20 = 0; //  GPIO20 =  GPIO20
  GpioCtrlRegs.GPADIR.bit.GPIO20 = 1;  //  GPIO20 = output

  GpioCtrlRegs.GPAPUD.bit.GPIO23 = 0;  // Enable pullup on  GPIO23
  GpioDataRegs.GPASET.bit.GPIO23 = 1;  // Load output latch
  GpioCtrlRegs.GPAMUX2.bit.GPIO23 = 0; //  GPIO23 =  GPIO23
  GpioCtrlRegs.GPADIR.bit.GPIO23 = 1;  //  GPIO23 = output

  GpioCtrlRegs.GPAPUD.bit.GPIO24 = 0;  // Enable pullup on  GPIO24
  GpioDataRegs.GPASET.bit.GPIO24 = 1;  // Load output latch
  GpioCtrlRegs.GPAMUX2.bit.GPIO24 = 0; //  GPIO24 =  GPIO24
  GpioCtrlRegs.GPADIR.bit.GPIO24 = 1;  //  GPIO24 = output

  GpioCtrlRegs.GPBPUD.bit.GPIO42 = 0;  // Enable pullup on GPIO11
  GpioCtrlRegs.GPBMUX1.bit.GPIO42 = 0; // GPIO11 = GPIO11
  GpioCtrlRegs.GPBDIR.bit.GPIO42 = 1;  // GPIO11 = output
  EDIS;
}

//#########################

//######################### 
void blink_dbg(){ 
    // GpioDataRegs.GPBTOGGLE.bit.GPIO42 = 1; 
    TOGGLE_PIN_B(42);
}

