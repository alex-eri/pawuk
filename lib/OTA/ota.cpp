#include "ota.hpp"
#include <ArduinoOTA.h>
#include "hostname.hpp"

void ota_loop(void *parameter)
{
    while (1)
    {
        ArduinoOTA.handle();
        vTaskDelay(pdMS_TO_TICKS(100));
    }
    vTaskDelete(NULL);
}

void setup_ota(void)
{
    ArduinoOTA.setHostname(get_hostname());
    ArduinoOTA.begin();

    xTaskCreatePinnedToCore(
        ota_loop,
        "ota_loop",
        4096,
        NULL,
        3,
        NULL,
        0);
}