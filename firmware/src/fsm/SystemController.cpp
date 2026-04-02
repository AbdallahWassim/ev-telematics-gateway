#include "SystemController.h"
#include "EventBus.h"

// FSM Implementation using the State Design Pattern
void SystemController::init() {
    currentState = &IdleState::getInstance();
    
    // Subscribe to system events
    EventBus::getInstance().subscribe(EVENT_PH_LOW, this);
    EventBus::getInstance().subscribe(EVENT_WATER_LEVEL_LOW, this);
    EventBus::getInstance().subscribe(EVENT_SYSTEM_FAULT, this);
}

void SystemController::onEvent(const Event& e) {
    // Event-Driven transition handling
    if (e.type == EVENT_SYSTEM_FAULT) {
        transitionTo(&FaultState::getInstance());
        return;
    }
    
    // Delegate event handling to the current state
    currentState->handleEvent(this, e);
}

void SystemController::transitionTo(State* newState) {
    if (currentState != nullptr) {
        currentState->exit(this);
    }
    currentState = newState;
    currentState->enter(this);
}

// Example State Implementation
void IdleState::handleEvent(SystemController* ctx, const Event& e) {
    if (e.type == EVENT_PH_LOW) {
        ctx->transitionTo(&DosingState::getInstance());
    } else if (e.type == EVENT_TIMER_IRRIGATION) {
        ctx->transitionTo(&IrrigationState::getInstance());
    }
}
