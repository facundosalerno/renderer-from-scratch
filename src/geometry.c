#include "geometry.h"

#include <math.h>
#include <assert.h>

int min(int a, int b){
    return a < b ? a : b;
}

int max(int a, int b){
    return a > b ? a : b;
}


void vec_add(int len, double* v1, double* v2, double* out){
    for(int i=0; i<len; i++){
        out[i] = v1[i] + v2[i];
    }
}

void vec_sub(int len, double* v1, double* v2, double* out){
    for(int i=0; i<len; i++){
        out[i] = v1[i] - v2[i];
    }
}

void vec_mul(int len, double* v1, double v, double* out){
    for(int i=0; i<len; i++){
        out[i] = v1[i] * v;
    }
}

double vec_dot(int len, double* v1, double* v2){
    double out = 0.0;
    for(int i=0; i<len; i++){
        out += v1[i] * v2[i];
    }
    return out;
}

void matrix_transpose(int len, double* m, double* out){
    /* Implementacion generica para matriz cuadrada de 'len x len'
     * Cada puntero double* tiene las 'len x len' posiciones contiguas
     * Warn: no sirve para transponer in-place
     */


    for(int i=0; i<len; i++){
        for(int j=0; j<len; j++){
            /* 
             * Supongamos len=3 (matrix de 3x3)
             * Si cada letra es un double y estan todos contiguos, para moverse a los inicios de 
             * cada vector hay que moverse: i*len
             *
             *  double* -> [[a, b, c], [a, b, c], [a, b, c]]
             *               0          3          6
             *              i*len      i*len      i*len
             *              0*3        1*3        2*3
             *
             * Una vez dentro de la posicion deseada, se puede mover simplemente sumando j
             *
             * Analogamente se puede moverse al reves usando len*j y sumando i, la mecanica es la misma
             * lo unico que cambie es los momentos en los que se incrementan las variables.
             */
            out[(len * i) + j] = m[(len * j) + i];
        }
    }
}

void matrix_mul(int len, double* m1, double* m2, double* out){

    for(int i=0; i<len; i++){
        for(int j=0; j<len; j++){
            // Fila x columna
            out[(len * i) + j] = 0.0;
            for(int w=0; w<len; w++){
                out[(len * i) + j] += m1[(len * i) + w] * m2[(len * w) + j];
            }
        }
    }
}

void matrix_vec_mul(int len, double* m, double* v, double* out){
    /* Matrix de len x len * Vector de len */
    for(int i=0; i<len; i++){
        out[i] = 0;
        for(int j=0; j<len; j++){
            out[i] += m[(len * i) + j] * v[j];
        }
    }
}

Vec2 vec2_add(Vec2 v1, Vec2 v2){
    Vec2 v3;
    vec_add(2, v1.v, v2.v, v3.v);
    return v3;
}

Vec2 vec2_sub(Vec2 v1, Vec2 v2){
    Vec2 v3;
    vec_sub(2, v1.v, v2.v, v3.v);
    return v3;
}

Vec2 vec2_mul(Vec2 v1, double v){
    Vec2 v3;
    vec_mul(2, v1.v, v, v3.v);
    return v3;
}

double vec2_dot(Vec2 v1, Vec2 v2){
    return vec_dot(2, v1.v, v2.v);
}

Vec3 vec3_add(Vec3 v1, Vec3 v2){
    Vec3 v3;
    vec_add(3, v1.v, v2.v, v3.v);
    return v3;
}

Vec3 vec3_sub(Vec3 v1, Vec3 v2){
    Vec3 v3;
    vec_sub(3, v1.v, v2.v, v3.v);
    return v3;
}

Vec3 vec3_mul(Vec3 v1, double v){
    Vec3 v3;
    vec_mul(3, v1.v, v, v3.v);
    return v3;
}

double vec3_dot(Vec3 v1, Vec3 v2){
    return vec_dot(3, v1.v, v2.v);
}

Vec4 vec4_add(Vec4 v1, Vec4 v2){
    Vec4 v3;
    vec_add(4, v1.v, v2.v, v3.v);
    return v3;
}

Vec4 vec4_sub(Vec4 v1, Vec4 v2){
    Vec4 v3;
    vec_sub(4, v1.v, v2.v, v3.v);
    return v3;
}

Vec4 vec4_mul(Vec4 v1, double v){
    Vec4 v3;
    vec_mul(4, v1.v, v, v3.v);
    return v3;
}

double vec4_dot(Vec4 v1, Vec4 v2){
    return vec_dot(4, v1.v, v2.v);
}

Matrix2 matrix2_transpose(Matrix2 matrix){
    Matrix2 transposed;
    // Le pasa el primer elemento (el primer double), el resto estan todos contiguos en memoria
    matrix_transpose(2, matrix.m[0].v, transposed.m[0].v);
    return transposed;
}

Matrix2 matrix2_mul(Matrix2 m1, Matrix2 m2){
    Matrix2 m3;
    matrix_mul(2, m1.m[0].v, m2.m[0].v, m3.m[0].v);
    return m3;
}

Vec2 matrix2_vec2_mul(Matrix2 matrix, Vec2 vector){
    Vec2 out;
    matrix_vec_mul(2, matrix.m[0].v, vector.v, out.v);
    return out;
}

