#pragma once
class Center;

class InputReader
{
    static const int MAX_CARS = 5000;

public:
    bool read(const char* fileName, Center& center, char* errorMsg, int msgSize);
};
