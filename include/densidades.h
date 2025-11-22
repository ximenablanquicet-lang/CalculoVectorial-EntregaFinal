#ifndef DENSIDADES_H
#define DENSIDADES_H

typedef double (*FuncionDensidad)(double x, double y, double z);

double densidad_constante(double x, double y, double z);
double densidad_lineal(double x, double y, double z);
double densidad_gaussiana(double x, double y, double z);

#endif // DENSIDADES_H
