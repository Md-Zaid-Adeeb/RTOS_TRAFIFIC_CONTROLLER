/*
  RTOS Based Smart Traffic Controller
  -------------------------------------
  Platform   : Arduino Mega (simulated on Wokwi)
  RTOS       : FreeRTOS (Arduino_FreeRTOS library)
  Author     : MD ZAID ADEEB

  Description:
  Two FreeRTOS tasks run concurrently:
    1. TaskTrafficLight  -> Controls the Red/Yellow/Green light sequence
    2. TaskPedestrian     -> Monitors a pedestrian push-button

  A FreeRTOS Queue is used for inter-task communication:
  when the pedestrian button is pressed, TaskPedestrian sends a
  request to TaskTrafficLight, which safely inserts a pedestrian
  crossing phase into the light sequence.
*/

#include <Arduino_FreeRTOS.h>
#include <queue.h>
#include <semphr.h>

// ---------- Pin Definitions ----------
#define RED_LED     8
#define YELLOW_LED  9
#define GREEN_LED   10
#define PED_LED     11   // Pedestrian "Walk" indicator
#define PED_BUTTON  2    // Push button (interrupt capable pin on Mega)

// ---------- RTOS Handles ----------
QueueHandle_t pedestrianQueue;
SemaphoreHandle_t xSerialSemaphore;   // Protects Serial prints across tasks

// ---------- Task Prototypes ----------
void TaskTrafficLight(void *pvParameters);
void TaskPedestrian(void *pvParameters);

void setup() {
  Serial.begin(9600);

  pinMode(RED_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(PED_LED, OUTPUT);
  pinMode(PED_BUTTON, INPUT_PULLUP);

  // Queue: holds up to 1 pedestrian request at a time
  pedestrianQueue = xQueueCreate(1, sizeof(bool));

  if (xSerialSemaphore == NULL) {
    xSerialSemaphore = xSemaphoreCreateMutex();
    if (xSerialSemaphore != NULL) xSemaphoreGive(xSerialSemaphore);
  }

  // Create tasks and pin them to run under the FreeRTOS scheduler
  xTaskCreate(TaskTrafficLight, "TrafficLight", 128, NULL, 2, NULL);
  xTaskCreate(TaskPedestrian,   "Pedestrian",   128, NULL, 1, NULL);

  // Scheduler takes over from here — loop() is never really used
  vTaskStartScheduler();
}

void loop() {
  // Empty. Everything happens inside FreeRTOS tasks.
}

// =========================================================
// TASK 1: Handles the main Red -> Green -> Yellow sequence
// =========================================================
void TaskTrafficLight(void *pvParameters) {
  (void) pvParameters;
  bool pedestrianRequest = false;

  for (;;) {
    // ---- RED ----
    digitalWrite(RED_LED, HIGH);
    digitalWrite(YELLOW_LED, LOW);
    digitalWrite(GREEN_LED, LOW);
    safePrint("RED - Stop");
    vTaskDelay(pdMS_TO_TICKS(4000));

    // ---- GREEN ----
    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
    safePrint("GREEN - Go");
    vTaskDelay(pdMS_TO_TICKS(4000));

    // ---- YELLOW ----
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(YELLOW_LED, HIGH);
    safePrint("YELLOW - Prepare to stop");
    vTaskDelay(pdMS_TO_TICKS(1500));
    digitalWrite(YELLOW_LED, LOW);

    // ---- Check if a pedestrian requested to cross ----
    if (xQueueReceive(pedestrianQueue, &pedestrianRequest, 0) == pdTRUE) {
      if (pedestrianRequest) {
        digitalWrite(RED_LED, HIGH);      // Vehicles stay stopped
        digitalWrite(PED_LED, HIGH);      // Pedestrian walk signal ON
        safePrint("PEDESTRIAN CROSSING - Walk");
        vTaskDelay(pdMS_TO_TICKS(5000));
        digitalWrite(PED_LED, LOW);
        safePrint("Pedestrian phase complete");
      }
    }
  }
}

// =========================================================
// TASK 2: Monitors the pedestrian button independently
// =========================================================
void TaskPedestrian(void *pvParameters) {
  (void) pvParameters;
  bool requestFlag = true;

  for (;;) {
    if (digitalRead(PED_BUTTON) == LOW) {   // Button pressed (active LOW)
      safePrint("Pedestrian button pressed - request queued");
      xQueueOverwrite(pedestrianQueue, &requestFlag);
      vTaskDelay(pdMS_TO_TICKS(1000)); // simple debounce
    }
    vTaskDelay(pdMS_TO_TICKS(100)); // polling interval
  }
}

// =========================================================
// Helper: thread-safe Serial printing using a mutex semaphore
// =========================================================
void safePrint(const char *msg) {
  if (xSemaphoreTake(xSerialSemaphore, (TickType_t)5) == pdTRUE) {
    Serial.println(msg);
    xSemaphoreGive(xSerialSemaphore);
  }
}
