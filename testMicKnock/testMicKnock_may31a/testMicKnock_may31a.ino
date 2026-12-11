
  
/*
 * 
  DigitalReadSerial
 Reads a digital input on pin 2, prints the result to the serial monitor

 This example code is in the public domain.
 */

// digital pin 2 has a pushbutton attached to it. Give it a name:
int pushButton = 7;
int pOpen=8;
int pLED=11;
int pUWaveTrig=4;//超声波测距输出
int pUWaveEcho=5;//超声波测距结果
int sensorPin = A5;    // select the input pin for the potentiometer
int sensorValue=0;
unsigned long previousMillis=0;
unsigned long interval=1500;

int distance=0;
int cntKnock=0;
int openDelay=10;
unsigned long prevDistTime=0;

// the setup routine runs once when you press reset:
void setup() {
  // initialize serial communication at 9600 bits per second:
  Serial.begin(9600);
  // make the pushbutton's pin an input:
  pinMode(pushButton, INPUT);
  pinMode(pOpen,OUTPUT);
  pinMode(pLED,OUTPUT);
  pinMode(pLED+1,OUTPUT);
  pinMode(pLED+2,OUTPUT);
  digitalWrite(pOpen,LOW);

  pinMode(pUWaveEcho,INPUT);
  pinMode(pUWaveTrig,OUTPUT);
}
void funUW()
{
  digitalWrite(pUWaveTrig,LOW);
  delayMicroseconds(2);
  digitalWrite(pUWaveTrig,HIGH);
  delayMicroseconds(10);
  digitalWrite(pUWaveTrig,LOW);
  //prevDistTime=millis();
  distance=pulseIn(pUWaveEcho,HIGH,10000);
  distance=distance/58;

  if(distance<60 && distance!=0){
    Serial.print("distance:");
    Serial.println(distance);    
    openDoor();
  }
  
  //delay(500);
}
// the loop routine runs over and over again forever:
void loop() {
  // read the input pin:
  int buttonState = digitalRead(pushButton);
  sensorValue = analogRead(sensorPin);
  
  
  // print out the state of the button:
  /**/
    if(openDelay>0){
        openDelay--;
        //delay(1);
    }else{
        if(buttonState==0){      
          if(cntKnock==0)previousMillis=millis();
          digitalWrite(pLED+cntKnock,HIGH);   
          cntKnock++;
          //Serial.println(cntKnock);
          //Serial.print("analog");
          //Serial.println(sensorValue);
          openDelay=10;
          if(cntKnock>=3){
             openDoor();
          }
        }else{
          //if(openDelay>0)openDelay--;
          //delay(1);    
        }      
    }  

  unsigned long currentMillis=millis();
  if(currentMillis-previousMillis>interval)
  {
     previousMillis=currentMillis;
     cntKnock=0;
     digitalWrite(pLED,LOW);
     digitalWrite(pLED+1,LOW);
     digitalWrite(pLED+2,LOW);       
  }  
        // delay in between reads for stability
  funUW();
}

void openDoor(){
  cntKnock=0;
  openDelay=10;
               
  digitalWrite(pOpen,HIGH);
  digitalWrite(pLED,HIGH);
  digitalWrite(pLED+1,HIGH);
  digitalWrite(pLED+2,HIGH);
  delay(900);
  digitalWrite(pLED,LOW);
  digitalWrite(pLED+1,LOW);
  digitalWrite(pLED+2,LOW);  
  digitalWrite(pOpen,LOW);
}


