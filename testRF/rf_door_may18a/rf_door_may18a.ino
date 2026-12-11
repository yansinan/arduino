/*以下四个管脚定义，对应遥控器上的四个按键(遥控器为推荐的无线遥控器315MHz(SKU:FIT0355))*/
int D1 = 8;    //解码芯片数字输出管脚1  
int D2 = 9;    //解码芯片数字输出管脚2 
int D3 = 10;   //解码芯片数字输出管脚3  
int D4 = 11;   //解码芯片数字输出管脚4  
int ledPin = 13;   //接收指示灯
//dr door
int doorOut=0;
int doorIn=0;
int lock=0;
int unlock=1;
bool isLocked=false;
bool isALocked=false;
bool isBLocked=false;

int pLockAStat=1;//input
int pLockBStat=2;//input
int pLockA=4;//4--锁A继电器
int pLockB=5;//5--锁B继电器
int pDoorAOut=6;//6--门外开继电器
int pDoorAIn=7;//7--门内开继电器

volatile int state = LOW; 

void setup()
{
  Serial.begin(9600);
  /*以下管脚的顺序分别对应遥控器的4个按键*/
  pinMode(pLockAStat, INPUT);  //锁A状态
  pinMode(pLockBStat, INPUT);  //锁B状态
  pinMode(D4, INPUT);  //分别初始化为输入端口，读取解码芯片输出管脚的电平
  pinMode(D2, INPUT);  
  pinMode(D1, INPUT);   
  pinMode(D3, INPUT);  
  pinMode(ledPin, OUTPUT);
  pinMode(pLockA, OUTPUT);//锁A继电器
  pinMode(pLockB, OUTPUT);//锁B继电器
  pinMode(pDoorAOut, OUTPUT);//门外开继电器
  pinMode(pDoorAIn, OUTPUT); //门内开继电器 
  attachInterrupt(1,blink,RISING); //数字口3，中断1，对应解码芯片的接收中断管脚  
  digitalWrite(ledPin, LOW);
  setUnlock();
}

void loop()
{
  if(state!=LOW)    //如果接收到遥控器的命令，则进入该语句
     {
       state=LOW;
       delay(1);   //适当延时，等待管脚电平稳定
       digitalWrite(ledPin, HIGH);
       doorOut=digitalRead(D1);
       doorIn=digitalRead(D2);
       lock=digitalRead(D4);
       unlock=digitalRead(D3);   
      if(doorOut || doorIn){//如果是门动作
          if(isLocked)setUnlock();
          if(doorOut)setDoorOut();//如果没能解锁，不开门
          if(doorIn)setDoorIn();//如果没能解锁，不开门
      }
      if(lock || unlock){//如果是锁动作
          if(lock)setLock();
          if(unlock)setUnlock();
      }                 
       /* 
       Serial.print(digitalRead(D4));  //分别读取解码芯片输出管脚的电平，并打印出来    
       Serial.print(digitalRead(D2));
       Serial.print(digitalRead(D1));
       Serial.println(digitalRead(D3));
       */
       delay(300);
       digitalWrite(ledPin, LOW);
     } 
}
void setUnlock(){
  digitalWrite(pLockA,HIGH);
  //while(digitalRead(pLockAStat))delay(10);
  isALocked=false;
  digitalWrite(pLockB,HIGH);
  //while(digitalRead(pLockBStat))delay(10);
  isBLocked=false;
  
  isLocked=!(!isALocked && !isBLocked);
  if(!isLocked){
      Serial.println("setUnlock:");
  }else{
      Serial.println("setUnlock Failed");
  }
}
void setLock(){
  digitalWrite(pLockA,LOW);
  //while(digitalRead(pLockAStat)!=0)delay(10);
  isALocked=true;  
  digitalWrite(pLockB,LOW);
  //while(digitalRead(pLockBStat)!=0)delay(10);
  isBLocked=true;    
  isLocked=isALocked && isBLocked;
  if(isLocked){
      Serial.println("setLock:");
  }else{
    Serial.println("setLock Failed");
  }
}
void setDoorOut(){
  if(isLocked)return;
  digitalWrite(pDoorAOut,HIGH);
  delay(500);
  digitalWrite(pDoorAOut,LOW); 
  Serial.println("setDoorOut"); 
}
void setDoorIn(){
  if(isLocked)return;
  digitalWrite(pDoorAIn,HIGH);
  delay(500);
  digitalWrite(pDoorAIn,LOW);   
  Serial.println("setDoorIn");  
}
void blink()
{
 state =! state;
}

