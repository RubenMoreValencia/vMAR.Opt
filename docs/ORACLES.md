# Oráculos y pruebas de referencia

## Contrato C

`tests/test_opt.c` verifica dos objetivos cuadráticos: uno con solución interior sin cotas y otro cuyo minimizador queda en la frontera de una caja. También verifica error de callback, rechazo de workspace insuficiente, salida no finita y cotas invertidas. La aceptación macOS debe compilar y ejecutar esta prueba con CTest; no se declara PASS en tu máquina hasta observar la salida.

## Oráculo analítico independiente en R

`reference/run_in_RStudio_OPT_H01.R` calcula por separado el minimizador de la cuadrática separable

`f(x) = 0.5 * ((x1 - 3)^2 + 2 * (x2 + 2)^2)`

con `x1` en `[-1, 1]` y `x2` en `[-1, 0]`. El óptimo restringido es `(1, -1)`, `f=3`, con gradiente proyectado cero. El script no carga ni invoca la biblioteca C; permite contrastar el consumidor instalado con una respuesta analítica independiente.

## Límites

Estas referencias no prueban convergencia global para funciones no convexas ni cubren restricciones generales. El ejemplo es una verificación de contrato y frontera, no un benchmark de rendimiento.

## Ejecución del oráculo en RStudio

En RStudio, con directorio de trabajo en la raíz de `vMAR.Opt`, ejecuta:

```r
source("reference/run_in_RStudio_OPT_H01.R", encoding = "UTF-8")
```

La salida esperada termina en `OPT-H01 independent R oracle PASS` y reporta `solution=[1, -1], f=3, projected_gradient_linf=0`.
