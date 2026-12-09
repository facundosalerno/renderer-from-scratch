#include <stdlib.h>

#include "geometry.h"

int min(int a, int b){
    return a < b ? a : b;
}

int max(int a, int b){
    return a > b ? a : b;
}

Line line(Point a, Point b) {
    Line line = { .len = 0, .points = NULL };

    bool steep = abs(a.x-b.x) < abs(a.y-b.y);
    if (steep) { // if the line is steep, we transpose the image
        SWAP(int, a.x, a.y);
        SWAP(int, b.x, b.y);
    }
    if (a.x>b.x) { // make it left−to−right
        SWAP(int, a.x, b.x);
        SWAP(int, a.y, b.y);
    }
    int y = a.y;
    int ierror = 0;
    for (int x=a.x; x<=b.x; x++) {
        line.points = realloc(line.points, ++line.len * sizeof(Point));
        
        if (steep){ // if transposed, de−transpose
            line.points[line.len - 1].x = y;
            line.points[line.len - 1].y = x;
            line.points[line.len - 1].z = 0;
        }else{
            line.points[line.len - 1].x = x;
            line.points[line.len - 1].y = y;
            line.points[line.len - 1].z = 0;
        }

        ierror += 2 * abs(b.y-a.y);
        if (ierror > b.x - a.x) {
            y += b.y > a.y ? 1 : -1;
            ierror -= 2 * (b.x-a.x);
        }
    }
    return line;
}

Triangle triangle(Point a, Point b, Point c){
    Triangle t;
    t.points[0] = a;
    t.points[1] = b;
    t.points[2] = c;
    return t;
}

Surface triangle_perimeter(Triangle triangle){
    Surface s = { .len = 3, .lines = malloc(sizeof(Line) * 3) };

    Point a = triangle.points[0];
    Point b = triangle.points[1];
    Point c = triangle.points[2];

    s.lines[0] = line(a, b);
    s.lines[1] = line(b, c);
    s.lines[2] = line(c, a);
    return s;
}

