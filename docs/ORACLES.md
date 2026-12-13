# Oráculos y pruebas de referencia

## Contrato C

`tests/test_opt.c` verifica dos objetivos cuadráticos: uno con solución interior sin cotas y otro cuyo minimizador queda en la frontera de una caja. También verifica error de callback, rechazo de workspace insuficiente, salida no finita y cotas invertidas. El autor ejecutó el contrato con Apple clang 17 en macOS: CTest informó `1/1` y `100% tests passed`, tanto en Release como con ASan/UBSan. La salida registrada está en `docs/ESTADO_ACEPTACION.md`.

La prueba actual no ejercita directamente los estados `VMAR_OPT_TERM_MAX_ITERATIONS` ni `VMAR_OPT_TERM_LINE_SEARCH_STALLED`; no se deben considerar cubiertos por el PASS de CTest.

## Oráculo analítico independiente en R

`reference/run_in_RStudio_OPT_H01.R` calcula por separado el minimizador de la cuadrática separable

`f(x) = 0.5 * ((x1 - 3)^2 + 2 * (x2 + 2)^2)`

con `x1` en `[-1, 1]` y `x2` en `[-1, 0]`. El óptimo restringido es `(1, -1)`, `f=3`, con gradiente proyectado cero. El script no carga ni invoca la biblioteca C; contrasta el consumidor instalado con una respuesta analítica independiente.

El autor ejecutó el script en RStudio y observó `OPT-H01 independent R oracle PASS`, con solución `[1, -1]`, objetivo `3` y norma infinito del gradiente proyectado `0`.

## Límites

Estas referencias no prueban convergencia global para funciones no convexas ni cubren restricciones generales. El ejemplo es una verificación de contrato y frontera, no un benchmark de rendimiento.

## Ejecución del oráculo en RStudio

En RStudio, con directorio de trabajo en la raíz de `vMAR.Opt`, ejecuta:

```r
source("reference/run_in_RStudio_OPT_H01.R", encoding = "UTF-8")
```

La salida esperada termina en `OPT-H01 independent R oracle PASS` y reporta `solution=[1, -1], f=3, projected_gradient_linf=0`.
