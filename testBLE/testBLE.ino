

#include "IRremote.h"
#include <SoftwareSerial.h>
#include "UDPServer.h"

#include <Adafruit_CC3000.h>
#include <Adafruit_CC3000_Server.h>
#include <ccspi.h>


// Config the interrupt and control pins on Wido
#define ADAFRUIT_CC3000_IRQ   7
#define ADAFRUIT_CC3000_VBAT  5
#define ADAFRUIT_CC3000_CS    10

Adafruit_CC3000 cc3000 = Adafruit_CC3000(ADAFRUIT_CC3000_CS, ADAFRUIT_CC3000_IRQ, ADAFRUIT_CC3000_VBAT,
                                         SPI_CLOCK_DIVIDER); // you can change this clock speed but DI
                                         
//Please enter the SSID and password of the router you want to connect

#define WLAN_SSID       "druidHome"        // cannot be longer than 32 characters!
#define WLAN_PASS       "5015025015"     // 

//DHCP
  uint32_t ipAddress = cc3000.IP2U32(192, 168, 1, 12);
  uint32_t netMask = cc3000.IP2U32(255, 255, 255, 0);
  uint32_t defaultGateway = cc3000.IP2U32(192, 168, 1, 1);
  uint32_t dns = cc3000.IP2U32(192, 168, 1, 1);
  
// Security can be WLAN_SEC_UNSEC, WLAN_SEC_WEP, WLAN_SEC_WPA or WLAN_SEC_WPA2
#define WLAN_SECURITY   WLAN_SEC_WPA2


/////////////////////////////////////////////////UDP
// udp buffer definition
#define UDP_READ_BUFFER_SIZE 20
#define LISTEN_PORT_UDP 2811
UDPServer udpServer(LISTEN_PORT_UDP);
/**************************************************************************/
/*!
    @brief  Sets up the HW and the CC3000 module (called automatically
            on startup)
*/
/**************************************************************************/
// variabili per lo stato della devices
//int state = 0;
//int lastState = 0;
long TimePassed = 0;

// 86000000;
long Limite = 86000000;
//Dichiarazione di funzione che punta all'indirizzo zero--restart cpu?::dr
void(* Restart)(void) = 0;
// 10000 = 10 secondi

/////////////////////////////////////////////////SoftSerial
SoftwareSerial SerialTV(6, 7); // RX, TX
char tvOff[]="A60100000004011801BB\0";
char tvOn[]="A60100000004011802B8\0";
char tvPIPOff[]="A60100000007013C000000009D\0";
char tvPIP2Win[]="A60100000007013C020000009F\0";
char tvHDML[]="A6010000000701AC0602000009\0";
char tvMHL[]="A6010000000701AC0603000008\0";
char tvDPa[]="A6010000000701AC0904000000\0";
char tvDPb[]="A6010000000701AC0905000001\0";

char err[]="err:\0";
void tvSend(char* inCode){
    Serial.write("tvSerialCommand is ::"); Serial.write(inCode);Serial.println();//for Serial feed back
    SerialTV.write(inCode);//Control SerivalTV
}

/////////////////////////////////////////////////IRremote

