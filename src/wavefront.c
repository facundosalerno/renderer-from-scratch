#include "wavefront.h"

#include <stdlib.h>
#include <string.h>

Model* wavefront_create(char** definition, const char** error){
    Model* model = malloc(sizeof(Model));
    model->vec = NULL; 
    model->v_len = 0; 
    model->v_x_lower = 0;
    model->v_x_higher = 0;
    model->v_y_lower = 0;
    model->v_y_higher = 0;
    model->v_z_lower = 0;
    model->v_z_higher = 0;
    model->f = NULL; 
    model->f_len = 0; 

    for(int i=0; definition[i] != NULL; i++){
        char* line_copy = malloc(strlen(definition[i]) + 1);
        strcpy(line_copy, definition[i]);
        
        char* token = strtok(line_copy, " ");
        if(token == NULL){
            free(line_copy);
            continue;
        }

        if(strcmp(token, "v") == 0){
            char* raw_x = strtok(NULL, " ");
            char* raw_y = strtok(NULL, " ");
            char* raw_z = strtok(NULL, " ");
            if(raw_x == NULL || raw_y == NULL || raw_z == NULL){
                free(line_copy);
                wavefront_free(model);
                *error = "failed to parse v line";
                return NULL;
            }
            model->vec = realloc(model->vec, ++model->v_len * sizeof(Vec3));
            float x = model->vec[model->v_len-1].v[0] = atof(raw_x);
            float y = model->vec[model->v_len-1].v[1] = atof(raw_y);
            float z = model->vec[model->v_len-1].v[2] = atof(raw_z);
            if(model->v_len == 1){
                model->v_x_lower = model->v_x_higher = x;
                model->v_y_lower = model->v_y_higher = y;
                model->v_z_lower = model->v_z_higher = z;
            } else {
                if(x > model->v_x_higher)
                    model->v_x_higher = x;
                if(y > model->v_y_higher)
                    model->v_y_higher = y;
                if(z > model->v_z_higher)
                    model->v_z_higher = z;

                if(x < model->v_x_lower)
                    model->v_x_lower = x;
                if(y < model->v_y_lower)
                    model->v_y_lower = y;
                if(z < model->v_z_lower)
                    model->v_z_lower = z;
            }
        }

        if(strcmp(token, "f") == 0){
            char* raw_f1 = strtok(NULL, " ");
            char* raw_f2 = strtok(NULL, " ");
            char* raw_f3 = strtok(NULL, " ");
            if(raw_f1 == NULL || raw_f2 == NULL || raw_f3 == NULL){
                free(line_copy);
                wavefront_free(model);
                *error = "failed to parse f line";
                return NULL;
            }

            char* raw_idx_1 = strtok(raw_f1, "/");
            char* raw_idx_2 = strtok(raw_f2, "/");
            char* raw_idx_3 = strtok(raw_f3, "/");
            if(raw_idx_1 == NULL || raw_idx_2 == NULL || raw_idx_3 == NULL){
                free(line_copy);
                wavefront_free(model);
                *error = "failed to parse f line segment";
                return NULL;
            }
            model->f = realloc(model->f, ++model->f_len * sizeof(Face));
            model->f[model->f_len-1].v[0] = atoi(raw_idx_1) - 1;
            model->f[model->f_len-1].v[1] = atoi(raw_idx_2) - 1;
            model->f[model->f_len-1].v[2] = atoi(raw_idx_3) - 1;
        }

        free(line_copy);
    }
    return model;
}

void wavefront_free(Model* model){
    model->v_len = 0;
    model->f_len = 0;
    free(model->vec);
    model->vec = NULL;
    free(model->f);
    model->f = NULL;
    free(model);
}