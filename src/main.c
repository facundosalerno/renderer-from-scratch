#include <math.h>
#include <stdio.h> 
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "file.h"
#include "tgaimage.h"
#include "raster.h"
#include "geometry.h"
#include "transform.h"
#include "wavefront.h"
#include "color.h"
#include "framebuffer.h"
#include "zbuffer.h"

// https://haqr.eu/tinyrenderer/bresenham/#homework-wireframe-rendering


void triangle_rasterization(){
    const char* error;
    char** model_definition = file_read("input/diablo3_pose.obj", &error);
    if(error){
        printf("could not read file: %s\n", error);
        return;
    }
    
    Model* model = wavefront_create(model_definition, &error);
    if(error != NULL){
        file_free(model_definition);
        printf("error loading model: %s\n", error);
        return;
    }

    file_free(model_definition);

    for(int g=30; g==30; g++){
        int width = 512;
        int height = 512;
        Framebuffer* fb = framebuffer_create(width, height);
        ZBuffer* zb = zbuffer_create(width, height);

        framebuffer_clear(fb, black);

        for(int i=0; i<model->f_len; i++){
            // Las faces son simplemente instrucciones de donde poner las lineas. Son 3 indices que corresponden a
            // puntos que tienen que estar unidos con lineas.
            Face f = model->f[i];

            // Los 3 vertices del triangulo
            // 'model->v' son los vertices accesibles por indice y 'model->f' son las faces que indican indices a acceder. 'f' es la face actual
            // y 'f.v' contiene los tres indices particulares que hay que conectar
            Vec3 v1 = model->vec[f.v[0]];
            Vec3 v2 = model->vec[f.v[1]];
            Vec3 v3 = model->vec[f.v[2]];

            Point p1 = project(width, height, perspective(rotate(v1, g)));
            Point p2 = project(width, height, perspective(rotate(v2, g)));
            Point p3 = project(width, height, perspective(rotate(v3, g)));

            Triangle t = triangle(p1, p2, p3);
            Surface* s = triangle_area_bb(t);
            raster_draw_surface(s, fb, zb);
            //Color random_color = {.bgra={rand() % 255, rand() % 255, rand() % 255}, .bytespp=4};
            surface_free(s);
        }

        // TODO: esto es temporal, el buffer de profundidad solo conoce al final los maximos y minimos, asi que actualizamos
        // el buffer de color para que la imagen se vea bien, mas adelante seguro haya que sacarlo
        for(int y=0; y < zb->h; y++){
            for(int x=0; x < zb->w; x++){
                double z = zbuffer_get(zb, x, y);
                if(z == -INFINITY)
                    continue;
                // Transformaciones: [min, max] -> [min-min, max-min] -> [0, max-min] -> [0, 255]
                framebuffer_set(fb, x, y, (Color){.bgra = {0, 0, round((z - zb->min) * 255.0 / (zb->max - zb->min)), 255}, .bytespp = 4});
            }
        }

        char filename[64];
        snprintf(filename, sizeof(filename), "output/rotate/diablo3_pose_%dg.tga", g);
        tga_write(&(TGAImageWriter){.w = width, .h = height, .bpp = TGA_RGBA}, fb->data, filename, true, false);
        //snprintf(filename, sizeof(filename), "output/diablo3_pose_%dg_zbuffer.tga", g);
        //tga_write(&(TGAImageWriter){.w = width, .h = height, .bpp = TGA_GRAYSCALE}, zbuffer_debug(zb), filename, true, false);
        
        framebuffer_free(fb);
        zbuffer_free(zb);
    }

    wavefront_free(model);
    return;
}



int main(){
    triangle_rasterization();
    return 0;
}