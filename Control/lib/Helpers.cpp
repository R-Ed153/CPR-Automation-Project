#include <Arduino.h>
#include "Helpers.h"

int parse_int(const char *message)
{
    errno = 0;
    char *endptr = nullptr;
    int result = strtol(message, &endptr, 10);
    if (endptr == message)
    {
        // string did not start with numbers
        result = -1;
    }
    return result;
}

float parse_float(const char *message)
{
    errno = 0;
    char *endptr = nullptr;
    float result = strtof(message, &endptr);
    if (endptr == message)
    {
        result = -1;
    }

    return result;
}