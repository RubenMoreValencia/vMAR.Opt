#include <vmar_opt/opt.h>

#include <math.h>
#include <stdio.h>

static int objective(size_t n, const double *x, void *context, double *f,
                     double *g) {
    (void)context;
    if (n != 2) return 1;
    double d0 = x[0] - 3.0;
    double d1 = x[1] + 2.0;
    *f = 0.5 * (d0 * d0 + 2.0 * d1 * d1);
    g[0] = d0;
    g[1] = 2.0 * d1;
    return 0;
}

int main(void) {
    const double lower[] = {-1.0, -1.0};
    const double upper[] = {1.0, 0.0};
    const double initial[] = {8.0, 6.0};
    double solution[2] = {0.0, 0.0};
    double workspace[10];
    vmar_opt_problem p = {.n = 2, .evaluate = objective, .context = NULL,
                          .lower_bounds = lower, .upper_bounds = upper};
    vmar_opt_options o = {.max_iterations = 1000,
                          .max_line_search_steps = 40,
                          .projected_gradient_tolerance = 1e-9,
                          .armijo_constant = 1e-4,
                          .step_contraction = 0.5,
                          .minimum_step = 1e-12};
    vmar_opt_result result;
    vmar_opt_status status = vmar_opt_solve(&p, &o, initial, solution,
                                            &result, workspace, 10);
    if (status != VMAR_OPT_OK ||
        result.termination != VMAR_OPT_TERM_PROJECTED_GRADIENT ||
        fabs(solution[0] - 1.0) > 1e-7 ||
        fabs(solution[1] + 1.0) > 1e-7) return 1;
    printf("installed Opt consumer PASS; x=[%.12g, %.12g], f=%.12g\n",
           solution[0], solution[1], result.objective);
    return 0;
}
