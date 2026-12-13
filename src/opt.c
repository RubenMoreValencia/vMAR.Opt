#include "vmar_opt/opt.h"

#include <vmar_numalg/vector.h>

#include <math.h>
#include <stdint.h>
#include <string.h>

static int finite_vector(const double *x, size_t n) {
    for (size_t i = 0; i < n; ++i) if (!isfinite(x[i])) return 0;
    return 1;
}

static int byte_range(const void *p, size_t count, size_t width,
                      uintptr_t *begin, uintptr_t *end) {
    if (p == NULL || width == 0 || count > SIZE_MAX / width) return 0;
    size_t bytes = count * width;
    uintptr_t b = (uintptr_t)p;
    if (bytes > UINTPTR_MAX - b) return 0;
    *begin = b;
    *end = b + bytes;
    return 1;
}

static int ranges_overlap(const void *a, size_t an, const void *b, size_t bn) {
    uintptr_t ab, ae, bb, be;
    if (!byte_range(a, an, 1, &ab, &ae) ||
        !byte_range(b, bn, 1, &bb, &be)) return 1;
    return ab < be && bb < ae;
}

static double project_component(double x, const vmar_opt_problem *p,
                                size_t i) {
    if (p->lower_bounds != NULL) {
        if (x < p->lower_bounds[i]) x = p->lower_bounds[i];
        if (x > p->upper_bounds[i]) x = p->upper_bounds[i];
    }
    return x;
}

static vmar_na_vec na_view(const double *x, size_t n) {
    return (vmar_na_vec){.data = x, .length = n, .stride = 1, .capacity = n};
}

static vmar_opt_status na_norm_inf(const double *x, size_t n, double *out) {
    if (vmar_na_norm_linf(na_view(x, n), out) != VMAR_NA_OK || !isfinite(*out))
        return VMAR_OPT_ERR_NUMERICAL;
    return VMAR_OPT_OK;
}

static vmar_opt_status na_dot(const double *x, const double *y, size_t n,
                              double *out) {
    if (vmar_na_dot(na_view(x, n), na_view(y, n), out) != VMAR_NA_OK ||
        !isfinite(*out)) return VMAR_OPT_ERR_NUMERICAL;
    return VMAR_OPT_OK;
}

static vmar_opt_status evaluate(const vmar_opt_problem *p, const double *x,
                                double *f, double *g) {
    if (p->evaluate(p->n, x, p->context, f, g) != 0)
        return VMAR_OPT_ERR_CALLBACK;
    if (!isfinite(*f) || !finite_vector(g, p->n))
        return VMAR_OPT_ERR_NONFINITE;
    return VMAR_OPT_OK;
}

static vmar_opt_status projected_direction(const vmar_opt_problem *p,
                                           const double *x, const double *g,
                                           double *direction, double *norm) {
    const size_t n = p->n;
    for (size_t i = 0; i < n; ++i) {
        double z = x[i] - g[i];
        if (!isfinite(z)) return VMAR_OPT_ERR_NUMERICAL;
        direction[i] = project_component(z, p, i) - x[i];
    }
    return na_norm_inf(direction, n, norm);
}

vmar_opt_status vmar_opt_workspace_required(size_t n, size_t *doubles) {
    if (doubles == NULL) return VMAR_OPT_ERR_ARGUMENT;
    if (n == 0) return VMAR_OPT_ERR_DIMENSION;
    if (n > SIZE_MAX / (5u * sizeof(double))) return VMAR_OPT_ERR_CAPACITY;
    *doubles = 5u * n;
    return VMAR_OPT_OK;
}

