// Cuentas módulo p e interpolación de Lagrange

#ifndef MODULAR_H
#define MODULAR_H

#include <stddef.h>

#include "shamir.h"

long long modulo(long long numero, long long primo);
long long potencia_modular(long long base, long long exponente,
                           long long primo);
long long inverso_modular(long long numero, long long primo);

/**
 * @brief Calcula f(0) con Lagrange
 * @param primo Primo p
 * @param participaciones Puntos del polinomio
 * @param cantidad Cuántos puntos usamos
 * @param resultado Aquí se guarda f(0)
 * @return 1 si funciona, 0 si un denominador no tiene inverso
 */
int interpolar_en_cero(long long primo,
                       const Participacion *participaciones,
                       size_t cantidad, long long *resultado);

#endif
