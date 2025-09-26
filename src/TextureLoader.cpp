#define STB_IMAGE_IMPLEMENTATION
#include<stb_image.h>
#include<glad/glad.h>

#include<iostream>

GLuint LoadTexture(char* path){

    int w, h, inChannales;
	stbi_uc* data = stbi_load(path,&w,&h,&inChannales,STBI_rgb_alpha);
    if(!data){
        std::cerr<<"Failed to load texture"<<std::endl;
        return 0;
    }

    GLuint tex;
    glGenTextures(1,&tex);
    glBindTexture(GL_TEXTURE_2D,tex);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,w,h,0,GL_RGBA,GL_UNSIGNED_BYTE,data);

    return tex;
}
