#define isDebug
#define NRF24L01
#include "RF24_Server.h"
#include <RBD_Timer.h>
int pbIn = 2;                   // Define the interrupt PIN is 0, that is, digital pins 2
int count=0;

unsigned long timeLastHuman;
unsigned long timeMaxWait=(long)1000*60*5;
bool stateHuman=false;
String stateSystem = "auto";
//#define cHumanIn "human:in"
RBD::Timer timerHuman;
void setup() {
    Serial.begin(9600);
  // put your setup code here, to run once:
#ifdef NRF24L01//RF24
    initRF24Server();
#endif
     attachInterrupt(digitalPinToInterrupt(pbIn), stateChange, FALLING); // Sets the interrupt function, falling edge triggered interrupts.
     //MsTimer2::set(1000,process); // Set the timer interrupt time 1000ms
     //MsTimer2::start();//Timer interrupt start
     timerHuman.setTimeout(60000);
     timerHuman.restart();
     timeLastHuman=millis();
}

void loop() {
  // put your main code here, to run repeatedly:
#ifdef NRF24L01//RF24
    loopRF24Server();
#endif  
    if(millis()-timeLastHuman > timeMaxWait){setHuman(false);}//normal 是HIGH，有动作是LOW一下
    //Serial.println(digitalRead(pbIn)); // Printing times of 1000ms suspension
    if(timerHuman.onRestart()){
      Serial.print(millis()/1000/60);
      Serial.print(",");
    }

}
bool sysSend(String str){
  if(stateSystem=="auto")
  {
    Serial.println("stateSystem:auto"+str);
    //strToSend=str;
    SendString_RF(str);
  }else{
    Serial.println("stateSystem!auto"+str);
    return false;
  }
}
bool setHuman(bool inH){    
    if(inH && !stateHuman)//一旦有新人就重新计数，减到-1的方法
    {
      count=timeMaxWait/2;
      timeLastHuman=millis();
      stateHuman=inH;
      sysSend(String("human:in"));
    }
    else if(inH && stateHuman)//之前就有人
    {
      timeLastHuman=millis();
      return true;
    }
    else if(!inH && stateHuman)//有人-》没人
    {
      stateHuman=inH;
      timeLastHuman=millis();
      sysSend(String("human:out"));
      Serial.println("0000000000000000000000000000000000000000000000000000000000000000000");
    }else if(!inH && !stateHuman)//没人-》没人
    {
      timeLastHuman=millis();
      Serial.println("1111111111111111111111111111111111111111111111111111");
    }

    return stateHuman;
}
void stateChange()//Interrupt function
{
  count+=1000;
  if(!stateHuman)setHuman(true);//TODO:可以考虑加一个初始多次才算有人的判断;
  if(count>timeMaxWait)count=timeMaxWait;
  //timeLastLow=millis();
}  
void process()   //Timer handler
{
  return;
} 

