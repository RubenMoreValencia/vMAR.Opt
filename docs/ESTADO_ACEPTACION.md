# Estado de aceptación — vMAR.Opt OPT-H01

**Resultado de OPT-H01: puertas locales informadas como aprobadas por el autor el 13-12-2026.**  
**Estado del artefacto: candidato no publicado; revisión y publicación corresponden al autor.**  
**Alcance: este resultado acepta únicamente las pruebas registradas para OPT-H01; no declara completo MP-F7.**

| Puerta | Resultado observado en macOS del autor | Evidencia registrada |
|---|---|---|
| Herramientas y rutas | macOS 15.7.9, Apple clang 17.0.0, CMake 3.21.2, R 4.6.0; rutas Opt y NumAlg presentes | Salida compartida en el chat |
| Pin NumAlg | HEAD `3f358526315363b17569ae3a00ba37a810f92695`, `main...origin/main`, sin cambios sin commit | Salida compartida en el chat; `docs/dependencies.lock` |
| NumAlg Release | Configuración, compilación e instalación completadas | `Validacion_vMAR_Opt_H01/numalg-configure.log`, `numalg-build.log`, `numalg-install.log` |
| Opt Release y CTest | Configuración y compilación completadas; 1/1 prueba, 100% PASS | `opt-configure-release.log`, `opt-build-release.log`, `opt-ctest-release.log` |
| Opt con ASan/UBSan | Configuración y compilación completadas; 1/1 prueba, 100% PASS, sin diagnóstico informado | `opt-configure-sanitize.log`, `opt-build-sanitize.log`, `opt-ctest-sanitize.log` |
| Instalación y consumidor externo | Instalación, configuración y compilación completadas; consumidor PASS con `x=[1, -1], f=3` | `opt-install.log`, `consumer-configure.log`, `consumer-build.log`, `consumer-run.log` |
| API/ABI y enlace | Se observaron los tres símbolos públicos; consumidor depende de `@rpath/libvmar_numalg.dylib` y usa RPATH del prefijo fijado | Salida `nm -gU`, `otool -L` y `otool -l` compartida en el chat |
| Oráculo R independiente | PASS; solución `[1, -1]`, objetivo `3`, gradiente proyectado infinito `0` | Salida de RStudio compartida en el chat |
| Manifiesto SHA-256 del paquete actualizado | Regenerado y verificado en la preparación de esta candidata; la copia extraída en Mac debe volver a verificarse tras aplicar la actualización documental | `SHA256SUMS` |

Las pruebas nativas, de consumidor y de oráculo se reportan según las salidas que compartió el autor; los archivos de log permanecen en su Mac. No se copiaron ni fabricaron logs dentro de esta carpeta. El manifiesto incluido corresponde a esta versión del resumen y fue verificado al crear el ZIP. Después de aplicar la actualización documental en Mac, se debe repetir allí la comprobación SHA-256.

La candidata de compilación usa `0.1.0` como identificador de configuración. No se ha creado repositorio Git, commit, etiqueta ni publicación. La decisión de incorporar esta carpeta a GitHub Desktop es exclusivamente del autor.
