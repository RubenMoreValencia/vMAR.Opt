# Estado de aceptación — vMAR.Opt OPT-H01

**Resultado local:** puertas nativas de OPT-H01 informadas como aprobadas el 13-12-2026.  
**Repositorio:** [RubenMoreValencia/vMAR.Opt](https://github.com/RubenMoreValencia/vMAR.Opt), público; rama `main`.  
**Versión:** no hay release ni etiqueta de versión; `0.1.0` es solo el identificador de configuración de CMake.  
**Alcance:** aceptación local de OPT-H01; no declara completo MP-F7.

## Evidencia de aceptación

| Puerta | Resultado observado en macOS del autor | Evidencia registrada |
|---|---|---|
| Herramientas y rutas | macOS 15.7.9, Apple clang 17.0.0, CMake 3.21.2 y R 4.6.0 | Salida compartida en el chat |
| Pin NumAlg | HEAD `3f358526315363b17569ae3a00ba37a810f92695`, `main...origin/main`, sin cambios sin commit | Salida compartida en el chat; [`dependencies.lock`](dependencies.lock) |
| NumAlg Release | Configuración, compilación e instalación completadas | `Validacion_vMAR_Opt_H01/numalg-configure.log`, `numalg-build.log`, `numalg-install.log` |
| Opt Release y CTest | Configuración y compilación completadas; 1/1 prueba, 100% PASS | `opt-configure-release.log`, `opt-build-release.log`, `opt-ctest-release.log` |
| Opt con ASan/UBSan | Configuración y compilación completadas; 1/1 prueba, 100% PASS, sin diagnóstico informado | `opt-configure-sanitize.log`, `opt-build-sanitize.log`, `opt-ctest-sanitize.log` |
| Instalación y consumidor externo | Instalación, configuración y compilación completadas; consumidor PASS con `x=[1, -1], f=3` | `opt-install.log`, `consumer-configure.log`, `consumer-build.log`, `consumer-run.log` |
| API/ABI y carga | Se observaron los tres símbolos públicos; consumidor ligado a `@rpath/libvmar_numalg.dylib` y RPATH del prefijo fijado | Salidas `nm -gU`, `otool -L` y `otool -l` compartidas en el chat |
| Oráculo R independiente | PASS; solución `[1, -1]`, objetivo `3`, gradiente proyectado infinito `0` | Salida de RStudio compartida en el chat |
| Manifiesto SHA-256 | PASS después de actualizar la documentación en la carpeta local | 22 archivos verificados con `shasum -a 256 -c SHA256SUMS` |

Las pruebas y resultados se registran según las salidas compartidas por el autor; los logs permanecen en su Mac. No se copiaron ni generaron logs en el repositorio. La carpeta de validación y sus logs no forman parte de la distribución de la biblioteca.

## Estado del repositorio y publicación

El repositorio público existe y contiene la candidata OPT-H01. La consulta del repositorio no mostró releases y la API de referencias no encontró etiquetas de versión el 13-12-2026. Por tanto, el estado correcto es **código disponible en el repositorio, sin release ni tag**. La existencia pública del repositorio no equivale a una publicación versionada.

## Límites de evidencia

La aceptación cubre las puertas ejecutadas: configuración y compilación Release, CTest, ASan/UBSan, instalación, consumidor externo, símbolos/API/ABI, carga de NumAlg, oráculo analítico y hashes. La prueba de contrato ejercita el óptimo interior, la frontera de caja y varios errores de entrada. Los estados `MAX_ITERATIONS` y `LINE_SEARCH_STALLED` están implementados, pero no son rutas cubiertas directamente por `tests/test_opt.c`; esa cobertura debe añadirse antes de afirmar que esas terminaciones fueron probadas.

OPT-H01 no implica estabilidad global para objetivos no convexos, convergencia universal ni aceptación completa de MP-F7. El detalle de supuestos está en [`SPEC_MP_F7_OPT.md`](SPEC_MP_F7_OPT.md) y [`API_ABI.md`](API_ABI.md).
