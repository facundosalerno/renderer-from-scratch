#pragma once

#include <stdbool.h>
#include "color.h"
#define SWAP(T, a, b) do { T _tmp = (a); (a) = (b); (b) = _tmp; } while(0)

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

int min(int, int);
int max(int, int);

Line line(Point, Point);
void line_free(Line*);

Triangle triangle(Point, Point, Point);
Surface triangle_perimeter(Triangle);
double signed_area(Point, Point, Point);
double signed_triangle_area(Triangle);
bool point_inside_triangle(Point, Triangle);
Surface triangle_area_sr(Triangle);
Surface triangle_area_bb(Triangle);

void surface_free(Surface*);