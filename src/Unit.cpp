#include"Unit.hpp"

const char* const Unit::TYPE_NAME[UNIT_TYPES_COUNT]={
    #define U(i, n, p, m) #n,
    #include"UnitTypeDefs.hpp"
    #undef U
};

const uint8_t Unit::PROD_TIME[UNIT_TYPES_COUNT]={
    #define U(i, n, p, m) p,
    #include"UnitTypeDefs.hpp"
    #undef U
};

const uint8_t Unit::MAX_MOVE[UNIT_TYPES_COUNT]={
    #define U(i, n, p, m) m,
    #include"UnitTypeDefs.hpp"
    #undef U
};





