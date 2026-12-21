// Bateria 3: Reservas, prioridad universitaria y asignacion de tecnico (RF-06, RF-07, RF-08; HU-06, HU-07, HU-08; CU-04, CU-05).
#include "Escenario.h"

TEST_F(Escenario, ReservaNominalConfirmada) {
    const Reserva* r = sis.solicitarReserva(ext->id(), espectro->id(), 20270110, 20270115);
    ASSERT_NE(r, nullptr);
    EXPECT_EQ(r->estado(), EstadoReserva::Confirmada);
    EXPECT_EQ(r->solicitante(), ext);
    EXPECT_EQ(r->horasConsumidas(), 0);
}
TEST_F(Escenario, ReservaDeLaboratorio) {
    EXPECT_NE(sis.solicitarReserva(inv->id(), lab->id(), 20270110, 20270111), nullptr);
}
TEST_F(Escenario, FinAnteriorOIgualAInicioRechazada) {  // excepcion y limite
    EXPECT_EQ(sis.solicitarReserva(inv->id(), espectro->id(), 20270115, 20270110), nullptr);
    EXPECT_EQ(sis.solicitarReserva(inv->id(), espectro->id(), 20270110, 20270110), nullptr);
}
TEST_F(Escenario, FechaInexistenteRechazada) {  // excepcion
    EXPECT_EQ(sis.solicitarReserva(inv->id(), espectro->id(), 20270230, 20270301), nullptr);
}
TEST_F(Escenario, UsuarioORecursoInexistenteRechazado) {  // excepcion
    EXPECT_EQ(sis.solicitarReserva(999, espectro->id(), 20270110, 20270115), nullptr);
    EXPECT_EQ(sis.solicitarReserva(inv->id(), 999, 20270110, 20270115), nullptr);
}
TEST_F(Escenario, EquipoEnMantenimientoNoSeReserva) {  // excepcion
    ASSERT_TRUE(sis.registrarEstadoEquipo(tec->id(), espectro->id(), EstadoEquipo::En_mantenimiento, 20270105));
    EXPECT_EQ(sis.solicitarReserva(inv->id(), espectro->id(), 20270110, 20270115), nullptr);
}
TEST_F(Escenario, ReservasContiguasCompatibles) {  // limite
    ASSERT_NE(sis.solicitarReserva(ext->id(), espectro->id(), 20270110, 20270115), nullptr);
    EXPECT_NE(sis.solicitarReserva(ext2->id(), espectro->id(), 20270115, 20270120), nullptr);
}
TEST_F(Escenario, ReservaSolicitadaDosVecesEnElMismoObjetoRechazada) {  // excepcion a nivel de clase
    Reserva r(1);
    ASSERT_TRUE(r.solicitar(*inv, *espectro, 20270110, 20270115));
    EXPECT_FALSE(r.solicitar(*inv, *lab, 20270201, 20270202));
}

