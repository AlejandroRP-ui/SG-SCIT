#include "Tecnicos.h"
#include "Recursos.h"

RegistroEstado::RegistroEstado(int id, const Tecnico* registrador, const EquipoAnalitico* equipo)
    : id_(id), registrador_(registrador), equipo_(equipo) {}

bool RegistroEstado::registrar(int fecha, EstadoEquipo estado) {
    if (!fechaValida(fecha) || !estadoEquipoValido(estado)) return false;
    fecha_ = fecha;
    estado_ = estado;
    return true;
}

std::optional<RegistroEstado> Tecnico::registrarEstado(EquipoAnalitico& equipo, EstadoEquipo estado, int fecha,
                                                       int idRegistro) const {
    if (idRegistro <= 0) return std::nullopt;
    RegistroEstado registro(idRegistro, this, &equipo);
    if (!registro.registrar(fecha, estado) || !equipo.actualizarEstado(estado)) return std::nullopt;
    equipo.agregarRegistro(registro);
    return registro;
}
