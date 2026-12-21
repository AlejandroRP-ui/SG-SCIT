#include "Sistema.h"

namespace {
template <typename Contenedor>
auto* buscarPorId(const Contenedor& c, int id) {
    using Ptr = decltype(c.front().get());
    for (const auto& e : c)
        if (e->id() == id) return e.get();
    return static_cast<Ptr>(nullptr);
}
}  // namespace

Usuario* SistemaCICT::registrarUsuario(const std::string& nombre, const std::string& correo,
                                       const std::string& entidad, int idInstitucional,
                                       const std::string& departamento) {
    if (entidad.empty()) return nullptr;
    for (const auto& u : usuarios_)
        if (u->correo() == correo) return nullptr;  // correo ya registrado

    const TipoInstitucion tipo = PerfilInstitucional::identificarTipo(entidad);
    const PerfilInstitucional perfil(entidad, tipo);
    std::unique_ptr<Usuario> nuevo;
    if (tipo == TipoInstitucion::Universidad) {
        auto inv = std::make_unique<InvestigadorUniversitario>(sigUsuario_);
        if (!inv->registrarse(nombre, correo, perfil, idInstitucional, departamento)) return nullptr;
        nuevo = std::move(inv);
    } else {
        auto ext = std::make_unique<UsuarioExterno>(sigUsuario_);
        if (!ext->registrarse(nombre, correo, perfil, idInstitucional)) return nullptr;
        nuevo = std::move(ext);
    }
    ++sigUsuario_;
    usuarios_.push_back(std::move(nuevo));
    return usuarios_.back().get();
}

EquipoAnalitico* SistemaCICT::registrarEquipo(const std::string& nombre, const std::string& ubicacion,
                                              const std::string& laboratorio, bool requiereSupervision,
                                              EstadoEquipo estado) {
    if (nombre.empty() || ubicacion.empty() || !estadoEquipoValido(estado)) return nullptr;
    auto equipo = std::make_unique<EquipoAnalitico>(sigRecurso_++, nombre, ubicacion, laboratorio,
                                                    requiereSupervision, estado);
    EquipoAnalitico* p = equipo.get();
    recursos_.push_back(std::move(equipo));
    return p;
}

Recurso* SistemaCICT::registrarLaboratorio(const std::string& nombre, const std::string& ubicacion) {
    if (nombre.empty() || ubicacion.empty()) return nullptr;
    recursos_.push_back(std::make_unique<Recurso>(sigRecurso_++, nombre, ubicacion, nombre, TipoRecurso::Laboratorio));
    return recursos_.back().get();
}

Tecnico* SistemaCICT::registrarTecnico(const std::string& nombre) {
    if (nombre.empty()) return nullptr;
    tecnicos_.push_back(std::make_unique<Tecnico>(sigTecnico_++, nombre));
    return tecnicos_.back().get();
}

GestorEconomico* SistemaCICT::registrarGestor(const std::string& nombre) {
    if (nombre.empty()) return nullptr;
    gestores_.push_back(std::make_unique<GestorEconomico>(sigGestor_++, nombre));
    return gestores_.back().get();
}

std::vector<const Recurso*> SistemaCICT::consultarCatalogo() const {
    std::vector<const Recurso*> catalogo;
    catalogo.reserve(recursos_.size());
    for (const auto& r : recursos_) catalogo.push_back(r.get());
    return catalogo;
}

std::optional<std::string> SistemaCICT::consultarUbicacion(int idRecurso) const {
    const Recurso* r = buscarRecurso(idRecurso);
    if (!r) return std::nullopt;
    return r->ubicacion();
}

bool SistemaCICT::consultarDisponibilidad(int idRecurso, int fechaInicio, int fechaFin) const {
    const Recurso* r = buscarRecurso(idRecurso);
    return r && r->consultarDisponibilidad(fechaInicio, fechaFin);
}

Reserva* SistemaCICT::solicitarReserva(int idUsuario, int idRecurso, int fechaInicio, int fechaFin) {
    Usuario* u = buscarUsuario(idUsuario);
    Recurso* r = buscarRecurso(idRecurso);
    if (!u || !r) return nullptr;
    auto reserva = std::make_unique<Reserva>(sigReserva_);
    if (!reserva->solicitar(*u, *r, fechaInicio, fechaFin)) return nullptr;
    ++sigReserva_;
    reservas_.push_back(std::move(reserva));
    return reservas_.back().get();
}

bool SistemaCICT::asignarTecnico(int idReserva, int idTecnico) {
    Reserva* r = buscarReserva(idReserva);
    Tecnico* t = buscarTecnico(idTecnico);
    return r && t && r->asignarTecnico(*t);
}

bool SistemaCICT::registrarHoras(int idReserva, double horas) {
    Reserva* r = buscarReserva(idReserva);
    return r && r->registrarHoras(horas);
}

bool SistemaCICT::registrarEstadoEquipo(int idTecnico, int idEquipo, EstadoEquipo estado, int fecha) {
    Tecnico* t = buscarTecnico(idTecnico);
    EquipoAnalitico* e = buscarEquipo(idEquipo);
    if (!t || !e) return false;
    if (!t->registrarEstado(*e, estado, fecha, sigRegistro_)) return false;
    ++sigRegistro_;
    return true;
}

const ParteAveria* SistemaCICT::registrarAveria(int idInvestigador, int idEquipo, const std::string& descripcion,
                                                int fecha) {
    auto* inv = dynamic_cast<InvestigadorUniversitario*>(buscarUsuario(idInvestigador));
    EquipoAnalitico* e = buscarEquipo(idEquipo);
    if (!inv || !e) return nullptr;
    auto parte = inv->registrarAveria(*e, descripcion, fecha, sigParte_);
    if (!parte) return nullptr;
    ++sigParte_;
    averias_.push_back(*parte);
    return &averias_.back();
}

const InformeMensual* SistemaCICT::generarInforme(int idGestor, int mes, int anio, const std::string& departamento) {
    GestorEconomico* g = buscarGestor(idGestor);
    if (!g) return nullptr;
    auto informe = g->generarInforme(sigInforme_, mes, anio, departamento, reservas());
    if (!informe) return nullptr;
    ++sigInforme_;
    informes_.push_back(*informe);
    return &informes_.back();
}

Usuario* SistemaCICT::buscarUsuario(int id) const { return buscarPorId(usuarios_, id); }
Recurso* SistemaCICT::buscarRecurso(int id) const { return buscarPorId(recursos_, id); }
EquipoAnalitico* SistemaCICT::buscarEquipo(int id) const { return dynamic_cast<EquipoAnalitico*>(buscarRecurso(id)); }
Tecnico* SistemaCICT::buscarTecnico(int id) const { return buscarPorId(tecnicos_, id); }
GestorEconomico* SistemaCICT::buscarGestor(int id) const { return buscarPorId(gestores_, id); }
Reserva* SistemaCICT::buscarReserva(int id) const { return buscarPorId(reservas_, id); }

std::vector<const Reserva*> SistemaCICT::reservas() const {
    std::vector<const Reserva*> lista;
    for (const auto& r : reservas_) lista.push_back(r.get());
    return lista;
}

std::vector<const Tecnico*> SistemaCICT::tecnicos() const {
    std::vector<const Tecnico*> lista;
    for (const auto& t : tecnicos_) lista.push_back(t.get());
    return lista;
}
