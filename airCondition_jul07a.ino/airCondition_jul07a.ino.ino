#include <RBD_Timer.h>
#include <OneWire.h>

// OneWire DS18S20, DS18B20, DS1822 Temperature Example
//
// http://www.pjrc.com/teensy/td_libs_OneWire.html
//
// The DallasTemperature library can do all this work for you!
// http://milesburton.com/Dallas_Temperature_Control_Library
byte addr[8]={0x28 ,0xB3 ,0x1B ,0xB1 ,0x4 ,0x0 ,0x0,0xCC};
OneWire ds(6);
float temperature=0;
RBD::Timer timerTemperature;
#define LED
#ifdef LED 
#include "LedControl_drSPI.h"
  /*
    Now we need a LedControl to work with.
    pin 12 is connected to the DataIn ,pin 11 is connected to the CLK ,pin 10 is connected to LOAD ,We have only a single MAX72XX.
 */
  LedControl lc=LedControl(4,1);
#endif
#define NRF24L01
#ifdef NRF24L01
#include "RF24_Sender.h"
#endif
//Relay
const int pRelay=5;
String state="auto";
byte tempRange[]={23,25,22,26};
void setAC(bool inB){digitalWrite(pRelay,!inB);}
void setMode(String inMode="auto"){
  if(inMode=="manual:on" || inMode=="manual:off"){
      if(inMode=="manual:on"){
          state=inMode;
          setAC(HIGH);
      }
      if(inMode=="manual:off"){
          state=inMode;
          setAC(LOW);
      }
  }else if(inMode=="auto"){
      state=inMode;
  }else if(inMode=="human:in" || inMode=="human:out"){
      if(inMode=="human:in"){
          state=inMode;
      }
      if(inMode=="human:out"){
          state=inMode;
      }
  }else if(inMode=="outDoor"){
      state=inMode;
      setAC(LOW);
  }else if(inMode.toInt()!=0)
  {
      tempRange[1]=inMode.toInt();
      tempRange[3]=inMode.toInt()+1;
  }else
  {
    state="manual";
  }
  Serial.print("state:");
  Serial.print(state);
  Serial.print(",getMsg:");
  Serial.println(inMode);
}
void setup(void) {
  pinMode(pRelay,OUTPUT);
  digitalWrite(pRelay,HIGH);
  Serial.begin(9600);
  timerTemperature.setTimeout(1000*1);
  timerTemperature.restart();
    /*
   The MAX72XX is in power-saving mode on startup,
   we have to do a wakeup call
   */
#ifdef LED 
  lc.shutdown(0,false);/* Set the brightness to a medium values */
  lc.setIntensity(0,3);/* and clear the display */
  lc.clearDisplay(0);
#endif
#ifdef NRF24L01//RF24
  initRF24Server();
#endif
}
void loop(){
#ifdef NRF24L01//RF24  
      
  String msg="";
  String getMsg=ReadRF();
    //Serial.println(temperature);
    temperature=round(temperature);
  if(getMsg!="")setMode(getMsg);
#endif    
  if(timerTemperature.onRestart()) {  
    temperature=readTemperature();
    SendString_RF(String(temperature,3));
    if((temperature<tempRange[2] || temperature>tempRange[3]) && (state=="auto" || state == "human:in"))setAC(HIGH);
    if((temperature>=tempRange[0] && temperature<=tempRange[1]) && (state=="auto" || state == "human:out"))setAC(LOW);
    if(state == "outDoor" || state == "human:out")setAC(LOW);//人离开也停止;TODO:睡觉怎么办？
    
  }
#ifdef LED 
  int10((int)temperature);
#endif  
  lc.setIntensity(0,LEDBreath());/* and clear the display */
}
#ifdef LED 
const byte charTable8 []  = {
    B00000000,B01111110,B01000010,B01111110,
    B00000000,B00100000,B01111110,B00000000,B00000000,B01011110,B01010010,B01110010,
    B00000000,B01010010,B01010010,B01111110,B00000000,B01110000,B00010000,B01111110,
    B00000000,B01110010,B01010010,B01011110,B00000000,B01111110,B01010010,B01011110,
    B00000000,B01000000,B01000000,B01111110,B00000000,B01111110,B01010010,B01111110,
    B00000000,B01110010,B01010010,B01111110,B00000000,B00000000,B00000000,B00000000
};
/**/
void intDigtal(int d,int p=1){
  lc.setRow(0,7-4*p,charTable8[(d)*4+0+(1-p)]);
  lc.setRow(0,6-4*p,charTable8[(d)*4+1+(1-p)]);
  lc.setRow(0,5-4*p,charTable8[(d)*4+2+(1-p)]);
  lc.setRow(0,4-4*p,charTable8[(d)*4+3+(1-p)]);
}
void int10(int d){
  if(d>=10){
    intDigtal(d/10,0);
    intDigtal(d%10,1);
  }else{
    intDigtal(11,0);
    intDigtal(d%10,1);
  }
}
float LEDBreath() {
    float b=0;//((float)i/(float)2.0)*0.3*3.14159226;//延后顺序
    float t=(float)millis();//时间
    float c=650;//周期放大倍数
    float p=(float)sin((t/c)-b)+1.0;
    p=map_f(p,0,2,0,8);
    p=constrain(p,0,15);
    return p;
}
float map_f(float x, float in_min, float in_max, float out_min, float out_max){return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;}
#endif
float readTemperature() {
      byte i;      
      byte type_s;
      byte data[12];
      byte present = 0;
      float celsius, fahrenheit;
      present = ds.reset();
      ds.select(addr);    
      ds.write(0xBE);         // Read Scratchpad
      type_s = 0;
      /*
      Serial.print("  Data = ");
      Serial.print(present, HEX);
      Serial.print(" ");
      */
      for ( i = 0; i < 9; i++) {           // we need 9 bytes
        data[i] = ds.read();
        //Serial.print(data[i], HEX);
        //Serial.print(" ");
      }
      //Serial.print(" CRC=");
      //Serial.print(OneWire::crc8(data, 8), HEX);
      //Serial.println();
      OneWire::crc8(data, 8);
      // Convert the data to actual temperature
      // because the result is a 16 bit signed integer, it should
      // be stored to an "int16_t" type, which is always 16 bits
      // even when compiled on a 32 bit processor.
      int16_t raw = (data[1] << 8) | data[0];
      if (type_s) {
        raw = raw << 3; // 9 bit resolution default
        if (data[7] == 0x10) {
          // "count remain" gives full 12 bit resolution
          raw = (raw & 0xFFF0) + 12 - data[6];
        }
      } else {
        byte cfg = (data[4] & 0x60);
        // at lower res, the low bits are undefined, so let's zero them
        if (cfg == 0x00) raw = raw & ~7;  // 9 bit resolution, 93.75 ms
        else if (cfg == 0x20) raw = raw & ~3; // 10 bit res, 187.5 ms
        else if (cfg == 0x40) raw = raw & ~1; // 11 bit res, 375 ms
        //// default is 12 bit resolution, 750 ms conversion time
      }
      celsius = (float)raw / 16.0;
      fahrenheit = celsius * 1.8 + 32.0;
      //Serial.print("  Temperature = ");
      //Serial.println(celsius);
      //Serial.print(" Celsius, ");
      //Serial.print(fahrenheit);
      //Serial.println(" Fahrenheit");

      //init and reset;
      ds.reset();
      ds.select(addr);//Chip = DS18B20
      ds.write(0x44, 1);        // start conversion, with parasite power on at the end
      
      //delay(1000);     // maybe 750ms is enough, maybe not
      // we might do a ds.depower() here, but the reset will take care of it.
   
      return celsius;
}

