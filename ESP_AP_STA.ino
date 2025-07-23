#include<WiFi.h>
const char* ssid_AP="LOCAL_WiFi";
String ssid_STA="";
String passwd_STA="";
const int LED=2;
unsigned long blinkint=1000;
unsigned long prevmilli=0;
bool clientconnected=false;
int retries=0;
void setup() {
  Serial.begin(115200);
  delay(2000);
  pinMode(LED,OUTPUT);
  digitalWrite(LED,LOW);
  while(true){
  ssid_STA="";
  passwd_STA="";
 bool ssidasked=false;
 while(ssid_STA.length()==0){
  if(!ssidasked){
   Serial.println("Enter the ssid of WiFi:");
   ssidasked=true;
  }
  if(Serial.available()){
    ssid_STA= Serial.readStringUntil('\n');
    ssid_STA.trim();
  }
 }
bool passwdasked=false;
 while(passwd_STA.length()==0){
  if(!passwdasked){
    Serial.println("Enter the Password of WiFi:");
    passwdasked=true;
  }
  if(Serial.available()){
    passwd_STA= Serial.readStringUntil('\n');
    passwd_STA.trim();
  }
 }
 Serial.println(ssid_STA);
 WiFi.begin(ssid_STA.c_str(),passwd_STA.c_str());
 while(WiFi.status() != WL_CONNECTED && retries < 20){
  delay(500);
  Serial.println("Connecting to WiFi network");
  retries++;
 }
 if(WiFi.status() == WL_CONNECTED){
 Serial.println("\n Connected to WiFi ");
 Serial.print("IP Address: ");
 Serial.println(WiFi.localIP());
 break;
 }
 else{
  Serial.println("NOT CONNECTED...");
  Serial.println("Retry!!");
  retries=0;
 }
}
 Serial.println("Starting AP.....");
 WiFi.softAP(ssid_AP);
 Serial.println("Accespoint started...");
 Serial.print("IP ADDRESS: ");
 Serial.println(WiFi.softAPIP());
}

void loop() {
  int numclient = WiFi.softAPgetStationNum();
  if(numclient >0 && !clientconnected){
    Serial.println("Device Conneted to AP");
    blinkint=300;
    clientconnected=true;
  }
  else if(numclient==0 && clientconnected ){
    Serial.println("NO Device is Connected");
    blinkint=1000;
    clientconnected=false;
  }

unsigned long currmilli = millis();
if(currmilli - prevmilli >= blinkint){
  prevmilli = currmilli;
  digitalWrite(LED, !digitalRead(LED));
}
}
