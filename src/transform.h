#pragma once

#include "raster.h"
#include "geometry.h"

Vec3 rotate(Vec3 vec, int a);
Vec3 perspective(Vec3 vec);
Point project(int w, int h, Vec3 vec);