Surface triangle_area_sr(Triangle triangle){
    /* Devuelve el area del triangulo calculada por el metodo Scanline Rendering */
    
    // Si el triangulo debe contener tambien las lineas necesarias para cubrir toda su area o caso 
    // contrario solo sus tres lineas de perimetro

    // Algoritmo Scanline rendering:
    // 1. Ordeno los vertices de menor a mayor (en funcion de la coordenada Y): esto es para establecer 
    //    el orden del render, siempre va a ser de abajo hacia arriba. Graficamente siempre me va a 
    //    quedar el segmento desde 'a' hasta 'c' como el mas largo, mientras que los segmentos de 'a' a 'b' 
    //    y 'b' a 'c' como los mas cortos.
    // 2. Rasterizo los bordes izquierdos y derechos para cada punto de 'y': en este caso rasterizacion 
    //    se debe entender como encontrar los puntos de 'x' de forma analitica tal que pueda trazar la 
    //    linea horizontal que los una. Esto para cada punto de 'y' incrementando de a una unidad hasta 
    //    el tope.
    // 3. Dibujo la linea horizontal a partir de los vertices encontrados en el paso 2

    Point a = triangle.points[0];
    Point b = triangle.points[1];
    Point c = triangle.points[2];

    // 1. Para el ordenado uso bubblesort adhoc: establezco el orden ascendente a < b < c
    if(a.y > b.y){
        SWAP(int, a.x, b.x);
        SWAP(int, a.y, b.y);
    }
    if(a.y > c.y){
        SWAP(int, a.x, c.x);
        SWAP(int, a.y, c.y);
    }
    if(b.y > c.y){
        SWAP(int, b.x, c.x);
        SWAP(int, b.y, c.y);
    }

    // A partir de aca los vertices 'a', 'b' y 'c' pueden ser interpretados mas intuitivamente ya que estan 
    // ordenados: 'a' es el de mas abajo, no importa cual era antes. 'b' es el del medio. 'c' es el de mas 
    // arriba en la imagen.

    unsigned int len = c.y - a.y + 1;
    Surface surface = {
        .lines = malloc(sizeof(Line) * len), 
        .len = len
    };

    // 2. Aca ocurre el 50% del paso 2: encontrar para cada punto de 'y' (solo del segmento desde 'a' 
    // hasta 'b') cuales serian los puntos en 'x' del segmento izquiero y del segmento derecho. 
    // En principio no se cual es cual pero si se que uno tiene que ser el segmento 'a' y 'b', y otro 
    // tiene que ser el 'a' y 'c' ya que obligatoriamente 'a' es el mas chico (por que estan ordenados 
    // desde el paso 1)
    // En esta parte solo se pinta la primer mitad del triangulo

    // Primero chequea que el borde de abajo no sea degenerado: si 'a' y 'b' tienen la misma componente 
    // en 'y' significa que no hay "altura" entre ellos por lo tanto no hay nada que rellenar (en realidad 
    // tecnicamente si hay una sola linea horizontal que si tiene que ser dibujada). 
    // Es como si el triangulo no tuviera "parte de abajo". Esta relacion no podria darse con 'c' ya 
    // que este debe ser obligatoriamente mayor a 'b' ya que si no lo fuese, la figura seria una linea 
    // recta en lugar de un triangulo (a.y = b.y = c.y).
    if(a.y != b.y){

        for(int y=a.y; y<=b.y; y++){
            // Usando exactamente la misma formula que en 'Bresenham’s line drawing' podemos 
            // despejar 'x' a partir de 'y'.
            // Para dos puntos genericos 'a' y 'b' es: x(y) = ax + (y - ay) * (bx - ax) / (by - ay)

            // Calculo 'x1' para la linea formada entre 'a' y 'b'
            int x1 = a.x + (y - a.y) * (b.x - a.x) / (b.y - a.y);
            // Calculo 'x2' para la linea formada entre 'a' y 'c'
            int x2 = a.x + (y - a.y) * (c.x - a.x) / (c.y - a.y);
            Point px1 = {.x=x1, .y=y};
            Point px2 = {.x=x2, .y=y};
            // Si 'a.y' es la ubicacion de la parte mas baja del triangulo y 'y' es la ubicacion 
            // actual, 'y - a.y' es la ubicaicon actual relativa. Esto aplica igual para el segundo loop
            surface.lines[y - a.y] = line(px1, px2);
        }
    }else{
        // Solo dibujamos la linea segmento entre a y b
        surface.lines[0] = line(a, b);
    }

    // 2. Aca ocurre el 50% restante del paso 2: analogamente se pinta la parte restante

    // Mismo chequeo que antes pero midiendo la altura entre 'b' y 'c'

    // Aca esta representada la parte restante del triangulo: va de 'b' a 'c' en lugar de 'a' a 'b'
    // Este segundo loop no tiene chequeo de b.y == c.y por que ya este protegido implicitamente por el 
    // for que arranca en 'y=b.y+1'. si fueran iguales no haria ningun loop.
    // Esto hace surgir otra pregunta, por que arranca de 'b.y+1'? La razon es que esta es una variacion 
    // del algoritmo de la guia, el loop anterior termina cuando 'y' es igual a 'b.y', por lo tanto comenzar
    // desde ese punto seria repetir la misma linea asi que la salteamos. De esta manera, el primer loop 
    // va de [a.y, b.y] y el segundo de [b.y+1, c.y] cubriendo asi todo el rango.
    for(int y=b.y+1; y<=c.y; y++){
        // 'x1' para segmento ['b', 'c']
        int x1 = b.x + (y - b.y) * (c.x - b.x) / (c.y - b.y);
        // 'x2' para segmento ['a', 'c']
        int x2 = a.x + (y - a.y) * (c.x - a.x) / (c.y - a.y);
        Point px1 = {.x=x1, .y=y};
        Point px2 = {.x=x2, .y=y};
        surface.lines[y - a.y] = line(px1, px2);
    }

    return surface;
}

double signed_area(Point a, Point b, Point c){
    /* Devuelve el area de el triangulo formado por los puntos a, b y c pudiendo devolver area negativa (por eso es signed) */
    
    // La interpretacion del area negativa es en realidad que el poligono esta orientado negativamente
    // https://en.wikipedia.org/wiki/Shoelace_formula
    return 0.5 * ((b.y-a.y)*(b.x+a.x) + (c.y-b.y)*(c.x+b.x) + (a.y-c.y)*(a.x+c.x));
}

double signed_triangle_area(Triangle triangle){
    return signed_area(triangle.points[0], triangle.points[1], triangle.points[2]);
}

