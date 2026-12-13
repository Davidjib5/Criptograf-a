// Funciones para leer datos y mostrar el menú y los resultados

#ifndef INTERFAZ_H
#define INTERFAZ_H

#include <stddef.h>

#include "shamir.h"

void configurar_interfaz(void);
void mostrar_cabecera(const char *modo);
int mostrar_menu_principal(void);
void mostrar_informacion(void);
void mostrar_uso(const char *programa);
long long pedir_entero(const char *mensaje, long long minimo,
                       long long maximo);
long long pedir_primo(void);
void mostrar_participaciones(const Participacion *participaciones,
                             size_t cantidad);
void mostrar_faltan_participaciones(size_t cantidad, size_t umbral);
void mostrar_secreto(long long secreto);

#endif
