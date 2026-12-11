#include "framebuffer.h"

#include <stdlib.h>
#include <string.h>


Framebuffer* framebuffer_create(int w, int h){
    Framebuffer* fb = malloc(sizeof(Framebuffer));
    fb->w = w;
    fb->h = h;
    fb->bpp = FRAMEBUFFER_BPP;
    // Buffer de w*h pixeles de 4 bytes cada uno (uint8_t = 1 byte)
    fb->data = calloc(w * h, sizeof(uint8_t)*fb->bpp);
    return fb;
}

void framebuffer_free(Framebuffer* fb){
    if(fb != NULL){
        if(fb->data != NULL){
            free(fb->data);
            fb->data = NULL;
        }
        free(fb);
    }
}

void framebuffer_set(Framebuffer* fb, int x, int y, Color color){
    if (!fb->data || x < 0 || y < 0 || x >= fb->w || y >= fb->h) 
        return;
    memcpy(fb->data + (x + y * fb->w) * fb->bpp, color.bgra, fb->bpp);
}

Color framebuffer_get(const Framebuffer* fb, int x, int y){
    Color color = {{0, 0, 0, 0}, 0};
    if (!fb->data || x < 0 || y < 0 || x >= fb->w || y >= fb->h)
        return color;
    color.bytespp = fb->bpp;
    const uint8_t *p = fb->data + (x + y * fb->w) * fb->bpp;
    for (int i = 0; i < (int)fb->bpp; i++)
        color.bgra[i] = p[i];
    return color;
}

void framebuffer_clear(Framebuffer* fb, Color color){
    for(int y=0; y < fb->h; y++){
        for(int x=0; x < fb->w; x++){
            memcpy(fb->data + (x + y * fb->w) * fb->bpp, color.bgra, fb->bpp);
        }
    }
}