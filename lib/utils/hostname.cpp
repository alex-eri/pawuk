
#include "hostname.hpp"

static Hwid hwid = {0};
static String hostname = String("gate-");

static bool hwid_set = false;

void setup_hwid()
{
    hwid.esp32.efusemac = ESP.getEfuseMac();
    hwid.esp32.chipId = 0;
    for (int i = 0; i < 17; i += 8)
    {
        hwid.esp32.chipId |= ((hwid.esp32.efusemac >> (40 - i)) & 0xff) << i;
    }
    hwid.esp32.pad = hwid.esp32.chipId;
    if (hwid.esp32.chipId == 0)
        hwid.esp32.chipId = -1;

    hostname = String("tlps-") + String(hwid.esp32.chipId, HEX);
    hwid_set = true;
}

static char hwids[33]={0};


String get_hwid() {
    if (hwid_set==false)
        setup_hwid();

    if ( strlen(hwids) == 0 )
        sprintf(hwids, "%016llx%016llx", hwid.upper,hwid.lower);

    return hwids;
}

const char *get_hostname()
{
    if (hwid_set==false)
        setup_hwid();
    return hostname.c_str();
}