// Bateria 4: Estados de equipos, partes de averia e informes (RF-09, RF-10, RF-11; HU-09, HU-10, HU-11; CU-06, CU-07, CU-08).
#include "Escenario.h"

// ---- Estados de los equipos ----
TEST_F(Escenario, TecnicoActualizaEstado) {
    EXPECT_TRUE(sis.registrarEstadoEquipo(tec->id(), micro->id(), EstadoEquipo::En_mantenimiento, 20270105));
    EXPECT_EQ(micro->consultarEstado(), EstadoEquipo::En_mantenimiento);
}
TEST_F(Escenario, HistorialAcumulaRegistros) {
    sis.registrarEstadoEquipo(tec->id(), micro->id(), EstadoEquipo::Averiado, 20270105);
    sis.registrarEstadoEquipo(tec->id(), micro->id(), EstadoEquipo::Disponible, 20270106);
    ASSERT_EQ(micro->historial().size(), 2u);
    EXPECT_EQ(micro->historial()[0].estado(), EstadoEquipo::Averiado);
    EXPECT_EQ(micro->historial()[1].id(), 2);
}
TEST_F(Escenario, EstadoConEquipoOTecnicoInexistente) {  // excepcion
    EXPECT_FALSE(sis.registrarEstadoEquipo(tec->id(), 999, EstadoEquipo::Averiado, 20270105));
    EXPECT_FALSE(sis.registrarEstadoEquipo(999, micro->id(), EstadoEquipo::Averiado, 20270105));
}
TEST_F(Escenario, EstadoEnLaboratorioRechazado) {  // excepcion: los laboratorios no tienen estado propio
    EXPECT_FALSE(sis.registrarEstadoEquipo(tec->id(), lab->id(), EstadoEquipo::Averiado, 20270105));
}
TEST_F(Escenario, EstadoConFechaInvalidaNoModificaNada) {  // excepcion
    EXPECT_FALSE(sis.registrarEstadoEquipo(tec->id(), micro->id(), EstadoEquipo::Averiado, 20270230));
    EXPECT_EQ(micro->consultarEstado(), EstadoEquipo::Disponible);
    EXPECT_TRUE(micro->historial().empty());
}
TEST_F(Escenario, EstadoFueraDeRangoRechazado) {  // limite
    EXPECT_FALSE(sis.registrarEstadoEquipo(tec->id(), micro->id(), static_cast<EstadoEquipo>(0), 20270105));
    EXPECT_FALSE(sis.registrarEstadoEquipo(tec->id(), micro->id(), static_cast<EstadoEquipo>(5), 20270105));
}

// ---- Partes de averia ----
TEST_F(Escenario, InvestigadorRegistraParte) {
    const ParteAveria* p = sis.registrarAveria(inv->id(), micro->id(), "El detector no enciende", 20270105);
    ASSERT_NE(p, nullptr);
    EXPECT_EQ(p->equipo(), micro);
    EXPECT_EQ(p->descripcion(), "El detector no enciende");
    EXPECT_EQ(sis.averias().size(), 1u);
}
TEST_F(Escenario, UsuarioExternoNoPuedeRegistrarParte) {  // excepcion
    EXPECT_EQ(sis.registrarAveria(ext->id(), micro->id(), "Fallo", 20270105), nullptr);
}
TEST_F(Escenario, ParteConDescripcionVaciaRechazado) {  // excepcion y limite
    EXPECT_EQ(sis.registrarAveria(inv->id(), micro->id(), "", 20270105), nullptr);
    EXPECT_NE(sis.registrarAveria(inv->id(), micro->id(), "x", 20270105), nullptr);  // minimo valido
}
TEST_F(Escenario, ParteConDescripcionDemasiadoLargaRechazado) {  // limite: 200 caracteres o mas
    EXPECT_NE(sis.registrarAveria(inv->id(), micro->id(), std::string(199, 'a'), 20270105), nullptr);
    EXPECT_EQ(sis.registrarAveria(inv->id(), micro->id(), std::string(200, 'a'), 20270105), nullptr);
}
TEST_F(Escenario, ParteConEquipoInexistenteOFechaInvalida) {  // excepcion
    EXPECT_EQ(sis.registrarAveria(inv->id(), 999, "Fallo", 20270105), nullptr);
    EXPECT_EQ(sis.registrarAveria(inv->id(), micro->id(), "Fallo", 20271301), nullptr);
}

