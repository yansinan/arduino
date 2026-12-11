
  //NRF24L01 network
  #include <SPI.h>
  #include "RF24.h"
#ifdef NRF24L01  
  RF24 radio(9,10);
  byte addresses[][6] = {"1Node","2Node"};
#endif

void Send_RF(char *str){
  int lens=strlen(str);
  char msg[lens];
  for (int i=0;i<lens;i++)msg[i]= int(str[i]);
  radio.stopListening();
  radio.write((byte *)&msg, lens);
  //while(radio.isSending()){}
#ifdef isDebug
  Serial.print("Send::");
  Serial.println(str);
#endif
  radio.startListening();  
}
void SendString_RF(String str){
  char buf[str.length()+1];
  str.toCharArray(buf,sizeof(buf));
  radio.stopListening();
  radio.write((byte *)&buf, sizeof(buf));
  //while(radio.isSending()){}
#ifdef isDebug
  Serial.print("Send::");
  Serial.println(str);
#endif
  radio.startListening();  
}

void initRF24Server(){
    radio.begin();
    //radio.setRetries(15,5);
    radio.setPALevel(RF24_PA_LOW);
    radio.openWritingPipe(addresses[1]);
    radio.openReadingPipe(1,addresses[0]);
    radio.startListening();
}
void loopRF24Server(){
    radio.stopListening();
    String msg="";
    while(Serial.available()> 0){msg+=Serial.readString();}
      
      if (msg!="")
      {// && !radio.write(&msg, sizeof(String) )
        //char buf[msg.length()+1];
        //msg.toCharArray(buf,sizeof(buf));
        //Send_RF(buf);
        SendString_RF(msg);
      }    
    unsigned long getMsg=0;
    unsigned long t=millis();
    radio.startListening();                                    // Now, continue listening
    while (radio.available() && millis()-t<200) {radio.read( &getMsg, sizeof(unsigned long) );}             // While there is data readyGet the payload
    if(getMsg!=0)Serial.println(getMsg);  
}


