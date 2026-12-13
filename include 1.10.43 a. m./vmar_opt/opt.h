#ifndef VMAR_OPT_OPT_H
#define VMAR_OPT_OPT_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Experimental C23 interface for OPT-H01. */
typedef enum {
    VMAR_OPT_OK = 0,
    VMAR_OPT_ERR_ARGUMENT = 1,
    VMAR_OPT_ERR_DIMENSION = 2,
    VMAR_OPT_ERR_CAPACITY = 3,
    VMAR_OPT_ERR_ALIAS = 4,
    VMAR_OPT_ERR_NONFINITE = 5,
    VMAR_OPT_ERR_WORKSPACE = 6,
    VMAR_OPT_ERR_CALLBACK = 7,
    VMAR_OPT_ERR_NUMERICAL = 8
} vmar_opt_status;

typedef enum {
    VMAR_OPT_TERM_NONE = 0,
    VMAR_OPT_TERM_PROJECTED_GRADIENT = 1,
    VMAR_OPT_TERM_MAX_ITERATIONS = 2,
    VMAR_OPT_TERM_LINE_SEARCH_STALLED = 3
} vmar_opt_termination;

/* Return zero on success. The callback writes one finite objective and all n
 * finite gradient entries. Nonzero return is reported as ERR_CALLBACK. */
typedef int (*vmar_opt_value_gradient_fn)(
    size_t n, const double *x, void *context, double *objective,
    double *gradient);

typedef struct {
    size_t n;
    vmar_opt_value_gradient_fn evaluate;
    void *context;
    /* Supply both arrays or neither. Bounds are finite and inclusive. */
    const double *lower_bounds;
    const double *upper_bounds;
} vmar_opt_problem;

typedef struct {
    size_t max_iterations;
    size_t max_line_search_steps;
    double projected_gradient_tolerance;
    double armijo_constant;
    double step_contraction;
    double minimum_step;
} vmar_opt_options;

typedef struct {
    vmar_opt_termination termination;
    size_t iterations;          /* Accepted projected steps. */
    size_t evaluations;         /* Objective/gradient callback calls. */
    double objective;
    double projected_gradient_linf;
    double last_step_linf;
} vmar_opt_result;

/* Required caller-owned workspace size in doubles (5*n). */
vmar_opt_status vmar_opt_workspace_required(size_t n, size_t *doubles);

/* Minimize a differentiable objective with optional finite box bounds using
 * projected gradient and Armijo backtracking. The solver does not allocate,
 * retain state, estimate derivatives, or mutate the problem/context. On an
 * API error, solution and result remain unchanged. A nonconverged algorithmic
 * stop returns VMAR_OPT_OK and is described by result->termination. */
vmar_opt_status vmar_opt_solve(
    const vmar_opt_problem *problem,
    const vmar_opt_options *options,
    const double *initial,
    double *solution,
    vmar_opt_result *result,
    double *workspace,
    size_t workspace_doubles);

const char *vmar_opt_status_string(vmar_opt_status status);

#ifdef __cplusplus
}
#endif

#endif
