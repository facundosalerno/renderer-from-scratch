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

void vec_add(int len, double* v1, double* v2, double* out);
void vec_sub(int len, double* v1, double* v2, double* out);
void vec_mul(int len, double* v1, double v, double* out);
double vec_dot(int len, double* v1, double* v2);

void matrix_transpose(int len, double* m, double* out);
void matrix_mul(int len, double* m1, double* m2, double* out);

void matrix_vec_mul(int len, double* m, double* v, double* out);

Vec2 vec2_add(Vec2 v1, Vec2 v2);
Vec2 vec2_sub(Vec2 v1, Vec2 v2);
Vec2 vec2_mul(Vec2 v1, double v);
double vec2_dot(Vec2 v1, Vec2 v2);

Vec3 vec3_add(Vec3 v1, Vec3 v2);
Vec3 vec3_sub(Vec3 v1, Vec3 v2);
Vec3 vec3_mul(Vec3 v1, double v);
double vec3_dot(Vec3 v1, Vec3 v2);

Vec4 vec4_add(Vec4 v1, Vec4 v2);
Vec4 vec4_sub(Vec4 v1, Vec4 v2);
Vec4 vec4_mul(Vec4 v1, double v);
double vec4_dot(Vec4 v1, Vec4 v2);

Matrix2 matrix2_transpose(Matrix2 matrix);
Matrix2 matrix2_mul(Matrix2 m1, Matrix2 m2);
Vec2 matrix2_vec2_mul(Matrix2 matrix, Vec2 vector);
double matrix2_det(Matrix2 matrix);
Matrix2 matrix2_adj(Matrix2 matrix);
Matrix2 matrix2_inverse(Matrix2 matrix);

Matrix3 matrix3_transpose(Matrix3 matrix);
Matrix3 matrix3_mul(Matrix3 m1, Matrix3 m2);
Vec3 matrix3_vec3_mul(Matrix3 matrix, Vec3 vector);
double matrix3_det(Matrix3 matrix);
Matrix3 matrix3_adj(Matrix3 matrix);
Matrix3 matrix3_inverse(Matrix3 matrix);

Matrix4 matrix4_transpose(Matrix4 matrix);
Matrix4 matrix4_mul(Matrix4 m1, Matrix4 m2);
Vec4 matrix4_vec4_mul(Matrix4 matrix, Vec4 vector);