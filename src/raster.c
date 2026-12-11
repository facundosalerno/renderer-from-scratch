#include "raster.h"
#include "framebuffer.h"
#include "geometry.h"
#include "zbuffer.h"

#include <stdlib.h>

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

Surface* triangle_perimeter(Triangle triangle){
    Surface* s = malloc(sizeof(Surface));
    s->len = 3;
    s->lines = malloc(sizeof(Line) * 3);

    Point a = triangle.points[0];
    Point b = triangle.points[1];
    Point c = triangle.points[2];

    s->lines[0] = line(a, b);
    s->lines[1] = line(b, c);
    s->lines[2] = line(c, a);
    return s;
}

Surface* triangle_area_sr(Triangle triangle){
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
    Surface* surface = malloc(sizeof(Surface));
    surface->len = len;
    surface->lines = malloc(sizeof(Line) * len);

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
            surface->lines[y - a.y] = line(px1, px2);
        }
    }else{
        // Solo dibujamos la linea segmento entre a y b
        surface->lines[0] = line(a, b);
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
        surface->lines[y - a.y] = line(px1, px2);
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

Surface* triangle_area_bb(Triangle triangle){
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

    Surface* surface = malloc(sizeof(Surface));
    surface->len = 0;
    surface->lines = NULL;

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

    surface->lines = malloc(sizeof(Line) * (bb_max_x - bb_min_x + 1));
    surface->len = 0;

    for(int x=bb_min_x; x<=bb_max_x; x++){
        Line* l = &surface->lines[surface->len];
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
                // Profundidad para zbuffer
                p->z = alpha * a.z + beta * b.z + gamma * c.z;
                // Color para framebuffer
                // TODO temporalmente movido al for del zbuffer en main.c
                // p->color = (Color){.bgra = {p->z, 0, 0, 255}, .bytespp = 4};
            }
        }

        if(l->len > 0){
            surface->len++;
            l->points = realloc(l->points, sizeof(Point) * l->len);
        }
    }

    if(surface->len > 0){
        surface->lines = realloc(surface->lines, (sizeof(Line)) * surface->len);
    }

    return surface;
}

void raster_draw_surface(const Surface *surface, Framebuffer *fb, ZBuffer *zb){
    if(surface->lines != NULL){
        for(unsigned int i=0; i < surface->len; i++){
            Line line = surface->lines[i];
            for(unsigned int i=0; i < line.len; i++){
                Point p = line.points[i];
                if(p.z <= zbuffer_get(zb, p.x, p.y))
                    continue;
                zbuffer_set(zb, p.x, p.y, p.z);
                framebuffer_set(fb, p.x, p.y, p.color);
            }
        }   
    }
}

void line_deinit(Line* line){
    free(line->points);
    line->len = 0;
    line->points = NULL;
}

void surface_free(Surface* surface){
    if(surface->lines != NULL){
        for(unsigned int i=0; i<surface->len; i++){
            line_deinit(&surface->lines[i]);
        }
    }
    free(surface->lines);
    surface->lines = NULL;
    surface->len = 0;
    free(surface);
}