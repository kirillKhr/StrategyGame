#include"GameMap.hpp"

#include"Random.hpp"

#include<glad/glad.h>


#include<cassert>
#include<iostream>
#include<limits>

//#define UNIT_BUF_INIT_CAP 255

/*static const Unit EMPTY_UNIT={
    Unit::Type::NONE    
};*/

GameMap::GameMap(CoordT width, CoordT height):
    width(width),
    height(height)
{

    assert(
        (width>=GAME_MAP_MIN_SIZE)&&
        (height>=GAME_MAP_MIN_SIZE)&&
        (width<=GAME_MAP_MAX_SIZE)&&
        (height<=GAME_MAP_MAX_SIZE)
    );

    cells=new Cell[width*height];

    for(size_t i=0;i<width*height;i++)
        cells[i].unit=nullptr;
    
    //unitBuf=new Unit[UNIT_BUF_INIT_CAP];
    
}

void GameMap::watchArea(PlayerId pl, Location loc){
    assert(
        hasUnit(loc)&&
        getUnit(loc).owner==(Unit::Owner)pl
    );
    
    for(DimensionT y=loc.y-1;y<=loc.y+1;y++){
        for(DimensionT x=loc.x-1;x<=loc.x+1;x++){
            if(inRange(Point{x,y})){
                Location l={(CoordT)x,(CoordT)y};
                Cell& c=getCell(l);
                if(hasUnit(l)){
                    const Unit& u=getUnit(l);
                    std::cout<<(int)u.owner<<std::endl;
                    if(u.owner!=(Unit::Owner)pl){
                        if((u.type==Unit::Type::CITY)&&(u.owner==Unit::Owner::NONE))
                            c.vis[(int)pl]=Cell::Visibility::INDEP_CITY;
                        else
                            c.vis[(int)pl]=(Cell::Visibility)u.type;
                    }
                    else
                        c.vis[(int)pl]=Cell::Visibility::NONE;
                }else
                    c.vis[(int)pl]=Cell::Visibility::NONE;
            }
        }
    }
}

