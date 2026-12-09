#pragma once

#include <stdbool.h>
#include <math.h>
#include <assert.h>

#include "color.h"

#define SWAP(T, a, b) do { T _tmp = (a); (a) = (b); (b) = _tmp; } while(0)
#define EPSILON 1e-9
#define PI 3.14159265358979323846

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

typedef struct {
    double v[2];
} Vec2;

typedef struct {
    double v[3];
} Vec3;

typedef struct {
    double v[4];
} Vec4;

typedef struct {
    Vec2 m[2];
} Matrix2;

typedef struct {
    Vec3 m[3];
} Matrix3;

typedef struct {
    Vec4 m[4];
} Matrix4;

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

void vec_add(int, double*, double*, double*);
void vec_sub(int, double*, double*, double*);
void vec_mul(int, double*, double, double*);
double vec_dot(int, double*, double*);

void matrix_transpose(int, double*, double*);
void matrix_mul(int, double*, double*, double*);

void matrix_vec_mul(int n, double* m, double* v, double* out);

Vec2 vec2_add(Vec2, Vec2);
Vec2 vec2_sub(Vec2, Vec2);
Vec2 vec2_mul(Vec2, double);
double vec2_dot(Vec2, Vec2);

Vec3 vec3_add(Vec3, Vec3);
Vec3 vec3_sub(Vec3, Vec3);
Vec3 vec3_mul(Vec3, double);
double vec3_dot(Vec3, Vec3);

Vec4 vec4_add(Vec4, Vec4);
Vec4 vec4_sub(Vec4, Vec4);
Vec4 vec4_mul(Vec4, double);
double vec4_dot(Vec4, Vec4);

Matrix2 matrix2_transpose(Matrix2);
Matrix2 matrix2_mul(Matrix2, Matrix2);
Vec2 matrix2_vec2_mul(Matrix2, Vec2);
double matrix2_det(Matrix2);
Matrix2 matrix2_adj(Matrix2);
Matrix2 matrix2_inverse(Matrix2);

Matrix3 matrix3_transpose(Matrix3);
Matrix3 matrix3_mul(Matrix3, Matrix3);
Vec3 matrix3_vec3_mul(Matrix3, Vec3);
double matrix3_det(Matrix3);
Matrix3 matrix3_adj(Matrix3);
Matrix3 matrix3_inverse(Matrix3);

Matrix4 matrix4_transpose(Matrix4);
Matrix4 matrix4_mul(Matrix4, Matrix4);
Vec4 matrix4_vec4_mul(Matrix4, Vec4);