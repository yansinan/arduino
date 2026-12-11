//We always have to include the library
#include "LedControl.h"

/*
 Now we need a LedControl to work with.
 ***** These pin numbers will probably not work with your hardware *****
 pin 12 is connected to the DataIn 
 pin 11 is connected to the CLK 
 pin 10 is connected to LOAD 
 We have only a single MAX72XX.
 */
LedControl lc=LedControl(12,11,10,1);

/* we always wait a bit between updates of the display */
unsigned long delaytime=250;

void setup() {
  /*
   The MAX72XX is in power-saving mode on startup,
   we have to do a wakeup call
   */
  lc.shutdown(0,false);
  /* Set the brightness to a medium values */
  lc.setIntensity(0,3);
  /* and clear the display */
  lc.clearDisplay(0);
}


/*
 This method will display the characters for the
 word "Arduino" one after the other on digit 0. 
 */
void writeArduinoOn7Segment() {
  lc.setChar(0,0,'a',false);
  delay(delaytime);
  lc.setRow(0,0,0x05);
  delay(delaytime);
  lc.setChar(0,0,'d',false);
  delay(delaytime);
  lc.setRow(0,0,0x1c);
  delay(delaytime);
  lc.setRow(0,0,B00010000);
  delay(delaytime);
  lc.setRow(0,0,0x15);
  delay(delaytime);
  lc.setRow(0,0,0x1D);
  delay(delaytime);
  lc.clearDisplay(0);
  delay(delaytime);
} 

/*
  This method will scroll all the hexa-decimal
 numbers and letters on the display. You will need at least
 four 7-Segment digits. otherwise it won't really look that good.
 */
void scrollDigits() {
  for(int i=0;i<13;i++) {
    lc.setDigit(0,1,i,false);
    //lc.setDigit(0,2,i+1,false);
    //lc.setDigit(0,1,i+2,false);
    //lc.setDigit(0,0,i+3,false);
    delay(delaytime);
  }
  lc.clearDisplay(0);
  delay(delaytime);
}
const byte charTable8 []  = {
    B00000000,B01111110,B01000010,B01111110,
    B00000000,B00100000,B01111110,B00000000,B00000000,B01011110,B01010010,B01110010,
    B00000000,B01010010,B01010010,B01111110,B00000000,B01110000,B00010000,B01111110,
    B00000000,B01110010,B01010010,B01011110,B00000000,B01111110,B01010010,B01011110,
    B00000000,B01000000,B01000000,B01111110,B00000000,B01111110,B01010010,B01111110,
    B00000000,B01110010,B01010010,B01111110,B00000000,B00000000,B00000000,B00000000,
    B00000000,B00000000,B00000000,B00000000,B10000000,B00000001,B10000000,B00000000,
    B01111110,B00110000,B01101101,B01111001,B00110011,B01011011,B01011111,B01110000,
    B01111111,B01111011,B00000000,B00000000,B00000000,B00000000,B00000000,B00000000,
    B00000000,B01110111,B00011111,B00001101,B00111101,B01001111,B01000111,B00000000,
    B00110111,B00000000,B00000000,B00000000,B00001110,B00000000,B00000000,B00000000,
    B01100111,B00000000,B00000000,B00000000,B00000000,B00000000,B00000000,B00000000,
    B00000000,B00000000,B00000000,B00000000,B00000000,B00000000,B00000000,B00001000,
    B00000000,B01110111,B00011111,B00001101,B00111101,B01001111,B01000111,B00000000,
    B00110111,B00000000,B00000000,B00000000,B00001110,B00000000,B00010101,B00011101,
    B01100111,B00000000,B00000000,B00000000,B00000000,B00000000,B00000000,B00000000,
    B00000000,B00000000,B00000000,B00000000,B00000000,B00000000,B00000000,B00000000
};

void intDigtal(int d,int p=1){
  lc.setRow(0,7-4*p,charTable8[(d)*4+0]);
  lc.setRow(0,6-4*p,charTable8[(d)*4+1]);
  lc.setRow(0,5-4*p,charTable8[(d)*4+2]);
  lc.setRow(0,4-4*p,charTable8[(d)*4+3]);
}
void int10(int d){
  if(d>=10){
    intDigtal(d/10,0);
    intDigtal(d%10,1);
  }else{
    intDigtal(d%10,1);
  }
}
int d=0;
void loop() { 
  //writeArduinoOn7Segment();
  //scrollDigits();
  //lc.setDigit(0,1,3,true);
  /*
  for(int i=d;i<d+8;i++){
    lc.setRow(0,i,charTable9[i]);
    delay(1000);
  }
  d++;
  

  intDigtal(9,0);
  intDigtal(0,1);
*/  
  int10(d++);
  delay(500);
}

