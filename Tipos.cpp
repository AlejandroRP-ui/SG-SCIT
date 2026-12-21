#include "Tipos.h"

bool fechaValida(int fecha) {
    const int anio = fecha / 10000;
    const int mes = (fecha / 100) % 100;
    const int dia = fecha % 100;
    if (anio < 2000 || anio > 9999 || mes < 1 || mes > 12 || dia < 1) return false;
    int dias[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (mes == 2 && (anio % 400 == 0 || (anio % 4 == 0 && anio % 100 != 0))) dias[2] = 29;
    return dia <= dias[mes];
}

std::string aTexto(TipoInstitucion tipo) {
    return tipo == TipoInstitucion::Universidad ? "Universidad" : "Empresa";
}
std::string aTexto(TipoRecurso tipo) {
    return tipo == TipoRecurso::Equipo ? "Equipo" : "Laboratorio";
}
std::string aTexto(EstadoEquipo estado) {
    switch (estado) {
        case EstadoEquipo::Disponible: return "Disponible";
        case EstadoEquipo::En_uso: return "En uso";
        case EstadoEquipo::Averiado: return "Averiado";
        case EstadoEquipo::En_mantenimiento: return "En mantenimiento";
    }
    return "Desconocido";
}
std::string aTexto(EstadoReserva estado) {
    switch (estado) {
        case EstadoReserva::Pendiente: return "Pendiente";
        case EstadoReserva::Confirmada: return "Confirmada";
        case EstadoReserva::Cancelada: return "Cancelada";
        case EstadoReserva::Finalizada: return "Finalizada";
    }
    return "Desconocido";
}
