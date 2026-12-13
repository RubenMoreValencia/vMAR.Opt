# vMAR.Opt

**Biblioteca de optimización del ecosistema vMAR**  
**Hito inicial: OPT-H01 — descenso proyectado con búsqueda de Armijo**  
**Estado: candidato no publicado; puertas OPT-H01 locales informadas como aprobadas**

`vMAR.Opt` inicia la familia de optimización de vMAR con un contrato pequeño y explícito para minimizar funciones diferenciables con restricciones opcionales de caja. Esta carpeta se entrega para revisión y creación manual del repositorio por su autor. No representa una publicación, etiqueta, commit ni aceptación de MP-F7.

## Alcance de OPT-H01

- Minimización de una función escalar diferenciable definida por una función de evaluación del usuario.
- Gradiente proporcionado por el usuario; no calcula derivadas automáticamente.
- Problemas sin restricciones o con cotas inferiores y superiores finitas por variable.
- Descenso de gradiente proyectado con búsqueda de retroceso y condición de Armijo.
- Dimensión `n` determinada por la instancia; el estado del algoritmo no presupone dimensión fija.
- Memoria de trabajo suministrada por quien llama; sin asignación dinámica ni estado global.
- C API en C23, paquete CMake instalable y consumidor C independiente.

La primera versión no ofrece restricciones generales, optimización multiobjetivo, Hessianos, diferenciación automática, KKT general, programación cuadrática, búsqueda combinatoria, planificación, control ni acoplamiento específico a motores físicos.

## Relación con el ecosistema

```mermaid
flowchart TD
    EQ["vMAR.EQUDIF: estados y entradas"] --> OPT["vMAR.Opt: formulación y solución de optimización"]
    NA["vMAR.NumAlg: álgebra numérica"] --> OPT
    OPT --> CT["vMAR.CtrlMov: selección de ley y tarea de control"]
    OPT --> CO["vMAR.Contact: contacto y restricciones físicas"]
    OPT --> HY["vMAR.Hybrid: modos, guardas y eventos"]
    DD["vMAR.DinDifMBody: dinámica"] -."provee modelos cuando el problema lo requiere".-> OPT
```

Las flechas representan relaciones funcionales posibles, no dependencias CMake declaradas para este hito. La única dependencia de compilación de OPT-H01 es `vMAR.NumAlg`, fijada al commit indicado en `docs/dependencies.lock`. Los demás componentes no se incorporan como requisitos.

## Inicio rápido en macOS

Después de extraer el archivo, consulta [`docs/ACEPTACION_MACOS.md`](docs/ACEPTACION_MACOS.md). La secuencia solicita primero una comprobación de rutas y commit; las fases posteriores se ejecutan solo después de revisar su salida.

## Documentos

- [`docs/SPEC_MP_F7_OPT.md`](docs/SPEC_MP_F7_OPT.md): requisitos y límites del hito.
- [`docs/API_ABI.md`](docs/API_ABI.md): contrato público, errores y convenciones.
- [`docs/ARQUITECTURA_ECOSISTEMA.md`](docs/ARQUITECTURA_ECOSISTEMA.md): responsabilidades y relaciones.
- [`docs/ORACLES.md`](docs/ORACLES.md): oráculos C y R independientes.
- [`docs/ESTADO_ACEPTACION.md`](docs/ESTADO_ACEPTACION.md): estado observado de las pruebas.
- [`docs/dependencies.lock`](docs/dependencies.lock): dependencia y pin de entrada.
- [`docs/TRACEABILITY.csv`](docs/TRACEABILITY.csv): trazabilidad de requisitos.

## Estado de publicación

Esta carpeta es una **candidata no publicada**. `0.1.0` identifica la versión candidata en los metadatos de compilación para que el paquete pueda configurarse; no afirma que exista una versión publicada o aceptada. La decisión de versión y publicación corresponde al autor después de revisar los contratos y completar las puertas nativas.
