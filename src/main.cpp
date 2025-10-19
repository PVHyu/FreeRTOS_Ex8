#include <Arduino.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

void vTask1(void *pvParameters);
void vTask2(void *pvParameters);

TaskHandle_t xTask2Handle = NULL;

void setup() {
    Serial.begin(9600);
    xTaskCreate(vTask1, "Task 1", 2000, NULL, 2, NULL);
    xTaskCreate(vTask2, "Task 2", 2000, NULL, 1, &xTask2Handle);
    vTaskStartScheduler(); 
    while(1);
}

void vTask1(void *pvParameters) {
    UBaseType_t uxPriority = uxTaskPriorityGet(NULL);
    for (;;) {
        Serial.println("Task 1 is running");
        Serial.println("About to raise the Task 2 priority");
        vTaskPrioritySet(xTask2Handle, (uxPriority + 1));
    }
}

void vTask2(void *pvParameters) {
    UBaseType_t uxPriority = uxTaskPriorityGet(NULL);
    for (;;) {
        Serial.println("Task 2 is running");
        Serial.println("About to lower the Task 2 priority");
        vTaskPrioritySet(NULL, (uxPriority - 2));
    }
}

void loop() {}
