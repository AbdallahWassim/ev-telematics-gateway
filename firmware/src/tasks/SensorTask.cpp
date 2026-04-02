#include "FreeRTOS.h"
#include "task.h"
#include "EventBus.h"
#include "HardwareI2C.h"

// FreeRTOS Task for Sensor Data Acquisition
void vSensorTask(void *pvParameters) {
    TickType_t xLastWakeTime = xTaskGetTickCount();
    const TickType_t xFrequency = pdMS_TO_TICKS(1000); // 1Hz sampling
    
    float currentPh = 7.0f;
    
    for(;;) {
        // Read from I2C ADC
        uint16_t rawAdc = HardwareI2C::readRegister(I2C_ADDR_ADC, REG_PH_DATA);
        currentPh = convertRawToPh(rawAdc);
        
        // Evaluate and trigger events
        if (currentPh < 5.5f) {
            EventBus::getInstance().publish(EVENT_PH_LOW, &currentPh);
        } else if (currentPh > 6.5f) {
            EventBus::getInstance().publish(EVENT_PH_HIGH, &currentPh);
        }
        
        // Block task until next cycle
        vTaskDelayUntil(&xLastWakeTime, xFrequency);
    }
}
