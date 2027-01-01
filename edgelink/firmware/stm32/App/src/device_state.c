#include "device_state.h"

DeviceState DeviceState_Transition(DeviceState current, DeviceEvent event)
{
    switch (current) {
    case DEVICE_STATE_RESET:
        return event == DEVICE_EVENT_BOOT ? DEVICE_STATE_INITIALIZING : current;
    case DEVICE_STATE_INITIALIZING:
        if (event == DEVICE_EVENT_INITIALIZATION_SUCCEEDED) return DEVICE_STATE_READY;
        if (event == DEVICE_EVENT_INITIALIZATION_FAILED) return DEVICE_STATE_DEGRADED;
        return current;
    case DEVICE_STATE_READY:
        return event == DEVICE_EVENT_START ? DEVICE_STATE_RUNNING : current;
    case DEVICE_STATE_RUNNING:
        return (event == DEVICE_EVENT_INITIALIZATION_FAILED || event == DEVICE_EVENT_SAMPLE_FAILED)
                   ? DEVICE_STATE_DEGRADED
                   : current;
    case DEVICE_STATE_DEGRADED:
        if (event == DEVICE_EVENT_INITIALIZATION_SUCCEEDED || event == DEVICE_EVENT_SAMPLE_SUCCEEDED) {
            return DEVICE_STATE_RUNNING;
        }
        return current;
    default:
        return current;
    }
}
