/*
 * ======================================================================================
 * Proyecto: Simulador de Reloj Digital (C++)
 * Archivo:  Reloj.h]
 * Autor:    Ada Cortez <3
 * Fecha:    24 de mayo de 2026
 * Descripcion: Esqueleto de la clase y sus funciones
 * ======================================================================================
 */

 // Guardas de inclusion para evitar duplicados en el compilador
#ifndef RELOJ_H //Verifica si la etiqueta RELOJ_H no existe en memoria
#define RELOJ_H //Crea la etiqueta RELOJ_H en este momento

// Las librerías que necesita el archivo
#include <string>

using namespace std; //Permite usar elementos estándar (como string) sin escribir std:: antes

// Definición de clase (esqueleto de atributos y métodos)
class Reloj {
    private: 
    int horas;
    int minutos;
    int segundos;

    public:
    //Constructor de la clase
    Reloj(int _horas, int _minutos, int _segundos); //Parámetros que recibirá

    // Getters de texto: solo leen los datos
    string getHora12() const; //Modificador de tipo const porque la función no modifica el objeto
    string getHora24() const; //Modificador de tipo const porque la función no modifica el objeto

    // Métodos para alterar el tiempo (Setters lógicos)
    void addOneHour();
    void addOneMinute();
    void addOneSecond();

    // Método que de verdad imprime en pantalla
    void displayClocks() const;
};

#endif //Cierre de protección de inclusión