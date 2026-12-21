// Informes.h - Informe mensual de horas por departamento (CU-08).
#pragma once
#include <optional>
#include <string>
#include <vector>

class Reserva;
class GestorEconomico;

class InformeMensual {
public:
    InformeMensual(int id, int mes, int anio, std::string departamento, const GestorEconomico* generador);
    // Suma las horas de las reservas finalizadas cuyo mes de inicio coincide y cuyo solicitante es del departamento.
    double calcularHoras(const std::vector<const Reserva*>& reservas);

    int id() const { return id_; }
    int mes() const { return mes_; }
    int anio() const { return anio_; }
    const std::string& departamento() const { return departamento_; }
    double horasTotales() const { return horasTotales_; }
    const GestorEconomico* generador() const { return generador_; }

private:
    int id_;
    int mes_;
    int anio_;
    std::string departamento_;
    double horasTotales_ = 0;
    const GestorEconomico* generador_;
};

class GestorEconomico {
public:
    GestorEconomico(int id, std::string nombre) : id_(id), nombre_(std::move(nombre)) {}
    std::optional<InformeMensual> generarInforme(int idInforme, int mes, int anio, const std::string& departamento,
                                                 const std::vector<const Reserva*>& reservas) const;
    int id() const { return id_; }
    const std::string& nombre() const { return nombre_; }

private:
    int id_;
    std::string nombre_;
};