void GameMap::generate(){
    
    static const uint16_t continentMax=23, landMax=800, cityMax=50,seaCity=30, pl2CityCount=2;
    static const CoordT X_END_CONTINENT=std::numeric_limits<CoordT>::max();

    unsigned int seed=time(NULL);

    std::cout<<"generation seed: "<<seed<<std::endl;
    srand(seed);

    //clear units
    /*for(size_t i=0;i<UNIT_BUF_INIT_CAP;i++){
        unitBuf[i].type=Unit::Type::NONE;
    }*/
    deleteUnits();


    //clear tiles
    for(size_t i=0;i<width*height;i++){
        cells[i].continent=NO_CONTINENT;
        cells[i].groundType=Cell::GroundType::WATER;
        cells[i].unit=nullptr;
        cells[i].vis[0]=Cell::Visibility::UNEXP;
        cells[i].vis[1]=Cell::Visibility::UNEXP;
    }
    

    DimensionT maxX=width-1,maxY=height-1;

    ContinentId continent=0;
    DimensionT x;
    CoordT y;
    uint16_t landCount=0;
    

    landCount=0;
    do{
        continent++;
        
        do{
            x=randRange(1,maxX-1);
            y=randRange(1,maxY-1);
        }while(getCell({(CoordT)x,y}).continent||nearbyContinent({(CoordT)x,y})!=NO_CONTINENT);
        
        
        landCount++;
        Cell& c=getCell({(CoordT)x,y});
        c.groundType=Cell::GroundType::LAND;
        c.continent=continent;

        DimensionT x1=x;
        uint8_t n=0;

        do{
            y++;
            n++;
            switch(randRange(0,n)){
                case 0,4: break;
                case 1: x-=2;break;
                case 2: case 5: x--;break;
                case 6: x+=2;break;
                default: x++;
            }
            switch(randRange(0,n)){
                case 0,4: break;
                case 1: x1+=2;break;
                case 2: case 5: x1++;break;
                case 6: x1-=2;break;
                default: x1--;
            }
            
            while((x<0)||(nearbyContinentIds({(CoordT)x,y},continent-1)!=NO_CONTINENT))x++;
            while((x1>maxX)||(nearbyContinentIds({(CoordT)x1,y},continent-1)!=NO_CONTINENT))x1--;

            
            if(y!=maxY){
                for(CoordT i=x;i<=x1;i++)
                    if(getCell({i,(CoordT)(y+1)}).continent!=NO_CONTINENT) x=X_END_CONTINENT;
            }

            if((x==x1)&&(n!=1)&&(!nearbyContinent({(CoordT)x,y},continent)))
                x=X_END_CONTINENT;
            
            for(CoordT i=x;i<=x1;i++)
            {
                Cell& c=getCell({i,y});
                c.groundType=Cell::GroundType::LAND;
                c.continent=continent;
            }
            if(x<=x1)landCount+=x1-x+1;
        }while((x1>=x)&&(y<maxY));
    }while (((landCount<landMax)&&(continent<continentMax))||(continent<2));
    
    ContinentId pl1Continent;
    landCount=0;

    while(landCount<cityMax){
        Location loc;
        do{
            x=randRange(1,maxX-1);
            y=randRange(1,maxY-1);
            loc={(CoordT)x,y};
        }while(
            getCell(loc).groundType!=Cell::GroundType::LAND||
            nearbyContinent(loc)==NO_CONTINENT||
            ((landCount!=0)&&(landCount<=pl2CityCount)
            &&(getCell(loc).continent==pl1Continent))
        );

        if(landCount==0)pl1Continent=getCell(loc).continent;
        
        bool cityPass=true;
        if(landCount<seaCity){
            cityPass=false;
            for(CoordT i=x-1;i<=x+1;i++)
                for(CoordT j=y-1;j<=y+1;j++)
                    if(getCell({i,j}).groundType==Cell::GroundType::WATER)cityPass=true;
        }

        for(CoordT i=x-1;i<=x+1;i++)
            for(CoordT j=y-1;j<=y+1;j++)
                if(getCell({i,j}).unit!=nullptr)cityPass=false;

        if(cityPass){
            Location loc={(CoordT)x,y};
            Cell &c=getCell(loc);
            c.unit=new Unit;
            Unit& city=*c.unit;
            city.type=Unit::Type::CITY;
            city.next=nullptr;
            city.loc=loc;
            city.city.prodType=Unit::Type::NONE;
            city.city.prodCount=0;

            if(landCount==0){
                city.owner=Unit::Owner::PL1;
                watchArea(PlayerId::PL1,loc);
            }
            else if(landCount<=pl2CityCount){
                city.owner=Unit::Owner::PL2;
                watchArea(PlayerId::PL2,loc);
            }
            else {
                std::cout<<"none"<<std::endl;
                city.owner=Unit::Owner::NONE;
            }
            landCount++;
        }
    }

    curPl=PlayerId::PL1;
}

void GameMap::nextPlayer(){
    assert(!getUnconfCity(nullptr)&&!getNewUnit(nullptr,nullptr)&&!getAllowedMove(nullptr,nullptr));

    curPl=(PlayerId)(1-(int)curPl);
    if(curPl==PlayerId::PL1){
        incProd();
        updateMoveCap();
    }
}

void GameMap::makeMove(uint8_t dir){
    Location from;
    Directions dirs;
    assert(getAllowedMove(&from,dirs)&&dirs[dir]);

    Unit ** handle=getUnmovedUnit(from);
    assert(handle);

    Unit* u=*handle;
    
    assert((!movingUnit)||(movingUnit==u));
    movingUnit=u;


    *handle=(*handle)->next;
    placeUnit(u,nextLocation(from,dir));
}

Location GameMap::nextLocation(Location loc,uint8_t dir)const {
    CoordT x=loc.x,y=loc.y;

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
        assert(x!=(width-1));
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
        assert(y!=(height-1));
        y++;
    default:
        break;
    }
    return{x,y};
}

