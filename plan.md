# Dec 26–31, 2026 · MLGO register allocation priority

Target: run one training update on one C translation unit (TU). Minimum useful result: a reproducible blocker with a focused test. No MLIR or memtrace dependency.

- [ ] **Dec 26 — Isolate.** From this checkout, run `git fetch origin` then `git worktree add -b priority-smoke ../mlgo-priority origin/main`. Record both repo SHAs and Clang version. Check for MLGO development support; start a compatible build if needed.
- [ ] **Dec 27 — Log.** Write a small loop with several live accumulators and observable output. Run `clang -O3 -c sample.c -mllvm -regalloc-enable-priority-advisor=development -mllvm -regalloc-priority-training-log=priority.log -o sample.o`. Confirm nonempty decisions and a finite reward with `compiler_opt/rl/log_reader.py`.
- [ ] **Dec 28 — Test Python integration.** Build a one-TU corpus. Exercise the configured priority runner through the normal collection path. Check `compile_fn` vs `_compile_fn` and whether the selected config expects priority features (`li_size`, `stage`, `weight`) or eviction features.
- [ ] **Dec 29 — Isolate the first failure.** Save the failing command and traceback. Add a regression test and minimal fix if confirmed. If collection works, record trajectory count and baseline reward.
- [ ] **Dec 30 — Train.** Try a reduced `train_locally.py` run using `regalloc_priority/gin_configs/ppo_nn_agent.gin`. Verify one optimizer update, not just log collection. If blocked, finish the reproducer instead.
- [ ] **Dec 31 — Handoff.** Rerun from clean outputs. Prepare a short note with revisions, command, observed result, test/patch link if available, and one question. Keep personal planning files out of the PR.

January: once training works, compare one new feature against the default heuristic and the original model on held-out programs. Measure runtime separately from reward.
