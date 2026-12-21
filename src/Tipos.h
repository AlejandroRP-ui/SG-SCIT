// Tipos.h - Tipos enumerados y utilidades comunes de SG-CICT.
#pragma once
#include <string>

enum class TipoInstitucion { Universidad = 1, Empresa = 2 };
enum class TipoRecurso { Equipo = 1, Laboratorio = 2 };
enum class EstadoEquipo { Disponible = 1, En_uso = 2, Averiado = 3, En_mantenimiento = 4 };
enum class EstadoReserva { Pendiente = 1, Confirmada = 2, Cancelada = 3, Finalizada = 4 };

// Las fechas se expresan como enteros AAAAMMDD (por ejemplo, 20270115).
bool fechaValida(int fecha);

std::string aTexto(TipoInstitucion tipo);
std::string aTexto(TipoRecurso tipo);
std::string aTexto(EstadoEquipo estado);
std::string aTexto(EstadoReserva estado);
