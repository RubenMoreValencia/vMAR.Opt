# vMAR.Opt

**Biblioteca de optimización del ecosistema vMAR**  
**Hito implementado:** OPT-H01 — gradiente proyectado con búsqueda de Armijo  
**Idioma:** [Español](README.md) · [English](README.en.md)  
**Estado:** repositorio público; OPT-H01 aceptado localmente; sin release ni etiqueta de versión.

`vMAR.Opt` aporta métodos de optimización al ecosistema vMAR. El hito OPT-H01 implementa un solver C23 para minimizar una función escalar diferenciable con o sin cotas de caja. El consumidor proporciona la función y su gradiente; Opt administra las iteraciones, la proyección y la búsqueda de paso.

> El resultado documentado corresponde a OPT-H01 y a las pruebas locales ejecutadas en macOS. No implica que MP-F7 esté completo ni que exista una versión publicada como release. El identificador `0.1.0` de CMake es el identificador de compilación de esta candidata.

## Capacidades de OPT-H01

- Dimensión de variables `n > 0`, definida en cada problema.
- Problemas sin restricciones o con cotas finitas inferiores y superiores por variable.
- Descenso de gradiente proyectado con búsqueda de retroceso y condición de Armijo.
- Criterio de parada por norma infinito del gradiente proyectado.
- Estados de terminación distintos de los errores de API: convergencia, máximo de iteraciones y búsqueda estancada.
- Workspace proporcionado por el consumidor (`5*n` valores `double`); sin asignación dinámica ni estado global.
- Paquete CMake instalable, API C23 y ejemplo de consumidor externo.

La función debe ser diferenciable y el callback debe entregar un gradiente consistente y finito. El método no certifica optimalidad global, no verifica convexidad y no admite restricciones generales en este hito.

## Posición en el ecosistema

```mermaid
flowchart TD
    NUMALG["vMAR.NumAlg: operaciones vectoriales"] --> OPT["vMAR.Opt: objetivo, cotas y método de optimización"]
    CONSUMER["Consumidor: aporta objetivo, gradiente, datos y unidades"] --> OPT
    EQUDIF["vMAR.EQUDIF: formaliza estados y entradas"] -. "puede apoyar la formulación" .-> CONSUMER
    DYN["vMAR.DinDifMBody: modelos dinámicos aceptados"] -. "evaluación de modelo, si aplica" .-> CONSUMER
    OPT --> RESULT["Solución, terminación y métricas"]
    RESULT -. "posible consumo según contrato" .-> NEXT["CtrlMov, Contact u otros módulos"]
```

NumAlg es la única dependencia de compilación de OPT-H01. Su pin se documenta en [`docs/dependencies.lock`](docs/dependencies.lock): commit `3f358526315363b17569ae3a00ba37a810f92695`, identificado como candidato 1.3.0. No se sustituye por `HEAD` ni se actualiza automáticamente. EQUDIF y DinDifMBody son referencias funcionales posibles, no dependencias de este paquete.

## Compilar y probar en macOS

Primero instala `vMAR.NumAlg` desde el commit exacto del manifiesto. Define `NUMALG_PREFIX` como su prefijo de instalación; luego, desde la raíz de este repositorio:

```bash
NUMALG_PREFIX="/ruta/a/numalg-install"

cmake -S . -B build/opt-release \
  -DCMAKE_PREFIX_PATH="$NUMALG_PREFIX" \
  -DCMAKE_BUILD_TYPE=Release \
  -DOPT_BUILD_TESTS=ON
cmake --build build/opt-release --parallel 4
ctest --test-dir build/opt-release --output-on-failure
```

Para construir con AddressSanitizer y UndefinedBehaviorSanitizer, configura otro directorio con `-DOPT_ENABLE_SANITIZERS=ON` y `-DCMAKE_BUILD_TYPE=Debug`. La secuencia completa, con instalación y consumidor, está en [`docs/ACEPTACION_MACOS.md`](docs/ACEPTACION_MACOS.md).

## Ejemplo de uso

La API pública está en [`include/vmar_opt/opt.h`](include/vmar_opt/opt.h). Un consumidor define el objetivo y su gradiente, establece opciones y cotas, obtiene el tamaño del workspace y llama a `vmar_opt_solve`. El ejemplo que se compila contra el paquete instalado está en [`examples/installed_consumer/main.c`](examples/installed_consumer/main.c).

Resultado esperado del ejemplo:

```text
installed Opt consumer PASS; x=[1, -1], f=3
```

Para una validación independiente en RStudio, ejecuta desde la raíz de la carpeta:

```r
source("reference/run_in_RStudio_OPT_H01.R", encoding = "UTF-8")
```

El script R deriva el óptimo analíticamente y no carga ni invoca la biblioteca C. No hay bindings Python ni R en OPT-H01.

## Aceptación local informada

Las puertas se ejecutaron en macOS 15.7.9 con Apple clang 17.0.0, CMake 3.21.2 y R 4.6.0. El autor informó estos resultados el 13 de diciembre de 2026:

| Puerta | Resultado |
|---|---|
| NumAlg fijado: configuración, compilación e instalación Release | PASS; HEAD coincidió con el commit del manifiesto y el árbol estaba limpio |
| Opt Release: configuración, compilación y CTest | PASS; 1/1 prueba |
| Opt Debug con ASan/UBSan y CTest | PASS; 1/1 prueba, sin diagnósticos informados |
| Instalación y consumidor CMake externo | PASS; solución `[1, -1]`, objetivo `3` |
| Símbolos públicos y carga de NumAlg | PASS; tres símbolos `vmar_opt_*`, dylib y RPATH en el prefijo fijado |
| Oráculo R independiente | PASS; solución `[1, -1]`, objetivo `3`, gradiente proyectado `0` |
| Manifiesto SHA-256 | PASS en la carpeta local después de la actualización documental |

El detalle, los nombres de los logs locales y los límites de la evidencia están en [`docs/ESTADO_ACEPTACION.md`](docs/ESTADO_ACEPTACION.md). Los logs de ejecución permanecen en la carpeta de validación del autor.

## Límites y trabajo futuro

OPT-H01 no implementa restricciones lineales o no lineales generales, KKT general, multiplicadores, diferenciación automática, JVP/VJP, Hessianos, Newton, optimización multiobjetivo, entera/mixta, combinatoria, planificación, control, contacto, solución DAE ni integración de EDO. Esas capacidades requieren contratos y evidencia propios antes de incorporarse a hitos posteriores.

## Documentación

- [Especificación MP-F7 / OPT-H01](docs/SPEC_MP_F7_OPT.md)
- [API/ABI, errores, unidades y estabilidad](docs/API_ABI.md)
- [Arquitectura y responsabilidades del ecosistema](docs/ARQUITECTURA_ECOSISTEMA.md)
- [Aceptación local en macOS](docs/ACEPTACION_MACOS.md)
- [Estado de aceptación y evidencia](docs/ESTADO_ACEPTACION.md)
- [Oráculos y pruebas](docs/ORACLES.md)
- [Trazabilidad de requisitos](docs/TRACEABILITY.csv)
- [Pin de dependencias](docs/dependencies.lock)
- [Directiva de escalabilidad vMAR](https://github.com/RubenMoreValencia/vMAR)
- [Repositorio vMAR.NumAlg](https://github.com/RubenMoreValencia/vMAR.NumAlg)
- [Repositorio vMAR.EQUDIF](https://github.com/RubenMoreValencia/vMAR.EQUDIF)
