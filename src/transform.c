#include "transform.h"

#include <math.h>

Vec3 rotate(Vec3 vec, int a /* 0 a 365 */){
    // Angulo en radianes (pi=180 => pi/6=30)
    const double angle = a * PI / 180;
    const Matrix3 matrix = {{
        {{cos(angle), 0, sin(angle)}}, 
        {{0, 1, 0}}, 
        {{-sin(angle), 0, cos(angle)}}
    }};
    return matrix3_mul_vec3(matrix, vec);
}

Vec3 perspective(Vec3 vec){
    /* Esta funcion proyecta respecto a una camara en 'z', es decir, le da perspectiva */
    // posicion en el eje z, este punto lo podemos elegir para posicionar la camara
    const double z_camera = 3;
    /* Los puntos x' e y' son las proyecciones entre los puntos originales 'x' e 'y', y la camara en 'z':
     * x' = x / (1 - (z/c))
     * y' = y / (1 - (z/c))
     */

    return vec3_mul_scalar(vec, 1/(1-(vec.v[2]/z_camera)));
}

Point project(int w, int h, Vec3 vec){
    /* Esta funcion proyecta el vector original en 3d, en un punto fisico de la imagen */
    // El modelo viene en el rango [-1, 1] pero despues de rotarlo podria ser que se excedan esos valores, por lo que hay que
    // establecer limites para que no tenga overflow
    Point p = {
        // x: se mapea de [-1, 1] -> [0, 2] -> [0, w]
        .x = round((vec.v[0] + 1.0) * w / 2),
        // y: se mapea de [-1, 1] -> [0, 2] -> [0, h]
        .y = round((vec.v[1] + 1.0) * h / 2),

        // z: se mapea de [-1, 1] -> [0, 2] -> [0, 255]
        // TODO: temporalmente movido al for del zbuffer en main.c
        // TODO 2: esto tambien esta mal por que transforma el double del Vec3 a int del Point, solo para que luego el zbuffer cargue ese int
        // como double otra vez. Ademas de perder precision, este no es el lugar adecuado para hacerlo, y Point no parece ser el tipo de dato
        // adecuado tampoco
        // TODO 3: el round con escalado tiene que quedarse momentaneamente por que vec.v[2] es un valor muy chico que al transformarse a int se 
        // redondea a 0 en la mayoria de los casos, pero tecnicamente no es necesario tener esta cuenta aca, solo hay que escalar z para que no 
        // pierda tanta precision en el paso a int
        .z = round((vec.v[2] + 1.0) * 255.0 / 2)
    };
    return p;
}