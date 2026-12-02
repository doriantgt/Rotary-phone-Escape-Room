#include <sys/types.h>



  String gPhoneNumber = "";  

uint8_t rotaryBlinkLed = 26;
const uint8_t rotaryPin = 25;
bool hasUpdated;
bool rotaryPinState;



//static void IRAM_ATTR rotaryInterrupt() {    hasUpdated=true;  }
 void IRAM_ATTR rotaryInterrupt() {    hasUpdated=true;  }
   // rotaryPinState = LOW;



TaskHandle_t rotaryTaskHandle;

void rotaryTask( void * pvParameters ){ 
 // Serial.print("rotary task running on core ");
 // Serial.println(xPortGetCoreID());


  pinMode(rotaryBlinkLed, OUTPUT);
  int8_t currentDigit=-1;

  uint32_t startTime;
  uint16_t timeLength = 200;
  bool debouncedRotaryPinState;
  bool checkTimeOut=false;//stop checking last dial time for math
  bool ready =false;

   delay(500);//make sure all the variables are ready
   for(;;){

        //have the builtin led blink with the pulses
       rotaryPinState = digitalRead(rotaryPin);      digitalWrite(rotaryBlinkLed, rotaryPinState); //debug;

       //Serial.println(rotaryPinState);
      if(checkTimeOut ){
        
        if((uint32_t)millis()-startTime > timeLength){
          checkTimeOut = false;

         if(currentDigit > 0){ //make sure that it was a proper number spin
   
          currentDigit%=10;
          gPhoneNumber += currentDigit;
          Serial.println(gPhoneNumber);

         }
       
           currentDigit= -1; //set to negative 1 because there's one extra low pulse

        }

      }

  

   if(hasUpdated){ //has gone low
    playAudio(1); //to fast still need to stop dial sound
     
     delay(12);
     debouncedRotaryPinState=digitalRead(rotaryPin); 
     startTime = millis();

     if(!debouncedRotaryPinState){
   
       currentDigit++;
       rotaryPinState = digitalRead(rotaryPin); 
    
   // uint32_t number = esp_timer_get_time(); // some info about whats going on
   // printf( "%i  : %i  : %i \n", millis(), rotaryPinState,currentDigit);
    }
    hasUpdated=false;
    checkTimeOut = true;
   }

   //printf(" %i words(4bytes) of extra ram \n" ,uxTaskGetStackHighWaterMark(NULL));
   delay(1);
  } 
}

