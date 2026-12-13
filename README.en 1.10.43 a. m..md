# vMAR.Opt

**Optimization library for the vMAR ecosystem**  
**Implemented milestone:** OPT-H01 — projected gradient with Armijo backtracking  
**Language:** [Español](README.md) · [English](README.en.md)  
**Status:** public repository; OPT-H01 locally accepted; no release or version tag.

`vMAR.Opt` provides optimization methods for the vMAR ecosystem. Milestone OPT-H01 implements a C23 solver for minimizing a differentiable scalar objective, with or without box bounds. The caller supplies the objective and gradient; Opt manages iterations, projection, and step-size backtracking.

> The reported result covers OPT-H01 and local tests run on macOS. It does not mean that all of MP-F7 is complete or that a version has been published as a release. CMake's `0.1.0` identifier is the build version for this candidate.

## OPT-H01 capabilities

- Runtime decision dimension `n > 0` for each problem.
- Unconstrained problems or finite lower and upper bounds per variable.
- Projected gradient descent with backtracking and the Armijo condition.
- Stopping criterion based on the infinity norm of the projected gradient.
- Algorithm termination states separated from API errors: convergence, iteration limit, and stalled line search.
- Caller-owned workspace (`5*n` `double` values); no dynamic allocation or global state.
- Installable CMake package, C23 API, and external consumer example.

The objective must be differentiable and the callback must provide a consistent finite gradient. The method does not certify global optimality, check convexity, or support general constraints in this milestone.

## Position in the ecosystem

```mermaid
flowchart TD
    NUMALG["vMAR.NumAlg: vector operations"] --> OPT["vMAR.Opt: objective, bounds, and optimization method"]
    CONSUMER["Consumer: supplies objective, gradient, data, and units"] --> OPT
    EQUDIF["vMAR.EQUDIF: formalizes states and inputs"] -. "may support problem formulation" .-> CONSUMER
    DYN["vMAR.DinDifMBody: accepted dynamic models"] -. "model evaluation, when applicable" .-> CONSUMER
    OPT --> RESULT["Solution, termination, and metrics"]
    RESULT -. "possible use under a defined contract" .-> NEXT["CtrlMov, Contact, or other modules"]
```

NumAlg is the only build dependency in OPT-H01. Its pin is recorded in [`docs/dependencies.lock`](docs/dependencies.lock): commit `3f358526315363b17569ae3a00ba37a810f92695`, identified as candidate 1.3.0. It is not replaced with `HEAD` or updated automatically. EQUDIF and DinDifMBody are possible functional references, not package dependencies.

## Build and test on macOS

First install `vMAR.NumAlg` from the exact commit in the dependency lock. Set `NUMALG_PREFIX` to its install prefix, then run from the root of this repository:

```bash
NUMALG_PREFIX="/path/to/numalg-install"

cmake -S . -B build/opt-release \
  -DCMAKE_PREFIX_PATH="$NUMALG_PREFIX" \
  -DCMAKE_BUILD_TYPE=Release \
  -DOPT_BUILD_TESTS=ON
cmake --build build/opt-release --parallel 4
ctest --test-dir build/opt-release --output-on-failure
```

To build with AddressSanitizer and UndefinedBehaviorSanitizer, use a separate build directory with `-DOPT_ENABLE_SANITIZERS=ON` and `-DCMAKE_BUILD_TYPE=Debug`. The complete sequence, including installation and an external consumer, is in [`docs/ACEPTACION_MACOS.md`](docs/ACEPTACION_MACOS.md).

## Usage example

The public API is in [`include/vmar_opt/opt.h`](include/vmar_opt/opt.h). A consumer defines the objective and gradient, sets options and bounds, obtains the required workspace size, and calls `vmar_opt_solve`. See [`examples/installed_consumer/main.c`](examples/installed_consumer/main.c) for the example linked against the installed package.

Expected example output:

```text
installed Opt consumer PASS; x=[1, -1], f=3
```

For independent validation in RStudio, run this from the repository root:

```r
source("reference/run_in_RStudio_OPT_H01.R", encoding = "UTF-8")
```

The R script derives the analytical optimum independently and does not load or call the C library. OPT-H01 does not provide Python or R bindings.

## Reported local acceptance

The gates were run on macOS 15.7.9 with Apple clang 17.0.0, CMake 3.21.2, and R 4.6.0. The author reported these results on December 13, 2026:

| Gate | Result |
|---|---|
| Pinned NumAlg: Release configure, build, and install | PASS; HEAD matched the locked commit and the worktree was clean |
| Opt Release: configure, build, and CTest | PASS; 1/1 test |
| Opt Debug with ASan/UBSan and CTest | PASS; 1/1 test, no diagnostics reported |
| Install and external CMake consumer | PASS; solution `[1, -1]`, objective `3` |
| Public symbols and NumAlg loading | PASS; three `vmar_opt_*` symbols, dylib, and RPATH use the pinned prefix |
| Independent R oracle | PASS; solution `[1, -1]`, objective `3`, projected gradient `0` |
| SHA-256 manifest | PASS in the local folder after the documentation update |

See [`docs/ESTADO_ACEPTACION.md`](docs/ESTADO_ACEPTACION.md) for details, local log names, and evidence limits. Execution logs remain in the author's validation directory.

## Limits and future work

OPT-H01 does not implement general linear or nonlinear constraints, general KKT systems, multipliers, automatic differentiation, JVP/VJP, Hessians, Newton methods, multiobjective, integer/mixed-integer, combinatorial optimization, planning, control, contact, DAE solving, or ODE integration. Each capability requires its own contracts and evidence before inclusion in a later milestone.

## Documentation

- [MP-F7 / OPT-H01 specification](docs/SPEC_MP_F7_OPT.md)
- [API/ABI, errors, units, and numerical stability](docs/API_ABI.md)
- [Ecosystem architecture and responsibilities](docs/ARQUITECTURA_ECOSISTEMA.md)
- [macOS acceptance sequence](docs/ACEPTACION_MACOS.md)
- [Acceptance state and evidence](docs/ESTADO_ACEPTACION.md)
- [Oracles and tests](docs/ORACLES.md)
- [Requirement traceability](docs/TRACEABILITY.csv)
- [Dependency pin](docs/dependencies.lock)
- [vMAR scalability directive](https://github.com/RubenMoreValencia/vMAR)
- [vMAR.NumAlg repository](https://github.com/RubenMoreValencia/vMAR.NumAlg)
- [vMAR.EQUDIF repository](https://github.com/RubenMoreValencia/vMAR.EQUDIF)