bool point_inside_triangle(Point point, Triangle triangle){
    /* Indica si un punto esta dentro del area del triangulo */

    /* Para entender esta funcion repasar barycentric coordinates (https://haqr.eu/tinyrenderer/barycentric/)
     * La idea es que el punto pertenece al triangulo si los factores alpha, beta y gamma son positivos.
     * Estos factores son obtenidos a partir de dividir dos areas:
     * - la del subtriangulo formado entre el punto y el triangulo (son 3 subatriangulos)
     * - la del triangulo (ABC)
     *
     *        C
     *       /|\
     *      / | \
     *     /  |  \
     *    /   P   \
     *   /  .   .  \
     *  / .       . \
     * A-------------B
     *
     * Queda entonces:
     * alpha = Area(PBC) / Area(ABC)
     * beta = Area(PCA) / Area(ABC)
     * gamma = Area(PAB) / Area(ABC)
     *
     * Notar que el divisor es siempre el area del triangulo completa y cada uno de los tres dividendos es uno
     * de los subtriangulos formados entre P y el triangulo ABC
     */

    Point a = triangle.points[0];
    Point b = triangle.points[1];
    Point c = triangle.points[2];

    double total_area = signed_area(a, b, c);
    double alpha = signed_area(point, b, c) / total_area;
    double beta = signed_area(point, c, a) / total_area;
    double gamma = signed_area(point, a, b) / total_area;
    return alpha >= 0 && beta >= 0 && gamma >= 0;
}

Surface triangle_area_bb(Triangle triangle){
    /* Devuelve el area del triangulo calculada por el metodo Bounding Box */

    // Este algoritmo se puede resumir en el siguiente pseudo-codigo
    //
    // triangle(vec2 points[3]) {
    //     vec2 bbox[2] = find_bounding_box(points);
    //     for (each pixel in the bounding box) {
    //         if (inside(points, pixel)) {
    //             put_pixel(pixel);
    //         }
    //     }
    // }
    //
    // Es menos eficiente que el metodo por Scanline Rendering pero es paralelizable

    Point a = triangle.points[0];
    Point b = triangle.points[1];
    Point c = triangle.points[2];

    Surface surface = { .len = 0, .lines = NULL };

    double total_area = signed_area(a, b, c);
    if(total_area < 1){
        // Descarta triangulos que estan orientados negativamente, es decir, que son
        // la parte "de atras" de la figura. Y ademas descarta los triangulos que cubren
        // menos de un pixel
        return surface;
    }

    // Determina los vertices del bounding box: seria el rectangulo mas chico posible que encierra al triangulo

    int bb_min_x = min(a.x, min(b.x, c.x));
    int bb_min_y = min(a.y, min(b.y, c.y));
    int bb_max_x = max(a.x, max(b.x, c.x));
    int bb_max_y = max(a.y, max(b.y, c.y));

    surface.lines = malloc(sizeof(Line) * (bb_max_x - bb_min_x + 1));
    surface.len = 0;

    for(int x=bb_min_x; x<=bb_max_x; x++){
        Line* l = &surface.lines[surface.len];
        l->points = NULL;
        l->len = 0;

        for(int y=bb_min_y; y<=bb_max_y; y++){
            Point test_point = {.x = x, .y = y};
            double alpha = signed_area(test_point, b, c) / total_area;
            double beta = signed_area(test_point, c, a) / total_area;
            double gamma = signed_area(test_point, a, b) / total_area;

            // Le saca el "centro" al triangulo (queda como si fuese el perimetro pero con mas grosor)
            // if(alpha > 0.1 && beta > 0.1 && gamma > 0.1) continue;

            if(alpha >= 0 && beta >= 0 && gamma >= 0){
                // El punto esta dentro del triangulo
                if(l->len == 0){
                    l->points = malloc(sizeof(Point) * (bb_max_y - bb_min_y + 1));
                }

                Point* p = &l->points[l->len++];
                p->x = x;
                p->y = y;
                p->z = alpha * a.z + beta * b.z + gamma * c.z;
                Color color = { .bgra = {p->z, 0, 0, 0}, .bytespp = 4 };
                p->color = color;
            }
        }

        if(l->len > 0){
            surface.len++;
            l->points = realloc(l->points, sizeof(Point) * l->len);
        }
    }

    if(surface.len > 0){
        surface.lines = realloc(surface.lines, (sizeof(Line)) * surface.len);
    }

    return surface;
}

void line_free(Line* line){
    free(line->points);
    line->points = NULL;
}

void surface_free(Surface* surface){
    if(surface->lines != NULL){
        for(unsigned int i=0; i<surface->len; i++){
            line_free(&surface->lines[i]);
        }
    }
    free(surface->lines);
    surface->lines = NULL;
    surface->len = 0;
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