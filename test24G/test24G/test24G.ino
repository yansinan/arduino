/*
 
*/
#include <SPI.h>
#include "nRF24L01.h"
#include "RF24.h"
//com8 isMaster sender
//com9 is Receiver
bool isMaster=false;
RF24 radio(8,7);
const uint64_t pipe = 0xE8E8F0F0E1LL;
 
void setup(void){
  Serial.begin(9600);
  radio.begin();
  if(isMaster){
    radio.openWritingPipe(pipe);
    radio.printDetails();
  }
  else{
    radio.openReadingPipe(1,pipe);
    radio.startListening();
  }
  
  //pinMode(2,INPUT_PULLUP);
}
 
char command[6]="hello";
int intTmp=13;
void loop(void)
{
  if (isMaster){
        Serial.print("Sending...");
        bool ok = radio.write(command,5);
        if(ok) Serial.println("successed");
        else Serial.println("failed");
          
        delay(1500); 
   }else{
        char cRev[6];
        if (radio.available())
        {
          radio.read( cRev, 6 );
          Serial.println(cRev);
          delay(500);
        }else{
          
        }

    }
      
}