void GameMap::placeUnit(Unit* u, Location loc){
    assert(canBePlaced(u->type,loc));

    u->loc=loc;

    Cell &c=getCell(loc);
    if(c.unit){
        Unit* parent=c.unit;
        while(parent->next)parent=parent->next;

        parent->next=u;
    }
    else{
        c.unit=u;
        watchArea(curPl,loc);
    }


}

bool GameMap::getAllowedMove(Location *loc, Directions dirs)const{
    assert(!getUnconfCity(nullptr));

    if(movingUnit){
        assert(movingUnit->moves!=0);
        if(loc)
            *loc=movingUnit->loc;
        if(dirs)
            getAllowedDirs(movingUnit->type,movingUnit->loc,dirs);
        return true;
    }

    static const CoordT AREA_W = 16,AREA_H = 16;
    for(CoordT ay=0;ay<height;ay+=AREA_H){
        for(CoordT ax=0;ax<width;ax+=AREA_W){
            
            for(CoordT y=ay;(y<ay+AREA_H)&&(y<height);y++){
                for(CoordT x=ax;(x<ax+AREA_W)&&(x<width);x++){
                    Location l={x,y};
                    if(hasUnit(l)){
                        const Unit *const *u=getUnmovedUnit(l);
                        if(u){
                            
                            if(loc)*loc=(*u)->loc;
                            if(dirs)getAllowedDirs((*u)->type,l,dirs);

                            return true;
                        }
                    }
                }
            }

        }
    }
    return false;
}

void GameMap::getAllowedDirs(Unit::Type t, Location loc, Directions dirs)const{
    assert(dirs);
    
    const Location
        UP={loc.x,(CoordT)(loc.y-1)},
        UP_RIGHT={(CoordT)(loc.x+1),(CoordT)(loc.y-1)},
        RIGHT={(CoordT)(loc.x+1),loc.y},
        DOWN_RIGHT={(CoordT)(loc.x+1),(CoordT)(loc.y+1)},
        DOWN={loc.x,(CoordT)(loc.y+1)},
        DOWN_LEFT={(CoordT)(loc.x-1),(CoordT)(loc.y+1)},
        LEFT={(CoordT)(loc.x-1),loc.y},
        UP_LEFT={(CoordT)(loc.x-1),(CoordT)(loc.y-1)};

    dirs[Direction::UP]=inRange(UP)&&canBePlaced(t,UP);
    dirs[Direction::UP_RIGHT]=inRange(UP_RIGHT)&&canBePlaced(t,UP_RIGHT);
    dirs[Direction::RIGHT]=inRange(RIGHT)&&canBePlaced(t,RIGHT);
    dirs[Direction::DOWN_RIGHT]=inRange(DOWN_RIGHT)&&canBePlaced(t,DOWN_RIGHT);
    dirs[Direction::DOWN]=inRange(DOWN)&&canBePlaced(t,DOWN);
    dirs[Direction::DOWN_LEFT]=inRange(DOWN_LEFT)&&canBePlaced(t,DOWN_LEFT);
    dirs[Direction::LEFT]=inRange(LEFT)&&canBePlaced(t,LEFT);
    dirs[Direction::UP_LEFT]=inRange(UP_LEFT)&&canBePlaced(t,UP_LEFT);
}

void GameMap::updateMoveCap(){
    assert(!getUnconfCity(nullptr)&&!getAllowedMove(nullptr,nullptr));

    for(size_t i=0;i<width*height;i++){
        Unit *u=cells[i].unit;
        while(u){
            u->moves=Unit::MAX_MOVE[(int)u->type];
            u=u->next;
        }
    }
}

const Unit *const *GameMap::getUnmovedUnit(Location loc)const{

    const Cell& c=getCell(loc);
    assert(c.unit);

    const Unit *const *u=&c.unit;

    if((*u)->owner==(Unit::Owner)curPl){
        if(
            (*u)->type!=Unit::Type::CITY&&
            (*u)->moves!=0
        ){
            return u;
        }

        while((*u)->next){
            u=&((*u)->next);
            if((*u)->moves!=0)
                return u;
        }
    }

    return nullptr;
}