int RECV_PIN = 8;
IRrecv irrecv(RECV_PIN);
decode_results results;
bool isTVOn=true;
bool isPIP2=false;
//NoPIP  1  FD08F7  Home FF11EE
//PIP2  2  FD8877  menu FF41BE
//power power FD00FF  power FF3BC4
//v+  v+  FD807F  v+  FF01FE
//v-  v-    FD906F  v-  FF817E
//pcOn  func  FD40BF  
void irControl(decode_results *results){
  Serial.write("irSignal is ::"); Serial.println(results->value,HEX);//for Serial feed back
  if(results->value==0xFD00FF){//////////////////tv power
   if(isTVOn==false)tvSend(tvOn);
   else tvSend(tvOff);
   isTVOn=!isTVOn;
  }else if(results->value==0xFD08F7 || results->value==0xFF11EE){//////////////////NoPIP
   if(isPIP2==true)tvSend(tvPIPOff);
   isPIP2=false;
  }else if(results->value==0xFD8877 || results->value==0xFF41BE){//////////////////PIP2
   if(isPIP2==false)tvSend(tvPIP2Win);
   else tvSend(tvPIPOff);
   isPIP2=!isPIP2;
  }
}
void setup(void)
{
  Serial.begin(9600);
   while (!Serial) {
    ; // wait for serial port to connect. Needed for Leonardo only
  }
  SerialTV.begin(9600);
  initWIFI();
  if(!udpServer.begin())while(1);
  irrecv.enableIRIn(); // Start the receiver
  /* You need to make sure to clean up after yourself or the CC3000 can freak out */
  /* the next time you try to connect ... */
  //Serial.println(F("\n\nClosing the connection"));
  //cc3000.disconnect();
}

  void loop(void)
{
   //Time test;//10s
#ifdef DEBUG_dr
   if(millis()%100000==0){
    Serial.print("-------------------------------------------T:"); 
    Serial.println(millis()/1000);
   }
#endif
  //check IR;
  if (irrecv.decode(&results)) {// && millis()%300==0
    if(TimePassed-millis()>300)irControl(&results);    
    //dump(&results);//for ir key test by Serial;
    irrecv.resume(); // Receive the next value
    TimePassed=millis();
  }
  
  //check udp;
  if (udpServer.available()) {

      char buffer[UDP_READ_BUFFER_SIZE];
      int n = udpServer.readData(buffer, UDP_READ_BUFFER_SIZE);  // n contains # of bytes read into buffer
      
      Serial.write("b:"); Serial.print(n);Serial.write("--->");Serial.write(buffer);Serial.println();
      //String.toCharArray(buf,len)//char[] to String
      //c.getBytes(byte(buffer),n);//String to char[]
      //char* c=analog(buffer,n);//c::serial command sent to tv;
      tvSend(analog(buffer,n));//serial command sent to tv;
      //echo data back to sender
      n = udpServer.writeData(buffer, n);//send back to udp
   }

   delay(10);

}
#ifdef DEBUG_dr
////////////////////////////////////////////////////////////////////////////IR
// Dumps out the decode_results structure.
// Call this after IRrecv::decode()
// void * to work around compiler issue
//void dump(void *v) {
//  decode_results *results = (decode_results *)v
void dump(decode_results *results) {
  int count = results->rawlen;
  if (results->decode_type == UNKNOWN) {
    Serial.println("Could not decode message");
  } 
  else {
    if (results->decode_type == NEC) {
      Serial.print("Decoded NEC: ");
    } 
    else if (results->decode_type == SONY) {
      Serial.print("Decoded SONY: ");
    } 
    else if (results->decode_type == RC5) {
      Serial.print("Decoded RC5: ");
    } 
    else if (results->decode_type == RC6) {
      Serial.print("Decoded RC6: ");
    }
    Serial.print(results->value, HEX);
    Serial.print(" (");
    Serial.print(results->bits, DEC);
    Serial.println(" bits)");
  }
  Serial.print("Raw (");
  Serial.print(count, DEC);
  Serial.print("): ");

  for (int i = 0; i < count; i++) {
    if ((i % 2) == 1) {
      Serial.print(results->rawbuf[i]*USECPERTICK, DEC);
    } 
    else {
      Serial.print(-(int)results->rawbuf[i]*USECPERTICK, DEC);
    }
    Serial.print(" ");
  }
  Serial.println("");
}
#endif
////////////////////////////////////////////////////////////////////////////analog
char* analog(char* inC,int n){
  String tmp=String(inC).substring(0,n);
  //tmp.toCharArray(inC,n);  
  if(tmp=="tvOff")return tvOff;
  if(tmp=="tvOn")return tvOn;
  if(tmp=="tvPIPOff")return tvPIPOff;
  if(tmp=="tvPIP2Win")return tvPIP2Win;
  Serial.write("err:"); Serial.write(inC);;Serial.print("||");Serial.println(tmp); 
  return err;         
}
////////////////////////////////////////////////////////////////////////////initWIFI
void initWIFI(){
  //Serial.println(F("\n\nClosing the connection"));
  cc3000.disconnect();
  /* Initialise the module */
  Serial.println(F("\nInitialising the CC3000 ..."));
  if (!cc3000.begin())
  {
    Serial.println(F("Unable to initialise the CC3000! Check your wiring?"));
    while(1);
  }

  /* Delete any old connection data on the module */
  //Serial.println(F("\nDeleting old connection profiles"));
  if (!cc3000.deleteProfiles()) {
    Serial.println(F("Failed!"));
    while(1);
  }
  /* Optional: Set a static IP address instead of using DHCP.
     Note that the setStaticIPAddress function will save its state
     in the CC3000's internal non-volatile memory and the details
     will be used the next time the CC3000 connects to a network.
     This means you only need to call the function once and the
     CC3000 will remember the connection details.  To switch back
     to using DHCP, call the setDHCP() function (again only needs
     to be called once).
  */

  if (!cc3000.setStaticIPAddress(ipAddress, netMask, defaultGateway, dns)) {
    Serial.println(F("Failed to set static IP!"));
    while(1);
  }
  /* Optional: Revert back from static IP addres to use DHCP.
     See note for setStaticIPAddress above, this only needs to be
     called once and will be remembered afterwards by the CC3000.
  */
  /*
  if (!cc3000.setDHCP()) {
    Serial.println(F("Failed to set DHCP!"));
    while(1);
  }
  */
  /* Attempt to connect to an access point */
  Serial.print(F("\nAttempting to connect to ")); Serial.println(WLAN_SSID);
  
  /* NOTE: Secure connections are not available in 'Tiny' mode!
     By default connectToAP will retry indefinitely, however you can pass an
     optional maximum number of retries (greater than zero) as the fourth parameter.
  */
  if (!cc3000.connectToAP(WLAN_SSID, WLAN_PASS, WLAN_SECURITY)) {
    Serial.println(F("Failed!"));
    while(1);
  }
   
  Serial.println(F("Connected!"));
  
  /* Wait for DHCP to complete */
  Serial.println(F("Request DHCP"));
  while (!cc3000.checkDHCP())
  {
    delay(100); // ToDo: Insert a DHCP timeout!
  }  

  /* Display the IP address DNS, Gateway, etc. */  
  while (! displayConnectionDetails()) {
    delay(1000);
  }  

}

