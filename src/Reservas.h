// Reservas.h - Reserva de recursos con prioridad universitaria (CU-04, CU-05).
#pragma once
#include <vector>
#include "Tipos.h"

class Usuario;
class Recurso;
class Tecnico;

class Reserva {
public:
    explicit Reserva(int id) : id_(id) {}

    // Intenta confirmar la reserva sobre [fechaInicio, fechaFin).
    // Si hay reservas confirmadas solapadas de menor prioridad, las cancela (RF-07); si alguna es de igual o
    // mayor prioridad, la solicitud se rechaza. Solo se puede solicitar una vez por objeto.
    bool solicitar(Usuario& usuario, Recurso& recurso, int fechaInicio, int fechaFin);
    int aplicarPrioridad() const;                  // prioridad del solicitante
    bool asignarTecnico(Tecnico& tecnico);         // solo si la reserva esta confirmada y el equipo requiere supervision
    bool registrarHoras(double horas);             // cierra la reserva (Finalizada)
    bool solapa(int fechaInicio, int fechaFin) const;

    int id() const { return id_; }
    int fechaInicio() const { return fechaInicio_; }
    int fechaFin() const { return fechaFin_; }
    EstadoReserva estado() const { return estado_; }
    double horasConsumidas() const { return horasConsumidas_; }
    const Usuario* solicitante() const { return solicitante_; }
    const Recurso* recurso() const { return recurso_; }
    const Tecnico* supervisor() const { return supervisor_; }
    const std::vector<Reserva*>& desplazadas() const { return desplazadas_; }

private:
    int id_;
    int fechaInicio_ = 0;
    int fechaFin_ = 0;
    EstadoReserva estado_ = EstadoReserva::Pendiente;
    double horasConsumidas_ = 0;
    const Usuario* solicitante_ = nullptr;
    Recurso* recurso_ = nullptr;
    const Tecnico* supervisor_ = nullptr;
    std::vector<Reserva*> desplazadas_;
};
