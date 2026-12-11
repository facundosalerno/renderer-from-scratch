#pragma once

#include <stdint.h>

#include "color.h"

/* Buffer de color */

#define FRAMEBUFFER_BPP 4;

typedef struct {
    int w;
    int h;
    int bpp;
    uint8_t *data;
} Framebuffer;

Framebuffer* framebuffer_create(int w, int h);
void framebuffer_free(Framebuffer* fb);
void framebuffer_set(Framebuffer* fb, int x, int y, Color color);
Color framebuffer_get(const Framebuffer* fb, int x, int y);
void framebuffer_clear(Framebuffer* fb, Color color);