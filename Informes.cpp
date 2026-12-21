#include "Informes.h"
#include "Reservas.h"
#include "Usuarios.h"

InformeMensual::InformeMensual(int id, int mes, int anio, std::string departamento, const GestorEconomico* generador)
    : id_(id), mes_(mes), anio_(anio), departamento_(std::move(departamento)), generador_(generador) {}

double InformeMensual::calcularHoras(const std::vector<const Reserva*>& reservas) {
    double total = 0;
    for (const Reserva* r : reservas) {
        if (r->estado() != EstadoReserva::Finalizada || r->solicitante() == nullptr) continue;
        if (r->fechaInicio() / 10000 != anio_ || (r->fechaInicio() / 100) % 100 != mes_) continue;
        if (r->solicitante()->departamento() == departamento_) total += r->horasConsumidas();
    }
    horasTotales_ = total;
    return total;
}

std::optional<InformeMensual> GestorEconomico::generarInforme(int idInforme, int mes, int anio,
                                                              const std::string& departamento,
                                                              const std::vector<const Reserva*>& reservas) const {
    if (idInforme <= 0 || mes < 1 || mes > 12 || anio < 2000 || departamento.empty() || departamento.size() >= 100)
        return std::nullopt;
    InformeMensual informe(idInforme, mes, anio, departamento, this);
    informe.calcularHoras(reservas);
    return informe;
}