static vmar_opt_status validate(const vmar_opt_problem *p,
                                const vmar_opt_options *o,
                                const double *initial, double *solution,
                                vmar_opt_result *result, double *work,
                                size_t work_count, size_t *required) {
    if (p == NULL || o == NULL || initial == NULL || solution == NULL ||
        result == NULL || work == NULL || p->evaluate == NULL)
        return VMAR_OPT_ERR_ARGUMENT;
    vmar_opt_status st = vmar_opt_workspace_required(p->n, required);
    if (st != VMAR_OPT_OK) return st;
    if (work_count < *required) return VMAR_OPT_ERR_WORKSPACE;
    if ((p->lower_bounds == NULL) != (p->upper_bounds == NULL))
        return VMAR_OPT_ERR_ARGUMENT;
    if (o->max_line_search_steps == 0 ||
        !isfinite(o->projected_gradient_tolerance) ||
        o->projected_gradient_tolerance < 0.0 ||
        !isfinite(o->armijo_constant) || o->armijo_constant <= 0.0 ||
        o->armijo_constant >= 1.0 ||
        !isfinite(o->step_contraction) || o->step_contraction <= 0.0 ||
        o->step_contraction >= 1.0 || !isfinite(o->minimum_step) ||
        o->minimum_step <= 0.0 || o->minimum_step > 1.0)
        return VMAR_OPT_ERR_ARGUMENT;
    if (!finite_vector(initial, p->n)) return VMAR_OPT_ERR_NONFINITE;
    if (p->lower_bounds != NULL) {
        if (!finite_vector(p->lower_bounds, p->n) ||
            !finite_vector(p->upper_bounds, p->n))
            return VMAR_OPT_ERR_NONFINITE;
        for (size_t i = 0; i < p->n; ++i)
            if (p->lower_bounds[i] > p->upper_bounds[i])
                return VMAR_OPT_ERR_ARGUMENT;
    }

    const size_t vector_bytes = p->n * sizeof(double);
    const size_t work_bytes = *required * sizeof(double);
    if (ranges_overlap(solution, vector_bytes, initial, vector_bytes) ||
        ranges_overlap(solution, vector_bytes, work, work_bytes) ||
        ranges_overlap(initial, vector_bytes, work, work_bytes) ||
        ranges_overlap(result, sizeof(*result), solution, vector_bytes) ||
        ranges_overlap(result, sizeof(*result), initial, vector_bytes) ||
        ranges_overlap(result, sizeof(*result), work, work_bytes) ||
        ranges_overlap(solution, vector_bytes, p, sizeof(*p)) ||
        ranges_overlap(solution, vector_bytes, o, sizeof(*o)) ||
        ranges_overlap(work, work_bytes, p, sizeof(*p)) ||
        ranges_overlap(work, work_bytes, o, sizeof(*o)) ||
        ranges_overlap(result, sizeof(*result), p, sizeof(*p)) ||
        ranges_overlap(result, sizeof(*result), o, sizeof(*o)))
        return VMAR_OPT_ERR_ALIAS;
    if (p->lower_bounds != NULL &&
        (ranges_overlap(solution, vector_bytes, p->lower_bounds, vector_bytes) ||
         ranges_overlap(solution, vector_bytes, p->upper_bounds, vector_bytes) ||
         ranges_overlap(work, work_bytes, p->lower_bounds, vector_bytes) ||
         ranges_overlap(work, work_bytes, p->upper_bounds, vector_bytes) ||
         ranges_overlap(result, sizeof(*result), p->lower_bounds, vector_bytes) ||
         ranges_overlap(result, sizeof(*result), p->upper_bounds, vector_bytes)))
        return VMAR_OPT_ERR_ALIAS;
    return VMAR_OPT_OK;
}

