// Tecnicos.h - Tecnico y registro historico de estados (CU-06).
#pragma once
#include <optional>
#include <string>
#include "Tipos.h"

class EquipoAnalitico;
class Tecnico;

class RegistroEstado {
public:
    RegistroEstado(int id, const Tecnico* registrador, const EquipoAnalitico* equipo);
    bool registrar(int fecha, EstadoEquipo estado);

    int id() const { return id_; }
    int fecha() const { return fecha_; }
    EstadoEquipo estado() const { return estado_; }
    const Tecnico* registrador() const { return registrador_; }
    const EquipoAnalitico* equipo() const { return equipo_; }

private:
    int id_;
    int fecha_ = 0;
    EstadoEquipo estado_ = EstadoEquipo::Disponible;
    const Tecnico* registrador_;
    const EquipoAnalitico* equipo_;
};

class Tecnico {
public:
    Tecnico(int id, std::string nombre) : id_(id), nombre_(std::move(nombre)) {}
    // Actualiza el estado del equipo y anota el registro en su historial (RF-09).
    std::optional<RegistroEstado> registrarEstado(EquipoAnalitico& equipo, EstadoEquipo estado, int fecha,
                                                  int idRegistro) const;
    int id() const { return id_; }
    const std::string& nombre() const { return nombre_; }

private:
    int id_;
    std::string nombre_;
};
