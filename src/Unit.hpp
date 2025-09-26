#pragma once

#include"GameMetrics.hpp"
#include<cstdint>

#define UNIT_TYPES_COUNT 4


struct Unit{

    static const uint8_t PROD_TIME[UNIT_TYPES_COUNT];
    static const char* const TYPE_NAME[UNIT_TYPES_COUNT];
    static const uint8_t Unit::MAX_MOVE[UNIT_TYPES_COUNT];

    enum class Type{

        #define U(i,n,p,m) n=i,
        #include"UnitTypeDefs.hpp"
        #undef  U

        NONE

    }type;

    Unit* next;
    Location loc;

    enum class Owner{
        NONE=2,
        PL1=0,
        PL2=1
    }owner;

    uint8_t moves;

    struct City{
        Type prodType;
        uint8_t prodCount;

        inline bool isReady()const{
            return prodCount==PROD_TIME[(int)prodType];
        }

    }city;
};