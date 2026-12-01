# Agent Handoff

## Last shipped slice — PR #7371 (#7226 VFP `_NullFlags` reader bounds)

PR #7371 merged to `main` as `cd89f090c0ee13389001b21cf8de4d8e58ab5c05`
from exact head `fb5687dfd9ae0c284aa7ac00dfa09188344e64e9`. All required
hosted checks passed, Codex's clean review receipt matched the exact head, and
there were no unresolved review threads. Issue #7226 is closed. Focused and
broader local test evidence is retained under
`/mnt/build-artifacts/copperfin/evidence/issue-7226-nullflags-short-bitmap/`.

## Active slice — `_NullFlags` descriptor ownership under #6094

Issue #6094 is open, repository-owner-authored, and `agent-approved`. Its
broader goal is a shared structural validator across parsing, inspection, and
DBF mutation paths. This bounded slice addresses the newly reproduced
`_NullFlags` descriptor collision cases: duplicate descriptors (including
disjoint spans), overlap with user-field storage, and overlap with deletion
byte 0. It must reject before any mutation write and preserve input bytes.

Worktree `/home/rich/.codex/worktrees/dbf-nullflags-layout-6094/Project-Copperfin`,
branch `fix/dbf-nullflags-layout-6094`, starts from exact
`origin/main` `cd89f090c0ee13389001b21cf8de4d8e58ab5c05`. Claude's scratch
analysis ran a fresh build of #7371 head `fb5687dfd9ae0c284aa7ac00dfa09188344e64e9`;
it found the parser keeps the last `_NullFlags` descriptor while mutation
uses the first, and accepts in-record overlap with a user field. The scratch
source/build directories were removed after confirming no process used them;
the harness and result matrices remain in Claude's `scratchpad/m/`. Agy's
read-only scope review confirms #6094 owns duplicate/overlap validation;
missing, short, and out-of-record bitmap coverage remains in #7372.

Implementation is now in progress. `null_flags_layout_error()` is shared by
full and fields-only parsing, the mutation preflight used by the direct DBF
write APIs, and staged raw-record mutation loading. Regression fixtures cover
disjoint duplicate descriptors, overlap with user data at byte 1, and overlap
with deletion byte 0. They assert detailed diagnostics and byte-for-byte
preservation across parsers, targeted/full REPLACE and APPEND, deletion,
truncate, PACK, and ZAP. The focused `test_dbf_null_hardening` CTest passes on
GNU 15.2 Release. Running the same new test source against unchanged merge
base `cd89f090c0ee13389001b21cf8de4d8e58ab5c05` failed 127 assertions across
the three malformed layouts; after the fix, all six focused DBF, inspector,
localization, and locale-ledger CTests pass. Changelog validation passes too.
Exact commands, frozen input hashes, build output, and pass/fail logs are under
`/mnt/build-artifacts/copperfin/evidence/issue-6094-nullflags-ownership/`.

## Active pull request — #7373

PR #7373 is open from `fix/dbf-nullflags-layout-6094`. Its initial head
`bfda278126264ac39faed93d5ed179c27cbc7e65` has an `@codex review` request in
progress and required hosted checks running. The next handoff-only commit will
change the exact head, so re-request Codex review and use only checks/review
evidence tied to the new head. Do not merge until the exact-head authorized
review is clean, all required checks pass, and all review conversations are
resolved. The PR intentionally does not close #6094.

## Deferred admitted issues

- #7235: reject `_NullFlags` capacity overflow before any create/rewrite I/O;
  agy reproduced silent NULL loss and existing DBF/FPT overwrites at 2,041
  nullable fields on `origin/main` `3f1051abcb04ad16b118aa90498e73eff253655f`.
- #7372: reject missing, short, and out-of-record bitmaps at direct mutation
  boundaries; direct `TABLEUPDATE` corruption on main and parser bypass are
  documented in the live issue.
- #7282: defer until a fresh exact failure or owner steering; prior Windows
  audit-append intermittency did not reproduce.

## Next action

At the next scheduled check-in, inspect #7373's live exact head, required
checks, authorized review, review comments and conversations. The handoff
update changes the head, so require fresh review and CI evidence for that
commit. Resolve any actionable feedback, then merge only after the exact-head
review is clean, required checks are green, and all conversations are
resolved. Keep #6094 open for general field-overlap types and any remaining
mutation paths until those acceptance criteria have their own evidence.
#7235 and #7372 remain separate.
