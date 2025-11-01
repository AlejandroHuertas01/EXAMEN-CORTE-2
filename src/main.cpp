#include "../include/Estudiante.h"
#include <iostream>
#include <vector>
#include <numeric>
#include <fstream>

double promedioGeneralPonderado(const std::vector<Estudiante>& v);
void   imprimir(const std::vector<Estudiante>& v);
bool   reporte(const std::vector<Estudiante>& v, const std::string& ruta);

int main() {
    std::vector<Estudiante> estudiantes;
    estudiantes.emplace_back("Camila Gómez", 1, 4.0f, 70);
    estudiantes.emplace_back("Jorge Pérez",  2, 3.6f, 80);
    estudiantes.emplace_back("Sofía Núñez",  1, 4.5f, 95);

    estudiantes[0].registrarNota(4.7f, 3);
    estudiantes[0].registrarNota(4.1f, 4);
    estudiantes[0].agregarCreditos(2);

    estudiantes[1].registrarNota(3.2f, 4);
    estudiantes[1].agregarCreditos(1);

    estudiantes[2].registrarNota(4.0f, 4);
    estudiantes[2].registrarNota(3.8f, 2);

    imprimir(estudiantes);

    int req = 90;
    float proporcionQueCumplen = std::accumulate(
        estudiantes.begin(), estudiantes.end(), 0.0f,
        [req](float acc, const Estudiante& e) {
            return acc + (e.cumpleRequisitosGrado(req) ? 1.0f : 0.0f);
        }
    ) / static_cast<float>(estudiantes.size());

    std::cout << "\nProporción que cumple créditos de grado (" << req
              << "): " << proporcionQueCumplen << '\n';

    std::cout << "Promedio general ponderado (por créditos): "
              << promedioGeneralPonderado(estudiantes) << '\n';

    if (reporte(estudiantes, "reporte_estudiantes.txt")) {
        std::cout << "Reporte generado: reporte_estudiantes.txt\n";
    } else {
        std::cout << "Error al generar el reporte.\n";
    }

    return 0;
}

double promedioGeneralPonderado(const std::vector<Estudiante>& v) {
    double num = 0.0, den = 0.0;
    for (const auto& e : v) {
        // Hack pequeño: parseamos los datos desde el resumen (para no tocar la clase)
        // Formato: "Nombre: X | Programa: Y | Promedio: P | Créditos aprobados: C"
        const std::string s = e.obtenerResumen();
        auto posP = s.find("Promedio:");
        auto posC = s.find("Créditos aprobados:");
        if (posP != std::string::npos && posC != std::string::npos) {
            double prom = std::stod(s.substr(posP + 9, s.find('|', posP) - (posP + 9)));
            int credit = std::stoi(s.substr(posC + 19));
            num += prom * credit;
            den += credit;
        }
    }
    return den > 0.0 ? num / den : 0.0;
}

void imprimir(const std::vector<Estudiante>& v) {
    std::cout << "=== Resumen de estudiantes ===\n";
    for (const auto& e : v) std::cout << e.obtenerResumen() << '\n';
}

bool reporte(const std::vector<Estudiante>& v, const std::string& ruta) {
    std::ofstream out(ruta);
    if (!out) return false;
    out << "Reporte Académico\n";
    for (const auto& e : v) out << e.obtenerResumen() << '\n';
    return true;
}