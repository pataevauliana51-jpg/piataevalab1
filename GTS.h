#pragma once
#include "Pipe.h"
#include "Station.h"
#include <vector>
class GTS
{
private:
    std::vector<Pipe> pipes;
    std::vector<Station> stations;
public:
    void run();
};