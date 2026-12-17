// Menús, mensajes y lectura de datos
// Si queréis cambiar el dibujo de CRIPTO, está en mostrar_cabecera

//=============================================================//
//                           IMPORTS                           //
//=============================================================//

#include "interfaz.h"

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include <string>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <unistd.h>
#endif

#include "validaciones.h"

static int usar_colores = 0;

#ifdef _WIN32
static HANDLE consola;
static DWORD modo_anterior;
static UINT pagina_anterior;
#endif

//=============================================================//
//                          FUNCIONES                          //
//=============================================================//

#ifdef _WIN32
static void restaurar_consola(void) {
    fflush(stdout);
    fflush(stderr);
    SetConsoleMode(consola, modo_anterior);
    if (pagina_anterior != 0) {
        SetConsoleOutputCP(pagina_anterior);
    }
}
#endif

void configurar_interfaz(void) {
#ifdef _WIN32
    consola = GetStdHandle(STD_OUTPUT_HANDLE);
    if (!GetConsoleMode(consola, &modo_anterior)) {
        return;
    }

    // UTF-8 para que salgan bien el dibujo y las tildes en Windows
    pagina_anterior = GetConsoleOutputCP();
    atexit(restaurar_consola);
    SetConsoleOutputCP(CP_UTF8);
    usar_colores = SetConsoleMode(consola, modo_anterior | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#else
    usar_colores = isatty(STDOUT_FILENO);
#endif
}

static const char *color(const char *codigo) {
    return usar_colores ? codigo : "";
}

//-------------------------------------------------------------//
// Cabecera de CRIPTO
//-------------------------------------------------------------//

void mostrar_cabecera(const char *modo) {
    printf("%s", color("\033[1;36m"));
    printf("  ▄████▄   ██▀███   ██▓ ██▓███  ▄▄▄█████▓ ▒█████  \n");
    printf(" ▒██▀ ▀█  ▓██ ▒ ██▒▓██▒▓██░  ██▒▓  ██▒ ▓▒▒██▒  ██▒\n");
    printf(" ▒▓█    ▄ ▓██ ░▄█ ▒▒██▒▓██░ ██▓▒▒ ▓██░ ▒░▒██░  ██▒\n");
    printf(" ▒▓▓▄ ▄██▒▒██▀▀█▄  ░██░▒██▄█▓▒ ▒░ ▓██▓ ░ ▒██   ██░\n");
    printf(" ▒ ▓███▀ ░░██▓ ▒██▒░██░▒██▒ ░  ░  ▒██▒ ░ ░ ████▓▒░\n");
    printf(" ░ ░▒ ▒  ░░ ▒▓ ░▒▓░░▓  ▒▓▒░ ░  ░  ▒ ░░   ░ ▒░▒░▒░\n");
    printf("   ░  ▒     ░▒ ░ ▒░ ▒ ░░▒ ░         ░      ░ ▒ ▒░\n");
    printf(" ░          ░░   ░  ▒ ░░░         ░      ░ ░ ░ ▒\n");
    printf(" ░ ░         ░      ░                        ░ ░\n");
    printf(" ░\n");
    printf("%s", color("\033[0m"));
    printf("\n---------------------------------------------------------------\n");
    printf("  ESQUEMA DE SHAMIR · %s\n", modo);
    printf("---------------------------------------------------------------\n\n");
}

/**
 * @brief Pide un entero dentro del intervalo
 * @param mensaje Texto de la pregunta
 * @param minimo Menor valor permitido
 * @param maximo Mayor valor permitido
 * @return Entero que se ha introducido
 */
long long pedir_entero(const char *mensaje, long long minimo,
                       long long maximo) {
    std::string entrada;
    char *fin;
    long long valor;

    for (;;) {
        std::cout << mensaje;

        // Leemos la línea entera por si escriben algo como 12abc
        if (!std::getline(std::cin, entrada)) {
            std::cout << "\nFin de la entrada\n";
            exit(EXIT_FAILURE);
        }

        const char *inicio = entrada.c_str();
        errno = 0;
        valor = strtoll(inicio, &fin, 10);
        const bool hay_numero = fin != inicio;

        while (isspace((unsigned char)*fin)) {
            fin++;
        }

        if (errno == 0 && hay_numero && fin == inicio + entrada.size() &&
            valor >= minimo && valor <= maximo) {
            return valor;
        }

        printf("  Escribe un entero entre %lld y %lld\n",
               minimo, maximo);
    }
}

long long pedir_primo(void) {
    const long long primo_maximo = 2147483647LL;
    long long primo;

    for (;;) {
        primo = pedir_entero("  Introduce un número primo (p): ", 3, primo_maximo);

        if (es_primo(primo)) {
            return primo;
        }

        printf("  %lld no es primo, prueba con otro\n", primo);
    }
}

//-------------------------------------------------------------//
// Menú principal
//-------------------------------------------------------------//
int prueba = 0;
int mostrar_menu_principal(void) {
    if(prueba == 0){
    mostrar_cabecera("MENÚ PRINCIPAL");
        prueba++;
    }

    printf("  [1] Generar y repartir un secreto\n");
    printf("  [2] Reconstruir un secreto\n");
    printf("  [3] Información sobre el algoritmo\n");
    printf("  [0] Salir\n");
    printf("\n---------------------------------------------------------------\n");

    return (int)pedir_entero("  Elige una opción: ", 0, 3);
}

void mostrar_informacion(void) {
    //mostrar_cabecera("INFORMACIÓN");
    puts("El secreto es f(0) y cada share es un punto del polinomio");
    puts("Con t shares podemos recuperar f(0) usando Lagrange");
    puts("Con menos de t, hay varios secretos posibles");
}

void mostrar_uso(const char *programa) {
    printf("Uso:\n");
    printf("  %s              Abre el menú\n", programa);
    printf("  %s dealer       Reparte el secreto\n", programa);
    printf("  %s reconstruct  Reconstruye el secreto\n", programa);
}

void mostrar_participaciones(const Participacion *participaciones,
                             size_t cantidad) {
    size_t i;

    printf("\n%sENTREGA 1 SHARE A CADA PERSONA:%s\n\n",
           color("\033[1;32m"), color("\033[0m"));
    printf("==========================================================\n");

for (i = 0; i < cantidad; i++) {
    printf("|  ID = %-10lld          | SHARE = %-10lld         |\n",
           participaciones[i].id,
           participaciones[i].valor);
}

printf("==========================================================\n");
}

void mostrar_faltan_participaciones(size_t cantidad, size_t umbral) {
    printf("\n%sNO HAY SUFICIENTES PARTICIPACIONES%s\n",
           color("\033[1;33m"), color("\033[0m"));
    printf("Hacen falta %zu shares como mínimo y hay %zu\n",
           umbral, cantidad);
}

void mostrar_secreto(long long secreto) {
    printf("\n%sSecreto reconstruido: %lld%s\n",
           color("\033[1;32m"), secreto, color("\033[0m"));
}
