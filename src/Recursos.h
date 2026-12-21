// Recursos.h - Catalogo de recursos reservables (CU-02, CU-03).
#pragma once
#include <string>
#include <vector>
#include "Tecnicos.h"
#include "Tipos.h"

class Reserva;

bool estadoEquipoValido(EstadoEquipo estado);

class Recurso {
public:
    Recurso(int id, std::string nombre, std::string ubicacion, std::string laboratorio, TipoRecurso tipo);
    virtual ~Recurso() = default;

    // true si el recurso esta operativo y no tiene reservas confirmadas solapadas en [inicio, fin).
    bool consultarDisponibilidad(int fechaInicio, int fechaFin) const;
    virtual bool operativo() const { return true; }
    virtual bool requiereSupervision() const { return false; }

    void anadirReserva(Reserva* reserva) { reservas_.push_back(reserva); }
    const std::vector<Reserva*>& reservas() const { return reservas_; }

    int id() const { return id_; }
    const std::string& nombre() const { return nombre_; }
    const std::string& ubicacion() const { return ubicacion_; }
    const std::string& laboratorio() const { return laboratorio_; }
    TipoRecurso tipo() const { return tipo_; }

private:
    int id_;
    std::string nombre_;
    std::string ubicacion_;
    std::string laboratorio_;
    TipoRecurso tipo_;
    std::vector<Reserva*> reservas_;
};

class EquipoAnalitico : public Recurso {
public:
    EquipoAnalitico(int id, std::string nombre, std::string ubicacion, std::string laboratorio,
                    bool requiereSupervision, EstadoEquipo estado = EstadoEquipo::Disponible);

    EstadoEquipo consultarEstado() const { return estado_; }
    bool actualizarEstado(EstadoEquipo estado);
    void agregarRegistro(const RegistroEstado& registro) { historial_.push_back(registro); }
    const std::vector<RegistroEstado>& historial() const { return historial_; }

    // Un equipo averiado o en mantenimiento no se puede reservar.
    bool operativo() const override;
    bool requiereSupervision() const override { return requiereSupervision_; }

private:
    bool requiereSupervision_;
    EstadoEquipo estado_;
    std::vector<RegistroEstado> historial_;
};
