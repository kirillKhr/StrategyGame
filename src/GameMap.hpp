#pragma once

#include"GameMetrics.hpp"
#include"Unit.hpp"

#include<cstdint>

#define GAME_MAP_MIN_SIZE 60
#define GAME_MAP_MAX_SIZE 254


class GameMap{
    
    public: 
        
    using ContinentId=uint8_t;

    enum class PlayerType{
        HUM=0,
        COM=1
    };
    enum class PlayerId{
        PL1=0,
        PL2=1
    };
    
    struct Cell{
        enum class GroundType{
            LAND=0,
            WATER=1
        } groundType;
        
        ContinentId continent;
        Unit* unit;

        enum class Visibility{
            #define U(i,n,p,m) n=i,
            #include"UnitTypeDefs.hpp"
            #undef U
            INDEP_CITY,
            NONE,
            UNEXP
        }vis[2];
    };
        
    static const GameMap::ContinentId NO_CONTINENT=0;
        
    
    private:
        CoordT width, height;
        Cell* cells;
        PlayerId curPl;
        Unit *movingUnit=nullptr;

    public:
        GameMap(CoordT width, CoordT height);
        void generate();
        void nextPlayer();
        void makeMove(uint8_t dir);
        bool getAllowedMove(Location* loc, Directions dirs)const;
        bool getUnconfCity(Location *loc)const;
        void confirmNewUnit(Location loc);
        bool getNewUnit(Location* loc, Unit::Type* type)const;
        void GameMap::updateMoveCap();
        void incProd();
        void setProd(Location cityLoc, Unit::Type type);
        Unit::Type getUnitType(Location loc)const;
        Unit::Owner getUnitOwner(Location loc)const;
        bool hasUnit(Location loc)const;
        Cell::Visibility getVisibility(PlayerId pl, Location loc)const;
        Cell::GroundType getGroundType(Location loc)const;
        bool isExplored(PlayerId pl, Location loc)const;
        PlayerId getPlayer()const{return curPl;}
        bool inRange(Point p)const;
        bool inRange(Location l)const; 
        CoordT getWidth()const {return width;}
        CoordT getHeight()const {return height;}
        ~GameMap(); 

    private:

        void placeUnit(Unit* u, Location loc);
        const Unit *const *getUnmovedUnit(Location loc)const;
        Unit ** getUnmovedUnit(Location loc);
        bool canBePlaced(Unit::Type t, Location loc)const;
        void getAllowedDirs(Unit::Type t, Location loc, Directions dirs)const;
        Cell& getCell(Location loc);
        const Cell& getCell(Location loc)const;
        const Unit& getUnit(Location loc)const;
        Unit& getUnit(Location loc);
        void watchArea(PlayerId pl, Location loc);

        Location nextLocation(Location loc,uint8_t dir)const;
        void deleteUnits();
        ContinentId nearbyContinentIds(Location loc, ContinentId max);
        bool nearbyContinent(Location loc, ContinentId id);
        ContinentId nearbyContinent(Location loc);


};