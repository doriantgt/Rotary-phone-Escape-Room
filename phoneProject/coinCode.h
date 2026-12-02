//#include <sys/types.h>

bool playCoinAudio = false;
uint8_t coinMicrophonePin = 33;
// interuppt to detect coin inserted
// then let the task handle the bouncing
bool gCoinInserted = false;
bool coinInsertedTrigger=0;

static void IRAM_ATTR coinInteruppt() { 
  
  coinInsertedTrigger = true;    }




TaskHandle_t coinTaskHandle;
//mostly just a debounce for the interrupt
void coinTask( void * pvParameters ){ 
  //Serial.print("coin task runnig on core ");
  Serial.println(xPortGetCoreID());

 // pinMode(coinMicrophonePin, INPUT);//IF ISSUES CHANGE TO INPUT
 // attachInterrupt(digitalPinToInterrupt(coinMicrophonePin), coinInteruppt, RISING); //you only need 1

    delay(500);//make sure all the variables are ready
  for(;;){
  //Serial.println("cointask");

   if(coinInsertedTrigger){
    digitalWrite(ledBuiltin, HIGH); //debug;
    delay(100);
    digitalWrite(ledBuiltin, LOW); //debug;
    coinInsertedTrigger=false; //reset interrupt
    gCoinInserted=true;//handle at systemControl
    Serial.println("coin intserted");
      
      
   }
   //static bool printonce=true;
   //if(printonce){ printonce = false; printf("coin task %i wordsof extra ram \n" ,uxTaskGetStackHighWaterMark(NULL)); }
  
  delay(1);

  }
}