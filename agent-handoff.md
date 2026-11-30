# Agent Handoff

## Last shipped slice — PR #7370 (#7358 repeat SCAN at EOF)

PR #7370 merged to `main` as `3f1051abcb04ad16b118aa90498e73eff253655f`.
Issue #7358 was closed after exact-head Codex review, resolved review
conversation, green required hosted checks, and focused six-test GNU 15.2
Release verification. Retained evidence is under
`/mnt/build-artifacts/copperfin/evidence/issue-7358-repeat-scan/`. The primary
checkout was synchronized to `origin/main` at that merge commit; its untracked
user assets remain preserved.

## Deferred follow-up — Windows audit concurrency (#7282)

Live metadata confirms #7282 remains open, owner-authored, and
`agent-approved`. Its latest owner comment says the unchanged failed-shard
retry passed, while a full three-shard retry was still needed to produce one
complete evidence set. No reproducible append failure or root cause is
recorded. Defer implementation until a fresh exact failure or owner direction;
keep its retained evidence under
`/mnt/build-artifacts/copperfin/evidence/issue-7282-audit-concurrency/`.

## Active slice — malformed VFP `_NullFlags` bitmap (#7226)

Selected from live owner-authored, open, `agent-approved` issue #7226 after
revalidating #7282 and reviewing the dependency-first roadmap. It is a P1
silent data-corruption defect in the shared DBF reader: a short hidden bitmap
currently converts unrepresented NULL bits to ordinary values. This parser
feeds runtime, schema inspection, mutation, and interchange consumers. The
closely related writer-capacity defect #7235 remains a separate follow-up; do
not mix it into this slice.

Worktree `/home/rich/.codex/worktrees/dbf-nullflags-short-bitmap-7226/Project-Copperfin`,
branch `fix/dbf-nullflags-short-bitmap-7226`, was created from exact
`origin/main` `3f1051abcb04ad16b118aa90498e73eff253655f`. Regression coverage was
added first, including valid 8/9/16/17-field controls and malformed
short-bitmap/out-of-record cases for both full-table and fields-only parsing.
The unchanged production parser failed ten rejection assertions; after the
VFP-only descriptor validation and localized diagnostic, the focused test
passes. Seven related DBF/import/mutation/relation tests pass, as do the
localization catalog and installation-contract tests. Exact commands and
results are retained under
`/mnt/build-artifacts/copperfin/evidence/issue-7226-nullflags-short-bitmap/`.
The supplemental requirement row is `RQ-CF-DBF-NULLFLAGS-STRUCTURE-001`, linked
to `RQ-CF-PRG-059` and `HZ-data-corruption-01`; no malformed-file VFP9 behavior
is claimed. Keep #7235 separate.

## Active PR — malformed VFP `_NullFlags` bitmap (#7226)

PR #7371 is open against `main` and closes owner-approved issue #7226. The
implementation commit is `dea02262566d0fdd8ad7a04b60d0e495370a329e`; retained
baseline and post-fix evidence is at
`/mnt/build-artifacts/copperfin/evidence/issue-7226-nullflags-short-bitmap/`.
The prior exact PR head `4bc9ecde4ca10edc825e759fb299b64d8eb55582` received a
read-only local Codex adversarial review with no actionable findings. GitHub
checks on that prior head had passed initial gates and the native/platform
matrix, installer, sanitizer and stress checks were still pending. Since this
handoff refresh changes the PR head, review/check evidence must be revalidated
on the resulting head.

## Next action

Commit and push this handoff refresh, request `@codex review` on the resulting
exact PR head, and use a local Codex review on that exact head if GitHub does not
respond by the next scheduled check. Do not poll between turns. At the next
scheduled run, derive current review, conversations and checks from live GitHub
state. Merge only with a clean authorized exact-head review, all required
checks green and all review conversations resolved. Keep #7282 deferred until
its stated re-entry condition is met.
