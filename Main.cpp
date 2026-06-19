/*
 * ======================================================================================
 * Proyecto: Simulador de Reloj Digital (C++)
 * Archivo:  Main.cpp]
 * Autor:    Ada Cortez <3
 * Fecha:    24 de mayo de 2026
 * Descripcion: Controlador principal para el simulador de reloj digital 
 * que utiliza la hora local del sistema.
 * ======================================================================================
 */

 #include <iostream>
#include <ctime>     // Para leer la hora real de la computadora
#include "Reloj.h"   // Importa el plano de la clase Reloj

using namespace std;

// Definimos el ENUM para los estados del menú.
enum OpcionesMenu {
    OPCION_INVALIDA = 0,
    AGREGAR_SEGUNDO = 1,
    AGREGAR_MINUTO  = 2,
    AGREGAR_HORA    = 3,
    SALIR           = 4
};


//===============
// CONTROLADOR  |
//===============

int main() {
    // 1. CAPTURAR LA HORA REAL DEL SISTEMA
    time_t tiempoActual = time(0);                 // Obtiene el tiempo actual en segundos
    tm* fechaHoraLocal = localtime(&tiempoActual); // Convierte a estructura de hora local

    // Inicializamos reloj directamente con la hora exacta de la computadora
    Reloj miReloj(fechaHoraLocal->tm_hour, fechaHoraLocal->tm_min, fechaHoraLocal->tm_sec); 
    
    int entradaUsuario = 0;

    // BUCLE PRINCIPAL
    do {
        // Limpiamos la pantalla para que el reloj se actualice de forma fija y estética
        #ifdef _WIN32
            system("cls"); //Comando clear screen nativo de Windows
        #else
            system("clear"); //Comando clear en otros OS
        #endif //Fin del bloque de compatibiliad: el resto del código es indiferente al OS

        // Mostramos las pantallas actuales del reloj
        miReloj.displayClocks();

        // Menú de opciones
        cout << "\n--- CONTROLADOR DEL RELOJ ---" << endl;
        cout << "1. Agregar 1 Segundo" << endl;
        cout << "2. Agregar 1 Minuto" << endl;
        cout << "3. Agregar 1 Hora" << endl;
        cout << "4. Salir" << endl;
        cout << "Seleccione una opcion: ";
        cin >> entradaUsuario;

        // Validación de entrada segura
        if (cin.fail()) {
            cin.clear();             // Resetea el estado de error de cin si meten letras
            cin.ignore(10000, '\n'); // Limpia la basura residual en la memoria del teclado
            entradaUsuario = OPCION_INVALIDA; // Forzamos a que valga 0
        }

        // Convertimos el entero ingresado al tipo de nuestro ENUM para el switch
        OpcionesMenu opcion = static_cast<OpcionesMenu>(entradaUsuario);

        // SWITCH DE OPCIONES DE CONTROLADOR (ESTRUCTURADO CON ENUM)
        switch (opcion) {
            case AGREGAR_SEGUNDO:
                miReloj.addOneSecond();
                break;
                
            case AGREGAR_MINUTO:
                miReloj.addOneMinute();
                break;
                
            case AGREGAR_HORA:
                miReloj.addOneHour();
                break;
                
            case SALIR:
                cout << "Saliendo del simulador de reloj... Bye!" << endl;
                break;
                
            case OPCION_INVALIDA:
            default:
                cout << "Opcion no valida. Intente de nuevo." << endl;
                cout << "Presione Enter para continuar...";
                cin.ignore(10000, '\n'); 
                cin.get(); // Se queda congelado esperando a que presiones Enter
                break;
        }

    } while (entradaUsuario != SALIR); // El ciclo sigue vivo hasta que el usuario decida salir

    return 0;
}