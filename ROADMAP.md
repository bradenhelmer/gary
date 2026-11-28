# gary roadmap

Pipeline: frontend → sema → SSA IR → mid-end passes → PTX backend →
CUDA driver JIT → benchmarks on sm_89.

Each milestone exits with a demoable state and a `docs/devlog/` post.
Effort is sequenced, not dated — no calendar commitments.

## M0 — Bootstrap (complete)

- CMake + Ninja + C++23 build, ASan on by default, clang-format target,
  hand-rolled assert test harness with a `test` custom target.
- `docs/spec-v0.md` frozen: tokens, grammar, typing rules, semantics notes.
- Devlog #0 written.

Exit: green build + tests; spec committed; devlog live. ✓

## M1 — Frontend (in progress)

- Hand-written lexer: clang-style token enum, `string_view` payloads,
  transparent keyword lookup, line/col locations. (done, tested)
- Arena allocator for AST nodes.
- Recursive-descent parser **with error recovery** — multiple errors per
  file, recovery points at statement/parameter boundaries; no die-on-first.
- Diagnostics with source spans; error quality is a design goal of the
  language, not an afterthought.
- `.gary` test corpus grows with every feature.

Exit: `--emit-ast` prints a parseable dump of the whole corpus;
parse → print → re-parse is structure-identical; a crafted ≥3-error file
reports all errors without aborting; fuzzer over the parser finds no crashes.

## M2 — Sema + SSA IR + verifier

- Type checking: scalar/array arithmetic discipline, `map`/`reduce` typing
  (body type → result type; `reduce` acc typing), builtin signatures,
  arrays-not-first-class enforcement.
- SSA construction from the AST: dominance, dominance frontiers, phi
  placement, renaming. Combinator bodies become regions with
  index/accumulator parameters.
- IR printer (text form is the review/debug surface) and a **structural
  verifier from day one** — malformed IR is a failed check, never UB.
- Crafted-bad-IR fixtures (≥20) must be rejected.

Exit: full corpus lowers to SSA text; verifier rejects every bad fixture;
devlog post on SSA construction.

## M3 — Mid-end passes + pass manager

- Pass manager: ordered pipeline, dependencies, analysis invalidation —
  hand-rolled analog of the well-known frameworks, built small first.
- Passes in order of value: constant folding, SCCP, DCE (mark-sweep from
  side-effect roots), GVN, LICM. Each pass lands with before/after IR
  fixtures. Idempotence and monotonicity checks run in the default pipeline.

Exit: per-pass IR dumps via CLI flag; pipeline verifies idempotent on the
corpus; devlog post on pass-manager design.

## M4 — PTX backend + driver JIT (GPU-first checkpoint)

- Lowering of SSA to kernel form: `map` → one thread per index, `reduce`
  → sequential fold per thread; shared-memory staging; textual PTX printer
  (PTX ISA version pinned in the emitter).
- CUDA driver runtime: context, `cuModuleLoadDataEx` on generated PTX,
  launch configuration, host/device buffers, error plumbing.
- Occupancy-oriented register capping (honest framing: the driver does
  final allocation; this pass shapes pressure).
- Differential testing comes online and never stops: same program runs on
  the CPU reference executor and the GPU, results compared with tolerance,
  on the whole corpus.

Exit: `saxpy`, `dot`, and an elementwise composite numerically correct on
the 4070S; PTX dump readable; devlog post: first light on the GPU.

**GPU-first rule:** this milestone is the scope guard for everything before
it. If the schedule slips, the frontend shrinks — the GPU payoff never
moves later.

## M5 — Performance, numerically honest

- GEMM via flat arrays + combinator layering (`map(i in 0..n*m)` + inner
  `reduce`): naive → shared-memory tiled → register-blocked; work
  distribution tuning. Secondary targets: stencil/1D sweeps.
- Benchmark harness vs cuBLAS: fixed methodology (N ∈ {512…4096}, warmup,
  median-of-K, FLOP/s and % of cuBLAS), reported with roofline context.

Exit: committed benchmark table + honest write-up (what cuBLAS does that
gary doesn't yet); target ≥50% of cuBLAS fp32 GEMM at large N as the
headline, >70% stretch. Devlog post: the benchmark story.

## M6 — One differentiator (choose exactly one at entry)

- (a) Reverse-mode automatic differentiation as a compiler pass over the
  SSA IR (the hardest correctness story; verified against finite differences).
- (b) Schedule annotations (tile/fuse/unroll knobs in source) with measured
  deltas.
- (c) MLIR-comparison backend: alternative lowering of the same IR into
  MLIR for one honest comparison post. (The only sanctioned MLIR contact —
  comparison, never foundation.)

Default lean: (a). Decide at milestone entry.

## Post-M6 (open ideas, not commitments)

- CPU x86-64 JIT backend (makes register allocation real rather than
  pressure shaping).
- `let` bindings in combinator bodies; multi-D types with strides/views;
  nested-`map` scheduling.

## Cut order (decided in calm, applied in crisis)

When time pressure hits, cut from the top and never re-litigate:

1. M6 differentiator
2. Extra optimization passes (GVN, fusion beyond elementwise)
3. Language niceties (more types, sugar)
4. CPU JIT backend
5. Never cut: lexer → parser → sema → SSA → fold/DCE → PTX → driver-run →
   differential-verify loop, and the benchmark story.
