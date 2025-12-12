#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);

#include <Wire.h>

#include <SoftwareSerial.h>

SoftwareSerial BT(10, 11); // RX, TX


bool flag=false;
int ledR = 2;
int ledG = 3;
int ledY = 4;
int relayPin = 5;
int buzzer=6;

// Store the last message shown
String currentMessage = "";
bool flag1=false;
bool flag2=false;
void setup() {
  Serial.begin(9600);
  BT.begin(9600);

  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("BT Ready");

  pinMode(ledR, OUTPUT);
  pinMode(ledG, OUTPUT);
  pinMode(ledY, OUTPUT);
  pinMode(relayPin, OUTPUT);
 pinMode(buzzer, OUTPUT);
  digitalWrite(ledR, LOW);
  digitalWrite(ledG, LOW);
  digitalWrite(ledY, LOW);
  digitalWrite(relayPin, LOW);
}

void loop() {
  if (BT.available() > 0) {
    String btMessage = BT.readStringUntil('\n'); // Read full message
    btMessage.trim(); // Remove whitespace

    Serial.print("BT Message: ");
    Serial.println(btMessage);
int value = 0;
String status="";
if (btMessage.endsWith("c")) {
  status="c";
} else {
 status="d";
}



btMessage.remove(btMessage.length() - 1);   

Serial.println(btMessage); 

//status=status+" "+btMessage+" %";


if (isNumeric(btMessage)) {
  value = btMessage.toInt();
  Serial.println(value);
  if(value<30)
  {
    digitalWrite(ledR, HIGH); digitalWrite(ledG, LOW); digitalWrite(ledY, LOW);
  }
  else if(value>=30 && value<=70)
  {
  digitalWrite(ledY, HIGH); digitalWrite(ledR, LOW); digitalWrite(ledG, LOW);
  }
  else{

     digitalWrite(ledG, HIGH); digitalWrite(ledR, LOW); digitalWrite(ledY, LOW);
     if(value>=79)
     {

       lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Charge Completed");
      lcd.setCursor(0, 1);
      
      lcd.print(String(value)+" %");
      currentMessage = "Charge Completed";
      if(flag2==false){
      tone(buzzer, 1000);  // 1 kHz beep
  delay(10000);

  noTone(buzzer); 
   digitalWrite(relayPin, HIGH);
   flag=true;
   flag1=true;
   flag2=true;
     }
     }
  }
} 
    // --- Command block: control LEDs / relay ---
    if (btMessage == "r") {
      digitalWrite(ledR, HIGH); digitalWrite(ledG, LOW); digitalWrite(ledY, LOW);
    } else if (btMessage == "R") digitalWrite(ledR, LOW);

    else if (btMessage == "g") {
      digitalWrite(ledG, HIGH); digitalWrite(ledR, LOW); digitalWrite(ledY, LOW);
    } else if (btMessage == "G") digitalWrite(ledG, LOW);

    else if (btMessage == "y") {
      digitalWrite(ledY, HIGH); digitalWrite(ledR, LOW); digitalWrite(ledG, LOW);
    } else if (btMessage == "Y") digitalWrite(ledY, LOW);

    else if (btMessage == "O" || btMessage == "l") { // Turn relay ON
      digitalWrite(relayPin, HIGH);
    } else if (btMessage == "F" || btMessage == "L") { // Turn relay OFF
      digitalWrite(relayPin, LOW);
    }
else if (status == "c") {
       lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Charging");
      lcd.setCursor(0, 1);
      
      lcd.print(String(value)+" %");
      currentMessage = "Charging";
      if(flag==false)
      {
   tone(buzzer, 1000);  // 1 kHz beep
  delay(2000);

  noTone(buzzer);      // stop beep
  flag=true;
flag1=false;
      }
      else{
        noTone(buzzer); 
      }
   
 
    }
    else if (status == "d") {
       lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Not Charging");
      
      currentMessage = "Not Charging";

    if(flag1==false)
      {
   tone(buzzer, 1000);  // 1 kHz beep
  delay(2000);

  noTone(buzzer);      // stop beep
  flag=false;
  flag1=true;

      }
      else{
        noTone(buzzer); 
      }
   digitalWrite(relayPin, LOW);
    }
    // --- Display message only if not a command ---
    // else if (btMessage.length() > 0 && btMessage != currentMessage) {
    //   lcd.clear();
    //   lcd.setCursor(0, 0);
    //   lcd.print("Message:");
    //   lcd.setCursor(0, 1);
    //   lcd.print(btMessage);
    //   currentMessage = btMessage; // Store message to avoid repetition
    // }
  }

}
  bool isNumeric(String s) {
  for (int i = 0; i < s.length(); i++) {
    if (!isDigit(s[i])) return false;
  }
  return true;
}

