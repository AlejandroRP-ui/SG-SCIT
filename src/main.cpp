// main.cpp - Interfaz de consola de SG-CICT (un menu por perfil de usuario).
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <string>
#include "Sistema.h"

namespace {

struct FinEntrada {};  // se lanza cuando se cierra la entrada estandar

std::string leerLinea(const std::string& mensaje) {
    std::cout << mensaje << std::flush;
    std::string s;
    if (!std::getline(std::cin, s)) throw FinEntrada{};
    return s;
}

int leerEntero(const std::string& mensaje) {
    while (true) {
        const std::string s = leerLinea(mensaje);
        try {
            std::size_t pos = 0;
            const int v = std::stoi(s, &pos);
            if (pos == s.size()) return v;
        } catch (...) {}
        std::cout << "  Entrada no valida: introduzca un numero entero.\n";
    }
}

double leerDecimal(const std::string& mensaje) {
    while (true) {
        std::string s = leerLinea(mensaje);
        for (char& c : s) if (c == ',') c = '.';
        try {
            std::size_t pos = 0;
            const double v = std::stod(s, &pos);
            if (pos == s.size()) return v;
        } catch (...) {}
        std::cout << "  Entrada no valida: introduzca un numero (por ejemplo 3.5).\n";
    }
}

bool leerSiNo(const std::string& mensaje) {
    while (true) {
        const std::string s = leerLinea(mensaje + " (s/n): ");
        if (s == "s" || s == "S") return true;
        if (s == "n" || s == "N") return false;
    }
}

void titulo(const std::string& texto) { std::cout << "\n=== " << texto << " ===\n"; }

void mostrarCatalogo(const SistemaCICT& sis) {
    titulo("Catalogo de equipos y laboratorios");
    const auto catalogo = sis.consultarCatalogo();
    if (catalogo.empty()) { std::cout << "  (el catalogo esta vacio)\n"; return; }
    std::cout << std::left << std::setw(5) << "ID" << std::setw(34) << "Nombre" << std::setw(13) << "Tipo"
              << std::setw(18) << "Estado" << "Supervision\n";
    for (const Recurso* r : catalogo) {
        const auto* e = dynamic_cast<const EquipoAnalitico*>(r);
        std::cout << std::left << std::setw(5) << r->id() << std::setw(34) << r->nombre() << std::setw(13)
                  << aTexto(r->tipo()) << std::setw(18) << (e ? aTexto(e->consultarEstado()) : "-")
                  << (r->requiereSupervision() ? "Si" : "No") << "\n";
    }
}

void mostrarReserva(const Reserva& r) {
    std::cout << "  Reserva " << r.id() << " | recurso " << r.recurso()->nombre() << " | " << r.fechaInicio()
              << " a " << r.fechaFin() << " | " << aTexto(r.estado());
    if (r.supervisor()) std::cout << " | tecnico: " << r.supervisor()->nombre();
    if (r.estado() == EstadoReserva::Finalizada) std::cout << " | horas: " << r.horasConsumidas();
    std::cout << "\n";
}

void consultarUbicacion(const SistemaCICT& sis) {
    const auto u = sis.consultarUbicacion(leerEntero("Id del recurso: "));
    std::cout << (u ? "  Ubicacion: " + *u : std::string("  Recurso inexistente.")) << "\n";
}

void consultarDisponibilidad(const SistemaCICT& sis) {
    const int id = leerEntero("Id del recurso: ");
    const int ini = leerEntero("Fecha de inicio (AAAAMMDD): ");
    const int fin = leerEntero("Fecha de fin (AAAAMMDD): ");
    if (!sis.buscarRecurso(id)) { std::cout << "  Recurso inexistente.\n"; return; }
    std::cout << (sis.consultarDisponibilidad(id, ini, fin)
                      ? "  El recurso esta DISPONIBLE en ese intervalo.\n"
                      : "  El recurso NO esta disponible (o las fechas no son validas).\n");
}

void solicitarReserva(SistemaCICT& sis, int idUsuario) {
    const int idRecurso = leerEntero("Id del recurso: ");
    const int ini = leerEntero("Fecha de inicio (AAAAMMDD): ");
    const int fin = leerEntero("Fecha de fin (AAAAMMDD): ");
    const Reserva* r = sis.solicitarReserva(idUsuario, idRecurso, ini, fin);
    if (!r) {
        std::cout << "  No se ha podido registrar la solicitud: recurso inexistente, fechas no validas, recurso no\n"
                     "  operativo o ya reservado por un usuario con igual o mayor prioridad.\n";
        return;
    }
    std::cout << "  Solicitud registrada. Numero de reserva: " << r->id() << "\n";
    for (const Reserva* d : r->desplazadas())
        std::cout << "  Aviso: la reserva " << d->id() << " (usuario externo) ha sido cancelada por prioridad.\n";
    if (r->recurso()->requiereSupervision())
        std::cout << "  Este equipo requiere supervision: puede asignar un tecnico desde 'Asignar tecnico'.\n";
}

void asignarTecnico(SistemaCICT& sis, int idUsuario) {
    const int idReserva = leerEntero("Id de la reserva: ");
    const Reserva* r = sis.buscarReserva(idReserva);
    if (!r || r->solicitante()->id() != idUsuario) { std::cout << "  Reserva inexistente o ajena.\n"; return; }
    if (!r->recurso()->requiereSupervision()) { std::cout << "  Ese equipo no requiere supervision.\n"; return; }
    std::cout << "  Tecnicos disponibles:\n";
    for (const Tecnico* t : sis.tecnicos()) std::cout << "    " << t->id() << " - " << t->nombre() << "\n";
    const bool ok = sis.asignarTecnico(idReserva, leerEntero("Id del tecnico: "));
    std::cout << (ok ? "  Tecnico asignado a la reserva.\n" : "  No se ha podido asignar el tecnico.\n");
}

void registrarAveria(SistemaCICT& sis, int idUsuario) {
    if (!dynamic_cast<InvestigadorUniversitario*>(sis.buscarUsuario(idUsuario))) {
        std::cout << "  Solo los investigadores universitarios pueden registrar partes de averia.\n";
        return;
    }
    const int idEquipo = leerEntero("Id del equipo averiado: ");
    const std::string desc = leerLinea("Descripcion de la averia: ");
    const int fecha = leerEntero("Fecha (AAAAMMDD): ");
    const ParteAveria* p = sis.registrarAveria(idUsuario, idEquipo, desc, fecha);
    std::cout << (p ? "  Parte de averia registrado con el numero " + std::to_string(p->id()) + ".\n"
                    : "  No se ha podido registrar el parte (equipo inexistente, descripcion vacia o fecha no valida).\n");
}

void menuUsuario(SistemaCICT& sis, int id) {
    const Usuario* u = sis.buscarUsuario(id);
    while (true) {
        titulo("Usuario: " + u->nombre() + " (" + aTexto(u->perfil().tipo()) + ")");
        std::cout << "1. Consultar catalogo\n2. Consultar ubicacion de un recurso\n3. Consultar disponibilidad\n"
                     "4. Solicitar reserva\n5. Asignar tecnico a una reserva\n6. Ver mis reservas\n"
                     "7. Registrar parte de averia (solo investigadores)\n0. Volver\n";
        switch (leerEntero("Opcion: ")) {
            case 1: mostrarCatalogo(sis); break;
            case 2: consultarUbicacion(sis); break;
            case 3: consultarDisponibilidad(sis); break;
            case 4: solicitarReserva(sis, id); break;
            case 5: asignarTecnico(sis, id); break;
            case 6: {
                bool alguna = false;
                for (const Reserva* r : sis.reservas())
                    if (r->solicitante()->id() == id) { mostrarReserva(*r); alguna = true; }
                if (!alguna) std::cout << "  No tiene reservas.\n";
                break;
            }
            case 7: registrarAveria(sis, id); break;
            case 0: return;
            default: std::cout << "  Opcion no valida.\n";
        }
    }
}

void menuTecnico(SistemaCICT& sis, int id) {
    const Tecnico* t = sis.buscarTecnico(id);
    while (true) {
        titulo("Tecnico: " + t->nombre());
        std::cout << "1. Registrar estado de un equipo\n2. Ver historial de estados de un equipo\n"
                     "3. Registrar horas consumidas (finaliza la reserva)\n4. Ver todas las reservas\n0. Volver\n";
        switch (leerEntero("Opcion: ")) {
            case 1: {
                const int idEquipo = leerEntero("Id del equipo: ");
                std::cout << "  Estados: 1 Disponible, 2 En uso, 3 Averiado, 4 En mantenimiento\n";
                const int estado = leerEntero("Estado: ");
                const int fecha = leerEntero("Fecha (AAAAMMDD): ");
                const bool ok = sis.registrarEstadoEquipo(id, idEquipo, static_cast<EstadoEquipo>(estado), fecha);
                std::cout << (ok ? "  Estado registrado.\n" : "  No se ha podido registrar (equipo, estado o fecha no validos).\n");
                break;
            }
            case 2: {
                const EquipoAnalitico* e = sis.buscarEquipo(leerEntero("Id del equipo: "));
                if (!e) { std::cout << "  Equipo inexistente.\n"; break; }
                std::cout << "  Estado actual: " << aTexto(e->consultarEstado()) << "\n";
                for (const RegistroEstado& r : e->historial())
                    std::cout << "  " << r.fecha() << " | " << aTexto(r.estado()) << " | tecnico " << r.registrador()->nombre() << "\n";
                break;
            }
            case 3: {
                const int idReserva = leerEntero("Id de la reserva: ");
                const double horas = leerDecimal("Horas consumidas: ");
                std::cout << (sis.registrarHoras(idReserva, horas) ? "  Horas registradas; reserva finalizada.\n"
                                                                   : "  No se ha podido registrar (reserva no confirmada o horas no validas).\n");
                break;
            }
            case 4: {
                const auto lista = sis.reservas();
                if (lista.empty()) std::cout << "  No hay reservas.\n";
                for (const Reserva* r : lista) mostrarReserva(*r);
                break;
            }
            case 0: return;
            default: std::cout << "  Opcion no valida.\n";
        }
    }
}

void menuGestor(SistemaCICT& sis, int id) {
    const GestorEconomico* g = sis.buscarGestor(id);
    while (true) {
        titulo("Gestor economico: " + g->nombre());
        std::cout << "1. Generar informe mensual\n2. Ver informes generados\n0. Volver\n";
        switch (leerEntero("Opcion: ")) {
            case 1: {
                const int mes = leerEntero("Mes (1-12): ");
                const int anio = leerEntero("Anio: ");
                const std::string dep = leerLinea("Departamento: ");
                const InformeMensual* i = sis.generarInforme(id, mes, anio, dep);
                if (!i) std::cout << "  No se ha podido generar el informe (mes, anio o departamento no validos).\n";
                else std::cout << "  Informe " << i->id() << ": " << dep << " " << mes << "/" << anio << " -> "
                               << i->horasTotales() << " horas consumidas.\n";
                break;
            }
            case 2:
                if (sis.informes().empty()) std::cout << "  No hay informes.\n";
                for (const InformeMensual& i : sis.informes())
                    std::cout << "  Informe " << i.id() << " | " << i.mes() << "/" << i.anio() << " | "
                              << i.departamento() << " | " << i.horasTotales() << " horas\n";
                break;
            case 0: return;
            default: std::cout << "  Opcion no valida.\n";
        }
    }
}

void menuAdministracion(SistemaCICT& sis) {
    while (true) {
        titulo("Administracion del CICT");
        std::cout << "1. Alta de equipo analitico\n2. Alta de laboratorio\n3. Alta de tecnico\n"
                     "4. Alta de gestor economico\n0. Volver\n";
        switch (leerEntero("Opcion: ")) {
            case 1: {
                const std::string n = leerLinea("Nombre: "), u = leerLinea("Ubicacion: "), l = leerLinea("Laboratorio: ");
                const bool sup = leerSiNo("Requiere supervision");
                const auto* e = sis.registrarEquipo(n, u, l, sup);
                std::cout << (e ? "  Equipo registrado con id " + std::to_string(e->id()) + ".\n" : "  Datos no validos.\n");
                break;
            }
            case 2: {
                const std::string n = leerLinea("Nombre: "), u = leerLinea("Ubicacion: ");
                const auto* l = sis.registrarLaboratorio(n, u);
                std::cout << (l ? "  Laboratorio registrado con id " + std::to_string(l->id()) + ".\n" : "  Datos no validos.\n");
                break;
            }
            case 3: {
                const auto* t = sis.registrarTecnico(leerLinea("Nombre: "));
                std::cout << (t ? "  Tecnico registrado con id " + std::to_string(t->id()) + ".\n" : "  Nombre no valido.\n");
                break;
            }
            case 4: {
                const auto* g = sis.registrarGestor(leerLinea("Nombre: "));
                std::cout << (g ? "  Gestor registrado con id " + std::to_string(g->id()) + ".\n" : "  Nombre no valido.\n");
                break;
            }
            case 0: return;
            default: std::cout << "  Opcion no valida.\n";
        }
    }
}

void registrarse(SistemaCICT& sis) {
    titulo("Registro de usuario");
    const std::string nombre = leerLinea("Nombre completo: ");
    const std::string correo = leerLinea("Correo electronico: ");
    const std::string entidad = leerLinea("Entidad (universidad o empresa): ");
    const TipoInstitucion tipo = PerfilInstitucional::identificarTipo(entidad);
    std::cout << "  Perfil institucional detectado: " << aTexto(tipo) << "\n";
    const int idInst = leerEntero(tipo == TipoInstitucion::Universidad ? "Identificador universitario: "
                                                                        : "Identificador de empresa: ");
    const std::string dep = tipo == TipoInstitucion::Universidad ? leerLinea("Departamento: ") : "";
    const Usuario* u = sis.registrarUsuario(nombre, correo, entidad, idInst, dep);
    if (u) std::cout << "  Registro completado. Su id de usuario es " << u->id() << ".\n";
    else std::cout << "  No se ha podido completar el registro (datos no validos o correo ya registrado).\n";
}

void cargarDemo(SistemaCICT& sis) {
    sis.registrarUsuario("Ana Lopez", "ana.lopez@uco.es", "Universidad de Cordoba", 1001, "Quimica");
    sis.registrarUsuario("Pedro Ruiz", "pedro@analiticasl.com", "Analitica SL", 7001);
    sis.registrarEquipo("Microscopio electronico", "Edificio CICT, planta 1", "Laboratorio 1", true);
    sis.registrarEquipo("Espectrometro de masas", "Edificio CICT, planta 2", "Laboratorio 2", false);
    sis.registrarLaboratorio("Laboratorio de cromatografia", "Edificio CICT, planta baja");
    sis.registrarTecnico("Luis Gomez");
    sis.registrarGestor("Marta Diaz");
    std::cout << "Datos de demostracion cargados: usuarios 1 (investigadora) y 2 (externo), recursos 1-3,\n"
                 "tecnico 1 y gestor 1.\n";
}

template <typename Existe>
int pedirId(const std::string& mensaje, Existe existe) {
    const int id = leerEntero(mensaje);
    if (!existe(id)) { std::cout << "  No existe ningun perfil con ese id.\n"; return -1; }
    return id;
}

}  // namespace

