#pragma once
#include "physics/wind.hpp"

class Hangable
{
public:
    virtual ~Hangable() = default;
    virtual void hangStep(Wind wind) = 0;
};