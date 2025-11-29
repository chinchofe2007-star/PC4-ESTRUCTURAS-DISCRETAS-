#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>
#include <map>
#include <sstream> // Necesario para std::stringstream (C++98 compatible)

// Definición de variables globales
int contador_permutaciones_validas = 0;

// =================================================================
// MODULO 4.2: CALCULADORA DE PROBABILIDADES
// =================================================================

// 1. FUNCIÓN FACTORIAL
long long factorial(int n) {
    if (n < 0) return 0;
    if (n == 0 || n == 1) return 1;
    long long resultado = 1;
    for (int i = 2; i <= n; ++i) {
        resultado *= i;
    }
    return resultado;
}

// 2. FUNCIÓN COMBINACIÓN
long long combinacion(int n, int k) {
    if (k < 0 || k > n) return 0;
    if (k == 0 || k == n) return 1;
    if (k > n / 2) k = n - k; // Optimización
    
    // C(n, k) = n! / (k! * (n-k)!)
    long long num = factorial(n);
    long long den = factorial(k) * factorial(n - k);
    
    if (den == 0) return 0;
    return num / den; 
}

// 3. FUNCIÓN PARA MOSTRAR COMBINACIÓN PASO A PASO
void mostrarCombinacionPasoAPaso(int n, int k) {
    long long resultado = combinacion(n, k);
    
    // Uso de stringstream para construir la cadena de texto (C++98 compatible)
    std::stringstream ss_n, ss_k, ss_nk;
    ss_n << n;
    ss_k << k;
    ss_nk << (n - k);

    std::cout << "\n--- SOLUCION PASO A PASO (COMBINACION C(" << n << ", " << k << ")) ---" << std::endl;
    std::cout << "1. FORMULA: C(n, k) = n! / (k! * (n-k)!)" << std::endl;
    std::cout << "2. SUSTITUCION: C(" << n << ", " << k << ") = " << ss_n.str() << "! / (" << ss_k.str() << "! * " << ss_nk.str() << "!)" << std::endl;
    std::cout << "3. RESULTADO FINAL: " << resultado << std::endl;
    std::cout << "--------------------------------------------------------" << std::endl;
}

// 4. FUNCIÓN PERMUTACIÓN CON REPETICIÓN
void mostrarPermutacionRepeticion(const std::string& elementos) {
    int n = elementos.length();
    
    // 1. Contar la frecuencia de cada elemento
    std::map<char, int> frecuencias;
    for (size_t i = 0; i < elementos.length(); ++i) { 
        frecuencias[elementos[i]]++;
    }

    // 2. Calcular el denominador
    long long denominador = 1;
    // Usar iteradores (C++98)
    for (std::map<char, int>::iterator it = frecuencias.begin(); it != frecuencias.end(); ++it) {
        if (it->second > 1) { 
            denominador *= factorial(it->second);
        }
    }
    
    long long numerador = factorial(n);
    long long resultado = numerador / denominador;

    // 3. Mostrar la explicación
    std::cout << "\n--- SOLUCION PERMUTACION CON REPETICION ---" << std::endl;
    std::cout << "Elementos: " << elementos << " (n=" << n << ")" << std::endl;
    std::cout << "FORMULA: n! / (n1! * n2! * ...)" << std::endl;
    std::cout << "SUSTITUCION (n! / Denominador): " << numerador << " / " << denominador << std::endl;
    std::cout << "RESULTADO FINAL: " << resultado << std::endl;
    std::cout << "-------------------------------------------" << std::endl;
}


// =================================================================
// MODULO 4.1: SIMULADOR DE PERMUTACIONES CON RESTRICCIONES
// =================================================================

// 5. FUNCIONES DE VALIDACIÓN DE RESTRICCIONES (Fijas para la prueba)
bool validarRestriccionPosicion(char elemento_candidato, int posicion_actual) {
    // Restricción: 'B' no puede ir en la posición 2 (índice 1)
    return !(elemento_candidato == 'B' && posicion_actual == 1);
}

bool validarRestriccionOrden(const std::string& permutacion, char elemento_antes, char elemento_despues) {
    // Restricción: 'A' debe ir antes que 'C'
    size_t pos_antes = permutacion.find(elemento_antes);
    size_t pos_despues = permutacion.find(elemento_despues);

    if (pos_antes != std::string::npos && pos_despues != std::string::npos) {
        return pos_antes < pos_despues; 
    }
    return true;
}