double matrix2_det(Matrix2 matrix){
    return matrix.m[0].v[0] * matrix.m[1].v[1] - matrix.m[0].v[1] * matrix.m[1].v[0];
}

Matrix2 matrix2_adj(Matrix2 matrix){
    Matrix2 adj = {.m={
        {.v = {matrix.m[1].v[1], matrix.m[0].v[1] * -1}},
        {.v = {matrix.m[1].v[0] * -1, matrix.m[0].v[0]}},
    }};
    return adj;
}

Matrix2 matrix2_inverse(Matrix2 matrix){
    double det = matrix2_det(matrix);
    assert(fabs(det) >= EPSILON);
    Matrix2 adj = matrix2_adj(matrix);
    Matrix2 inverse = {.m={
        {.v = {adj.m[0].v[0] / det, adj.m[0].v[1] / det}},
        {.v = {adj.m[1].v[0] / det, adj.m[1].v[1] / det}}
    }};
    return inverse;
}

Matrix3 matrix3_transpose(Matrix3 matrix){
    Matrix3 transposed;
    matrix_transpose(3, matrix.m[0].v, transposed.m[0].v);
    return transposed;
}

Matrix3 matrix3_mul(Matrix3 m1, Matrix3 m2){
    Matrix3 m3;
    matrix_mul(3, m1.m[0].v, m2.m[0].v, m3.m[0].v);
    return m3;
}

Vec3 matrix3_vec3_mul(Matrix3 matrix, Vec3 vector){
    Vec3 out;
    matrix_vec_mul(3, matrix.m[0].v, vector.v, out.v);
    return out;
}

double matrix3_det(Matrix3 matrix){
    /*
     * matrix:
     *  0: | 0 1 2 |
     *  1: | 0 1 2 |
     *  2: | 0 1 2 |
     */

    double a = matrix.m[0].v[0];
    double b = matrix.m[0].v[1];
    double c = matrix.m[0].v[2];

    Matrix2 sub0 = {{{{matrix.m[1].v[1], matrix.m[1].v[2]}}, {{matrix.m[2].v[1] ,matrix.m[2].v[2]}}}};
    Matrix2 sub1 = {{{{matrix.m[1].v[0], matrix.m[1].v[2]}}, {{matrix.m[2].v[0] ,matrix.m[2].v[2]}}}};
    Matrix2 sub2 = {{{{matrix.m[1].v[0], matrix.m[1].v[1]}}, {{matrix.m[2].v[0] ,matrix.m[2].v[1]}}}};

    return a * matrix2_det(sub0) - b * matrix2_det(sub1) + c * matrix2_det(sub2);
}

Matrix3 matrix3_adj(Matrix3 matrix){
    // TODO este algoritmo podria generalizarse?
    Matrix3 adj;
    for(int i=0; i<3; i++){
        for(int j=0; j<3; j++){
            // Cada posicion i, j es una posicion de la matriz. Se debe descartar la fila y columna entera
            // de dicha casilla y eso nos deja una matriz 2x2 resultante.
            
            // Genero una submatriz de 2x2 con todos sus elementos contiguos en memoria
            Matrix2 sub;
            int next_sub_r = 0;
            for(int r=0; r<3; r++){

                if(r == i) continue;

                int next_sub_c = 0;
                for(int c=0; c<3; c++){
                    // Itero toda la matriz de vuelta salteando la fila i y columna j

                    if(c == j) continue;

                    sub.m[next_sub_r].v[next_sub_c] = matrix.m[r].v[c];
                    ++next_sub_c;
                }
                ++next_sub_r;
            }
            
            // El valor del determinante se guarda transpuesto (en ji en lugar de ij) y aplica la regla
            // de signos cuando i+j es impar
            adj.m[j].v[i] = matrix2_det(sub) * ((i+j) % 2 == 0 ? 1 : -1);
        }
    }
    return adj;
}

Matrix3 matrix3_inverse(Matrix3 matrix){
    double det = matrix3_det(matrix);
    assert(fabs(det) >= EPSILON);
    Matrix3 adj = matrix3_adj(matrix);
    Matrix3 inverse = {.m={
        {.v = {adj.m[0].v[0] / det, adj.m[0].v[1] / det, adj.m[0].v[2] / det}},
        {.v = {adj.m[1].v[0] / det, adj.m[1].v[1] / det, adj.m[1].v[2] / det}},
        {.v = {adj.m[2].v[0] / det, adj.m[2].v[1] / det, adj.m[2].v[2] / det}},
    }};
    return inverse;
}

Matrix4 matrix4_transpose(Matrix4 matrix){
    Matrix4 transposed;
    matrix_transpose(4, matrix.m[0].v, transposed.m[0].v);
    return transposed;
}

Matrix4 matrix4_mul(Matrix4 m1, Matrix4 m2){
    Matrix4 m3;
    matrix_mul(4, m1.m[0].v, m2.m[0].v, m3.m[0].v);
    return m3;
}

Vec4 matrix4_vec4_mul(Matrix4 matrix, Vec4 vector){
    Vec4 out;
    matrix_vec_mul(4, matrix.m[0].v, vector.v, out.v);
    return out;
}