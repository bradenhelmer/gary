# gary — from-scratch GPU array language

gary is a small statically-typed array language (`map`/`reduce` over index
ranges) compiled end-to-end by a from-scratch C++23 compiler: hand-written
lexer → error-recovering recursive-descent parser → SSA IR → optimization
passes → hand-rolled textual PTX, JIT-loaded via the CUDA driver API.

Zero compiler dependencies by design — no LLVM, no MLIR, no tree-sitter.
The CUDA driver API is the only external boundary (the "libc analog").
Target hardware: sm_89 (RTX 4070 Super).

Language contract: `docs/spec-v0.md`. Read it before answering anything
language-shaped; it is frozen, and its Notes/Semantics sections carry the
decisions (reserved words incl. `acc`, builtins, range semantics, i32
division rules, sequential left-fold reduction, arrays-not-first-class).

## Working mode (for AI assistants)

- The author writes all implementation code. The agent answers conceptual,
  language-design, and C++ questions, and reviews code on request.
- The agent does not write or modify implementation code, and keeps code
  blocks to illustrative fragments unless explicitly asked. Preferred answer
  style: say where the answer lives conceptually; let the author derive it.
- Answers must stay inside the spec's frozen decisions and the non-goals
  below. If a question can only be answered by changing the spec, say that
  explicitly — spec changes are versioned commits, not silent assumptions.

## Repo layout

- `include/<phase>/` headers, `src/<phase>/` definitions — one directory per
  compiler phase (`frontend/`, later `sema/`, `ir/`, `pass/`, `target/ptx/`,
  `driver/`, `exec/`); roughly one file per phase until size demands a split.
- `include/util/` — shared infrastructure (`arena.h`).
- `tools/garyc.cpp` — driver CLI.
- `docs/` — `spec-v0.md` (contract) + `devlog/` (milestone posts).
- `tests/` — `test_*.cpp` units + `.gary` source corpus in `tests/resources/`.

## Build & test

- Configure: `cmake -B build -G Ninja` (CMake ≥ 4.2, C++23, Debug + ASan).
- Build: `ninja -C build`.
- Tests: `ninja -C build test` — copies `tests/resources` → `build/resources`,
  then runs `garyc-tests`.
- Format: `ninja -C build format` (clang-format -i over src/include/tests/tools).
- clangd: `build/compile_commands.json` is exported at configure time.
- Note: sources are GLOB'd — re-run cmake when adding a new file.

## Code conventions

- Hand-rolled test harness (`tests/test_common.h`), one `test_*.cpp` per
  unit; new features land test-first (scaffold → red → green) where practical.
- Frontend tokens are a clang-style `TOK(...)` enum (`include/frontend/token_defs.h`);
  token payloads are `std::string_view` into the source buffer — copies happen
  at the earliest in the parser, never in the lexer.
- Heterogeneous (transparent) lookup for keyword maps — no transient
  `std::string` construction on lookup.
- AST nodes allocate from `include/util/arena.h`; nothing in the frontend
  per-node `new`s.
- Current error handling: `std::runtime_error` with line/col. This is
  scaffolding — the real diagnostics engine (spans, multi-error recovery)
  is part of M1 and replaces it.
- Commits: short lowercase imperative ("lexer done (i think)").

## Non-goals (do not propose until roadmap is complete or discussed with author)

- No general-purpose language features: no structs, strings, modules,
  closures in V0. No `let` until the expression trees genuinely hurt.
- No nested-`map` scheduling (parallelism nesting) — deferred to V2+.
  `reduce` inside `map` bodies is fine and is how kernels like GEMM are written.
- No nondeterministic reductions (atomics) — sequential left fold.
- No LLVM/MLIR anywhere in the core. A later MLIR *comparison* backend is
  a possible milestone-6 item, never a foundation.
- No autotuning framework, no general sparse support.

## Current status (update per session)

- **M0 — complete.** Repo, build, test harness, spec-v0, devlog #0.
- **M1 — in progress.** Lexer complete and tested (tokens, keyword lookup,
  literal validation, unknown-token errors). AST stub exists; arena has
  `allocate_bytes` done, templated `allocate<T>` pending its test. Parser
  is a stub wrapping the lexer (`printFile` only).
- **Next:** arena `allocate<T>` green → AST node definitions → recursive
  descent with multi-error recovery → `--emit-ast` round-trip on the corpus.
- Milestone definitions and exit criteria: `ROADMAP.md`.
