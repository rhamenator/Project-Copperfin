# Agent Handoff

## Last shipped slice — PR #7367 (#7351 CDX/index FIFO admission)

PR #7367 merged to `main` as `c07389d685bccc21c2a31759ec6d1f43a611fcf3`
from exact PR head `5bbe6c662199881f1cce181689cb651191489f41`. The exact-head
Codex review reported no major issues, every required hosted check passed, and
there were no review threads. Issue #7351 is now closed. The change routes the
CDX/index file APIs through the shared handle-bound regular-file reader and
adds regressions for regular, missing, malformed, direct FIFO, symlink-to-FIFO,
and replaced-path cases.

Focused GNU 15.2 Release verification passed six CTests plus the native
isolation contract; all 291 changelog fragments validated. Retained rebase
logs, exact heads, patch, and hashes are under
`/mnt/build-artifacts/copperfin/evidence/issue-7351-cdx-index-fifo/`. The
primary checkout and `origin/main` are synchronized at the merge commit.
Preserve its untracked user assets.

## Follow-up — Windows audit append intermittency (#7282)

PR #7368 merged diagnostic instrumentation at
`e91706e383f2de258318318702829a87be4ebbd6`. The original failure at PR #7367's
old head `4b64cfb7d1c6f221d85c0603b8fd0909ca68c09a` reported only a generic
append error. The rebased PR passed all Windows shards at head
`5bbe6c662199881f1cce181689cb651191489f41`; no operation/Win32 error was
emitted because the intermittent failure did not recur. Root cause and
reliability are therefore not established. Keep owner-authored issue #7282
OPEN and `agent-approved`; preserve evidence under
`/mnt/build-artifacts/copperfin/evidence/issue-7282-audit-concurrency/`.

## Active slice — VFP9 repeat SCAN after EOF (#7358)

Implementing the owner-approved core-runtime issue #7358 from exact
`origin/main` base `91f97a070808dce78e9502c12210321eed375d5d` in dedicated
worktree `/home/rich/.codex/worktrees/prg-scan-reset-from-eof-7358/Project-Copperfin`,
branch `fix/prg-scan-reset-from-eof-7358`. The regression copies the frozen
VFP9 fixture to a temporary directory and asserts the native same-order
repeat, order-switch repeat, EOF state, and `GO TOP` control. The public-main
baseline emitted no rows for both repeat scans; the runtime now starts an
unbounded, unfiltered EOF scan at the top of the active order. Explicit
`FOR`/`WHILE` scopes and active filters retain their previous start behavior.

Focused GNU 15.2 Release `test_prg_engine_seek_index` passed, as did related
CTest coverage for ordered iteration, relations, control flow, SQL cursor
seek/order, and table mutation (6/6 total). The test initially had an incorrect
ascending expectation; it was corrected against the retained VFP9 capture
before the fix was applied. Frozen input hashes, baseline failure, post-fix
results, and commands are retained at
`/mnt/build-artifacts/copperfin/evidence/issue-7358-repeat-scan/`. External
Release build: `/mnt/build-artifacts/copperfin/builds/prg-scan-reset-7358`.
No VM is required for this slice; the native VFP9 replay is already retained.
The focused clean Release build/verification took about 32 minutes wall clock
with two build jobs; local I/O pressure remained low and the build stayed on
the Kingston artifact volume.

PR #7370 carries this slice against `main`; the product implementation commit
is `5f999e0ad1afdc8f1325ef6d4aa099613f7bc5d0`. Derive its current state and
exact head, checks, review submissions, and unresolved conversations from live
GitHub metadata every turn. Review and check evidence is valid only for the
exact current PR head. If no Codex review request/report is tied to that head,
request `@codex review`; if no GitHub response arrives by a scheduled turn, use
the owner-authorized local Codex fallback and tie its report to the same SHA.
Do not claim #6334 or #6413 is closed by this work.

At exact review head `8981a57f9028f344a4e273e50d916a1cdc1c20f5`, Codex found
that `SCAN NEXT 1` and `SCAN RECORD 1` were also restarting at EOF because the
parser preserved only REST scope metadata. The branch now preserves explicit
scope kind/value, and regression coverage confirms EOF-bounded scans cannot
replay a mutating body over the full table. The focused Release target passes
with this correction. Check the current PR head to determine whether the fix is
pushed, the exact-head review has been refreshed, and the review conversation
is resolved; GitHub metadata is authoritative for those states.

Next: at the scheduled cadence derive PR #7370's exact current head, review,
conversation, and check state from GitHub. Do not poll between turns. Address
any remaining actionable findings on the same slice. Merge only after clean
authorized exact-head review, all required checks pass, and all review
conversations are resolved. Once merged, synchronize the primary checkout and
select the next live admitted issue by dependency reach.

## Current objective — dependency-first issue work

Continue owner-authorized issues by downstream reach and dependency. Read the
live roadmap and admitted GitHub metadata at each selection point; do not treat
historical issue numbers below or in old snapshots as active work. The scheduled
heartbeat remains at a 45-minute cadence. Use dedicated worktrees from current
`origin/main`, preserve unrelated branches/worktrees/evidence, and avoid VM use
unless hosted verification cannot answer the question.

## Next action

Continue PR #7370 from its latest exact head and derive its state live. Once it
is merged and the primary checkout is synchronized, revalidate the Windows
concurrency follow-up (#7282) and inspect live admitted issues against the
dependency roadmap before selecting the next highest-reach eligible slice.
The scheduled automation remains at its 45-minute cadence and its prompt
contains no static issue or PR queue.
