#include "Reservas.h"
#include "Recursos.h"
#include "Tecnicos.h"
#include "Usuarios.h"

bool Reserva::solapa(int fechaInicio, int fechaFin) const {
    return fechaInicio < fechaFin_ && fechaFin > fechaInicio_;
}

int Reserva::aplicarPrioridad() const { return solicitante_ ? solicitante_->prioridad() : 0; }

bool Reserva::solicitar(Usuario& usuario, Recurso& recurso, int fechaInicio, int fechaFin) {
    if (solicitante_ != nullptr || id_ <= 0) return false;
    if (!fechaValida(fechaInicio) || !fechaValida(fechaFin) || fechaInicio >= fechaFin) return false;
    if (!recurso.operativo()) return false;

    const int prioridad = usuario.prioridad();
    std::vector<Reserva*> conflictos;
    for (Reserva* r : recurso.reservas()) {
        if (r->estado_ == EstadoReserva::Confirmada && r->solapa(fechaInicio, fechaFin)) {
            if (r->aplicarPrioridad() >= prioridad) return false;
            conflictos.push_back(r);
        }
    }
    for (Reserva* r : conflictos) {
        r->estado_ = EstadoReserva::Cancelada;
        desplazadas_.push_back(r);
    }
    solicitante_ = &usuario;
    recurso_ = &recurso;
    fechaInicio_ = fechaInicio;
    fechaFin_ = fechaFin;
    estado_ = EstadoReserva::Confirmada;
    recurso.anadirReserva(this);
    return true;
}

bool Reserva::asignarTecnico(Tecnico& tecnico) {
    if (estado_ != EstadoReserva::Confirmada || recurso_ == nullptr || !recurso_->requiereSupervision()) return false;
    supervisor_ = &tecnico;
    return true;
}

bool Reserva::registrarHoras(double horas) {
    if (estado_ != EstadoReserva::Confirmada || horas < 0) return false;
    horasConsumidas_ = horas;
    estado_ = EstadoReserva::Finalizada;
    return true;
}
