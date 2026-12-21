# SG-CICT

Sistema de gestion de equipos analiticos y laboratorios del CICT (Ingenieria del Software, UCO, curso 2026-2027).
Implementacion orientada a objetos en **C++17**, con interfaz de consola y pruebas unitarias con **Google Test**.

- Tablero YouTrack: https://carlospascual.youtrack.cloud/projects/SPR
- Video tutorial: _(pendiente: enlace)_
- Manual Tecnico y Manual de Usuario: _(se entregan en Moodle)_

## Compilacion y ejecucion

Requisitos: compilador con C++17 (g++ 9+, clang o MSVC) y CMake 3.14+. Google Test se descarga solo.

```sh
cmake -S . -B build
cmake --build build
./build/sg-cict            # Linux/macOS   (en Windows: build\sg-cict.exe o build\Debug\sg-cict.exe)
./build/sg-cict --demo     # arranca con datos de demostracion ya cargados
```

## Pruebas

```sh
cd build && ctest --output-on-failure      # o bien ./sgcict_tests
```

## Estructura

| Archivo | Clases |
|---|---|
| `src/Usuarios.*` | `PerfilInstitucional`, `Usuario`, `InvestigadorUniversitario`, `UsuarioExterno` |
| `src/Recursos.*` | `Recurso`, `EquipoAnalitico` |
| `src/Reservas.*` | `Reserva` (prioridad universitaria, asignacion de tecnico, horas) |
| `src/Tecnicos.*` | `Tecnico`, `RegistroEstado` |
| `src/Averias.*` | `ParteAveria` |
| `src/Informes.*` | `GestorEconomico`, `InformeMensual` |
| `src/Sistema.*` | `SistemaCICT`: controlador que coordina las clases (participante "SG-CICT" de las secuencias) |
| `src/main.cpp` | Menu de consola por perfil |
| `tests/` | 4 baterias de pruebas (registro, catalogo, reservas, estados/averias/informes) |

## Decisiones y limitaciones

- Las fechas son enteros `AAAAMMDD`; las reservas usan intervalos semiabiertos `[inicio, fin)`.
- La prioridad universitaria **cancela** las reservas externas solapadas (sin notificacion). La solicitud es atomica: si alguna reserva solapada tiene igual o mayor prioridad, no se cancela ninguna.
- El perfil institucional se deduce del nombre de la entidad (si contiene "univers" es universidad). Es una heuristica de la practica.
- Las horas se imputan al mes de inicio de la reserva y al departamento del investigador; los usuarios externos no tienen departamento.
- Los datos viven en memoria y se pierden al salir. No subir datos personales reales.
