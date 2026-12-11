#pragma once

#include <stdbool.h>

#include "color.h"
#include "framebuffer.h"
#include "zbuffer.h"

typedef struct {
    int x, y, z;
    Color color;
} Point;

typedef struct {
    Point* points;
    unsigned int len;
} Line;

typedef struct {
    Point points[3];
} Triangle;

typedef struct {
    unsigned int len;
    Line* lines;
} Surface;

Line line(Point a, Point b);
void line_deinit(Line* line);

Triangle triangle(Point a, Point b, Point c);
Surface* triangle_perimeter(Triangle triangle);
double signed_area(Point a, Point b, Point c);
double signed_triangle_area(Triangle triangle);
bool point_inside_triangle(Point point, Triangle triangle);
Surface* triangle_area_sr(Triangle triangle);
Surface* triangle_area_bb(Triangle triangle);
void surface_free(Surface* surface);

void raster_draw_surface(const Surface *surface, Framebuffer *fb, ZBuffer *zb);