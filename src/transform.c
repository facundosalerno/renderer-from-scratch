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
    return matrix3_vec3_mul(matrix, vec);
}

Vec3 perspective(Vec3 vec){
    /* Esta funcion proyecta respecto a una camara en 'z', es decir, le da perspectiva */
    // posicion en el eje z, este punto lo podemos elegir para posicionar la camara
    const double z_camera = 3;
    /* Los puntos x' e y' son las proyecciones entre los puntos originales 'x' e 'y', y la camara en 'z':
     * x' = x / (1 - (z/c))
     * y' = y / (1 - (z/c))
     */

    return vec3_mul(vec, 1/(1-(vec.v[2]/z_camera)));
}

Point project(int w, int h, Vec3 vec){
    /* Esta funcion proyecta el vector original en 3d, en un punto fisico de la imagen */
    Point p = {
        .x = round((vec.v[0] + 1.0) * w / 2), 
        .y = round((vec.v[1] + 1.0) * h / 2),
        // Para representar profundidad aca tiene que transformarse de 0 a 255
        .z = round((vec.v[2] + 1.0) * 255.0 / 2)
    };
    return p;
}