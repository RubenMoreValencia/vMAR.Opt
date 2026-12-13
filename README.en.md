# vMAR.Opt

**Optimization library for the vMAR ecosystem**  
**Initial milestone: OPT-H01 — projected gradient with Armijo backtracking**  
**Status: unpublished candidate; OPT-H01 local gates reported as passed**

`vMAR.Opt` starts the vMAR optimization family with a small, explicit contract for minimizing differentiable functions with optional box constraints. This folder is provided for review and manual repository creation by its author. It is not a release, tag, commit, or MP-F7 acceptance claim.

## OPT-H01 scope

- Minimize a user-evaluated differentiable scalar objective.
- The caller supplies the gradient; no automatic differentiation is performed.
- Unconstrained problems or finite lower and upper bounds for each variable.
- Projected gradient descent with backtracking and the Armijo condition.
- Runtime dimension `n`; no fixed state dimension is assumed.
- Caller-owned workspace; no dynamic allocation or global state.
- C23 API, installable CMake package, and independent C consumer.

General constraints, multiobjective optimization, Hessians, automatic differentiation, general KKT systems, quadratic programming, combinatorial search, planning, control, and physics-engine coupling are outside this milestone.

See [`docs/SPEC_MP_F7_OPT.md`](docs/SPEC_MP_F7_OPT.md), [`docs/API_ABI.md`](docs/API_ABI.md), and [`docs/ACEPTACION_MACOS.md`](docs/ACEPTACION_MACOS.md).

`0.1.0` is a build-time candidate identifier only. The folder remains unpublished until its author reviews and accepts it.
