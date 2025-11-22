#include "../include/integracion.h"
#include <math.h>
#include <stdlib.h>
#include <time.h>

double generar_aleatorio(double min, double max) {
    double r = (double)rand() / (double)RAND_MAX;
    return min + r * (max - min);
}

double integral_triple(
    FuncionDensidad f,
    double xmin, double xmax,
    double ymin, double ymax,
    double zmin, double zmax,
    int num_puntos,
    int metodo
) {
    double resultado = 0.0;
    
    if (metodo == 2) { 
        srand(time(NULL)); 
    }

    if (metodo == 1) { 
        int N = num_puntos;
        
        double dx = (xmax - xmin) / N;
        double dy = (ymax - ymin) / N;
        double dz = (zmax - zmin) / N;
        double dV = dx * dy * dz;

        for (int i = 0; i < N; i++) {
            double x_i = xmin + (i + 0.5) * dx;
            for (int j = 0; j < N; j++) {
                double y_j = ymin + (j + 0.5) * dy;
                for (int k = 0; k < N; k++) {
                    double z_k = zmin + (k + 0.5) * dz;
                    resultado += f(x_i, y_j, z_k) * dV;
                }
            }
        }
    } else if (metodo == 2) { 
        int N = num_puntos;

        double V = (xmax - xmin) * (ymax - ymin) * (zmax - zmin);
        double suma_f = 0.0;

        for (int i = 0; i < N; i++) {
            double x_r = generar_aleatorio(xmin, xmax);
            double y_r = generar_aleatorio(ymin, ymax);
            double z_r = generar_aleatorio(zmin, zmax);

            suma_f += f(x_r, y_r, z_r);
        }

        if (N > 0) {
            resultado = V * (suma_f / N);
        }
    }

    return resultado;
}
