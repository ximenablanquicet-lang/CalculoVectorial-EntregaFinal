#include "../include/integracion.h" 
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Variable global para pasar la función de densidad a los integrados de momento (Fix C99)
FuncionDensidad g_rho_func = NULL; 

// I_x = x * rho(x, y, z)
double moment_x_integrand(double x, double y, double z) {
    if (g_rho_func == NULL) return 0.0;
    return x * g_rho_func(x, y, z);
}

// I_y = y * rho(x, y, z)
double moment_y_integrand(double x, double y, double z) {
    if (g_rho_func == NULL) return 0.0;
    return y * g_rho_func(x, y, z);
}

// I_z = z * rho(x, y, z)
double moment_z_integrand(double x, double y, double z) {
    if (g_rho_func == NULL) return 0.0;
    return z * g_rho_func(x, y, z);
}

ResultadoCalculo calcular_masa_y_centro_de_masa(
    FuncionDensidad rho_func, const char* dens_nombre,
    double xmin, double xmax, double ymin, double ymax, double zmin, double zmax,
    int num_puntos, int metodo
) {
    ResultadoCalculo res = {0};
    clock_t start, end;
    double M_momento_x, M_momento_y, M_momento_z;

    g_rho_func = rho_func; 

    start = clock();
    res.masa = integral_triple(rho_func, xmin, xmax, ymin, ymax, zmin, zmax, num_puntos, metodo);
    end = clock();
    res.tiempo += (double)(end - start) / CLOCKS_PER_SEC;

    start = clock();
    M_momento_x = integral_triple(moment_x_integrand, xmin, xmax, ymin, ymax, zmin, zmax, num_puntos, metodo);
    M_momento_y = integral_triple(moment_y_integrand, xmin, xmax, ymin, ymax, zmin, zmax, num_puntos, metodo);
    M_momento_z = integral_triple(moment_z_integrand, xmin, xmax, ymin, ymax, zmin, zmax, num_puntos, metodo);

    end = clock();
    res.tiempo += (double)(end - start) / CLOCKS_PER_SEC;

    if (res.masa > 1e-9 || res.masa < -1e-9) {
        res.x_bar = M_momento_x / res.masa;
        res.y_bar = M_momento_y / res.masa;
        res.z_bar = M_momento_z / res.masa;
    } else {
        res.x_bar = res.y_bar = res.z_bar = 0.0;
        fprintf(stderr, "Advertencia: Masa total cercana a cero. Centro de masa no calculado.\n");
    }

    g_rho_func = NULL;
    
    return res;
}

void escribir_csv(
    const char* filename,
    const char* metodo_nombre, const char* dens_nombre,
    int N_puntos, ResultadoCalculo res
) {
    FILE *fp = fopen(filename, "a");
    if (fp == NULL) {
        fprintf(stderr, "Error: No se pudo abrir el archivo CSV para escritura.\n");
        return;
    }

    fseek(fp, 0, SEEK_END);
    if (ftell(fp) == 0) {
        fprintf(fp, "Metodo,Densidad,Nx_Ny_Nz_o_N,M,x_bar,y_bar,z_bar,Tiempo\n");
    }

    fprintf(fp, "%s,%s,%d,%.10f,%.10f,%.10f,%.10f,%.6f\n",
            metodo_nombre, dens_nombre, N_puntos,
            res.masa, res.x_bar, res.y_bar, res.z_bar, res.tiempo);

    fclose(fp);
}

int main(int argc, char *argv[]) {
    struct {
        const char *nombre;
        FuncionDensidad func;
    } densidades[] = {
        {"Constante", densidad_constante},
        {"Lineal", densidad_lineal},
        {"Gaussiana", densidad_gaussiana}
    };
    int num_densidades = sizeof(densidades) / sizeof(densidades[0]);

    double xmin, xmax, ymin, ymax, zmin, zmax;
    int metodo_seleccionado = 0;
    int densidad_seleccionada = 0;
    int N_puntos = 0;

    printf("--- Calculadora de Masa y Centro de Masa ---\n");
    
    printf("\nIngrese límites para la región rectangular [Xmin, Xmax]: ");
    if (scanf("%lf %lf", &xmin, &xmax) != 2) return EXIT_FAILURE;
    printf("Ingrese límites para la región rectangular [Ymin, Ymax]: ");
    if (scanf("%lf %lf", &ymin, &ymax) != 2) return EXIT_FAILURE;
    printf("Ingrese límites para la región rectangular [Zmin, Zmax]: ");
    if (scanf("%lf %lf", &zmin, &zmax) != 2) return EXIT_FAILURE;

    printf("\nSeleccione el método de integración:\n");
    printf("  1. Suma de Riemann tridimensional\n");
    printf("  2. Método de Monte Carlo\n");
    printf("Opción (1 o 2): ");
    if (scanf("%d", &metodo_seleccionado) != 1 || (metodo_seleccionado != 1 && metodo_seleccionado != 2)) {
        fprintf(stderr, "Error: Opción de método no válida.\n");
        return EXIT_FAILURE;
    }

    if (metodo_seleccionado == 1) {
        printf("Ingrese el número de subdivisiones por eje (Nx=Ny=Nz): ");
    } else {
        printf("Ingrese el número total de muestras (N): ");
    }
    if (scanf("%d", &N_puntos) != 1 || N_puntos <= 0) {
        fprintf(stderr, "Error: Número de puntos/divisiones no válido.\n");
        return EXIT_FAILURE;
    }

    printf("\nSeleccione la función de densidad:\n");
    for (int i = 0; i < num_densidades; i++) {
        printf("  %d. %s\n", i + 1, densidades[i].nombre);
    }
    printf("Opción (1-%d): ", num_densidades);
    if (scanf("%d", &densidad_seleccionada) != 1 || densidad_seleccionada < 1 || densidad_seleccionada > num_densidades) {
        fprintf(stderr, "Error: Opción de densidad no válida.\n");
        return EXIT_FAILURE;
    }

    const char *metodo_nombre = (metodo_seleccionado == 1) ? "Riemann" : "Monte_Carlo";
    int dens_idx = densidad_seleccionada - 1;
    const char *dens_nombre = densidades[dens_idx].nombre;
    FuncionDensidad rho_func = densidades[dens_idx].func;

    printf("\n-- Iniciando cálculo --\n");
    printf("Método: %s, Densidad: %s, Puntos: %d\n", metodo_nombre, dens_nombre, N_puntos);

    ResultadoCalculo resultado = calcular_masa_y_centro_de_masa(
        rho_func, dens_nombre,
        xmin, xmax, ymin, ymax, zmin, zmax,
        N_puntos, metodo_seleccionado
    );

    printf("\nResultados:\n");
    printf("  Masa Total (M): %.10f\n", resultado.masa);
    printf("  Centro de Masa (x̄, ȳ, z̄): (%.10f, %.10f, %.10f)\n", resultado.x_bar, resultado.y_bar, resultado.z_bar);
    printf("  Tiempo de ejecución total: %.6f segundos\n", resultado.tiempo);

    escribir_csv("resultados_calculo.csv", metodo_nombre, dens_nombre, N_puntos, resultado);
    printf("\nResultados guardados en 'resultados_calculo.csv'.\n");

    return EXIT_SUCCESS;
}