int main(int argc, char** argv) {
    SistemaCICT sis;
    std::cout << "SG-CICT - Sistema de Gestion de Equipos Analiticos y Laboratorios\n";
    if (argc > 1 && std::string(argv[1]) == "--demo") cargarDemo(sis);
    try {
        while (true) {
            titulo("Menu principal");
            std::cout << "1. Registrarse\n2. Acceder como investigador o usuario externo\n3. Acceder como tecnico\n"
                         "4. Acceder como gestor economico\n5. Administracion del CICT\n"
                         "6. Cargar datos de demostracion\n0. Salir\n";
            switch (leerEntero("Opcion: ")) {
                case 1: registrarse(sis); break;
                case 2: {
                    const int id = pedirId("Su id de usuario: ", [&](int i) { return sis.buscarUsuario(i) != nullptr; });
                    if (id > 0) menuUsuario(sis, id);
                    break;
                }
                case 3: {
                    const int id = pedirId("Su id de tecnico: ", [&](int i) { return sis.buscarTecnico(i) != nullptr; });
                    if (id > 0) menuTecnico(sis, id);
                    break;
                }
                case 4: {
                    const int id = pedirId("Su id de gestor: ", [&](int i) { return sis.buscarGestor(i) != nullptr; });
                    if (id > 0) menuGestor(sis, id);
                    break;
                }
                case 5: menuAdministracion(sis); break;
                case 6: cargarDemo(sis); break;
                case 0: std::cout << "Hasta pronto.\n"; return 0;
                default: std::cout << "  Opcion no valida.\n";
            }
        }
    } catch (const FinEntrada&) {
        std::cout << "\nFin de la entrada.\n";
    }
    return 0;
}
