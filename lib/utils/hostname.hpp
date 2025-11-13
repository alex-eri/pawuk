#pragma once
#include <Arduino.h>

union Hwid {
    struct
    {
        uint32_t chipid;
        byte mac[6];
        byte mac2[6];
    } esp;
    struct
    {
        uint32_t chipId;
        uint32_t pad;
        uint64_t efusemac;
    } esp32;
    byte data[16];
    struct {
        uint64_t upper;
        uint64_t lower;
    };
};

const char *  get_hostname(void);
String get_hwid();