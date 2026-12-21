#include "Usuarios.h"
#include <algorithm>
#include <cctype>

PerfilInstitucional::PerfilInstitucional(std::string entidad, TipoInstitucion tipo)
    : entidad_(std::move(entidad)), tipo_(tipo) {}

TipoInstitucion PerfilInstitucional::identificarTipo(const std::string& entidad) {
    std::string minusculas = entidad;
    std::transform(minusculas.begin(), minusculas.end(), minusculas.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return minusculas.find("univers") != std::string::npos ? TipoInstitucion::Universidad
                                                           : TipoInstitucion::Empresa;
}

static bool correoValido(const std::string& correo) {
    const auto arroba = correo.find('@');
    if (arroba == std::string::npos || arroba == 0) return false;
    if (correo.find('@', arroba + 1) != std::string::npos) return false;
    const auto punto = correo.find('.', arroba);
    return punto != std::string::npos && punto > arroba + 1 && punto + 1 < correo.size() &&
           correo.find(' ') == std::string::npos;
}

bool Usuario::registrarse(const std::string& nombre, const std::string& correo,
                          const PerfilInstitucional& perfil) {
    if (nombre.empty() || nombre.size() >= 100 || !correoValido(correo) || perfil.entidad().empty()) return false;
    nombre_ = nombre;
    correo_ = correo;
    perfil_ = perfil;
    return true;
}

bool InvestigadorUniversitario::registrarse(const std::string& nombre, const std::string& correo,
                                            const PerfilInstitucional& perfil, int idUniversitario,
                                            const std::string& departamento) {
    if (perfil.tipo() != TipoInstitucion::Universidad || idUniversitario <= 0 || departamento.empty() ||
        departamento.size() >= 100)
        return false;
    if (!Usuario::registrarse(nombre, correo, perfil)) return false;
    idUniversitario_ = idUniversitario;
    departamento_ = departamento;
    return true;
}

std::optional<ParteAveria> InvestigadorUniversitario::registrarAveria(const EquipoAnalitico& equipo,
                                                                      const std::string& descripcion, int fecha,
                                                                      int idParte) const {
    if (idParte <= 0) return std::nullopt;
    ParteAveria parte(idParte, this, &equipo);
    if (!parte.registrar(fecha, descripcion)) return std::nullopt;
    return parte;
}

bool UsuarioExterno::registrarse(const std::string& nombre, const std::string& correo,
                                 const PerfilInstitucional& perfil, int idEmpresa) {
    if (perfil.tipo() != TipoInstitucion::Empresa || idEmpresa <= 0) return false;
    if (!Usuario::registrarse(nombre, correo, perfil)) return false;
    idEmpresa_ = idEmpresa;
    return true;
}
