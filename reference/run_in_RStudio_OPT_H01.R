# Oráculo analítico independiente para vMAR.Opt OPT-H01.
# Este script no carga ni invoca la biblioteca C.

cat("OPT-H01 independent R oracle\n")

objetivo <- function(x) {
  0.5 * ((x[1] - 3)^2 + 2 * (x[2] + 2)^2)
}
gradiente <- function(x) {
  c(x[1] - 3, 2 * (x[2] + 2))
}
proyectar <- function(x, inferior, superior) {
  pmax(inferior, pmin(superior, x))
}
norma_gradiente_proyectado <- function(x, inferior, superior) {
  p <- proyectar(x - gradiente(x), inferior, superior)
  max(abs(p - x))
}

inferior <- c(-1, -1)
superior <- c(1, 0)
x_optimo <- proyectar(c(3, -2), inferior, superior)
f_optimo <- objetivo(x_optimo)
residuo <- norma_gradiente_proyectado(x_optimo, inferior, superior)

stopifnot(identical(as.numeric(x_optimo), c(1, -1)))
stopifnot(isTRUE(all.equal(f_optimo, 3, tolerance = 1e-14)))
stopifnot(isTRUE(all.equal(residuo, 0, tolerance = 1e-14)))

cat(sprintf("solution=[%.12g, %.12g], f=%.12g, projected_gradient_linf=%.12g\n",
            x_optimo[1], x_optimo[2], f_optimo, residuo))
cat("OPT-H01 independent R oracle PASS\n")
