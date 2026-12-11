void setup() {
  // put your setup code here, to run once:
  pinMode(4,INPUT_PULLUP);
  pinMode(5,OUTPUT);
  //digitalWrite(5,LOW); //开
  Serial.begin(9600);
}
int lastState=LOW;
int cnt=0;
void loop() {
  //return;
  // put your main code here, to run repeatedly:
  int state4=digitalRead(4);
  if(state4==HIGH){
    digitalWrite(5,HIGH);  
  }
  if(state4==LOW && state4!=lastState){
    cnt++;
    //if(cnt%1 == 0)
    minLight();
    //
    //delay(50);
  }else digitalWrite(5,HIGH);
  lastState=state4;
  //Serial.println(cnt);
}
void minLight(){
    digitalWrite(5,LOW);
    delay(1000/120);
    digitalWrite(5,HIGH);  
}
