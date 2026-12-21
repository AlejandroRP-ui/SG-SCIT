#include "Averias.h"
#include "Tipos.h"

ParteAveria::ParteAveria(int id, const InvestigadorUniversitario* autor, const EquipoAnalitico* equipo)
    : id_(id), autor_(autor), equipo_(equipo) {}

bool ParteAveria::registrar(int fecha, const std::string& descripcion) {
    if (!fechaValida(fecha) || descripcion.empty() || descripcion.size() >= 200) return false;
    fecha_ = fecha;
    descripcion_ = descripcion;
    return true;
}
