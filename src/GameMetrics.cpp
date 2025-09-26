#include"GameMetrics.hpp"

#include<cassert>

Location Location::nextLocation(uint8_t dir)const {
    CoordT x=this->x,y=this->y;

    switch (dir)
    {
    case Direction::UP_LEFT:
    case Direction::LEFT:
    case Direction::DOWN_LEFT:
        assert(x!=0);
        x--;
        break;
    case Direction::UP_RIGHT:
    case Direction::RIGHT:
    case Direction::DOWN_RIGHT:
        assert(x!=(uint8_t)(-1));
        x++;
    default:
        break;
    }

    switch (dir)
    {
    case Direction::UP_LEFT:
    case Direction::UP:
    case Direction::UP_RIGHT:
        assert(y!=0);
        y--;
        break;
    case Direction::DOWN_LEFT:
    case Direction::DOWN:
    case Direction::DOWN_RIGHT:
        assert(y!=(uint8_t)(-1));
        y++;
    default:
        break;
    }
    return{x,y};
}