Unit * *GameMap::getUnmovedUnit(Location loc){
    Cell& c=getCell(loc);
    assert(c.unit);

    Unit **u=&c.unit;

    if((*u)->owner==(Unit::Owner)curPl){
        if(
            (*u)->type!=Unit::Type::CITY&&
            (*u)->moves!=0
        ){
            return u;
        }

        while((*u)->next){
            u=&((*u)->next);
            if((*u)->moves!=0)
                return u;
        }
    }

    return nullptr;
}

bool GameMap::canBePlaced(Unit::Type t, Location loc)const{
    assert(t!=Unit::Type::CITY);

    return (
        (
            hasUnit(loc)&&getUnit(loc).owner==(Unit::Owner)curPl&&
            getUnit(loc).type==Unit::Type::CITY
        )||
        (
            t==Unit::Type::ARMY&&
            (
                (getGroundType(loc)==Cell::GroundType::LAND&&!hasUnit(loc))
                ||
                (
                    getGroundType(loc)==Cell::GroundType::WATER&&
                    hasUnit(loc)&&
                    getUnit(loc).owner==(Unit::Owner)curPl&&
                    getUnit(loc).type==Unit::Type::TRANSPORT
                )
            )
        )||
        (
            t==Unit::Type::FLIGHT&&!hasUnit(loc)
        )||
        (
            t==Unit::Type::TRANSPORT&&
            getGroundType(loc)==Cell::GroundType::WATER&&
            !hasUnit(loc)
        )
    );
}

bool GameMap::getUnconfCity(Location *loc)const{
    for(CoordT y=0;y<height;y++){
        for(CoordT x=0;x<width;x++){
            if(hasUnit({x,y})){
                const Unit &u=getUnit({x,y});
                if(
                    u.type==Unit::Type::CITY&&
                    u.owner==(Unit::Owner)curPl&&
                    u.city.prodType==Unit::Type::NONE
                ){
                    if(loc)*loc={x,y};
                    return true;
                }
            }
        }
    }
    return false;
}

void GameMap::confirmNewUnit(Location loc){
    Location check;
    assert(getNewUnit(&check,nullptr)&&check==loc);

    Unit &u=getUnit(loc);
    Unit *newUnit=new Unit;
    newUnit->type=u.city.prodType;
    newUnit->next=nullptr;
    newUnit->loc=loc;
    newUnit->owner=(Unit::Owner)curPl;
    newUnit->moves=Unit::MAX_MOVE[(int)(newUnit->type)];

    Unit* parent=&u;
    while(parent->next)parent=parent->next;    
    parent->next=newUnit;

    u.city.prodCount=0;
}

bool GameMap::getNewUnit(Location* loc,  Unit::Type *type)const{
    assert(!getUnconfCity(nullptr));

    for(CoordT y=0;y<height;y++){
        for(CoordT x=0;x<width;x++){
            if(hasUnit({x,y})){
                const Unit &u=getUnit({x,y});
                if(
                    u.type==Unit::Type::CITY&&
                    u.owner==(Unit::Owner)curPl
                ){
                    if(u.city.isReady()){
                        if(loc)*loc={x,y};
                        if(type)*type=u.city.prodType;
                        
                        return true;
                    }
                }
            }
        }
    }

    return false;
}

void GameMap::incProd(){
    assert(!getUnconfCity(nullptr)&&!getNewUnit(nullptr,nullptr)&&!getAllowedMove(nullptr,nullptr));

    for(CoordT y=0;y<height;y++){
        for(CoordT x=0;x<width;x++){
            if(hasUnit({x,y})){
                Unit &u=getUnit({x,y});
                if(
                    u.type==Unit::Type::CITY&&
                    u.owner!=Unit::Owner::NONE
                ){
                    u.city.prodCount++;
                }
            }
        }
    }

    
}

