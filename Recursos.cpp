#include "Recursos.h"
#include "Reservas.h"

bool estadoEquipoValido(EstadoEquipo estado) {
    const int v = static_cast<int>(estado);
    return v >= static_cast<int>(EstadoEquipo::Disponible) && v <= static_cast<int>(EstadoEquipo::En_mantenimiento);
}

Recurso::Recurso(int id, std::string nombre, std::string ubicacion, std::string laboratorio, TipoRecurso tipo)
    : id_(id), nombre_(std::move(nombre)), ubicacion_(std::move(ubicacion)),
      laboratorio_(std::move(laboratorio)), tipo_(tipo) {}

bool Recurso::consultarDisponibilidad(int fechaInicio, int fechaFin) const {
    if (!fechaValida(fechaInicio) || !fechaValida(fechaFin) || fechaInicio >= fechaFin) return false;
    if (!operativo()) return false;
    for (const Reserva* r : reservas_)
        if (r->estado() == EstadoReserva::Confirmada && r->solapa(fechaInicio, fechaFin)) return false;
    return true;
}

EquipoAnalitico::EquipoAnalitico(int id, std::string nombre, std::string ubicacion, std::string laboratorio,
                                 bool requiereSupervision, EstadoEquipo estado)
    : Recurso(id, std::move(nombre), std::move(ubicacion), std::move(laboratorio), TipoRecurso::Equipo),
      requiereSupervision_(requiereSupervision), estado_(estado) {}

bool EquipoAnalitico::actualizarEstado(EstadoEquipo estado) {
    if (!estadoEquipoValido(estado)) return false;
    estado_ = estado;
    return true;
}

bool EquipoAnalitico::operativo() const {
    return estado_ != EstadoEquipo::Averiado && estado_ != EstadoEquipo::En_mantenimiento;
}