vmar_opt_status vmar_opt_solve(const vmar_opt_problem *problem,
                               const vmar_opt_options *options,
                               const double *initial, double *solution,
                               vmar_opt_result *result, double *workspace,
                               size_t workspace_doubles) {
    size_t required = 0;
    vmar_opt_status st = validate(problem, options, initial, solution, result,
                                  workspace, workspace_doubles, &required);
    if (st != VMAR_OPT_OK) return st;

    const size_t n = problem->n;
    const size_t vector_bytes = n * sizeof(double);
    double *x = workspace;
    double *trial = workspace + n;
    double *gradient = workspace + 2u * n;
    double *trial_gradient = workspace + 3u * n;
    double *direction = workspace + 4u * n;
    for (size_t i = 0; i < n; ++i)
        x[i] = project_component(initial[i], problem, i);

    double f = 0.0;
    size_t evaluations = 0;
    st = evaluate(problem, x, &f, gradient);
    ++evaluations;
    if (st != VMAR_OPT_OK) return st;

    vmar_opt_result local = {
        .termination = VMAR_OPT_TERM_NONE,
        .iterations = 0,
        .evaluations = evaluations,
        .objective = f,
        .projected_gradient_linf = 0.0,
        .last_step_linf = 0.0
    };

    for (;;) {
        st = projected_direction(problem, x, gradient, direction,
                                 &local.projected_gradient_linf);
        if (st != VMAR_OPT_OK) return st;
        if (local.projected_gradient_linf <=
            options->projected_gradient_tolerance) {
            local.termination = VMAR_OPT_TERM_PROJECTED_GRADIENT;
            break;
        }
        if (local.iterations >= options->max_iterations) {
            local.termination = VMAR_OPT_TERM_MAX_ITERATIONS;
            break;
        }

        double alpha = 1.0;
        int accepted = 0;
        double accepted_step_linf = 0.0;
        for (size_t ls = 0; ls < options->max_line_search_steps &&
                            alpha >= options->minimum_step; ++ls) {
            for (size_t i = 0; i < n; ++i)
                trial[i] = project_component(x[i] + alpha * direction[i],
                                             problem, i);
            if (!finite_vector(trial, n)) return VMAR_OPT_ERR_NUMERICAL;

            double step_linf = 0.0;
            for (size_t i = 0; i < n; ++i) {
                trial_gradient[i] = trial[i] - x[i];
                double a = fabs(trial_gradient[i]);
                if (a > step_linf) step_linf = a;
            }
            if (step_linf == 0.0) break;

            double slope = 0.0;
            st = na_dot(gradient, trial_gradient, n, &slope);
            if (st != VMAR_OPT_OK) return st;
            if (slope >= 0.0) {
                alpha *= options->step_contraction;
                continue;
            }

            double f_trial = 0.0;
            st = evaluate(problem, trial, &f_trial, trial_gradient);
            ++evaluations;
            if (st != VMAR_OPT_OK) return st;
            if (f_trial <= f + options->armijo_constant * slope) {
                accepted = 1;
                accepted_step_linf = step_linf;
                f = f_trial;
                memcpy(x, trial, vector_bytes);
                memcpy(gradient, trial_gradient, vector_bytes);
                ++local.iterations;
                break;
            }
            alpha *= options->step_contraction;
        }

        if (!accepted) {
            local.termination = VMAR_OPT_TERM_LINE_SEARCH_STALLED;
            local.evaluations = evaluations;
            break;
        }
        local.last_step_linf = accepted_step_linf;
        local.objective = f;
        local.evaluations = evaluations;
    }

    local.objective = f;
    local.evaluations = evaluations;
    memcpy(solution, x, n * sizeof(double));
    *result = local;
    return VMAR_OPT_OK;
}

const char *vmar_opt_status_string(vmar_opt_status status) {
    switch (status) {
    case VMAR_OPT_OK: return "success";
    case VMAR_OPT_ERR_ARGUMENT: return "invalid argument";
    case VMAR_OPT_ERR_DIMENSION: return "invalid dimension";
    case VMAR_OPT_ERR_CAPACITY: return "size overflow";
    case VMAR_OPT_ERR_ALIAS: return "overlapping buffers";
    case VMAR_OPT_ERR_NONFINITE: return "nonfinite input or callback output";
    case VMAR_OPT_ERR_WORKSPACE: return "insufficient workspace";
    case VMAR_OPT_ERR_CALLBACK: return "objective callback failed";
    case VMAR_OPT_ERR_NUMERICAL: return "numerical operation failed";
    default: return "unknown status";
    }
}
