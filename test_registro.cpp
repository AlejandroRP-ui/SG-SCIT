// Bateria 1: Registro de usuarios e identificacion del perfil institucional (RF-01, RF-02; HU-01, HU-02; CU-01).
#include "Escenario.h"

TEST(Perfil, UniversidadPorNombre) {
    EXPECT_EQ(PerfilInstitucional::identificarTipo("Universidad de Cordoba"), TipoInstitucion::Universidad);
    EXPECT_EQ(PerfilInstitucional::identificarTipo("University of Oxford"), TipoInstitucion::Universidad);
}
TEST(Perfil, EmpresaPorDefecto) {
    EXPECT_EQ(PerfilInstitucional::identificarTipo("Analitica SL"), TipoInstitucion::Empresa);
}
TEST(Perfil, InsensibleAMayusculas) {  // caso limite
    EXPECT_EQ(PerfilInstitucional::identificarTipo("UNIVERSIDAD DE SEVILLA"), TipoInstitucion::Universidad);
}
TEST(Perfil, EntidadVaciaSeConsideraEmpresa) {  // caso limite
    EXPECT_EQ(PerfilInstitucional::identificarTipo(""), TipoInstitucion::Empresa);
}

TEST_F(Escenario, RegistroInvestigadorValido) {
    ASSERT_NE(inv, nullptr);
    EXPECT_EQ(inv->perfil().tipo(), TipoInstitucion::Universidad);
    EXPECT_EQ(inv->prioridad(), 2);
    EXPECT_EQ(inv->departamento(), "Quimica");
    EXPECT_NE(dynamic_cast<InvestigadorUniversitario*>(inv), nullptr);
}
TEST_F(Escenario, RegistroExternoValido) {
    ASSERT_NE(ext, nullptr);
    EXPECT_EQ(ext->perfil().tipo(), TipoInstitucion::Empresa);
    EXPECT_EQ(ext->prioridad(), 1);
    EXPECT_NE(dynamic_cast<UsuarioExterno*>(ext), nullptr);
}
TEST_F(Escenario, IdsDeUsuarioCorrelativos) {
    EXPECT_EQ(inv->id(), 1);
    EXPECT_EQ(inv2->id(), 2);
    EXPECT_EQ(ext->id(), 3);
}
TEST_F(Escenario, CorreoSinArrobaRechazado) {  // excepcion
    EXPECT_EQ(sis.registrarUsuario("X", "correo-sin-arroba", "Analitica SL", 5), nullptr);
}
TEST_F(Escenario, CorreoSinDominioRechazado) {  // limite
    EXPECT_EQ(sis.registrarUsuario("X", "x@", "Analitica SL", 5), nullptr);
    EXPECT_EQ(sis.registrarUsuario("X", "x@dominio", "Analitica SL", 5), nullptr);
}
TEST_F(Escenario, NombreVacioRechazado) {  // excepcion
    EXPECT_EQ(sis.registrarUsuario("", "nuevo@uco.es", "Universidad de Cordoba", 5, "Quimica"), nullptr);
}
TEST_F(Escenario, EntidadVaciaRechazada) {  // excepcion
    EXPECT_EQ(sis.registrarUsuario("X", "nuevo@x.com", "", 5), nullptr);
}
TEST_F(Escenario, CorreoDuplicadoRechazado) {  // excepcion
    EXPECT_EQ(sis.registrarUsuario("Otra Ana", "ana@uco.es", "Universidad de Cordoba", 2000, "Quimica"), nullptr);
}
TEST_F(Escenario, InvestigadorSinDepartamentoRechazado) {  // excepcion
    EXPECT_EQ(sis.registrarUsuario("X", "x@uco.es", "Universidad de Cordoba", 9, ""), nullptr);
}
TEST_F(Escenario, IdInstitucionalLimite) {  // limite: 0 invalido, 1 valido
    EXPECT_EQ(sis.registrarUsuario("X", "x1@uco.es", "Universidad de Cordoba", 0, "Quimica"), nullptr);
    EXPECT_NE(sis.registrarUsuario("X", "x2@uco.es", "Universidad de Cordoba", 1, "Quimica"), nullptr);
}
TEST(Registro, PerfilInconsistenteRechazadoEnInvestigador) {  // excepcion a nivel de clase
    InvestigadorUniversitario i(1);
    EXPECT_FALSE(i.registrarse("X", "x@x.com", PerfilInstitucional("Analitica SL", TipoInstitucion::Empresa), 1, "Q"));
}
TEST(Registro, PerfilInconsistenteRechazadoEnExterno) {  // excepcion a nivel de clase
    UsuarioExterno e(1);
    EXPECT_FALSE(e.registrarse("X", "x@x.com", PerfilInstitucional("Universidad X", TipoInstitucion::Universidad), 1));
}
TEST(Fecha, Validaciones) {
    EXPECT_TRUE(fechaValida(20270115));
    EXPECT_TRUE(fechaValida(20240229));   // bisiesto
    EXPECT_FALSE(fechaValida(20250229));  // no bisiesto
    EXPECT_FALSE(fechaValida(20271301));  // mes 13
    EXPECT_FALSE(fechaValida(20270100));  // dia 0
    EXPECT_FALSE(fechaValida(19990101));  // anio fuera de rango
}
