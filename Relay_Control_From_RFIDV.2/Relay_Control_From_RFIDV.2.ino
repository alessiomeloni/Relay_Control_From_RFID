#include <Wiegand.h>

WIEGAND wg; 

void setup(){ 
  Serial.begin(9600);
   
  //////////RFID_INITIALIZATION//////////
  wg.begin();
  //////////RFID_INITIALIZATION//////////
  
  //////////PIN_SETTINGS//////////
  pinMode(5, OUTPUT); //Buzzer
  pinMode(7, OUTPUT); //Relay
  //////////PIN_SETTINGS//////////
  
  //////////RELAY_SETTINGS//////////
  digitalWrite(7, LOW);
  //////////RELAY_SETTINGS//////////
  
  //////////STARTER_NOTIFICATION//////////
  digitalWrite(5, HIGH);
  delay(1000);
  digitalWrite(5, LOW);
  delay(500);
  digitalWrite(5, HIGH);
  delay(500);
  digitalWrite(5, LOW);
  //////////STARTER_NOTIFICATION//////////
}

//////////AUTHENTICATED_UID//////////
String adminID[10]={"111111","222222","333333"};
//////////AUTHENTICATED_UID//////////

void loop(){  
  String uid;
  if(wg.available()){
    uid=String(wg.getCode(), HEX);
    Serial.println(uid);
    
    int flag=0;
    while(flag==0){
      for(int i=0; i<=sizeof(adminID); i++){
        if(uid==adminID[i]){   
          //////////BEEP//////////
          digitalWrite(5, HIGH);
          delay(100);
          digitalWrite(5, LOW);
          delay(100);
          digitalWrite(5, HIGH);
          delay(100);
          digitalWrite(5, LOW);
          //////////BEEP//////////
          //////////SERIAL_MONITOR//////////
          Serial.println("-------------------------------------");
          Serial.println("Autorizzo Sblocco: ");
          Serial.println(uid);
          Serial.println("-------------------------------------");
          //////////SERIAL_MONITOR//////////
          //////////START//////////
          digitalWrite(7, HIGH);
          delay(500);
          digitalWrite(7, LOW);
          //////////START//////////
          flag=1;
        }
      }
      if(flag==0){
        digitalWrite(7, LOW);
        //////////ALLARM//////////
        Serial.println("TAG NON AUTORIZZATO");
        Serial.println(uid);
        for(int buzz = 0; buzz <= 4; buzz++){
          digitalWrite(5, HIGH);
          delay(100);
          digitalWrite(5, LOW);
          delay(100);
        }
        //////////ALLARM//////////
        break;
      }
    }
  }
}
