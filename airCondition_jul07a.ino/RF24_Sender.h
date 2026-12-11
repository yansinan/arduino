
  //NRF24L01 network
#ifdef NRF24L01  
  //NRF24L01 network
  #include <SPI.h>
  #include "RF24.h"
  RF24 radio(9,10);
  byte addresses[][6] = {"1Node","2Node"};
  String ReadRF(){
    //if(!radio.available())return "";
    byte data[10];
    bool isDataIn=false;
    while (radio.available()) {radio.read(&data, sizeof(data) );isDataIn=true;}             // While there is data readyGet the payload
    String Temp="";
    if(!isDataIn)return Temp;
    for (int i = 0; i < sizeof(data); i++) {Temp += char(data[i]);}//把收到的信息拼起来，到一个串里面
    return Temp;
  }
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
#ifdef NRF24L01//RF24
    radio.begin();
    radio.setPALevel(RF24_PA_LOW);
    radio.openReadingPipe(1,addresses[1]);
    radio.openWritingPipe(addresses[0]);
    radio.startListening();
#endif
}



