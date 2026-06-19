/*
 * ======================================================================================
 * Proyecto: Simulador de Reloj Digital (C++)
 * Archivo:  Reloj.cpp]
 * Autor:    Ada Cortez <3
 * Fecha:    24 de mayo de 2026
 * Descripcion: Lógica de display y modificación de la hora.
 * ======================================================================================
 */

 #include "Reloj.h" // Importa el plano de la clase para conocer sus atributos y métodos declarados
#include <iostream> // Para acceder a cin y cout

using namespace std; //Permite usar elementos estándar (como string) sin escribir std:: antes

//=========================
// LOGICA DEL CONSTRUCTOR |
//=========================

Reloj::Reloj(int _horas, int _minutos, int _segundos) {
    horas = _horas;
    minutos = _minutos;
    segundos = _segundos;
}

//=========================
// LOGICA DE LOS GETTERS  |
//=========================

//ESTOS METODOS SOLO MIRAN LOS ATRIBUTOS

    string Reloj::getHora12() const { //Manejo de AM y PM////
        
        //Métodos para agregar 0 a la izquierda de minutos y horas menores a 10
        // Accedo directamente a los atributos de minutos y segundos porque pertenecen a la misma clase
        string textoMinutos = to_string(minutos);
        if (minutos < 10) {
            textoMinutos = "0" + textoMinutos; // Parche estético
        }

        string textoSegundos = to_string(segundos);
        if (segundos < 10) {
            textoSegundos = "0" + textoSegundos; // Parche estético
        }

        // Accedo directamente al atributo de horas porque pertenecen a la misma clase
        if (horas == 0) { //Caso especial: Media noche
            //Early return para salir de la función y evitar evaluación del resto de condiciones
            return "12:" + textoMinutos + ":" + textoSegundos + " AM."; 
        }

        if (horas == 12) { //Caso especial: Medio día
            return "12:" + textoMinutos + ":" + textoSegundos + " PM."; 
        }

        if (horas > 12) { //Caso general: A partir de la 1 PM (1-11)
            int horaTransformada = horas - 12;
            return to_string(horaTransformada) + ":" + textoMinutos + ":" + textoSegundos + " PM.";
        }

        // El piso común: Madrugada (1 a 11 AM). 
        // No necesita 'if' por descarte de los filtros anteriores
        return to_string(horas) + ":" + textoMinutos + ":" + textoSegundos + " AM.";
        
    }

    string Reloj::getHora24() const {
        //Métodos para agregar 0 a la izquierda de minutos y horas menores a 10
        // Accedo directamente a los atributos de minutos y segundos porque pertenecen a la misma clase
        string textoHoras = to_string(horas);
        if (horas < 10) {
            textoHoras = "0" + textoHoras; // Parche estético
        }

        string textoMinutos = to_string(minutos);
        if (minutos < 10) {
            textoMinutos = "0" + textoMinutos; // Parche estético
        }

        string textoSegundos = to_string(segundos);
        if (segundos < 10) {
            textoSegundos = "0" + textoSegundos; // Parche estético
        }

        return textoHoras + ":" + textoMinutos + ":" + textoSegundos;
        
    }

//=========================
// LOGICA DE LOS GETTERS  |
//=========================

//ESTOS METODOS MODIFICAN LOS ATRIBUTOS 
    
    void Reloj::addOneHour() {
        horas++;

        if (horas < 24) { //No ha terminado el día
            return; //Early return
        }                 // PISO COMÚN: Con certeza matemática, horas es 24
            horas = 0;    // REINICIO: Se acabó el día, volvemos a las 00 horas
        
    }

    void Reloj::addOneMinute() {
        minutos++;

        if (minutos < 60) {
            return;
        }                 // PISO COMÚN: Minutos vale 60 obligatoriamente
            minutos = 0;  // Reiniciamos el contador de minutos
            addOneHour(); // DELEGACIÓN: Llama al método para agregar una hora
           
    }

    void Reloj::addOneSecond() {
        segundos++;

        if (segundos < 60) {
            return;
        }                 // PISO COMÚN: Segundos vale 60 obligatoriamente
            segundos = 0;  // Reiniciamos el contador de segundos
            addOneMinute(); // DELEGACIÓN: Llama al método para agregar un minuto
           
    }

    
//=========================
// LOGICA DE LOS GETTERS  |
//=========================

//ESTE METODO IMPRIME LOS RESULTADOS (NO MODIFICA ATRIBUTOS)

  void Reloj::displayClocks() const {
    // Imprime una cabecera y ambos formatos alineados
    //ESTANDAR
     cout << "FORMATO ESTANDAR:" <<endl;
    cout << "=========================" << endl;
    cout << "  12-Horas: " << getHora12() << endl;
    cout << "=========================" << endl;

    // Un salto de línea extra para que el diseño respire
    cout << endl;
    
    //MILITAR
    cout << "FORMATO MILITAR:" <<endl;
    cout << "=========================" << endl;
    cout << "  24-Horas: " << getHora24() << endl;
    cout << "=========================" << endl;
}