/*!
    @brief  Tries to read the IP address and other connection details
*/
bool displayConnectionDetails(void)
{
  uint32_t ipAddress, netmask, gateway, dhcpserv, dnsserv;
  
  if(!cc3000.getIPAddress(&ipAddress, &netmask, &gateway, &dhcpserv, &dnsserv))
  {
    Serial.println(F("Unable to retrieve the IP Address!\r\n"));
    return false;
  }
  else
  {
    Serial.print(F("\nIP Addr: ")); cc3000.printIPdotsRev(ipAddress);
    Serial.print(F("\nNetmask: ")); cc3000.printIPdotsRev(netmask);
    Serial.print(F("\nGateway: ")); cc3000.printIPdotsRev(gateway);
    Serial.print(F("\nDHCPsrv: ")); cc3000.printIPdotsRev(dhcpserv);
    Serial.print(F("\nDNSserv: ")); cc3000.printIPdotsRev(dnsserv);
    Serial.println();
    return true;
  }
}

////////////////////////////////////////////////////////////////////////////////////////////RF315
/*以下四个管脚定义，对应遥控器上的四个按键(遥控器为推荐的无线遥控器315MHz(SKU:FIT0355))*/
/*
int D1 = 8;    //解码芯片数字输出管脚1  
int D2 = 9;    //解码芯片数字输出管脚2 
int D3 = 10;   //解码芯片数字输出管脚3  
int D4 = 11;   //解码芯片数字输出管脚4  
int ledPin = 13;   //接收指示灯

volatile int state = LOW; 

void setup()
{
  Serial.begin(9600);
  //以下管脚的顺序分别对应遥控器的4个按键
  pinMode(D4, INPUT);  //分别初始化为输入端口，读取解码芯片输出管脚的电平
  pinMode(D2, INPUT);  
  pinMode(D1, INPUT);   
  pinMode(D3, INPUT);  
  pinMode(ledPin, OUTPUT);  
  attachInterrupt(0,blink,RISING); //数字口3(Leonardo:0,uno:1)，中断1，对应解码芯片的接收中断管脚  
  digitalWrite(ledPin, LOW);
}

void loop()
{
  if(state!=LOW)    //如果接收到遥控器的命令，则进入该语句
     {
       state=LOW;
       delay(1);   //适当延时，等待管脚电平稳定
       digitalWrite(ledPin, HIGH);
       Serial.print(digitalRead(D4));  //分别读取解码芯片输出管脚的电平，并打印出来    
       Serial.print(digitalRead(D2));
       Serial.print(digitalRead(D1));
       Serial.println(digitalRead(D3));
       delay(300);
       digitalWrite(ledPin, LOW);
     } 
}

void blink()
{
 state =! state;
}
*/
/*
/////////////////////////////////////////////////////////////////////////////////BLE-Link
boolean isInit=true;

void setup() {
  Serial1.begin(115200); //initial the Serial
  Serial.begin(9600); //initial the Serial
  while (!Serial1);
}

void loop(){
  if(isInit && Serial.available()){
    Serial.write("L init done!");
    isInit=false;
  }
  if(Serial1.available()){
    Serial.write(Serial1.read()); //send what has been received
    Serial.println(); //print line feed character
  }
}
*/

