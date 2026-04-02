#pragma once
#include "FreeRTOS.h"
#include "queue.h"
#include <vector>
#include <map>

// Observer Pattern for Event-Driven Architecture
enum EventType {
    EVENT_PH_LOW,
    EVENT_PH_HIGH,
    EVENT_WATER_LEVEL_LOW,
    EVENT_TIMER_IRRIGATION,
    EVENT_SYSTEM_FAULT
};

struct Event {
    EventType type;
    void* payload;
};

class IObserver {
public:
    virtual void onEvent(const Event& e) = 0;
};

class EventBus {
private:
    std::map<EventType, std::vector<IObserver*>> subscribers;
    QueueHandle_t eventQueue;
    
    EventBus() {
        eventQueue = xQueueCreate(32, sizeof(Event));
    }

public:
    static EventBus& getInstance() {
        static EventBus instance;
        return instance;
    }

    void subscribe(EventType type, IObserver* observer) {
        subscribers[type].push_back(observer);
    }

    void publishFromISR(EventType type, void* payload, BaseType_t* pxHigherPriorityTaskWoken) {
        Event e = {type, payload};
        xQueueSendFromISR(eventQueue, &e, pxHigherPriorityTaskWoken);
    }

    void processEvents() {
        Event e;
        if (xQueueReceive(eventQueue, &e, 0) == pdTRUE) {
            for (auto observer : subscribers[e.type]) {
                observer->onEvent(e);
            }
        }
    }
};
