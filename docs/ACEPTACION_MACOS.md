# Aceptación local en macOS — OPT-H01

Ejecuta los bloques en Terminal, desde cualquier directorio. La secuencia usa la carpeta del ecosistema indicada por el autor y mantiene la validación fuera de las fuentes. No define `MACOSX_DEPLOYMENT_TARGET`; solo se añadirá si la salida confirma que es compatible.

## 1. Comprobación inicial

Después de extraer `vMAR.Opt` bajo `$ROOT`, copia y ejecuta este bloque. No compila ni modifica repositorios proveedores.

```bash
ROOT="/Users/rubenmorevalencia/Desktop/vMAR_Proyecto"
OPT="$ROOT/vMAR.Opt"
NUMALG="$ROOT/vMAR.NumAlg"
VALIDACION="$ROOT/Validacion_vMAR_Opt_H01"
EXPECTED_NUMALG="3f358526315363b17569ae3a00ba37a810f92695"

printf '=== Herramientas ===\n'
sw_vers -productVersion
clang --version | head -n 1
cmake --version | head -n 1
Rscript --version 2>&1
printf '\n=== Fuentes y estado ===\n'
test -f "$OPT/CMakeLists.txt" && echo "Opt encontrada: $OPT" || echo "Opt no encontrada: $OPT"
test -f "$NUMALG/CMakeLists.txt" && echo "NumAlg encontrado: $NUMALG" || echo "NumAlg no encontrado: $NUMALG"
if git -C "$NUMALG" rev-parse --is-inside-work-tree >/dev/null 2>&1; then
  git -C "$NUMALG" status --short --branch
  printf 'NumAlg HEAD: '
  git -C "$NUMALG" rev-parse HEAD
  printf 'NumAlg esperado: %s\n' "$EXPECTED_NUMALG"
  printf 'Diferencias sin commit:\n'
  git -C "$NUMALG" status --porcelain
else
  echo "NumAlg no tiene metadatos Git en esta ruta"
fi
printf '\n=== Candidato Opt ===\n'
grep -n '^project(vmar_opt' "$OPT/CMakeLists.txt" || true
printf 'Directorio de validación: %s\n' "$VALIDACION"
printf 'Prefijo deployment target: %s\n' "${MACOSX_DEPLOYMENT_TARGET:-no definido}"
```

**Resultado esperado:** las tres herramientas aparecen; Opt y NumAlg se encuentran; NumAlg HEAD coincide exactamente con el hash esperado y `status --porcelain` no muestra cambios. Revisa el resultado y continúa solo si coincide. Si no coincide, detén la secuencia y comparte la salida completa para ajustar rutas o revisar el pin; no reemplaces el pin por HEAD.

## 2. Preparar dependencia NumAlg fijada

Ejecutar solo después de confirmar la puerta 1. Configura, compila e instala NumAlg desde el checkout fijado. La compilación se hace en la carpeta de validación.

```bash
set -o pipefail
cmake -S "$NUMALG" -B "$VALIDACION/numalg-build-release" \
  -DCMAKE_C_COMPILER=clang \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_INSTALL_PREFIX="$VALIDACION/numalg-install" \
  -DBUILD_TESTING=OFF \
  2>&1 | tee "$VALIDACION/numalg-configure.log"
cmake --build "$VALIDACION/numalg-build-release" --target vmar_numalg --parallel 4 \
  2>&1 | tee "$VALIDACION/numalg-build.log"
cmake --install "$VALIDACION/numalg-build-release" \
  2>&1 | tee "$VALIDACION/numalg-install.log"
```

**Resultado esperado:** configuración, compilación e instalación terminan sin error y aparece `numalg-install/lib/cmake/vmar_numalg`. Si falla cualquier comando, detén la secuencia y comparte su salida.

## 3. Configurar, compilar y ejecutar CTest Release

Solo después de aprobar NumAlg:

```bash
set -o pipefail
cmake -S "$OPT" -B "$VALIDACION/opt-build-release" \
  -DCMAKE_PREFIX_PATH="$VALIDACION/numalg-install" \
  -DCMAKE_BUILD_TYPE=Release -DOPT_BUILD_TESTS=ON \
  2>&1 | tee "$VALIDACION/opt-configure-release.log"
cmake --build "$VALIDACION/opt-build-release" --parallel 4 \
  2>&1 | tee "$VALIDACION/opt-build-release.log"
ctest --test-dir "$VALIDACION/opt-build-release" --output-on-failure \
  2>&1 | tee "$VALIDACION/opt-ctest-release.log"
```

**Resultado esperado:** `100% tests passed`. Si falla, detente y comparte la salida observada.

## 4. Sanitizadores

Después de aprobar Release:

```bash
set -o pipefail
cmake -S "$OPT" -B "$VALIDACION/opt-build-sanitize" \
  -DCMAKE_PREFIX_PATH="$VALIDACION/numalg-install" \
  -DCMAKE_BUILD_TYPE=Debug -DOPT_ENABLE_SANITIZERS=ON \
  -DOPT_BUILD_TESTS=ON \
  2>&1 | tee "$VALIDACION/opt-configure-sanitize.log"
cmake --build "$VALIDACION/opt-build-sanitize" --parallel 4 \
  2>&1 | tee "$VALIDACION/opt-build-sanitize.log"
ctest --test-dir "$VALIDACION/opt-build-sanitize" --output-on-failure \
  2>&1 | tee "$VALIDACION/opt-ctest-sanitize.log"
```

**Resultado esperado:** `100% tests passed` sin diagnósticos de ASan/UBSan. Si falla, detente.

## 5. Instalar Opt y probar consumidor independiente

Después de aprobar las pruebas nativas:

```bash
set -o pipefail
cmake --install "$VALIDACION/opt-build-release" \
  --prefix "$VALIDACION/opt-install" \
  2>&1 | tee "$VALIDACION/opt-install.log"
cmake -S "$OPT/examples/installed_consumer" \
  -B "$VALIDACION/consumer-build" \
  -DCMAKE_PREFIX_PATH="$VALIDACION/opt-install;$VALIDACION/numalg-install" \
  -DCMAKE_BUILD_TYPE=Release \
  2>&1 | tee "$VALIDACION/consumer-configure.log"
cmake --build "$VALIDACION/consumer-build" --parallel 4 \
  2>&1 | tee "$VALIDACION/consumer-build.log"
"$VALIDACION/consumer-build/opt_external_consumer" \
  2>&1 | tee "$VALIDACION/consumer-run.log"
```

**Resultado esperado:** `installed Opt consumer PASS; x=[1, -1], f=3`. Si falla, detente.

## 6. Comprobación API/ABI y oráculo R

Solo después de aprobar las puertas nativas, inspecciona símbolos y ejecuta el oráculo independiente en RStudio según `docs/ORACLES.md`. En Terminal:

```bash
nm -gU "$VALIDACION/opt-install/lib/libvmar_opt.a" | grep '_vmar_opt_'
```

En RStudio, usa el bloque copiable al final de `ORACLES.md`; se espera `OPT-H01 independent R oracle PASS` con solución `(1, -1)` y `f=3`. El script no carga la biblioteca C.
