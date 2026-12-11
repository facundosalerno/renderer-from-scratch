#pragma once

#define SWAP(T, a, b) do { T _tmp = (a); (a) = (b); (b) = _tmp; } while(0)
#define EPSILON 1e-9
#define PI 3.14159265358979323846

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


int min(int a, int b);
int max(int a, int b);

/********************************************************************
 *              Operaciones genericas con vectores                  *
 ********************************************************************/
void vec_add(int len, double* v1, double* v2, double* out);
void vec_sub(int len, double* v1, double* v2, double* out);
void vec_mul_scalar(int len, double* v, double s, double* out);
double vec_dot(int len, double* v1, double* v2);


/********************************************************************
 *         Operaciones genericas con matrices cuadradas NxN         *
 ********************************************************************/
void matrix_transpose(int len, double* m, double* out);
void matrix_mul(int len, double* m1, double* m2, double* out);
void matrix_mul_scalar(int len, double* m, double s, double* out);
double matrix_det(int len, double* m);
void matrix_adj(int len, double* m, double* out);


/********************************************************************
 *     Operaciones genericas combinadas con matrices y vectores     *
 ********************************************************************/
void matrix_mul_vec(int len, double* m, double* v, double* out);


/********************************************************************
 *                           Vectores R2                            *
 ********************************************************************/
Vec2 vec2_add(Vec2 v1, Vec2 v2);
Vec2 vec2_sub(Vec2 v1, Vec2 v2);
Vec2 vec2_mul_scalar(Vec2 v, double s);
double vec2_dot(Vec2 v1, Vec2 v2);


/********************************************************************
 *                           Vectores R3                            *
 ********************************************************************/
Vec3 vec3_add(Vec3 v1, Vec3 v2);
Vec3 vec3_sub(Vec3 v1, Vec3 v2);
Vec3 vec3_mul_scalar(Vec3 v, double s);
double vec3_dot(Vec3 v1, Vec3 v2);


/********************************************************************
 *                           Vectores R4                            *
 ********************************************************************/
Vec4 vec4_add(Vec4 v1, Vec4 v2);
Vec4 vec4_sub(Vec4 v1, Vec4 v2);
Vec4 vec4_mul_scalar(Vec4 v, double s);
double vec4_dot(Vec4 v1, Vec4 v2);


/********************************************************************
 *                          Matrices 2x2                            *
 ********************************************************************/
Matrix2 matrix2_transpose(Matrix2 m);
Matrix2 matrix2_mul(Matrix2 m1, Matrix2 m2);
Matrix2 matrix2_mul_scalar(Matrix2 m, double s);
Vec2 matrix2_mul_vec2(Matrix2 m, Vec2 v);
double matrix2_det(Matrix2 m);
Matrix2 matrix2_adj(Matrix2 m);
Matrix2 matrix2_inverse(Matrix2 m);


/********************************************************************
 *                          Matrices 3x3                            *
 ********************************************************************/
Matrix3 matrix3_transpose(Matrix3 m);
Matrix3 matrix3_mul(Matrix3 m1, Matrix3 m2);
Matrix3 matrix3_mul_scalar(Matrix3 m, double s);
Vec3 matrix3_mul_vec3(Matrix3 m, Vec3 v);
double matrix3_det(Matrix3 m);
Matrix3 matrix3_adj(Matrix3 m);
Matrix3 matrix3_inverse(Matrix3 m);


/********************************************************************
 *                          Matrices 4x4                            *
 ********************************************************************/
Matrix4 matrix4_transpose(Matrix4 m);
Matrix4 matrix4_mul(Matrix4 m1, Matrix4 m2);
Matrix4 matrix4_mul_scalar(Matrix4 m, double s);
Vec4 matrix4_mul_vec4(Matrix4 m, Vec4 v);
double matrix4_det(Matrix4 m);
Matrix4 matrix4_adj(Matrix4 m);
Matrix4 matrix4_inverse(Matrix4 m);