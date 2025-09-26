#include"Application.hpp"
#include"TextureLoader.hpp"

//#include<glad/glad.h>
#include<GLFW/glfw3.h>

#include<imgui.h>
#include<imgui_impl_opengl3.h>
#include<imgui_impl_glfw.h>

#include<iostream>

static bool leftMB,rightMB;
static ImGuiIO *io;
static Application* appPtr;

void scrollCallback(GLFWwindow* window, double xoffset, double yoffset){
    if(!io->WantCaptureMouse)appPtr->onZoom(yoffset);
}

void mouseMoveCallback(GLFWwindow* window, double xpos, double ypos){
    static double lastX, lastY;

    if(rightMB)
       appPtr->onDrag(lastX-xpos,lastY-ypos);

    lastX=xpos;
    lastY=ypos;
}

void keyCallBack(GLFWwindow* window, int key, int scancode, int action, int mods){
    if(!io->WantCaptureKeyboard)
        appPtr->onKey(key,(action==GLFW_PRESS?true:false));
}

void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods){

    bool buttonValue=((action==GLFW_PRESS)&&(!io->WantCaptureMouse))?true:false;

    switch(button){
        case GLFW_MOUSE_BUTTON_LEFT:
            leftMB=buttonValue;
            break;
        case GLFW_MOUSE_BUTTON_RIGHT:
            rightMB=buttonValue;
            break;
    }
    if(!io->WantCaptureMouse&&buttonValue){
        double x,y;
        glfwGetCursorPos(window,&x,&y);
        appPtr->onClick((int)x,(int)y);
    }
}



int main(){
    GLFWwindow* window;

    /* Initialize the library */
    if (!glfwInit())
        return EXIT_FAILURE;

    /* Create a windowed mode window and its OpenGL context */
    window = glfwCreateWindow(640, 480, "StrategyGame", NULL, NULL);
    if (!window)
    {
        glfwTerminate();
        return EXIT_FAILURE;
    }
    glfwSetKeyCallback(window,keyCallBack);
    glfwSetMouseButtonCallback(window,mouseButtonCallback);
    glfwSetCursorPosCallback(window,mouseMoveCallback);
    glfwSetScrollCallback(window,scrollCallback);


    /* Make the window's context current */
    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "[ERROR] Couldn't initialize GLAD" << std::endl;
        return EXIT_FAILURE;
    }

    glfwSwapInterval(1);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    io = &ImGui::GetIO();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 130");

    GLuint spriteSheet = LoadTexture("tiles.png");


    Application app(spriteSheet);
    appPtr=&app;
    /* Loop until the user closes the window */
    while (!glfwWindowShouldClose(window))
    {
        /* Poll for and process events */
        glfwPollEvents();
        

        // start the Dear ImGui frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        app.update();


        // rendering
        int wndWidth, wndHeight;
        glfwGetFramebufferSize(window, &wndWidth, &wndHeight);
        
        glBindFramebuffer(GL_FRAMEBUFFER,0);
        glClearColor(0,0,0,1);
        glClear(GL_COLOR_BUFFER_BIT);

        app.render(wndWidth,wndHeight);

        glBindFramebuffer(GL_FRAMEBUFFER,0);
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        /* Swap front and back buffers */
        glfwSwapBuffers(window);
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwTerminate();
    return 0;
}