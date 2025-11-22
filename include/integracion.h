#ifndef INTEGRACION_H
#define INTEGRACION_H

#include "densidades.h"

typedef struct {
    double masa;
    double x_bar; 
    double y_bar; 
    double z_bar; 
    double tiempo;
} ResultadoCalculo;

double integral_triple(
    FuncionDensidad f,
    double xmin, double xmax,
    double ymin, double ymax,
    double zmin, double zmax,
    int num_puntos,
    int metodo
);

#endif // INTEGRACION_H
