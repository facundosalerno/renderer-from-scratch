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

void vec_mul_scalar(int len, double* v, double s, double* out){
    for(int i=0; i<len; i++){
        out[i] = v[i] * s;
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

void matrix_mul_scalar(int len, double* m, double s, double* out){

    for(int i=0; i<len; i++){
        for(int j=0; j<len; j++){
            out[(len * i) + j] = m[(len * i) + j] * s;
        }
    }
}

double matrix_det(int len, double* m){
    assert(len >= 1);
    if(len == 1)
        // Caso especial
        return m[0];
    if(len == 2)
        // Caso base
        return m[0] * m[3] - m[1] * m[2];

    double out = 0;
    int i = 0;
    for(int j=0; j<len; j++){
        // Recorremos la primer fila (i=0) y cada una de sus columnas (0<j<len)

        // Esta parte es similar a la de la adjunta, hay que descartar fila i columna j
        // y guardar todo en una submatriz

        // Genero una submatriz de (len-1)x(len-1) con todos sus elementos contiguos en memoria
        int sub_len = len - 1;
        double sub[sub_len * sub_len];
        int next_sub_r = 0;
        for(int r=0; r<len; r++){

            // Descarta toda la fila i
            if(r == i) continue;

            int next_sub_c = 0;
            for(int c=0; c<len; c++){

                // Descarta toda la columna j
                if(c == j) continue;

                sub[(sub_len * next_sub_r) + next_sub_c] = m[(len * r) + c];
                ++next_sub_c;
            }
            ++next_sub_r;
        }

        // La parte distinta respecto a calcular la adjunta es que ahora la submatriz la tenemos
        // que seguir achicando recursivamente hasta que quede una 2x2

        // Caso recursivo
        out += m[(len * i) + j] * matrix_det(sub_len, sub) * ((i+j) % 2 == 0 ? 1 : -1);
    }
    return out;
}

void matrix_adj(int len, double* m, double* out){
    for(int i=0; i<len; i++){
        for(int j=0; j<len; j++){
            // Cada posicion i, j es una posicion de la matriz. Se debe descartar la fila y columna entera
            // de dicha casilla y eso nos deja una matriz (len-1)x(len-1) resultante.
            
            // Genero una submatriz de (len-1)x(len-1) con todos sus elementos contiguos en memoria
            int sub_len = len - 1;
            double sub[sub_len * sub_len];
            int next_sub_r = 0;
            for(int r=0; r<len; r++){

                // Descarta toda la fila i
                if(r == i) continue;

                int next_sub_c = 0;
                for(int c=0; c<len; c++){
                    
                    // Descarta toda la columna j
                    if(c == j) continue;

                    sub[(sub_len * next_sub_r) + next_sub_c] = m[(len * r) + c];
                    ++next_sub_c;
                }
                ++next_sub_r;
            }
            
            // El valor del determinante se guarda transpuesto (en ji en lugar de ij) y aplica la regla
            // de signos cuando i+j es impar
            out[(len * j) + i] = matrix_det(sub_len, sub) * ((i+j) % 2 == 0 ? 1 : -1);
        }
    }
}

void matrix_mul_vec(int len, double* m, double* v, double* out){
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

Vec2 vec2_mul_scalar(Vec2 v, double s){
    Vec2 v3;
    vec_mul_scalar(2, v.v, s, v3.v);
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

Vec3 vec3_mul_scalar(Vec3 v, double s){
    Vec3 v3;
    vec_mul_scalar(3, v.v, s, v3.v);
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

Vec4 vec4_mul_scalar(Vec4 v, double s){
    Vec4 v3;
    vec_mul_scalar(4, v.v, s, v3.v);
    return v3;
}

double vec4_dot(Vec4 v1, Vec4 v2){
    return vec_dot(4, v1.v, v2.v);
}

Matrix2 matrix2_transpose(Matrix2 m){
    Matrix2 transposed;
    // Le pasa el primer elemento (el primer double), el resto estan todos contiguos en memoria
    matrix_transpose(2, m.m[0].v, transposed.m[0].v);
    return transposed;
}

Matrix2 matrix2_mul(Matrix2 m1, Matrix2 m2){
    Matrix2 m3;
    matrix_mul(2, m1.m[0].v, m2.m[0].v, m3.m[0].v);
    return m3;
}

Matrix2 matrix2_mul_scalar(Matrix2 m, double s){
    Matrix2 m3;
    matrix_mul_scalar(2, m.m[0].v, s, m3.m[0].v);
    return m3;
}

Vec2 matrix2_mul_vec2(Matrix2 m, Vec2 v){
    Vec2 out;
    matrix_mul_vec(2, m.m[0].v, v.v, out.v);
    return out;
}

double matrix2_det(Matrix2 m){
    return matrix_det(2, m.m[0].v);
}

Matrix2 matrix2_adj(Matrix2 m){
    Matrix2 adj = {.m={
        {.v = {m.m[1].v[1], m.m[0].v[1] * -1}},
        {.v = {m.m[1].v[0] * -1, m.m[0].v[0]}},
    }};
    return adj;
}

Matrix2 matrix2_inverse(Matrix2 m){
    double det = matrix2_det(m);
    assert(fabs(det) >= EPSILON);
    Matrix2 adj = matrix2_adj(m);
    return matrix2_mul_scalar(adj, 1/det);
}

Matrix3 matrix3_transpose(Matrix3 m){
    Matrix3 transposed;
    matrix_transpose(3, m.m[0].v, transposed.m[0].v);
    return transposed;
}

Matrix3 matrix3_mul(Matrix3 m1, Matrix3 m2){
    Matrix3 m3;
    matrix_mul(3, m1.m[0].v, m2.m[0].v, m3.m[0].v);
    return m3;
}

Matrix3 matrix3_mul_scalar(Matrix3 m, double s){
    Matrix3 m3;
    matrix_mul_scalar(3, m.m[0].v, s, m3.m[0].v);
    return m3;
}

Vec3 matrix3_mul_vec3(Matrix3 m, Vec3 v){
    Vec3 out;
    matrix_mul_vec(3, m.m[0].v, v.v, out.v);
    return out;
}

double matrix3_det(Matrix3 m){
    return matrix_det(3, m.m[0].v);
}

Matrix3 matrix3_adj(Matrix3 m){
    Matrix3 adj;
    matrix_adj(3, m.m[0].v, adj.m[0].v);
    return adj;
}

Matrix3 matrix3_inverse(Matrix3 m){
    double det = matrix3_det(m);
    assert(fabs(det) >= EPSILON);
    Matrix3 adj = matrix3_adj(m);
    return matrix3_mul_scalar(adj, 1/det);
}

Matrix4 matrix4_transpose(Matrix4 m){
    Matrix4 transposed;
    matrix_transpose(4, m.m[0].v, transposed.m[0].v);
    return transposed;
}

Matrix4 matrix4_mul(Matrix4 m1, Matrix4 m2){
    Matrix4 m3;
    matrix_mul(4, m1.m[0].v, m2.m[0].v, m3.m[0].v);
    return m3;
}

Matrix4 matrix4_mul_scalar(Matrix4 m, double s){
    Matrix4 m3;
    matrix_mul_scalar(4, m.m[0].v, s, m3.m[0].v);
    return m3;
}

Vec4 matrix4_mul_vec4(Matrix4 m, Vec4 v){
    Vec4 out;
    matrix_mul_vec(4, m.m[0].v, v.v, out.v);
    return out;
}

double matrix4_det(Matrix4 m){
    return matrix_det(4, m.m[0].v);
}

Matrix4 matrix4_adj(Matrix4 m){
    Matrix4 adj;
    matrix_adj(4, m.m[0].v, adj.m[0].v);
    return adj;
}

Matrix4 matrix4_inverse(Matrix4 m){
    double det = matrix4_det(m);
    assert(fabs(det) >= EPSILON);
    Matrix4 adj = matrix4_adj(m);
    return matrix4_mul_scalar(adj, 1/det);
}