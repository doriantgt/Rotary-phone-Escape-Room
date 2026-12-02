//#include <stdint.h>


TaskHandle_t playAudioHandle;

uint8_t gPlayPin;

//these are all the audio pins I plan to use in the future not necissarlly all the pins for this project

const uint8_t audioPins [] = {16,  //1 short click
                              17,  //2 wrong number
                              18,  //3 receiver click
                              19,  //4 ring konichiwa
                              21,  //5 dial tone
                              22,  //6 
                              23,   //7   
                                }; //8 and 9 tbd. 1-7 are on the right side of the esp32 leaving the left open for otherstuff

//Task2code: blinks an LED every 700 ms

void playAudio(uint8_t audioTrack){ //1 indexed

  gPlayPin = audioTrack-1;
  vTaskResume(playAudioHandle);

}


void playAudioTask( void * pvParameters ){
//  Serial.print("playAudioTask running on core ");
//  Serial.println(xPortGetCoreID());

 for(uint8_t i; i<sizeof(audioPins); i++){
   pinMode(audioPins[i], OUTPUT);
   digitalWrite(audioPins[i],HIGH);
 }
 Serial.println("all audio HIGH");


 delay(500); 
  for(;;){
 vTaskSuspend( NULL );

 uint8_t tempPin = gPlayPin;// if two audios trigger while delay pins get stuck low
    digitalWrite(audioPins[tempPin],LOW);
    delay(50);
    digitalWrite(audioPins[tempPin],HIGH);

    printf("play audio track %i \n" , tempPin+1);


    
   
   //static bool printonce=true;
   //if(printonce){ printonce = false; printf("coin task %i wordsof extra ram \n" ,uxTaskGetStackHighWaterMark(NULL)); }
  }
}