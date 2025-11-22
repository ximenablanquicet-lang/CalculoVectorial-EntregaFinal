#include "../include/densidades.h"
#include <math.h> 

double densidad_constante(double x, double y, double z) {
    return 1.0;
}

double densidad_lineal(double x, double y, double z) {
    return x + y + z;
}

double densidad_gaussiana(double x, double y, double z) {
    return exp(-(x * x + y * y + z * z));
}
