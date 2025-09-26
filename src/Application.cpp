#include"Application.hpp"


#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include<imgui.h>

#include<cassert>//assert
#include<cmath>//pow
#include<algorithm>//min max
#include<iostream>

#define TILE_PIXEL_SIZE 16
#define BORDER_PIXEL_THICKNESS 8
#define SPRITESHEET_TILE_COUNT_X 4
#define SPRITESHEET_TILE_COUNT_Y 8
#define SCALE_EXP_MIN 2
#define SCALE_EXP_MAX 16
#define CAPT_SCALE_EXP 4



const Application::SpriteLocation Application::piecCitySpiteLoc={2,0};

const Application::SpriteLocation Application::groundSpriteLocs[2]={
    {0,0},
    {1,0}
};

const Application::SpriteLocation Application::unitSpriteLocs[2][3]={
    {
        {3,0},
        {1,1}
    },{
        {0,1},
        {2,1}
    }
};

const Application::SpriteLocation Application::borderSpriteLocs[8]={
    {1,2},
    {2,2},
    {3,2},
    {3,3},
    {3,4},
    {2,4},
    {1,4},
    {1,3}
};

Application::Application(unsigned int spriteSheet):
    spriteSheet(spriteSheet)
{
    setCameraZoom(SCALE_EXP_MIN);
    
    GameMap* g=new GameMap(60,60);

    g->generate();
    
    setGame(g);
}

void Application::move(uint8_t dir){
    assert(mode.type==GameMode::Type::MOVE);

}

void Application::onClick(int x, int y){
    //std::cout<<x<<" "<<y<<std::endl;
}

uint8_t keyToDirection(int key){
    switch (key)
    {
        case GLFW_KEY_KP_8:
            return Direction::UP;

        case GLFW_KEY_KP_9:
            return Direction::UP_RIGHT;

        case GLFW_KEY_KP_6:
            return Direction::RIGHT;

        case GLFW_KEY_KP_3:
            return Direction::DOWN_RIGHT;
        
        case GLFW_KEY_KP_2:
            return Direction::DOWN;

        case GLFW_KEY_KP_1:
            return Direction::DOWN_LEFT;
        
        case GLFW_KEY_KP_4:
            return Direction::LEFT;

        case GLFW_KEY_KP_7:
            return Direction::UP_LEFT;

        default:
            return Direction::NONE;
    }
}

void Application::onKey(int key, bool press){
    if(mode.type==GameMode::Type::MOVE){
        if(press){
            uint8_t dir=keyToDirection(key);
            if(key!=Direction::NONE){
                if(mode.moveDirs[dir]){
                    game->makeMove(dir);
                    repaintMap(mode.target.nextLocation(dir));
                    if(!game->getAllowedMove(&mode.target,mode.moveDirs))
                        setGameMode(GameMode::Type::REQ_PROD);
                }
            }
        }
    }
}

void Application::onDrag(int x,int y){
    if(mode.type==GameMode::Type::MOVE){
        camera.x+=x/camera.scale;
        camera.y+=y/camera.scale;
    }
}

void Application::setCameraZoom(int8_t scaleExp){
    camera.scaleExp=std::max((int8_t)SCALE_EXP_MIN,std::min(scaleExp,(int8_t)SCALE_EXP_MAX));
    camera.scale=pow(2,camera.scaleExp/4);
}

bool Application::confirmUnitDialog(){

    bool confirm=false;

    Point p=cellLocToScreen(mode.target);
    ImGui::SetNextWindowPos({(float)p.x,(float)p.y},ImGuiCond_Always,{.5f,1.f});

    if(ImGui::Begin(
        "New unit",
        nullptr,
        ImGuiWindowFlags_NoResize|
        ImGuiWindowFlags_NoMove|
        ImGuiWindowFlags_NoCollapse|
        ImGuiWindowFlags_AlwaysAutoResize
    )){
        ImGui::Text("Your city produced new unit of type: %s",Unit::TYPE_NAME[(int)mode.targetType]);

        confirm=ImGui::Button("Confirm");
        if(confirm)game->confirmNewUnit(mode.target);

        ImGui::End();
    }
    return confirm;
}

bool Application::prodRequredDialog(){
    
    bool set=false;

    Point p=cellLocToScreen(mode.target);
    ImGui::SetNextWindowPos({(float)p.x,(float)p.y},ImGuiCond_Always,{.5f,1.f});

    if(ImGui::Begin(
        "Specify city production type",
        nullptr,
        ImGuiWindowFlags_NoResize|
        ImGuiWindowFlags_NoMove|
        ImGuiWindowFlags_NoCollapse|
        ImGuiWindowFlags_AlwaysAutoResize
    )){
    
        static int item=0;

        ImGui::ListBox("Production",&item,Unit::TYPE_NAME+1,UNIT_TYPES_COUNT-1);

        set=ImGui::Button("Confirm");
            
        if(set)game->setProd(mode.target,(Unit::Type)(item+1));

        ImGui::End();
    }

    return set;
}

