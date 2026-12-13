# Especificación de hito — OPT-H01

## Contexto y límite de fase

El Plan Maestro y la Directiva ubican vMAR.Opt en la familia funcional de optimización. Este documento convierte en un hito verificable solo la base numérica inicial de Opt. No adelanta la aceptación de MP-F7 completo ni obliga a NumAlg, EQUDIF, Contact, Hybrid, CtrlMov u otros proveedores a ampliar sus contratos.

## Requisitos verificables

| ID | Requisito | Evidencia |
|---|---|---|
| OPT-H01-R01 | Aceptar dimensión positiva arbitraria `n` con tamaño de workspace comprobable y detección de desbordamiento. | Prueba de contrato y API pública. |
| OPT-H01-R02 | Minimizar una función escalar diferenciable con gradiente entregado por callback. | Cuadrática anisótropa sin restricciones y oráculo R. |
| OPT-H01-R03 | Permitir problema sin cotas o cotas inferiores/superiores finitas por componente. | Prueba de óptimo interior y óptimo en la frontera. |
| OPT-H01-R04 | Emplear descenso proyectado y backtracking Armijo con parámetros explícitos. | Especificación API/ABI y código fuente. |
| OPT-H01-R05 | Informar convergencia, máximo de iteraciones o búsqueda estancada separadamente de errores de API. | `vmar_opt_result.termination` y pruebas. |
| OPT-H01-R06 | No reservar memoria dinámica ni mantener estado global. | API de workspace caller-owned y revisión del código. |
| OPT-H01-R07 | Consumir primitivas algebraicas de NumAlg respetando el pin exacto. | `dependencies.lock` y paquete CMake. |
| OPT-H01-R08 | Instalar el paquete y enlazarlo desde un consumidor externo. | Puerta de consumidor nativo. |

## Hipótesis matemáticas

La rutina asume que la función es diferenciable y el gradiente que devuelve el callback corresponde a esa función. El método no verifica convexidad, continuidad del gradiente ni Lipschitzianidad. La búsqueda de Armijo busca descenso local para las iteraciones evaluadas; no certifica óptimo global, unicidad ni estabilidad frente a perturbaciones. Para cotas, se requiere un conjunto no vacío y acotado por componentes: ambos vectores deben ser finitos y cumplir `lower[i] <= upper[i]`.

El criterio de parada es la norma infinito de `P_[l,u](x - grad f(x)) - x`, con proyección identidad cuando no hay cotas. Es un criterio de estacionariedad proyectada, no una prueba general KKT.

## Fuera de alcance

- Restricciones no lineales o lineales generales, multiplicadores y KKT general.
- Diferenciación automática, JVP/VJP, Hessiano, Newton y métodos de segundo orden.
- CARE/DARE, LQR, dinámica directa/inversa o integración de EDO.
- Contacto, fricción, impulsos, complementariedad y solución DAE.
- Optimización multiobjetivo, entera/mixta, combinatoria y planificación general.
- Políticas aprendidas o dependencias obligatorias de motores especializados.

## Criterios de salida del hito

## Resultado del hito

El autor informó que las puertas locales de OPT-H01 pasaron en macOS el 13-12-2026: configuración y construcción Release, CTest, ASan/UBSan, instalación, consumidor externo, símbolos/API/ABI, oráculo R independiente y verificación SHA-256. El detalle está en [`ESTADO_ACEPTACION.md`](ESTADO_ACEPTACION.md). Este resultado corresponde a las salidas de esa máquina; no completa MP-F7 ni establece convergencia global.

La implementación de terminaciones `MAX_ITERATIONS` y `LINE_SEARCH_STALLED` está documentada, pero sus rutas aún no tienen aserciones directas en la prueba C del contrato. Esa cobertura se mantiene como trabajo pendiente dentro de OPT-H01.
