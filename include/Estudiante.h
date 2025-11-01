#ifndef ESTUDIANTE_H
#define ESTUDIANTE_H

#include <string>

/**
 * @class Estudiante
 * @brief Representa a un estudiante y su información académica básica.
 */
class Estudiante {
private:
    std::string nombre;     ///< Nombre del estudiante
    int programa;           ///< Código del programa académico
    float promedio;         ///< Promedio ponderado acumulado
    int creditosAprobados;  ///< Créditos aprobados acumulados

public:
    /**
     * @brief Constructor que inicializa todos los atributos.
     * @param nombre Nombre del estudiante
     * @param programa Código del programa académico
     * @param promedio Promedio ponderado inicial
     * @param creditosAprobados Créditos aprobados iniciales
     */
    Estudiante(std::string nombre, int programa, float promedio, int creditosAprobados);

    /**
     * @brief Registra una nueva nota y actualiza el promedio ponderado.
     * @param nota Nota obtenida en la asignatura
     * @param creditos Créditos de la asignatura
     */
    void registrarNota(float nota, int creditos);

    /**
     * @brief Incrementa el total de créditos aprobados.
     * @param creditos Créditos adicionales aprobados
     *
     * @note Implementado en el archivo .h (método “a mano”).
     */
    inline void agregarCreditos(int creditos) {
        creditosAprobados += creditos;
    }

    /**
     * @brief Devuelve un resumen textual del estudiante.
     * @return Cadena con nombre, programa, promedio y créditos aprobados
     */
    std::string obtenerResumen() const;

    /**
     * @brief Verifica si cumple los créditos requeridos para graduarse.
     * @param creditosRequeridos Créditos necesarios para grado
     * @return true si los cumple, false en caso contrario
     */
    bool cumpleRequisitosGrado(int creditosRequeridos) const;
};

#endif // ESTUDIANTE_H