// ---- Horas e informes ----
TEST_F(Escenario, RegistrarHorasFinalizaLaReserva) {
    Reserva* r = sis.solicitarReserva(inv->id(), espectro->id(), 20270110, 20270111);
    ASSERT_TRUE(sis.registrarHoras(r->id(), 3.5));
    EXPECT_EQ(r->estado(), EstadoReserva::Finalizada);
    EXPECT_DOUBLE_EQ(r->horasConsumidas(), 3.5);
}
TEST_F(Escenario, HorasNegativasORepetidasRechazadas) {  // excepcion y limite
    Reserva* r = sis.solicitarReserva(inv->id(), espectro->id(), 20270110, 20270111);
    EXPECT_FALSE(sis.registrarHoras(r->id(), -0.5));
    EXPECT_TRUE(sis.registrarHoras(r->id(), 0));      // limite: 0 horas permitido
    EXPECT_FALSE(sis.registrarHoras(r->id(), 2));     // ya finalizada
    EXPECT_FALSE(sis.registrarHoras(999, 1));
}
TEST_F(Escenario, InformeSumaHorasDelDepartamentoYMes) {
    Reserva* a = sis.solicitarReserva(inv->id(), espectro->id(), 20270110, 20270111);
    Reserva* b = sis.solicitarReserva(inv->id(), micro->id(), 20270120, 20270121);
    sis.registrarHoras(a->id(), 3.5);
    sis.registrarHoras(b->id(), 2);
    const InformeMensual* i = sis.generarInforme(gestor->id(), 1, 2027, "Quimica");
    ASSERT_NE(i, nullptr);
    EXPECT_DOUBLE_EQ(i->horasTotales(), 5.5);
    EXPECT_EQ(i->generador(), gestor);
}
TEST_F(Escenario, InformeIgnoraOtroMesYOtroDepartamento) {
    Reserva* a = sis.solicitarReserva(inv->id(), espectro->id(), 20270110, 20270111);   // Quimica, enero
    Reserva* b = sis.solicitarReserva(inv->id(), espectro->id(), 20270210, 20270211);   // Quimica, febrero
    Reserva* c = sis.solicitarReserva(inv2->id(), micro->id(), 20270112, 20270113);     // Fisica, enero
    sis.registrarHoras(a->id(), 1);
    sis.registrarHoras(b->id(), 10);
    sis.registrarHoras(c->id(), 100);
    EXPECT_DOUBLE_EQ(sis.generarInforme(gestor->id(), 1, 2027, "Quimica")->horasTotales(), 1);
    EXPECT_DOUBLE_EQ(sis.generarInforme(gestor->id(), 1, 2027, "Fisica")->horasTotales(), 100);
}
TEST_F(Escenario, InformeIgnoraReservasNoFinalizadasNiCanceladas) {
    Reserva* a = sis.solicitarReserva(inv->id(), espectro->id(), 20270110, 20270111);  // confirmada, sin horas
    ASSERT_NE(a, nullptr);
    EXPECT_DOUBLE_EQ(sis.generarInforme(gestor->id(), 1, 2027, "Quimica")->horasTotales(), 0);
}
TEST_F(Escenario, InformeSinReservasDaCero) {  // limite
    EXPECT_DOUBLE_EQ(sis.generarInforme(gestor->id(), 6, 2030, "Quimica")->horasTotales(), 0);
}
TEST_F(Escenario, InformeMesLimite) {  // limite: meses 1 y 12 validos; 0 y 13 no
    EXPECT_NE(sis.generarInforme(gestor->id(), 1, 2027, "Quimica"), nullptr);
    EXPECT_NE(sis.generarInforme(gestor->id(), 12, 2027, "Quimica"), nullptr);
    EXPECT_EQ(sis.generarInforme(gestor->id(), 0, 2027, "Quimica"), nullptr);
    EXPECT_EQ(sis.generarInforme(gestor->id(), 13, 2027, "Quimica"), nullptr);
}
TEST_F(Escenario, InformeConDatosInvalidosRechazado) {  // excepcion
    EXPECT_EQ(sis.generarInforme(999, 1, 2027, "Quimica"), nullptr);
    EXPECT_EQ(sis.generarInforme(gestor->id(), 1, 2027, ""), nullptr);
    EXPECT_EQ(sis.generarInforme(gestor->id(), 1, 1999, "Quimica"), nullptr);
}
TEST_F(Escenario, InformesConservadosYNumerados) {
    sis.generarInforme(gestor->id(), 1, 2027, "Quimica");
    sis.generarInforme(gestor->id(), 2, 2027, "Quimica");
    ASSERT_EQ(sis.informes().size(), 2u);
    EXPECT_EQ(sis.informes()[1].id(), 2);
}