// 6. FUNCIÓN PRINCIPAL DE BACKTRACKING
void generarPermutaciones(const std::string& elementos, std::string& actual, std::vector<bool>& usado, int n) {
    if (actual.length() == n) {
        // Validación de Orden Relativo al final
        if (validarRestriccionOrden(actual, 'A', 'C')) {
            std::cout << actual << std::endl;
            contador_permutaciones_validas++;
        }
        return; 
    }

    for (int i = 0; i < n; ++i) {
        if (!usado[i]) {
            char elemento_candidato = elementos[i];
            int posicion_actual = actual.length();
            
            // Poda (Validación de Posición antes de continuar)
            if (validarRestriccionPosicion(elemento_candidato, posicion_actual)) {
                
                usado[i] = true;
                actual += elemento_candidato;

                generarPermutaciones(elementos, actual, usado, n);

                // Backtrack
                actual.erase(actual.length() - 1); 
                usado[i] = false;
            }
        }
    }
}

// =================================================================
// INTERACCIÓN CON EL USUARIO (FUNCIONES CORREGIDAS)
// =================================================================

void ejecutarSimulador() {
    std::string elementos;
    std::cout << "\n--- SIMULADOR (MODULO 4.1) ---" << std::endl;
    std::cout << "Ingrese los elementos a permutar (ej. ABC): ";
    std::cin >> elementos; // <-- ENTRADA DEL USUARIO

    int n = elementos.length();
    std::string actual = "";
    std::vector<bool> usado(n, false);
    contador_permutaciones_validas = 0;

    std::cout << "Elementos: " << elementos << ". (Restricciones fijas de prueba: 'B' no en pos 2, 'A' antes que 'C')." << std::endl;
    std::cout << "Permutaciones Validas generadas:" << std::endl;
    
    generarPermutaciones(elementos, actual, usado, n);

    std::cout << "Total de Permutaciones Validas: " << contador_permutaciones_validas << std::endl;
}

void ejecutarCalculadora() {
    int sub_opcion;
    int n, k;
    std::string elementos_rep;

    std::cout << "\n--- CALCULADORA (MÓDULO 4.2) ---" << std::endl;
    std::cout << "1. Combinacion (C(n, k))" << std::endl;
    std::cout << "2. Permutacion con Repeticion" << std::endl;
    std::cout << "Ingrese opcion: ";
    std::cin >> sub_opcion; // <-- ENTRADA DEL USUARIO

    switch (sub_opcion) {
        case 1:
            // Cálculo de Combinación
            std::cout << "Ingrese n (Total de elementos): ";
            std::cin >> n; // <-- ENTRADA DEL USUARIO
            std::cout << "Ingrese k (Elementos a seleccionar): ";
            std::cin >> k; // <-- ENTRADA DEL USUARIO
            if (n >= k && n >= 0 && k >= 0) {
                mostrarCombinacionPasoAPaso(n, k);
            } else {
                std::cout << "Error: Se requiere n >= k >= 0." << std::endl;
            }
            break;
        case 2:
            // Cálculo de Permutación con Repetición
            std::cout << "Ingrese la palabra/elementos con repetición (ej. CASA): ";
            std::cin >> elementos_rep; // <-- ENTRADA DEL USUARIO
            mostrarPermutacionRepeticion(elementos_rep);
            break;
        default:
            std::cout << "Opcion no valida." << std::endl;
            break;
    }
}


int main() {
    int opcion;

    do {
        std::cout << "\n==============================================" << std::endl;
        std::cout << "PROYECTO COMBINATORIA Y ESTRUCTURAS DISCRETAS" << std::endl;
        std::cout << "==============================================" << std::endl;
        std::cout << "1. Ejecutar Simulador (Modulo 4.1)" << std::endl;
        std::cout << "2. Ejecutar Calculadora (Modulo 4.2)" << std::endl;
        std::cout << "3. Salir" << std::endl;
        std::cout << "Ingrese opcion: ";
        
        if (!(std::cin >> opcion)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            opcion = 0;
        }

        switch (opcion) {
            case 1:
                ejecutarSimulador();
                break;
            case 2:
                ejecutarCalculadora();
                break;
            case 3:
                std::cout << "Saliendo del programa..." << std::endl;
                break;
            default:
                std::cout << "Opcion no valida. Intente de nuevo." << std::endl;
                break;
        }
    } while (opcion != 3);

    return 0;
}
