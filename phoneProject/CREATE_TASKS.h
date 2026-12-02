
//Task1code: blinks an LED every 1000 ms


void createTasks() {
 

  pinMode(rotaryPin, INPUT_PULLDOWN); 
  attachInterrupt(digitalPinToInterrupt(rotaryPin), rotaryInterrupt,  CHANGE ); 
 xTaskCreatePinnedToCore(
                    rotaryTask,   /* Task function. */
                    "rotaryTask",     /* name of task. */
                    10000,       /* Stack size of task */
                    NULL,        /* parameter of the task */
                    1,           /* priority of the task higher is more important */
                    &rotaryTaskHandle,      /* Task handle to keep track of created task */
                    1);          /* pin task to core 0 */          


  pinMode(coinMicrophonePin, INPUT);//IF ISSUES CHANGE TO INPUT
  attachInterrupt(digitalPinToInterrupt(coinMicrophonePin), coinInteruppt, RISING); //you only need 1
  xTaskCreatePinnedToCore(
                    coinTask,   /* Task function. */
                    "coinTask",     /* name of task. */
                    5000,       /* Stack size of task */
                    NULL,        /* parameter of the task */
                    1,           /* priority of the task */
                    &coinTaskHandle,      /* Task handle to keep track of created task */
                    0);          /* pin task to core 1 */

  xTaskCreatePinnedToCore(
                    handsetReceiverTask,   /* Task function. */
                    "handsetReceiverTask",     /* name of task. */
                    5000,       /* Stack size of task */
                    NULL,        /* parameter of the task */
                    1,           /* priority of the task */
                    &handsetReceiverHandle,      /* Task handle to keep track of created task */
                    0);          /* pin task to core 1 */

   xTaskCreatePinnedToCore(
                    systemControlTask,   /* Task function. */
                    "systemControlTask",     /* name of task. */
                    5000,       /* Stack size of task */
                    NULL,        /* parameter of the task */
                    1,           /* priority of the task */
                    &systemControlTaskHandle,      /* Task handle to keep track of created task */
                    0);          /* pin task to core 1 */

    xTaskCreatePinnedToCore(
                    playAudioTask,   /* Task function. */
                    "playAudioTask",     /* name of task. */
                    5000,       /* Stack size of task */
                    NULL,        /* parameter of the task */
                    1,           /* priority of the task */
                    &playAudioHandle,      /* Task handle to keep track of created task */
                    0);          /* pin task to core 1 */
 
}

