// Averias.h - Parte de averia (CU-07).
#pragma once
#include <string>

class InvestigadorUniversitario;
class EquipoAnalitico;

class ParteAveria {
public:
    ParteAveria(int id, const InvestigadorUniversitario* autor, const EquipoAnalitico* equipo);
    // Rellena fecha y descripcion. Falla si la fecha no es valida o la descripcion esta vacia.
    bool registrar(int fecha, const std::string& descripcion);

    int id() const { return id_; }
    int fecha() const { return fecha_; }
    const std::string& descripcion() const { return descripcion_; }
    const InvestigadorUniversitario* autor() const { return autor_; }
    const EquipoAnalitico* equipo() const { return equipo_; }

private:
    int id_;
    int fecha_ = 0;
    std::string descripcion_;
    const InvestigadorUniversitario* autor_;
    const EquipoAnalitico* equipo_;
};
