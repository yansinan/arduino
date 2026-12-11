#define NRF24L01
#ifdef NRF24L01
  //NRF24L01 network
  #include <SPI.h>
  #include "RF24.h"
  RF24 radio(9,10);
  byte addresses[][6] = {"1Node","2Node"};
#endif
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
}
void SendRF(char *str){
  int lens=strlen(str);
  char msg[lens];
  for (int i=0;i<lens;i++)msg[i]= int(str[i]);
  radio.write((byte *)&msg, lens);
  //while(radio.isSending()){}
}

