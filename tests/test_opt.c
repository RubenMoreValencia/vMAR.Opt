#include "vmar_opt/opt.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    double target[2];
    double weight[2];
    int fail;
    int nonfinite;
} quadratic_context;

static int quadratic(size_t n, const double *x, void *opaque, double *f,
                     double *g) {
    quadratic_context *ctx = opaque;
    if (ctx->fail) return 1;
    if (n != 2) return 1;
    double f_local = 0.0;
    for (size_t i = 0; i < n; ++i) {
        double d = x[i] - ctx->target[i];
        f_local += 0.5 * ctx->weight[i] * d * d;
        g[i] = ctx->weight[i] * d;
    }
    *f = ctx->nonfinite ? NAN : f_local;
    return 0;
}

static int solve_case(const double *lower, const double *upper,
                      const double initial[2], const double expected[2]) {
    quadratic_context ctx = {.target = {3.0, -2.0}, .weight = {1.0, 2.0}};
    vmar_opt_problem p = {.n = 2, .evaluate = quadratic, .context = &ctx,
                          .lower_bounds = lower, .upper_bounds = upper};
    vmar_opt_options o = {.max_iterations = 1000,
                          .max_line_search_steps = 40,
                          .projected_gradient_tolerance = 1e-9,
                          .armijo_constant = 1e-4,
                          .step_contraction = 0.5,
                          .minimum_step = 1e-12};
    double x[2] = {-77.0, -77.0};
    double work[10];
    vmar_opt_result result;
    if (vmar_opt_solve(&p, &o, initial, x, &result, work, 10) != VMAR_OPT_OK)
        return 0;
    return result.termination == VMAR_OPT_TERM_PROJECTED_GRADIENT &&
           fabs(x[0] - expected[0]) < 1e-7 &&
           fabs(x[1] - expected[1]) < 1e-7 &&
           result.projected_gradient_linf <= o.projected_gradient_tolerance &&
           result.evaluations > 0;
}

int main(void) {
    const double start[2] = {8.0, 6.0};
    const double unconstrained_expected[2] = {3.0, -2.0};
    if (!solve_case(NULL, NULL, start, unconstrained_expected)) return 1;

    const double lower[2] = {-1.0, -1.0};
    const double upper[2] = {1.0, 0.0};
    const double bounded_expected[2] = {1.0, -1.0};
    if (!solve_case(lower, upper, start, bounded_expected)) return 2;

    quadratic_context ctx = {.target = {3.0, -2.0}, .weight = {1.0, 2.0},
                             .fail = 1};
    vmar_opt_problem p = {.n = 2, .evaluate = quadratic, .context = &ctx,
                          .lower_bounds = NULL, .upper_bounds = NULL};
    vmar_opt_options o = {.max_iterations = 10,
                          .max_line_search_steps = 10,
                          .projected_gradient_tolerance = 1e-8,
                          .armijo_constant = 1e-4,
                          .step_contraction = 0.5,
                          .minimum_step = 1e-10};
    const double x0[2] = {0.0, 0.0};
    double x[2] = {91.0, 92.0};
    const double before[2] = {91.0, 92.0};
    double work[10];
    vmar_opt_result result = {.iterations = 1234};
    if (vmar_opt_solve(&p, &o, x0, x, &result, work, 10) !=
            VMAR_OPT_ERR_CALLBACK ||
        memcmp(x, before, sizeof(x)) != 0 || result.iterations != 1234)
        return 3;

    ctx.fail = 0;
    if (vmar_opt_solve(&p, &o, x0, x, &result, work, 9) !=
            VMAR_OPT_ERR_WORKSPACE ||
        memcmp(x, before, sizeof(x)) != 0 || result.iterations != 1234)
        return 4;

    ctx.nonfinite = 1;
    if (vmar_opt_solve(&p, &o, x0, x, &result, work, 10) !=
            VMAR_OPT_ERR_NONFINITE ||
        memcmp(x, before, sizeof(x)) != 0 || result.iterations != 1234)
        return 5;

    size_t required = 0;
    if (vmar_opt_workspace_required(2, &required) != VMAR_OPT_OK ||
        required != 10 ||
        vmar_opt_workspace_required(0, &required) != VMAR_OPT_ERR_DIMENSION)
        return 6;

    const double reversed_lower[2] = {1.0, 0.0};
    const double reversed_upper[2] = {0.0, 1.0};
    p.lower_bounds = reversed_lower;
    p.upper_bounds = reversed_upper;
    ctx.nonfinite = 0;
    if (vmar_opt_solve(&p, &o, x0, x, &result, work, 10) !=
        VMAR_OPT_ERR_ARGUMENT) return 7;

    puts("vMAR.Opt OPT-H01 contracts: PASS");
    return 0;
}
