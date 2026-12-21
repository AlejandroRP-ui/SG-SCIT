// Sistema.h - Controlador SG-CICT: orquesta las clases del dominio (participante "SG-CICT" de las secuencias).
#pragma once
#include <deque>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include "Averias.h"
#include "Informes.h"
#include "Recursos.h"
#include "Reservas.h"
#include "Tecnicos.h"
#include "Usuarios.h"

class SistemaCICT {
public:
    // --- Altas ---------------------------------------------------------------------------------------------
    // CU-01: identifica el perfil por la entidad y crea un investigador universitario o un usuario externo.
    // idInstitucional = idUniversitario o idEmpresa. departamento solo es obligatorio para universitarios.
    Usuario* registrarUsuario(const std::string& nombre, const std::string& correo, const std::string& entidad,
                              int idInstitucional, const std::string& departamento = "");
    EquipoAnalitico* registrarEquipo(const std::string& nombre, const std::string& ubicacion,
                                     const std::string& laboratorio, bool requiereSupervision,
                                     EstadoEquipo estado = EstadoEquipo::Disponible);
    Recurso* registrarLaboratorio(const std::string& nombre, const std::string& ubicacion);
    Tecnico* registrarTecnico(const std::string& nombre);
    GestorEconomico* registrarGestor(const std::string& nombre);

    // --- Consultas (CU-02, CU-03) ----------------------------------------------------------------------------
    std::vector<const Recurso*> consultarCatalogo() const;
    std::optional<std::string> consultarUbicacion(int idRecurso) const;
    bool consultarDisponibilidad(int idRecurso, int fechaInicio, int fechaFin) const;

    // --- Operaciones ---------------------------------------------------------------------------------------
    Reserva* solicitarReserva(int idUsuario, int idRecurso, int fechaInicio, int fechaFin);  // CU-04
    bool asignarTecnico(int idReserva, int idTecnico);                                        // CU-05
    bool registrarHoras(int idReserva, double horas);
    bool registrarEstadoEquipo(int idTecnico, int idEquipo, EstadoEquipo estado, int fecha);  // CU-06
    const ParteAveria* registrarAveria(int idInvestigador, int idEquipo, const std::string& descripcion,
                                       int fecha);                                            // CU-07
    const InformeMensual* generarInforme(int idGestor, int mes, int anio, const std::string& departamento);  // CU-08

    // --- Busquedas (nullptr si no existen) ------------------------------------------------------------------
    Usuario* buscarUsuario(int id) const;
    Recurso* buscarRecurso(int id) const;
    EquipoAnalitico* buscarEquipo(int id) const;
    Tecnico* buscarTecnico(int id) const;
    GestorEconomico* buscarGestor(int id) const;
    Reserva* buscarReserva(int id) const;

    // --- Listados ------------------------------------------------------------------------------------------
    std::vector<const Reserva*> reservas() const;
    std::vector<const Tecnico*> tecnicos() const;
    const std::deque<ParteAveria>& averias() const { return averias_; }
    const std::deque<InformeMensual>& informes() const { return informes_; }

private:
    std::vector<std::unique_ptr<Usuario>> usuarios_;
    std::vector<std::unique_ptr<Recurso>> recursos_;
    std::vector<std::unique_ptr<Tecnico>> tecnicos_;
    std::vector<std::unique_ptr<GestorEconomico>> gestores_;
    std::vector<std::unique_ptr<Reserva>> reservas_;
    std::deque<ParteAveria> averias_;
    std::deque<InformeMensual> informes_;
    int sigUsuario_ = 1, sigRecurso_ = 1, sigTecnico_ = 1, sigGestor_ = 1, sigReserva_ = 1;
    int sigRegistro_ = 1, sigParte_ = 1, sigInforme_ = 1;
};
