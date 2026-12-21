// Usuarios.h - Usuarios del sistema y perfil institucional (CU-01).
#pragma once
#include <optional>
#include <string>
#include "Averias.h"
#include "Tipos.h"

class PerfilInstitucional {
public:
    PerfilInstitucional() = default;
    PerfilInstitucional(std::string entidad, TipoInstitucion tipo);
    // Heuristica: si el nombre de la entidad contiene "univers" es Universidad; en otro caso, Empresa.
    static TipoInstitucion identificarTipo(const std::string& entidad);
    const std::string& entidad() const { return entidad_; }
    TipoInstitucion tipo() const { return tipo_; }

private:
    std::string entidad_;
    TipoInstitucion tipo_ = TipoInstitucion::Empresa;
};

class Usuario {
public:
    explicit Usuario(int id) : id_(id) {}
    virtual ~Usuario() = default;

    // Valida y guarda los datos comunes. Falla si el nombre/entidad estan vacios o el correo no es valido.
    bool registrarse(const std::string& nombre, const std::string& correo, const PerfilInstitucional& perfil);

    // Prioridad de reserva: a mayor valor, mayor prioridad (RF-07).
    virtual int prioridad() const = 0;
    // Departamento al que se imputan las horas consumidas (vacio si no aplica).
    virtual std::string departamento() const { return ""; }

    int id() const { return id_; }
    const std::string& nombre() const { return nombre_; }
    const std::string& correo() const { return correo_; }
    const PerfilInstitucional& perfil() const { return perfil_; }

private:
    int id_;
    std::string nombre_;
    std::string correo_;
    PerfilInstitucional perfil_;
};

class InvestigadorUniversitario : public Usuario {
public:
    explicit InvestigadorUniversitario(int id) : Usuario(id) {}
    // Oculta a Usuario::registrarse: exige perfil universitario, id universitario > 0 y departamento.
    bool registrarse(const std::string& nombre, const std::string& correo, const PerfilInstitucional& perfil,
                     int idUniversitario, const std::string& departamento);
    // Crea un parte de averia sobre un equipo (RF-10). Devuelve nullopt si los datos no son validos.
    std::optional<ParteAveria> registrarAveria(const EquipoAnalitico& equipo, const std::string& descripcion,
                                               int fecha, int idParte) const;

    int prioridad() const override { return 2; }
    std::string departamento() const override { return departamento_; }
    int idUniversitario() const { return idUniversitario_; }

private:
    int idUniversitario_ = 0;
    std::string departamento_;
};

class UsuarioExterno : public Usuario {
public:
    explicit UsuarioExterno(int id) : Usuario(id) {}
    // Oculta a Usuario::registrarse: exige perfil de empresa e id de empresa > 0.
    bool registrarse(const std::string& nombre, const std::string& correo, const PerfilInstitucional& perfil,
                     int idEmpresa);

    int prioridad() const override { return 1; }
    int idEmpresa() const { return idEmpresa_; }

private:
    int idEmpresa_ = 0;
};
