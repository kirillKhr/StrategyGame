#pragma once
#include<cstdint>

using CoordT = uint8_t;
using DimensionT=int32_t;
using Directions=bool[8];

struct Location
{
    CoordT x,y;
    Location nextLocation(uint8_t dir)const;
};

struct Point
{
    DimensionT x,y;
};

namespace Direction{
    static const uint8_t 
        UP=0,
        UP_RIGHT=1,
        RIGHT=2,
        DOWN_RIGHT=3,
        DOWN=4,
        DOWN_LEFT=5,
        LEFT=6,
        UP_LEFT=7,
        NONE=8;
};



inline bool operator==(Location l1, Location l2){
    return (l1.x==l2.x)&&(l1.y==l2.y);
}

//inline Location pointToLocation(Point& p){
    //assert()
//}