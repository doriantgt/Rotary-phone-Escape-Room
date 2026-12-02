

TaskHandle_t handsetReceiverHandle;
const uint8_t handsetReceiverPin = 32;
bool gHandsetIsUp;

//
//static 
void IRAM_ATTR receiverInterrupt() { 
   vTaskResume(handsetReceiverHandle);    }


//Task2code: blinks an LED every 700 ms
void handsetReceiverTask( void * pvParameters ){
//  Serial.print("handsetReceiver running on core ");
 // Serial.println(xPortGetCoreID());

  pinMode(handsetReceiverPin, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(handsetReceiverPin), receiverInterrupt, CHANGE); //you only need 1
   gHandsetIsUp = digitalRead(handsetReceiverPin);



  delay(500);//make sure all the variables are ready
  for(;;){

    vTaskSuspend(handsetReceiverHandle);
      digitalWrite(ledBuiltin, HIGH); //debug;
    delay(100);
       gHandsetIsUp = digitalRead(handsetReceiverPin);
      digitalWrite(ledBuiltin, LOW); //debug;  

       printf("receiver is %i \n" , gHandsetIsUp);
  }
}