bool Application::waitPlayerDialog(){
    static const char* TITLES[]={
        "Waiting for player 1",
        "Waiting for player 2"
    }; 

    bool ready=false;
    ImVec2 center = ImGui::GetMainViewport()->GetCenter();
    ImGui::SetNextWindowPos(center,ImGuiCond_Always,{.5f,.5f});

    if(ImGui::Begin(
        TITLES[(int)game->getPlayer()],
        nullptr,
        ImGuiWindowFlags_NoResize|
        ImGuiWindowFlags_NoMove|
        ImGuiWindowFlags_NoCollapse|
        ImGuiWindowFlags_AlwaysAutoResize
    )){

        ImGuiStyle& style = ImGui::GetStyle();

        float size = ImGui::CalcTextSize("Ready").x + style.FramePadding.x * 2.0f;
        float avail = ImGui::GetContentRegionAvail().x;

        float off = (avail - size) * 0.5f;
        if (off > 0.0f)
            ImGui::SetCursorPosX(ImGui::GetCursorPosX() + off);

        ready=ImGui::Button("Ready");
        ImGui::SetCursorPosX(ImGui::CalcTextSize(TITLES[(int)game->getPlayer()]).x);
        ImGui::End();
    }

    return ready;
}

void Application::setGameMode(GameMode::Type t){
    mode.type=t;
    
    switch (t)
    {
    case GameMode::Type::WAIT:
        if(!game->getUnconfCity(nullptr)&&!game->getNewUnit(nullptr,nullptr)&&!game->getAllowedMove(nullptr,nullptr))
        {
            game->nextPlayer();
            setGameMode(GameMode::Type::WAIT);
        }

        break;


    case GameMode::Type::REQ_PROD:
        if(!game->getUnconfCity(&mode.target)){
            setGameMode(GameMode::Type::NEW_UNIT);
        }

        break;

    case GameMode::Type::NEW_UNIT:
        if(!game->getNewUnit(&mode.target,&mode.targetType)){
            setGameMode(GameMode::Type::MOVE);
        }
        
        break;

    
    case GameMode::Type::MOVE:
        if(!game->getAllowedMove(&mode.target,mode.moveDirs)){
            game->nextPlayer();
            setGameMode(GameMode::Type::WAIT);
        }

        break;
    

    default:
        break;
    }
}

Point Application::cellLocToScreen(Location loc){
    return {
        (DimensionT)((loc.x*TILE_PIXEL_SIZE+TILE_PIXEL_SIZE/2-camera.x)*camera.scale)+
        (DimensionT)viewWidth/2,
        (DimensionT)((loc.y*TILE_PIXEL_SIZE+TILE_PIXEL_SIZE/2-camera.y)*camera.scale)+
        (DimensionT)(viewHeight/2+menuBarHeight)
    };
}

bool Application::cameraOnTarget(){
    uint32_t 
        targWorldX=mode.target.x*TILE_PIXEL_SIZE+TILE_PIXEL_SIZE/2,
        targWorldY=mode.target.y*TILE_PIXEL_SIZE+TILE_PIXEL_SIZE/2;

    float 
        deltaX=targWorldX-camera.x,
        deltaY=targWorldY-camera.y;

    if(abs(deltaX)<0.5f&&abs(deltaY)<0.5f){
        camera.x=targWorldX;
        camera.y=targWorldY;
        return true;
    }

    camera.x+=deltaX*0.1f;
    camera.y+=deltaY*0.1f;

    return false;
}

void Application::onZoom(int zoom){
    if(mode.type==GameMode::Type::MOVE)
        setCameraZoom(camera.scaleExp+zoom);
}

