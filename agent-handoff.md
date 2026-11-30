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

## Current objective — dependency-first issue work

Continue owner-authorized issues by downstream reach and dependency. Read the
live roadmap and admitted GitHub metadata at each selection point; do not treat
historical issue numbers below or in old snapshots as active work. The scheduled
heartbeat remains at a 45-minute cadence. Use dedicated worktrees from current
`origin/main`, preserve unrelated branches/worktrees/evidence, and avoid VM use
unless hosted verification cannot answer the question.

## Next action

This refreshed handoff is in an open documentation PR from current `main`.
At the next scheduled turn, derive its exact head, review, conversations, and
checks from live GitHub state; do not poll between scheduled runs. After it
merges, revalidate the Windows concurrency follow-up, inspect live admitted
issues against the dependency roadmap, and select one highest-reach eligible
slice from current `main`. Record that slice's exact issue, branch, requirements,
evidence, and next concrete action here.
