# API/ABI de vMAR.Opt — OPT-H01

## Convenciones

- Lenguaje: interfaz C23; los tipos públicos tienen prefijo `vmar_opt_`.
- Dimensiones: conteo de variables `n > 0`; vectores contiguos de `double` y stride 1.
- Unidades: Opt no asigna unidades físicas. Objetivo, variables y gradiente deben usar un sistema dimensional coherente proporcionado por el consumidor.
- Cotas: opcionales. Si una se proporciona, ambas son requeridas; valores finitos inclusivos y `lower[i] <= upper[i]`.
- Tolerancia: `projected_gradient_tolerance >= 0`, absoluta en la norma infinito del gradiente proyectado; debe escalarse según las unidades del problema.
- Defaults: no se fijan ocultamente. Quien llama debe inicializar todos los campos de `vmar_opt_options`.
- Memoria: workspace externo de `5*n` doubles; API sin asignación dinámica y sin estado global.
- Reentrancia: cada llamada usa su propio problema, contexto y workspace. La biblioteca no serializa callbacks ni protege el contexto del usuario.

## Contrato de callback

`evaluate(n, x, context, &f, gradient)` devuelve cero si escribió un objetivo finito y `n` entradas finitas de gradiente; cualquier retorno distinto de cero produce `VMAR_OPT_ERR_CALLBACK`. El callback no debe conservar punteros temporales ni escribir fuera de las salidas indicadas. No debe modificar el vector `x`. La biblioteca no puede inspeccionar ni validar el significado matemático del gradiente.

## Salidas y terminación

Los errores de API devuelven un código `VMAR_OPT_ERR_*` y dejan `solution` y `result` sin cambios. El workspace sí puede haberse escrito. Si la API devuelve `VMAR_OPT_OK`, se escriben la última solución evaluada y métricas, y `termination` explica el resultado del algoritmo:

- `VMAR_OPT_TERM_PROJECTED_GRADIENT`: norma proyectada menor o igual a la tolerancia.
- `VMAR_OPT_TERM_MAX_ITERATIONS`: alcanzó el máximo antes de converger.
- `VMAR_OPT_TERM_LINE_SEARCH_STALLED`: no encontró paso aceptable dentro del presupuesto/umbral.

Los dos últimos casos no son errores de interfaz; el llamador debe inspeccionar `termination`.

## Errores

| Código | Significado |
|---|---|
| `VMAR_OPT_ERR_ARGUMENT` | Puntero obligatorio nulo, opciones inválidas o cotas incoherentes. |
| `VMAR_OPT_ERR_DIMENSION` | `n == 0`. |
| `VMAR_OPT_ERR_CAPACITY` | El tamaño requerido excede `size_t`. |
| `VMAR_OPT_ERR_ALIAS` | Solución, resultado, entrada o workspace se solapan en combinaciones prohibidas. |
| `VMAR_OPT_ERR_NONFINITE` | Entrada o salida del callback no finita. |
| `VMAR_OPT_ERR_WORKSPACE` | Workspace menor que `5*n` doubles. |
| `VMAR_OPT_ERR_CALLBACK` | Callback informó fallo. |
| `VMAR_OPT_ERR_NUMERICAL` | Operación numérica de NumAlg o paso interno no finito. |

## Estabilidad y compatibilidad

OPT-H01 es experimental. El nombre de biblioteca estática es `vmar_opt`; el target CMake exportado es `vmar::vmar_opt` y el alias de construcción es `vmar::opt`. Los símbolos ABI públicos usan el prefijo `vmar_opt_`. Cambios incompatibles antes de la primera aceptación pueden requerir cambiar la versión candidata; no se promete compatibilidad ABI entre candidatos.

La rutina no impone escalado, precondicionamiento ni tolerancia relativa. La estabilidad depende del condicionamiento del objetivo, escalas de variables y calidad del gradiente del callback. Se recomienda normalizar escalas en el modelo que llama y auditar resultados con un oráculo independiente.