void Application::update(){
    //ImGui::ShowDemoWindow(NULL);

    
    if(ImGui::BeginMainMenuBar()){
        if(ImGui::BeginMenu("Game")){

            if(ImGui::MenuItem("New"))
            {
                
            }
            if(ImGui::MenuItem("Open"))
            {
                
            }
            if(ImGui::MenuItem("Save"))
            {
                
            }
            if(ImGui::MenuItem("Close"))
            {
                
            }
            
            ImGui::EndMenu();
        }

    menuBarHeight=(uint32_t)ImGui::GetWindowSize().y;
    ImGui::EndMainMenuBar();
    }
    if(mode.type==GameMode::Type::WAIT){
        if(waitPlayerDialog())
            setGameMode(GameMode::Type::REQ_PROD);
    }
    else if(mode.type==GameMode::Type::REQ_PROD){
        setCameraZoom(CAPT_SCALE_EXP);
        if(cameraOnTarget()&&prodRequredDialog()&&!game->getUnconfCity(&mode.target)){
            setGameMode(GameMode::Type::NEW_UNIT);
        }
    }
    else if(mode.type==GameMode::Type::NEW_UNIT){
        if(cameraOnTarget()&&confirmUnitDialog()&&!game->getNewUnit(&mode.target,&mode.targetType)){
            setGameMode(GameMode::Type::MOVE);     
        }
    }
    else if(mode.type==GameMode::Type::MOVE){
        
    }



    camera.x=std::max(0.f,std::min(camera.x,(float)mapPixW));
    camera.y=std::max(0.f,std::min(camera.y,(float)mapPixH));
}

void Application::render(int width, int height){

    

    viewWidth=width;
    viewHeight=height-menuBarHeight;



    renderMap();

}

void Application::setGame(GameMap* game){
    assert(
        (game!=NULL)&&(this->game==NULL)&&
        (mapTex[0]==0)&&(mapTex[1]==0)&&
        (mapFB[0]==0)&&(mapFB[1]==0)
    );

    this->game=game;

    uint8_t w=game->getWidth(),h=game->getHeight();
    mapPixW=w*TILE_PIXEL_SIZE;
    mapPixH=h*TILE_PIXEL_SIZE;

    glGenTextures(2,mapTex);
    glGenFramebuffers(2,mapFB);

    for(size_t i=0;i<2;i++){
        glBindTexture(GL_TEXTURE_2D, mapTex[i]);

        glTexImage2D(
            GL_TEXTURE_2D, 0, GL_RGB, 
            mapPixW+BORDER_PIXEL_THICKNESS*2, 
            mapPixH+BORDER_PIXEL_THICKNESS*2, 
            0, GL_RGB, GL_UNSIGNED_BYTE, NULL
        );

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

        
        glBindFramebuffer(GL_FRAMEBUFFER, mapFB[i]);

        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, mapTex[i], 0);

        //rendering
        glClearColor(0,0,0,1);
        glClear(GL_COLOR_BUFFER_BIT);

        glViewport(-BORDER_PIXEL_THICKNESS,-BORDER_PIXEL_THICKNESS,mapPixW+BORDER_PIXEL_THICKNESS*4,mapPixH+BORDER_PIXEL_THICKNESS*4);
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glOrtho(0,w+2,0,h+2,-1,1);

        glBindTexture(GL_TEXTURE_2D,spriteSheet);
        glEnable(GL_TEXTURE_2D);
        glEnable(GL_ALPHA_TEST);
        glAlphaFunc(GL_GREATER, 0.0f);
        glColor3f(1,1,1);

        glMatrixMode(GL_MODELVIEW);
        
        for(CoordT i=1;i<=w;i++){
            glLoadIdentity();
            glTranslatef(i,0,0);
            drawTexTile(borderSpriteLocs[(int)BorderSide::DOWN]);
            glTranslatef(0,h+1,0);
            drawTexTile(borderSpriteLocs[(int)BorderSide::UP]);
        }

        //right border
        for(CoordT i=1;i<=h;i++){
            glLoadIdentity();
            glTranslatef(0,i,0);
            drawTexTile(borderSpriteLocs[(int)BorderSide::LEFT]);
            glTranslatef(w+1,0,0);
            drawTexTile(borderSpriteLocs[(int)BorderSide::RIGHT]);
        }

        glLoadIdentity();
        drawTexTile(borderSpriteLocs[(int)BorderSide::DOWN_LEFT]);
        glTranslatef(0,h+1,0);
        drawTexTile(borderSpriteLocs[(int)BorderSide::UP_LEFT]);
        glTranslatef(w+1,0,0);
        drawTexTile(borderSpriteLocs[(int)BorderSide::UP_RIGHT]);
        glTranslatef(0,-h-1,0);
        drawTexTile(borderSpriteLocs[(int)BorderSide::DOWN_RIGHT]);

        prepareRenderToMap((GameMap::PlayerId)i);

        for(CoordT y=0;y<h;y++){
            for(CoordT x=0;x<w;x++){
                drawCell((GameMap::PlayerId)i,{x,y});
            }
        }
        //end rendering
    }

    //set camera to the centre of the map
    camera.x=mapPixW/2;
    camera.y=mapPixH/2;

    //set mode
    setGameMode(GameMode::Type::WAIT);
}