void GameMap::setProd(Location cityLoc, Unit::Type type){
    Unit &u=getUnit(cityLoc);
    assert(
        u.type==Unit::Type::CITY&&
        u.owner==(Unit::Owner)curPl&&
        type!=Unit::Type::NONE&&
        type!=Unit::Type::CITY
    );


    u.city.prodType=type;
    u.city.prodCount=0; 
}

GameMap::Cell::Visibility GameMap::getVisibility(GameMap::PlayerId pl, Location loc)const{
    assert(((int)pl==0)||((int)pl==1));

    return getCell(loc).vis[(int)pl];
}

GameMap::Cell::GroundType GameMap::getGroundType(Location loc)const{
    return getCell(loc).groundType;
}

GameMap::ContinentId GameMap::nearbyContinentIds(Location loc, ContinentId max){
    for(DimensionT j=loc.y-1;j<=loc.y+1;j++)
        for(DimensionT i=loc.x-1;i<=loc.x+1;i++)
            if(
                inRange(Point{i,j})&&((i!=loc.x)||(j!=loc.y))&&
                (getCell({(CoordT)i,(CoordT)j}).continent!=NO_CONTINENT)&&
                (getCell({(CoordT)i,(CoordT)j}).continent<=max)
            )
                return true;

    return NO_CONTINENT;
}

bool GameMap::nearbyContinent(Location loc, ContinentId id){
    for(DimensionT j=loc.y-1;j<=loc.y+1;j++)
        for(DimensionT i=loc.x-1;i<=loc.x+1;i++)
            if(
                inRange(Point{i,j})&&((i!=loc.x)||(j!=loc.y))&&
                (getCell({(CoordT)i,(CoordT)j}).continent==id)
            )
                return true;

    return false;
}

GameMap::ContinentId GameMap::nearbyContinent(Location loc){
    for(DimensionT j=loc.y-1;j<=loc.y+1;j++)
        for(DimensionT i=loc.x-1;i<=loc.x+1;i++)
            if(
                inRange(Point{i,j})&&((i!=loc.x)||(j!=loc.y))&&
                (getCell({(CoordT)i,(CoordT)j}).continent!=NO_CONTINENT)
            )
                return getCell({(CoordT)i,(CoordT)j}).continent;

    return NO_CONTINENT;
}

bool GameMap::isExplored(GameMap::PlayerId pl, Location loc)const{
    

    return getVisibility(pl,loc)!=Cell::Visibility::UNEXP;
}

bool GameMap::inRange(Point p)const {
    return (p.x>=0)&&(p.y>=0)&&(p.x<width)&&(p.y<height);
}

bool GameMap::inRange(Location l)const {
    return (l.x<width)&&(l.y<height);
}

GameMap::Cell& GameMap::getCell(Location loc){
    assert(inRange(loc));
    return cells[loc.x+loc.y*width];
}

const GameMap::Cell &GameMap::getCell(Location loc)const{
    assert(inRange(loc));
    return cells[loc.x+loc.y*width];
}

Unit::Owner GameMap::getUnitOwner(Location loc)const{
    return getUnit(loc).owner;
}

Unit::Type GameMap::getUnitType(Location loc)const{
    return getUnit(loc).type;
}

Unit& GameMap::getUnit(Location loc){
    const Cell &c=getCell(loc);
    assert(hasUnit(loc));

    return *c.unit; 
}

const Unit& GameMap::getUnit(Location loc)const{
    const Cell &c=getCell(loc);
    assert(hasUnit(loc));

    return *c.unit; 
}

bool GameMap::hasUnit(Location loc)const{
    const Cell &c=getCell(loc);
    if(c.unit){
        assert((c.unit->loc==loc));
        return true;
    }else return false;
}

void GameMap::deleteUnits(){
    //delete all units
    for(CoordT y=0;y<height;y++){
        for(CoordT x=0;x<width;x++){
            Cell &c=getCell({x,y});
            while(c.unit){
                Unit **u=&c.unit;
                while((*u)->next){
                    u=&((*u)->next);
                }
                delete *u;
                *u=nullptr;
            }
        }
    }
}

GameMap::~GameMap(){
    deleteUnits();
    delete[] cells;
}