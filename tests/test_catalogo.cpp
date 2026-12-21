// Bateria 2: Catalogo, ubicacion y disponibilidad (RF-03, RF-04, RF-05, RNF-01; HU-03, HU-04, HU-05; CU-02, CU-03).
#include <chrono>
#include "Escenario.h"

TEST(Catalogo, VacioAlInicio) {
    SistemaCICT s;
    EXPECT_TRUE(s.consultarCatalogo().empty());
}
TEST_F(Escenario, CatalogoListaEquiposYLaboratorios) {
    const auto c = sis.consultarCatalogo();
    ASSERT_EQ(c.size(), 3u);
    EXPECT_EQ(c[0]->tipo(), TipoRecurso::Equipo);
    EXPECT_EQ(c[2]->tipo(), TipoRecurso::Laboratorio);
}
TEST_F(Escenario, EquipoSinNombreRechazado) {  // excepcion
    EXPECT_EQ(sis.registrarEquipo("", "Planta 1", "Lab", false), nullptr);
    EXPECT_EQ(sis.registrarLaboratorio("Lab", ""), nullptr);
}
TEST(Catalogo, RendimientoMenorDeDosSegundos) {  // RNF-01, caso limite: 5000 recursos
    SistemaCICT s;
    for (int i = 0; i < 5000; ++i) s.registrarEquipo("Equipo " + std::to_string(i), "Ubicacion", "Lab", false);
    const auto t0 = std::chrono::steady_clock::now();
    const auto catalogo = s.consultarCatalogo();
    const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - t0).count();
    EXPECT_EQ(catalogo.size(), 5000u);
    EXPECT_LE(ms, 2000);
}

TEST_F(Escenario, UbicacionDeRecursoExistente) {
    const auto u = sis.consultarUbicacion(micro->id());
    ASSERT_TRUE(u.has_value());
    EXPECT_EQ(*u, "Planta 1");
}
TEST_F(Escenario, UbicacionDeRecursoInexistente) {  // excepcion
    EXPECT_FALSE(sis.consultarUbicacion(999).has_value());
}

TEST_F(Escenario, DisponibleSinReservas) {
    EXPECT_TRUE(sis.consultarDisponibilidad(micro->id(), 20270110, 20270115));
}
TEST_F(Escenario, NoDisponibleSiHayReservaConfirmadaSolapada) {
    ASSERT_NE(sis.solicitarReserva(inv->id(), micro->id(), 20270110, 20270115), nullptr);
    EXPECT_FALSE(sis.consultarDisponibilidad(micro->id(), 20270112, 20270113));
}
TEST_F(Escenario, IntervalosContiguosNoSolapan) {  // limite: [inicio, fin)
    ASSERT_NE(sis.solicitarReserva(inv->id(), micro->id(), 20270110, 20270115), nullptr);
    EXPECT_TRUE(sis.consultarDisponibilidad(micro->id(), 20270115, 20270120));
    EXPECT_TRUE(sis.consultarDisponibilidad(micro->id(), 20270105, 20270110));
}
TEST_F(Escenario, DisponibilidadConFechasInvalidas) {  // excepcion
    EXPECT_FALSE(sis.consultarDisponibilidad(micro->id(), 20270230, 20270301));  // 30 de febrero
    EXPECT_FALSE(sis.consultarDisponibilidad(micro->id(), 20270115, 20270110));  // fin anterior
    EXPECT_FALSE(sis.consultarDisponibilidad(micro->id(), 20270110, 20270110));  // limite: vacio
}
TEST_F(Escenario, DisponibilidadDeRecursoInexistente) {  // excepcion
    EXPECT_FALSE(sis.consultarDisponibilidad(999, 20270110, 20270115));
}
TEST_F(Escenario, EquipoAveriadoNoDisponible) {
    ASSERT_TRUE(sis.registrarEstadoEquipo(tec->id(), micro->id(), EstadoEquipo::Averiado, 20270105));
    EXPECT_FALSE(sis.consultarDisponibilidad(micro->id(), 20270110, 20270115));
}
