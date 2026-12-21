// Escenario.h - Datos base compartidos por las pruebas.
#pragma once
#include <gtest/gtest.h>
#include "Sistema.h"

class Escenario : public ::testing::Test {
protected:
    void SetUp() override {
        inv = sis.registrarUsuario("Ana Lopez", "ana@uco.es", "Universidad de Cordoba", 1001, "Quimica");
        inv2 = sis.registrarUsuario("Juan Perez", "juan@uco.es", "Universidad de Cordoba", 1002, "Fisica");
        ext = sis.registrarUsuario("Pedro Ruiz", "pedro@analitica.com", "Analitica SL", 7001);
        ext2 = sis.registrarUsuario("Eva Mora", "eva@labsur.com", "Labsur SA", 7002);
        micro = sis.registrarEquipo("Microscopio", "Planta 1", "Lab 1", true);      // requiere supervision
        espectro = sis.registrarEquipo("Espectrometro", "Planta 2", "Lab 2", false);
        lab = sis.registrarLaboratorio("Laboratorio de cromatografia", "Planta baja");
        tec = sis.registrarTecnico("Luis Gomez");
        gestor = sis.registrarGestor("Marta Diaz");
    }

    SistemaCICT sis;
    Usuario *inv, *inv2, *ext, *ext2;
    EquipoAnalitico *micro, *espectro;
    Recurso* lab;
    Tecnico* tec;
    GestorEconomico* gestor;
};
