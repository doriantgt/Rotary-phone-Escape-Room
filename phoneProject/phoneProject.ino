
String phoneNumberAnswer = "(801)"; //use any extra character to make it more readable they are cleaned up automatically
const int ledBuiltin = 2; //everything indicator

#include <playAudio.h>
#include <rotaryDial.h>
#include <handsetReceiver.h>
#include <coinCode.h>
#include <systemControl.h> //systemControl tells playAudio to do it's job


#include <CREATE_TASKS.h>



void setup() {
  
  pinMode(ledBuiltin, OUTPUT); //all device indicator

    Serial.begin(115200);
    delay(100);  Serial.println(phoneNumberAnswer);


  for(int i; i<phoneNumberAnswer.length(); i++){ //clean up phone number
   if( !isdigit(phoneNumberAnswer[i] ) ){ 
    phoneNumberAnswer.remove(i,1);
    i--; 
    }
  }


  delay(100); Serial.println(phoneNumberAnswer);

  delay(100);
  createTasks();



}

void loop() {
  vTaskDelete(nullptr);

}

