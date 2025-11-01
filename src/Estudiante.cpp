#include "../include/Estudiante.h"
#include <sstream>

Estudiante::Estudiante(std::string nombre, int programa, float promedio, int creditosAprobados)
    : nombre(std::move(nombre)),
      programa(programa),
      promedio(promedio),
      creditosAprobados(creditosAprobados) {}

void Estudiante::registrarNota(float nota, int creditos) {
    if (creditos <= 0) return;
    float totalAnterior = promedio * creditosAprobados;
    creditosAprobados += creditos;
    promedio = (totalAnterior + nota * creditos) / creditosAprobados;
}

std::string Estudiante::obtenerResumen() const {
    std::ostringstream os;
    os << "Nombre: " << nombre
       << " | Programa: " << programa
       << " | Promedio: " << promedio
       << " | Créditos aprobados: " << creditosAprobados;
    return os.str();
}

bool Estudiante::cumpleRequisitosGrado(int creditosRequeridos) const {
    return creditosAprobados >= creditosRequeridos;
}