TEST_F(Escenario, UniversitarioDesplazaAExterno) {  // RF-07: caso nominal
    Reserva* re = sis.solicitarReserva(ext->id(), espectro->id(), 20270110, 20270115);
    ASSERT_NE(re, nullptr);
    Reserva* ri = sis.solicitarReserva(inv->id(), espectro->id(), 20270112, 20270118);
    ASSERT_NE(ri, nullptr);
    EXPECT_EQ(re->estado(), EstadoReserva::Cancelada);
    EXPECT_EQ(ri->estado(), EstadoReserva::Confirmada);
    ASSERT_EQ(ri->desplazadas().size(), 1u);
    EXPECT_EQ(ri->desplazadas()[0], re);
}
TEST_F(Escenario, UniversitarioDesplazaVariasReservasExternas) {
    Reserva* a = sis.solicitarReserva(ext->id(), espectro->id(), 20270110, 20270112);
    Reserva* b = sis.solicitarReserva(ext2->id(), espectro->id(), 20270113, 20270115);
    ASSERT_TRUE(a && b);
    Reserva* ri = sis.solicitarReserva(inv->id(), espectro->id(), 20270109, 20270116);
    ASSERT_NE(ri, nullptr);
    EXPECT_EQ(a->estado(), EstadoReserva::Cancelada);
    EXPECT_EQ(b->estado(), EstadoReserva::Cancelada);
}
TEST_F(Escenario, ExternoNoDesplazaAUniversitario) {  // excepcion
    Reserva* ri = sis.solicitarReserva(inv->id(), espectro->id(), 20270110, 20270115);
    ASSERT_NE(ri, nullptr);
    EXPECT_EQ(sis.solicitarReserva(ext->id(), espectro->id(), 20270112, 20270113), nullptr);
    EXPECT_EQ(ri->estado(), EstadoReserva::Confirmada);
}
TEST_F(Escenario, UniversitarioNoDesplazaAOtroUniversitario) {  // excepcion
    ASSERT_NE(sis.solicitarReserva(inv->id(), espectro->id(), 20270110, 20270115), nullptr);
    EXPECT_EQ(sis.solicitarReserva(inv2->id(), espectro->id(), 20270112, 20270113), nullptr);
}
TEST_F(Escenario, ExternoNoDesplazaAOtroExterno) {  // excepcion
    ASSERT_NE(sis.solicitarReserva(ext->id(), espectro->id(), 20270110, 20270115), nullptr);
    EXPECT_EQ(sis.solicitarReserva(ext2->id(), espectro->id(), 20270112, 20270113), nullptr);
}
TEST_F(Escenario, NoSeDesplazaNadaSiUnaReservaBloqueante) {  // la solicitud falla de forma atomica
    Reserva* ext1 = sis.solicitarReserva(ext->id(), espectro->id(), 20270110, 20270112);
    Reserva* uni = sis.solicitarReserva(inv->id(), espectro->id(), 20270113, 20270115);
    ASSERT_TRUE(ext1 && uni);
    EXPECT_EQ(sis.solicitarReserva(inv2->id(), espectro->id(), 20270109, 20270116), nullptr);
    EXPECT_EQ(ext1->estado(), EstadoReserva::Confirmada);  // no se cancela la externa
}
TEST_F(Escenario, PrioridadDelSolicitante) {
    EXPECT_EQ(sis.solicitarReserva(inv->id(), lab->id(), 20270110, 20270111)->aplicarPrioridad(), 2);
    EXPECT_EQ(sis.solicitarReserva(ext->id(), lab->id(), 20270112, 20270113)->aplicarPrioridad(), 1);
}
TEST_F(Escenario, ReservaCanceladaLiberaElRecurso) {
    Reserva* re = sis.solicitarReserva(ext->id(), espectro->id(), 20270110, 20270115);
    ASSERT_NE(sis.solicitarReserva(inv->id(), espectro->id(), 20270110, 20270115), nullptr);
    ASSERT_EQ(re->estado(), EstadoReserva::Cancelada);
    EXPECT_FALSE(sis.consultarDisponibilidad(espectro->id(), 20270110, 20270115));  // ahora la ocupa la universitaria
}

TEST_F(Escenario, AsignarTecnicoEnEquipoConSupervision) {
    Reserva* r = sis.solicitarReserva(inv->id(), micro->id(), 20270110, 20270115);
    ASSERT_NE(r, nullptr);
    EXPECT_TRUE(sis.asignarTecnico(r->id(), tec->id()));
    EXPECT_EQ(r->supervisor(), tec);
}
TEST_F(Escenario, AsignarTecnicoTambienParaExterno) {
    Reserva* r = sis.solicitarReserva(ext->id(), micro->id(), 20270110, 20270115);
    ASSERT_NE(r, nullptr);
    EXPECT_TRUE(sis.asignarTecnico(r->id(), tec->id()));
}
TEST_F(Escenario, AsignarTecnicoRechazadoSinSupervision) {  // excepcion
    Reserva* r = sis.solicitarReserva(inv->id(), espectro->id(), 20270110, 20270115);
    ASSERT_NE(r, nullptr);
    EXPECT_FALSE(sis.asignarTecnico(r->id(), tec->id()));
    EXPECT_EQ(r->supervisor(), nullptr);
}
TEST_F(Escenario, AsignarTecnicoInexistenteOReservaInexistente) {  // excepcion
    Reserva* r = sis.solicitarReserva(inv->id(), micro->id(), 20270110, 20270115);
    EXPECT_FALSE(sis.asignarTecnico(r->id(), 999));
    EXPECT_FALSE(sis.asignarTecnico(999, tec->id()));
}
TEST_F(Escenario, AsignarTecnicoAReservaCanceladaRechazado) {  // excepcion
    Reserva* re = sis.solicitarReserva(ext->id(), micro->id(), 20270110, 20270115);
    ASSERT_NE(sis.solicitarReserva(inv->id(), micro->id(), 20270110, 20270115), nullptr);  // la cancela
    EXPECT_FALSE(sis.asignarTecnico(re->id(), tec->id()));
}
