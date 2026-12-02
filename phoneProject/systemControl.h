#include "esp32-hal-gpio.h"
//#include "HardwareSerial.h"
//#include <stdint.h>
TaskHandle_t systemControlTaskHandle;
#define gameCompletePin 13

//Task2code: blinks an LED every 700 ms
void systemControlTask( void * pvParameters ){
 // Serial.print("systemControl running on core ");
 // Serial.println(xPortGetCoreID());
  pinMode(gameCompletePin, OUTPUT);
  digitalWrite(gameCompletePin, LOW);
  bool lastHandsetState;
  bool coinAudioPlayed=false;
  bool wrongNumberPlayed=false;
  bool gameComplete =false;
  bool onTheRightTrack = false;
  String lastgPhoneNumber="";

 delay(500); 
  for(;;){
      if(!gameComplete){
      if(lastHandsetState != gHandsetIsUp){
         
         delay(60);
         //RESET clear number, clear coin
         playAudio(3); // PLAY PHONE CLICK
         }

         if( !gHandsetIsUp ){
         // Serial.println("reset everything"); delay(10);
          coinAudioPlayed = false;
          wrongNumberPlayed = false;

          gCoinInserted = false;
          gPhoneNumber = "";
          lastgPhoneNumber = "";
          onTheRightTrack = true; //stays true unless made false



          //don't store number //don't collect coin
         }


      if( gHandsetIsUp ){ 

      if(gCoinInserted){

        if(!coinAudioPlayed && onTheRightTrack){
          coinAudioPlayed = true;  
          Serial.println("play dial tone");
         playAudio(5);//dial tone
        } 
         }

         //not putting in a coin first makes onTheRightTrack false
         if(!onTheRightTrack){gCoinInserted=false;}//seems simple than other complex logic
          if(!gCoinInserted && gPhoneNumber.length() > 0 && !(gPhoneNumber == lastgPhoneNumber)
              || gPhoneNumber.length() > phoneNumberAnswer.length() &&  !(gPhoneNumber == lastgPhoneNumber)){
        onTheRightTrack = false;
        lastgPhoneNumber = gPhoneNumber;
        
            playAudio(2);//wrong number

             Serial.println("you need to insert a coin");

      }
        

      if(gPhoneNumber.length() == phoneNumberAnswer.length() && onTheRightTrack ){
          if(gPhoneNumber == phoneNumberAnswer){
            Serial.println("YAY");
              playAudio(4);
              gameComplete = true;
              digitalWrite(gameCompletePin, HIGH);
              delay(1000);
              digitalWrite(gameCompletePin, LOW);

          }else{  
            if(!wrongNumberPlayed ){
               lastgPhoneNumber = gPhoneNumber;
              wrongNumberPlayed = true;
            playAudio(2);//wrong number

             Serial.println("wrong number");
            }
             }
          //delay(1000);
         }
      }
    

    
    lastHandsetState = gHandsetIsUp;
     }//game complete
    
    delay(1);
   //static bool printonce=true;
   //if(printonce){ printonce = false; printf("coin task %i wordsof extra ram \n" ,uxTaskGetStackHighWaterMark(NULL)); }
     
  }
}