void Application::deleteGame(){
    if(game) delete game;
    game=NULL;

    if(mapTex[0]||mapTex[1])glDeleteTextures(2,mapTex);
    mapTex[0]=0;
    mapTex[1]=0;

    if(mapFB[0]||mapFB[1])glDeleteFramebuffers(2,mapFB);
    mapFB[0]=0;
    mapFB[1]=0;
}

Application::~Application(){
    deleteGame();
}

void Application::drawTexTile(SpriteLocation loc){
    glBegin(GL_QUADS);
    glTexCoord2f((float)loc.x/SPRITESHEET_TILE_COUNT_X,(float)(loc.y+1)/SPRITESHEET_TILE_COUNT_Y); 
    glVertex2f(0,0);
    glTexCoord2f((float)(loc.x+1)/SPRITESHEET_TILE_COUNT_X,(float)(loc.y+1)/SPRITESHEET_TILE_COUNT_Y); 
    glVertex2f(1,0);
    glTexCoord2f((float)(loc.x+1)/SPRITESHEET_TILE_COUNT_X,(float)loc.y/SPRITESHEET_TILE_COUNT_Y); 
    glVertex2f(1,1);
    glTexCoord2f((float)loc.x/SPRITESHEET_TILE_COUNT_X,(float)loc.y/SPRITESHEET_TILE_COUNT_Y); 
    glVertex2f(0,1);
    glEnd();
}

void Application::renderMap(){
    if(mode.type==GameMode::Type::WAIT)
        return;

    glViewport(0,0, viewWidth, viewHeight);

    glDisable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-(int)viewWidth/2,(int)(viewWidth-viewWidth/2),-(int)viewHeight/2,(int)(viewHeight-viewHeight/2),-1,1);

    glScalef(camera.scale,-camera.scale,camera.scale);

    glTranslatef(-camera.x,-camera.y,0);


    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(-BORDER_PIXEL_THICKNESS,-BORDER_PIXEL_THICKNESS,0);
    glScalef(mapPixW+BORDER_PIXEL_THICKNESS*2,mapPixH+BORDER_PIXEL_THICKNESS*2,0);
    

    glBindTexture(GL_TEXTURE_2D,mapTex[(int)game->getPlayer()]);
    glEnable(GL_TEXTURE_2D);
    glColor3f(1,1,1);
    glBegin(GL_QUADS);
    glTexCoord2f(0,0); glVertex2f(0,0);
    glTexCoord2f(1,0); glVertex2f(1,0);
    glTexCoord2f(1,1); glVertex2f(1,1);
    glTexCoord2f(0,1); glVertex2f(0,1);
    glEnd();
}

void Application::repaintMap(Location loc){
    prepareRenderToMap(game->getPlayer());

    drawCell(game->getPlayer(),loc);
    
    CoordT 
        xBeg=(CoordT)std::max((int)0,(int)loc.x-1),
        xEnd=(CoordT)std::min((int)loc.x+1,(int)game->getWidth()),
        yBeg=(CoordT)std::max((int)0,(int)loc.y-1),
        yEnd=(CoordT)std::min((int)loc.y+1,(int)game->getHeight());


    for(CoordT y=yBeg;y<=yEnd;y++){
        for(CoordT x=xBeg;x<=xEnd;x++){
            drawCell(game->getPlayer(),{x,y});
        }
    }

}

void Application::drawCell(GameMap::PlayerId pl, Location loc){

    if(!game->isExplored(pl, loc))return;

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(loc.x,game->getHeight()-loc.y-1,0);

    
    drawTexTile(groundSpriteLocs[(int)game->getGroundType(loc)]);
    
    GameMap::Cell::Visibility v=game->getVisibility(pl,loc);

    if(v!=GameMap::Cell::Visibility::NONE){
        if(v==GameMap::Cell::Visibility::INDEP_CITY)
            drawTexTile(piecCitySpiteLoc);
        else
            drawTexTile(unitSpriteLocs[1-(int)pl][(int)v]);
    }
    else if(game->hasUnit(loc)){
        drawTexTile(unitSpriteLocs[(int)pl][(int)game->getUnitType(loc)]); 
    }
    
}

void Application::prepareRenderToMap(GameMap::PlayerId pl){
    glBindFramebuffer(GL_FRAMEBUFFER, mapFB[(int)pl]);
    glViewport(BORDER_PIXEL_THICKNESS,BORDER_PIXEL_THICKNESS,mapPixW,mapPixH);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0,game->getWidth(),game->getHeight(),0,-1,1);

    glBindTexture(GL_TEXTURE_2D,spriteSheet);
    glEnable(GL_TEXTURE_2D);
    glEnable(GL_ALPHA_TEST);
    glAlphaFunc(GL_GREATER, 0.0f);
    glColor3f(1,1,1); 
}