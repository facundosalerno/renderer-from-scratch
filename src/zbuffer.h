#pragma once

#include <stdint.h>

/* Buffer de profundidad */

typedef struct {
    int w;
    int h;
    double *data;
    double min;
    double max;
} ZBuffer;

ZBuffer* zbuffer_create(int w, int h);
void zbuffer_free(ZBuffer* zb);
void zbuffer_set(ZBuffer* zb, int x, int y, double z);
double zbuffer_get(const ZBuffer* zb, int x, int y);
void zbuffer_clear(ZBuffer* zb);
uint8_t* zbuffer_debug(ZBuffer* zb);