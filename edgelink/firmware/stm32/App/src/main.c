#include "board.h"
#include "bmp180.h"
#include "uart_log.h"

static void log_sensor_status(BMP180_Status status)
{
    if (status == BMP180_OK) UART2_SendString("BMP180 detected and calibrated\r\n");
    else if (status == BMP180_ERR_NOT_FOUND) UART2_SendString("BMP180 not found at 0x77; retrying\r\n");
    else UART2_SendString("BMP180 initialization error; retrying\r\n");
}

static void log_integer(int32_t value)
{
    char digits[10];
    unsigned int count = 0;
    uint32_t magnitude;
    if (value < 0) {
        UART2_SendString("-");
        magnitude = 0U - (uint32_t)value; /* well-defined for INT32_MIN */
    } else {
        magnitude = (uint32_t)value;
    }
    do {
        digits[count++] = (char)('0' + (magnitude % 10U));
        magnitude /= 10U;
    } while (magnitude != 0U);
    while (count != 0U) {
        char digit[2] = { digits[--count], '\0' };
        UART2_SendString(digit);
    }
}

int main(void)
{
    Board_Init();
    UART2_Init();
    UART2_SendString("EdgeLink firmware starting; I2C1 100 kHz, UART2 115200\r\n");

    BMP180_Status sensor_status = BMP180_Init();
    log_sensor_status(sensor_status);
    if (sensor_status == BMP180_OK) Board_DelayMs(10U);
    bool button_pressed = Board_UserButtonPressed();
    uint32_t button_events = Board_ButtonEventCount();
    uint32_t sensor_errors = sensor_status == BMP180_OK ? 0U : 1U;
    uint32_t last_missed_samples = 0U;
    uint32_t last_reported_sensor_errors = sensor_errors;
    Board_SamplingStart();

    for (;;) {
        if (Board_TakeSamplingTick()) {
            Board_StatusLedToggle();

            if (sensor_status == BMP180_OK) {
                BMP180_Sample sample;
                if (BMP180_ReadSample(&sample, Board_DelayMs) == BMP180_OK) {
                    UART2_SendString("BMP180 temperature 0.1C / pressure Pa: ");
                    log_integer(sample.temperature_tenths_c);
                    UART2_SendString("/");
                    log_integer((int32_t)sample.pressure_pa);
                    UART2_SendString("\r\n");
                } else {
                    sensor_status = BMP180_ERR_I2C;
                    if (sensor_errors != UINT32_MAX) ++sensor_errors;
                    log_sensor_status(sensor_status);
                }
            } else {
                sensor_status = BMP180_Init();
                if (sensor_status == BMP180_OK) log_sensor_status(sensor_status);
                else if (sensor_errors != UINT32_MAX) ++sensor_errors;
            }
            Board_SamplingComplete();

            uint32_t missed_samples = Board_MissedSampleCount();
            if (missed_samples != last_missed_samples || sensor_errors != last_reported_sensor_errors) {
                UART2_SendString("Missed samples / sensor errors: ");
                log_integer((int32_t)missed_samples);
                UART2_SendString("/");
                log_integer((int32_t)sensor_errors);
                UART2_SendString("\r\n");
                last_missed_samples = missed_samples;
                last_reported_sensor_errors = sensor_errors;
            }
        }

        uint32_t current_button_events = Board_ButtonEventCount();
        if (current_button_events != button_events) {
            Board_DelayMs(20U); /* Debounce outside the interrupt handler. */
            bool current_button = Board_UserButtonPressed();
            if (current_button != button_pressed) {
                UART2_SendString(current_button ? "User button pressed\r\n" : "User button released\r\n");
                button_pressed = current_button;
            }
            button_events = current_button_events;
        }

        Board_WaitForEvent();
    }
}
