#pragma once

#include"GameMetrics.hpp"
#include"GameMap.hpp"
#include"GameMode.hpp"

#include<cstdint>



class Application{
    private:
        enum class BorderSide{
            UP_LEFT=0,
            UP=1,
            UP_RIGHT=2,
            RIGHT=3,
            DOWN_RIGHT=4,
            DOWN=5,
            DOWN_LEFT=6,
            LEFT=7
        };

        struct SpriteLocation{
            uint8_t x,y;
        };

        static const SpriteLocation groundSpriteLocs[2];
        static const SpriteLocation unitSpriteLocs[2][3];
        static const SpriteLocation borderSpriteLocs[8];
        static const SpriteLocation piecCitySpiteLoc;
        const unsigned int spriteSheet;

        struct{
            float x,y,scale;
            int8_t scaleExp;
        } camera;
        GameMap* game=NULL;
        unsigned int mapTex[2]={0,0}, mapFB[2]={0,0}, mapPixW=0, mapPixH=0, 
            viewWidth, 
            viewHeight,
            menuBarHeight;
        GameMode mode;


    public:
        Application(unsigned int spriteSheet);
        void render(int width, int height);
        void update();
        void onClick(int x, int y);
        void onDrag(int x,int y);
        void onZoom(int zoom);
        void onKey(int key, bool press);
        ~Application();

    private:
        void setGameMode(GameMode::Type t);
        bool confirmUnitDialog();
        bool prodRequredDialog();
        bool waitPlayerDialog();
        Point cellLocToScreen(Location loc);
        bool cameraOnTarget();
        void setCameraZoom(int8_t scaleExp);
        void setGame(GameMap* game);
        void deleteGame();
        void renderMap();
        void move(uint8_t dir);
        void repaintMap(Location loc);
        void drawCell(GameMap::PlayerId pl, Location loc);
        void prepareRenderToMap(GameMap::PlayerId pl);
        static void drawTexTile(SpriteLocation loc);
};