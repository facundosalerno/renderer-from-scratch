#include <stdio.h> 
#include <stdbool.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "tgaimage.h"
#include "geometry.h"
#include "wavefront.h"
#include "color.h"

// https://haqr.eu/tinyrenderer/bresenham/#homework-wireframe-rendering


Point project(int w, int h, Vertex v){
    Point p = {
        .x = round((v.x + 1.0) * w / 2), 
        .y = round((v.y + 1.0) * h / 2), 
        .z = round((v.z + 1.0) * 256 / 2) // Para representar profundidad aca tiene que transformarse de 0 a 255
    };
    return p;
}


void triangle_rasterization(){    
    Model model = wavefront_read("input/diablo3_pose.obj");
    if(strcmp(model.error, "") != 0){
        printf("error loading model: %s", model.error);
        return;
    }

    int width = 512;
    int height = 512;
    TGAImage* framebuffer = tga_create(width, height, TGA_RGB);

    for(int i=0; i<model.f_len; i++){
        // Las faces son simplemente instrucciones de donde poner las lineas. Son 3 indices que corresponden a
        // puntos que tienen que estar unidos con lineas.
        Face f = model.f[i];

        // Los 3 vertices del triangulo
        // 'model.v' son los vertices accesibles por indice y 'model.f' son las faces que indican indices a acceder. 'f' es la face actual
        // y 'f.v' contiene los tres indices particulares que hay que conectar
        Vertex v1 = model.v[f.v[0]];
        Vertex v2 = model.v[f.v[1]];
        Vertex v3 = model.v[f.v[2]];

        Point p1 = project(width, height, v1);
        Point p2 = project(width, height, v2);
        Point p3 = project(width, height, v3);

        Triangle t = triangle(p1, p2, p3);
        Surface s = triangle_area_bb(t);
        Color random_color = {.bgra={rand() % 255, rand() % 255, rand() % 255}, .bytespp=4};
        tga_draw_surface(framebuffer, s, random_color);
        surface_free(&s);
    }

    //char filename[64];
    //snprintf(filename, sizeof(filename), "output/rotate/diablo3_pose_bb_%dg.tga", g);
    tga_write(framebuffer, "output/diablo3_pose_bb.tga", true, false);

    tga_free(framebuffer);
    wavefront_free(&model);
    return;
}



void triangle_depth_testing(){
    int width = 64;
    int height = 64;
    TGAImage* framebuffer = tga_create(width, height, TGA_RGB);

    Point a = {.x = 17, .y =  4, .z =  13};
    Point b = {.x = 55, .y = 39, .z = 128};
    Point c = {.x = 23, .y = 59, .z = 255};

    Triangle t = triangle(a, b, c);
    Surface s = triangle_area_bb(t);
    Color dummy;
    tga_draw_surface(framebuffer, s, dummy);
    surface_free(&s);
    tga_write(framebuffer, "output/triangle_depth_testing.tga", true, false);
    tga_free(framebuffer);
}



int main(){
    triangle_depth_testing();
    return 0;
}