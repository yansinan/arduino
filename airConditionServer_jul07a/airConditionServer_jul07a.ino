#define NRF24L01
#ifdef NRF24L01
  //NRF24L01 network
  #include <SPI.h>
  #include "RF24.h"
  RF24 radio(9,10);
  byte addresses[][6] = {"1Node","2Node"};
#endif
#include <RBD_Timer.h>
int pbIn = 0;                   // Define the interrupt PIN is 0, that is, digital pins 2
int ledOut = 13;               
int count=0;                   
volatile int state = LOW;       //Define ledOut, default is off
RBD::Timer timerHuman;
void setup() {
  Serial.begin(9600);
  // put your setup code here, to run once:
#ifdef NRF24L01//RF24
    radio.begin();
    radio.setPALevel(RF24_PA_LOW);
    radio.openWritingPipe(addresses[1]);
    radio.openReadingPipe(1,addresses[0]);
    radio.startListening();
#endif
     pinMode(ledOut, OUTPUT);
     attachInterrupt(pbIn, stateChange, FALLING); // Sets the interrupt function, falling edge triggered interrupts.
     //MsTimer2::set(1000,process); // Set the timer interrupt time 1000ms
     //MsTimer2::start();//Timer interrupt start
     timerHuman.setTimeout(3000);
     timerHuman.restart();
}

void loop() {
  // put your main code here, to run repeatedly:
#ifdef NRF24L01//RF24
    radio.stopListening();
    String msg="";
    while(Serial.available()> 0){msg+=Serial.readString();}
      
      if (msg!="")
      {// && !radio.write(&msg, sizeof(String) )
        char buf[msg.length()+1];
        msg.toCharArray(buf,sizeof(buf));
        SendRF(buf);
        Serial.print(F("Send::"));
        Serial.println(buf);
      }
    
    unsigned long getMsg=0;
    radio.startListening();                                    // Now, continue listening
    while (radio.available()) {radio.read( &getMsg, sizeof(unsigned long) );}             // While there is data readyGet the payload
    if(getMsg!=0)Serial.println(getMsg);
#endif    
    if(timerHuman.onRestart())process();
    Serial.println(count); // Printing times of 1000ms suspension
    delay(1);       
    if(state == HIGH)  //When moving objects are detected later, 2s shut down automatically after the ledout light is convenient.
    {
      delay(2000);
      state = LOW;
      digitalWrite(ledOut, state);    //Turn off led
    }
}
void stateChange(){count++;}  //Interrupt function
void process()   //Timer handler
{
 if(count>1)  //1000ms interrupt number greater than 1 is considered detected a moving object (this value can be adjusted according to the actual situation, equivalent to adjust the detection threshold of the speed of a moving object)
 {
    state = HIGH;           
    digitalWrite(ledOut, state);    //Lighting led
    count=0;   //Count zero
  }
  else count=0;   //In 1000ms, interrupts does not reach set threshold value is considered not detect moving objects, interrupt the count number is cleared to zero. 
} 

void SendRF(char *str){
  int lens=strlen(str);
  char msg[lens];
  for (int i=0;i<lens;i++)msg[i]= int(str[i]);
  radio.write((byte *)&msg, lens);
  //while(radio.isSending()){}
}

