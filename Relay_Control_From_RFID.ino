#include <LiquidCrystal_I2C.h>
#include <SPI.h>
#include <RFID.h>
#define SDA_DIO 10  
#define RESET_DIO 9
LiquidCrystal_I2C lcd (0x3f,20,4);
RFID RC522(SDA_DIO, RESET_DIO); 
unsigned long time; 
 
void setup(){ 
  Serial.begin(9600);
  
  //////////SPI//////////
  SPI.begin();
  //////////SPI//////////
   
  //////////RFID_INITIALIZATION//////////
  RC522.init();
  //////////RFID_INITIALIZATION//////////

  //////////LCD_INITIALIZATION//////////
  lcd.init();
  lcd.backlight();
  //////////LCD_INITIALIZATION//////////
  
  //////////PIN_SETTINGS//////////
  pinMode(5, OUTPUT);
  pinMode(2, OUTPUT);
  //////////PIN_SETTINGS//////////
  
  //////////RELAY_SETTINGS//////////
  digitalWrite(2, LOW);
  //////////RELAY_SETTINGS//////////
  
  //////////STARTER_NOTIFICATION//////////
  digitalWrite(5, HIGH);
  delay(1000);
  digitalWrite(5, LOW);
  delay(500);
  digitalWrite(5, HIGH);
  delay(500);
  digitalWrite(5, LOW);
  lcd.clear();
  lcd.setCursor(3,1);
  lcd.print("Sistema Attivo");
  //////////STARTER_NOTIFICATION//////////
}


////////////////////////////////////////////////////////
String adminID[10]={"0a1b2c3d4e","1a2b3c4d5e","2a3b4c5d6e",
                    "3a4b5c6d7e","4a5b6c7d8e","5a6b7c8d9e"};

void loop(){
  if (RC522.isCard()){
    RC522.readCardSerial();//lettura UID
    String uid;
    for(int i = 0; i <= 4; i++)
    {
      uid+= String (RC522.serNum[i],HEX);//Inserimento dell' UID all' interno di una variabile di tipo string
    }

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
          digitalWrite(2, HIGH);
          delay(500);
          digitalWrite(2, LOW);
          //////////START//////////
          //////////LCD//////////
          lcd.clear();
          lcd.setCursor(1,1);
          lcd.print("Autorizzo Sblocco:");
          lcd.setCursor(3,2);
          lcd.print("UID: ");
          lcd.print(uid);
          delay(2000);
          lcd.clear();
          lcd.setCursor(3,1);
          lcd.print("Sistema Attivo");
          //////////LCD//////////
          flag=1;
        }
      }
      if(flag==0){
        digitalWrite(2, LOW);
        //////////ALLARM//////////
        Serial.println("TAG NON AUTORIZZATO");
        Serial.println(uid);
        for(int buzz = 0; buzz <= 4; buzz++){
        digitalWrite(5, HIGH);
        delay(100);
        digitalWrite(5, LOW);
        delay(100);
        }
        //////////LCD//////////
        lcd.clear();
        lcd.setCursor(3,1);
        lcd.print("ACCESSO NEGATO");
        lcd.setCursor(3,2);
        lcd.print("UID: ");
        lcd.print(uid);
        delay(2000);
        lcd.clear();
        lcd.setCursor(3,1);
        lcd.print("Sistema Attivo");
        //////////LCD//////////
        //////////ALLARM//////////
        break;
      }
    }
  }  
}
