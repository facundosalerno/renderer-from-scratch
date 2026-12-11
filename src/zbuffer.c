#include "zbuffer.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

ZBuffer* zbuffer_create(int w, int h){
    ZBuffer* zb = malloc(sizeof(ZBuffer));
    zb->w = w;
    zb->h = h;
    zb->data = malloc(sizeof(double) * w * h);
    zbuffer_clear(zb);
    return zb;
}

void zbuffer_free(ZBuffer* zb){
    if(zb != NULL){
        if(zb->data != NULL){
            free(zb->data);
            zb->data = NULL;
        }
        free(zb);
    }
}

void zbuffer_set(ZBuffer* zb, int x, int y, double z){
    if (!zb->data || x < 0 || y < 0 || x >= zb->w || y >= zb->h) 
        return;
    zb->data[(y * zb->w) + x] = z;
    if(z >= zb->max)
        zb->max = z;
    if(z <= zb->min)
        zb->min = z;
}

double zbuffer_get(const ZBuffer* zb, int x, int y){
    if (!zb->data || x < 0 || y < 0 || x >= zb->w || y >= zb->h) 
        return 0;
    return zb->data[(y * zb->w) + x];
}

void zbuffer_clear(ZBuffer* zb){
    zb->min = INFINITY;
    zb->max = -INFINITY;
    for(int i=0; i < zb->w * zb->h; i++){
        zb->data[i] = -INFINITY;
    }
}

uint8_t* zbuffer_debug(ZBuffer* zb){
    // WARN: solo debug, hacer free a mano
    const int bpp = 1; // 1 byte por color, escala de grises
    uint8_t* data = calloc(zb->w * zb->h, sizeof(uint8_t)*bpp);
    for(int i=0; i < zb->w * zb->h; i++){
        if(zb->data[i] != -INFINITY)
            data[i] = zb->data[i];
    }
    return data;
}