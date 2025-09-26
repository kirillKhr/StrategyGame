#pragma once
#include"GameMetrics.hpp"
#include"Unit.hpp"

struct GameMode{

    enum class Type{
        WAIT=0,
        REQ_PROD=1,
        MOVE=2,
        NEW_UNIT=3
    }type;

    Location target;
    Unit::Type targetType;
    Directions moveDirs;
};