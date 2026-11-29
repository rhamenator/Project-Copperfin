# Agent Handoff

## Last shipped slice — PR #7361 (`ALIAS()` result casing)

PR #7361 merged to `main` at `8bfb6984306f059e7fc3075525f813344889d99f` (2026-11-29).
PR #7361 merged at that commit from reviewed head
`6c5c6f9e2b8745d9c85bac1801f2a8c4c46bcb47`; it matches VFP9's uppercase
`ALIAS()` result while preserving input and internal cursor spelling. All
required checks passed, including Linux, macOS, and Windows native validation;
the exact-head Codex review reported no major issues. Its retained focused
local evidence is
`/home/rich/.codex/defect-discovery/project-copperfin/probes/issue-7360-alias-casing/verification-5abfd222.txt`
(SHA-256 `398d5ff1ad0ab7a168a994a604a044de3653844776ad9792607ca343164eaa16`).

PR #7359 merged at `fb5f0b6365b4feb48a56d66013709637082b888d` and adds the
real VFP9 index fixture regression for inspector metadata, `ASCTAG`/`DESCTAG`,
descending and ascending scans, and SEEK. Its required hosted checks passed;
its PR records GNU 15.2 Release CTest 2/2. The retained VFP9 expected output is
`tests/fixtures/vfp9-index-order-recovery/vfp9-result.txt`.

PR #7357 merged at `30ba85d39d19a08233c388990301ef05dc20b6c8` as the first
#6334 `SET ORDER` validation slice. The owner has since closed #6334; do not
reopen or continue that issue without renewed direct instruction.

## Current objective — promo-video readiness

Keep work limited to video-relevant fixes and evidence until the owner resumes
the broader issue-priority task. The latest supplied promo re-record used
`30ba85d39d19a08233c388990301ef05dc20b6c8`, before PR #7361. Its report
confirmed the real-fixture index results match VFP9, but it is not evidence for
the newer `ALIAS()` result casing in current public main. Do not say the video
has been rebuilt from current main or that its capture reflects #7361.

## Next slice — #6413 multi-expression output

Issue #6413 is owner-authored, open, and carries `agent-approved`. It remains a
known video-related defect: a multi-value `?`/`??` expression can lose values
(and `SET SPACE` behavior remains in scope). The supplied video report says its
program uses one string per print line as a workaround; do not claim #6413 is
fixed. Begin by inspecting the current implementation, recovered requirements,
and tests on current main, then reproduce the VFP9 behavior before selecting a
prompt-sized fix. Check whether the owner-approved output-routing issue #6311
is a necessary implementation dependency; keep #6384 (`NULLDISPLAY`) adjacent
only where the traceable print behavior requires it. Do not broaden a PR merely
because the issues are related.

The supplied report also raised repeat-`SCAN` without `GO TOP` and `TAG(n)`
observations that it explicitly marked unverified. They are not acceptance
criteria and must not be presented as VFP9 defects without a direct VFP9 replay.

The fresh promo regression test requested in Claude's draft already overlaps
PR #7359: its fixture, traceability, inspector checks, ordered runtime scan,
and SEEK assertions are merged. Do not duplicate that test. Re-record only
after the selected fix lands on public main; build from a clean checkout and
record the exact commit and outputs. The user will decide when the video is
ready and when to resume the broader priority map.

## In-progress #6413 bounded implementation

Branch `fix/print-expression-list-6413`, based on `origin/main` at
`7308f4ef40e4dd69520b034e3a7c874c43f159f8`. The working diff parses `?` and
`??` as distinct output forms, evaluates top-level comma-separated expressions
in order with resumable evaluation across user-function calls, and carries
line/separator metadata on each output event;
`SET SPACE` uses the existing per-session state map with VFP9's documented ON
default and ON/OFF behavior; VFP9 cross-session scope is not asserted. Focused
tests cover expression order, nested/literal commas, task output reconstruction,
line continuation, SPACE delimiters, and partial-error handling. This is not
evidence of full #6413 completion; sink routing, untested output/formatting
cases, and VFP9 SET scope/save-restore semantics remain outside this slice.
Completed expression events remain when a later expression fails, while the
faulting and subsequent expressions are not emitted; VFP9 parity for that
error edge is not claimed.

PR #7364 was opened at `5f1734381d749a6ac316a2651ab2637b42a86dbd`; the prior
checkpoint was `820ef93b7b5cf191c015bd7b89bc57ce94f80851`. GitHub Codex review
comment `4731830745` on `b135cf983c7897854f5e9cfd31fffb0bd7ba9ca8` found that
bracket literals could be misread as quote/grouping syntax, hiding later
expressions. The first repair covered literals at operand starts. A second
exact-head local review found the same issue after VFP comparison `#` and
containment `$`; those operator positions are now covered too. A first test
attempt caught incorrect `.T.` expectations; these were corrected to the
runtime's established `true` spelling. The final focused Release test passed
1/1 in 10.75 seconds. Exact log:
`/mnt/build-artifacts/copperfin/builds/print-expression-list-6413/ctest-control-flow-codex-operators-fixed.log`
(SHA-256 `8255cc0035324c140aa87b831d862f7cc1c20512f759df2d884ae6f8e4b5a05b`).
The failed expectation-only run is also retained at
`ctest-control-flow-codex-operators.log` (SHA-256
`e41c10c6961d24e98bb0546a81ca01ad1208a5beb8c575a709987dde06ab82c7`).
Exact-head local Codex review of code/test commit
`8688b72b08f5161379a352dd1e6d9812a3c9167f` found no adjacent in-scope gap.
That signed code/test commit is pushed to `origin/fix/print-expression-list-6413`;
the subsequent signed handoff checkpoint was `1fcbaac956592a72bdd5f4a0dba48358d795b02f`.
The GitHub review conversation `4731830745` was answered at
`discussion_r4731896536` and is resolved. The initial hosted DCO check failed
because it requires a `Signed-off-by` identity matching the commit author
`rhamenator <rhamenator@gmail.com>`; the prior `Rich Hamilton` noreply trailer
did not satisfy that exact check. All six PR commits were re-signed with the
matching identity, preserving the commit trees. Local
`scripts/check-contributor-signoffs.py` passed all six commits against base
`7308f4ef40e4dd69520b034e3a7c874c43f159f8`. The fix was pushed at
`9527781eb6e14749fe282aaf082514eced355c52`; retained evidence is
`/mnt/build-artifacts/copperfin/builds/print-expression-list-6413/dco-signoff-remediation-2026-11-29.txt`
(SHA-256 `e43e6bc85ff1cd4a14a2565b431111c60d8eabec50724d210c558c96ec817478`). Hosted checks restarted on that head and are pending.
NEXT: at the 45-minute schedule, inspect the exact #7364 head, hosted checks,
and review status once, without polling between turns. Merge only after an
exact-head authorized review is clean, required checks are green, and all
review conversations are resolved. Once video-blocking PRs merge, do the
requested read-only deep dive of the preserved untracked files before telling
the owner the video can be rebuilt. Do not start the broad issue-priority map
before further owner steering.

## Historical handoff snapshot — ALIAS() result casing (#7360; superseded)

This snapshot is retained for investigation history only. Its open-PR status and
NEXT instructions below are stale; current status is in the compact sections
above. Do not follow the historical NEXT instructions.

## Current active slice — #7360 `ALIAS()` result casing

Continue in `/home/rich/.codex/worktrees/alias-default-case-7360/Project-Copperfin`
on `fix/alias-default-case-7360`, based on `origin/main`
`fb5f0b6365b4feb48a56d66013709637082b888d`. The owner directly authorized
video-related fixes in this session; #7360 is owner-authored and open. Do not
expand into unrelated open issues.

Installed VFP9 9.0.00.7423 returns `INDEXED_DEMO` for default
`ALIAS()` after `USE indexed_demo`, and returns `MIXED` after `USE indexed_demo
ALIAS MiXeD` and for `ALIAS('mixed')`. The exact result, reproducible capture
script, fixture, methodology, and hashes are in
`tests/fixtures/vfp9-index-order-recovery/alias-case-observation.txt`,
`alias-case-observation.ps1`, and `README.md`. Runtime changes only uppercase
the `ALIAS()` function result; internal cursor alias spelling and selection
stay on their existing paths.

Focused GNU 15.2 Release build completed for `test_prg_engine_work_areas`,
`test_prg_engine`, and `test_prg_engine_seek_index`. `test_prg_engine_work_areas`
and `test_prg_engine_seek_index` pass 2/2 after updating all changed ALIAS
expectations. `test_prg_engine` ran but its PowerShell-dependent corpus-export
case failed because the host's Snap `/snap/bin/pwsh` lacks `cap_dac_override`;
this is not a passing result and hosted CI must provide that platform check.
Build and CTest evidence are under
`/mnt/build-artifacts/copperfin/builds/alias-default-case-7360/`. `git diff
--check` passes. Signed+DCO implementation commit
`5abfd222c48ff0344c3ef68cca2c8cf67f9f230c` is pushed to PR #7361. Local Codex
review found no actionable issues on that implementation commit; evidence is
under
`/home/rich/.codex/defect-discovery/project-copperfin/probes/issue-7360-alias-casing/`.
PR #7361 is open; verify its live head before acting. Its hosted Codex review
found stale lowercase `ALIAS()` expectations in runtime-surface tests. The
stress lane on exact head `4454ddf47284e246e984dc26d890b14b1ca4f83d` exposed
eight more stale expectations in control-flow recovery and SELECT/query tests.
The interop, XML failure-recovery, control-flow recovery, and SELECT/query
checks now expect VFP9-uppercase results. The affected local CTest sets pass:
`test_prg_engine_runtime_surface_functions`, `test_prg_engine_work_areas`, and
`test_prg_engine_seek_index`, and `test_prg_engine_control_flow` (1/1).
The first runtime-surface run exposed three more stale expectations; after
correcting them the complete suite passes. The prior Snap PowerShell limitation
in `test_prg_engine` remains accurately recorded above and hosted CI is still
required. The stress failure artifact is retained under
`/home/rich/.codex/defect-discovery/project-copperfin/probes/issue-7360-alias-casing/stress-46247318919/`.

Code commits include `5abfd222c48ff0344c3ef68cca2c8cf67f9f230c`,
`4454ddf47284e246e984dc26d890b14b1ca4f83d`, and
`b938afad7ec85228a0b573e8874d37c95ceb0c32`. The review finding was resolved;
Codex then reported no major issues on `4454ddf`, before the stress lane
exposed the remaining stale test expectations. A fresh Codex review of
`b938afad7ec85228a0b573e8874d37c95ceb0c32` found one stale SQL cursor result
expectation. It now expects `SQLCUST`; `test_prg_engine_sql_cursors_mutation`
passes locally 1/1.

The correction was pushed as `160a7089d704c1d8f39a94934d2506796184858b`.
Codex review on exact head `160a7089d704c1d8f39a94934d2506796184858b` found
additional lowercase `ALIAS()` expectations in
`test_prg_engine_numeric_behavior`, including SQL cursor state, CALLFN work
areas, TAG/KEY helpers, and financial/date/array cases. The current working
tree updates only expected current-alias values to uppercase; names used as
inputs and SQL `LastCursorAlias` fields retain their existing casing. The
numeric target builds and passes 1/1 locally (14.93 seconds); evidence is in
`/home/rich/.codex/defect-discovery/project-copperfin/probes/issue-7360-alias-casing/verification-5abfd222.txt`.

The signed+DCO numeric expectation correction is pushed at
`e2a555202982cca83cdb958cd1b7894dc97bc5c9`. Fresh GitHub Codex review on that
exact head found no major issues; its receipt is comment 7254042068 after
trigger comment 7254027907. All three earlier inline review conversations are
resolved.

The exact-head macOS native-validation run 46249318437 failed
`test_prg_engine_sql_cursors_seek_and_order` with
`targeted SQL SET FILTER should preserve the selected work area`. Local
reproduction confirmed the regression is a stale assertion: this PR changes
`ALIAS()` to VFP9-uppercase results, while that assertion still expected
`sqlother`. Updated it to `SQLOTHER`; rebuilding and rerunning that exact CTest
passes 1/1. The code behavior is unchanged. `git diff --check` passes. The
remaining hosted checks must run on the new head.

NEXT: create a signed+DCO expectation-only correction, push, request fresh
Codex review on its exact head, then require the complete hosted native matrix
and all required checks green on that same head before merge. The local VFP9 VM
is shut down and the shared VM slot is released to SoundCurrent. #6334 is now
closed by the owner; do not reopen it without renewed direct instruction.
#6413 remains open and owner-authorized; reassess it after this PR completes
before considering promo work complete.



## Historical handoff snapshot — structural compound CDX tag metadata (#5620; superseded)

Continue in `/home/rich/.codex/worktrees/cdx-directory-structural-5620/Project-Copperfin`
on `fix/cdx-directory-structural-5620`, based on `origin/main`
`0f3addaae04e949b8edfc87e21ee8901d13d43eb`. Issue #5620 is owner-authored,
open, and `agent-approved`. The exact frozen VFP9 inputs are `descending.CDX`
SHA-256 `6c9a2288e99193832f365140349cc4806c325a73ea7107bab03c1e8f4eab4520`,
paired DBF `fe081cf8cdf8c462a192962763f46c0d22a477bbe2e6dcd911a5aa097bb80eab`,
and independent `indexed_demo.cdx`
`9ca9c39ab716aab76fbd2c5d1af7cd38d37a30fdd65d9df97872a38fb447e946`.

PR #7356 is open at hosted head `bd76564cc99369963747f25714c1b5b46ccdd623`
(verify the live PR head before acting). The parser recovers both retained real
VFP9 tags (`ASCTAG`/`DESCTAG`, expression `name`, ascending/descending), binds
names, headers, roots, and NUL-terminated expression spans, and preserves the
fingerprinted single-tag writer profile. The writer rejects empty,
whitespace-only, embedded-NUL, disallowed-control, and DEL key expressions
before touching either file while preserving high-bit code-page bytes.
Independent local Codex review was clean on `58d2de1e8`; reviews on `877f585b8`
and `daf1cfd` found empty-declared-FOR and unterminated-expression gaps,
respectively. Both are fixed in pushed commits `daf1cfd22295103f696fb4e2ea7234f652de8c9d`
and `bd76564cc99369963747f25714c1b5b46ccdd623`, with positive real-fixture
coverage preserving VFP9's one-byte NUL no-FOR encoding.

The exact-head review of `bd76564cc99369963747f25714c1b5b46ccdd623` found two
remaining legacy synthetic DCX generators in
`tests/test_prg_engine_database_lifecycle.cpp` and
`tests/test_runtime_host_debug_output_support.h`. They used the former
heuristic directory shape, so OPEN DATABASE would fail before those tests' own
behavior. The current uncommitted patch changes both to the existing structural
`write_synthetic_cdx` helper and adds `prg_engine_test_support.cpp` to the
runtime-host audit test target. GNU 15.2 Release built `test_vfp_assets`,
`test_prg_engine_database_lifecycle`, and `test_runtime_host_audit_stream`;
focused CTest passed 3/3 in 6.63 seconds. Changelog validation reports 281
fragments valid and `git diff --check` is clean. Retained stage evidence is
`/home/rich/.codex/defect-discovery/project-copperfin/probes/cdx-directory-structural-5620/evidence.txt`
(SHA-256 `929dc774659c12c92ca4f23276c159bb4b80673c4edbcf15967ab6115b61bc02`).
NEXT: signed+DCO commit and push; then fresh local Codex review on the exact
pushed head, update PR verification text, and require all hosted checks green
on that same head before merge. Runtime order/SCAN/SEEK behavior is not claimed;
#6334 remains queued behind this merge.

Hosted `migration (pr)` failed on `test_dbf_table` because its synthetic
two-tag CDX helper still used the old heuristic layout. The parser correctly
returned no tags for that obsolete fixture. The current working tree rewrites
only that helper as a structurally bound compact leaf; production behavior and
the expected relation-inference result are unchanged. GNU15.2 Release
`test_dbf_table` passes 1/1 after the repair, and the full focused set
(`test_vfp_assets`, `test_dbf_table`, ordered iteration, `SEEK`, numeric
behavior, localization) passes 6/6. Changelog validation reports 281
fragments valid; `git diff --check` passes. Exact review, failure, and repair
evidence is retained in
`/home/rich/.codex/defect-discovery/project-copperfin/probes/cdx-directory-structural-5620/evidence.txt`
(SHA-256 `ae8de0944f01b646c4314d8c598bbbc53429c776c87d3d1833003762f687f259`).

This is metadata recovery only; no runtime `SET ORDER`, ordered scan, or `SEEK`
claim is established. After #5620 review/merge, continue to #6334 using the
owner-requested large, varied VFP9-tested data set for prefix compression, duplicate
ties, ascending/descending order, exact/missing/boundary `SEEK`, preserving
native observations and hashes. Then #6413 print-expression aggregation. NEXT:
commit and push the migration-fixture correction, update PR #7356's verification
text, and obtain a clean local Codex review on the exact new pushed head.
Recheck hosted reviews/checks and resolve every conversation before merge.

## Last shipped slice — VFP9 CDX tag and order evidence (#7353)

PR #7353 merged at f13f960e863ea3c1860b564d057827b214864b72 from exact head
d5bb564e9e877b774da0e021b5a4caec58689d05; required checks passed, Codex
reviewed that head cleanly, and no review conversations remained. Its fixture
tests/fixtures/vfp9-index-order-recovery/ preserves a real VFP9 three-record
DBF/CDX capture, capture PRG, native ORDER()/scan/SEEK() results, hashes, and
changelog evidence. It is linked to #5618 and #6334; #5619 remains related
but this capture does not establish its expression-binding failure. The
captured VFP9 ordering is CHARLIE, BRAVO, ALPHA for DESCTAG and starts at ALPHA
for ASCTAG. Copperfin still needs a replay against this exact fixture after the
bounded #5620 descriptor-containment fix and later #6334 ordering/navigation
work. The VFP9 VM is shut down.


The following older slice records are retained as historical evidence; verify
their live issue/PR state before treating any as active work.

## Active slice — primary DBF regular-file admission (2026-11-07)

PR #7281 merged DBC catalog regular-file admission as
`19afa498a55231a4fa8bbafba29ffc327230794c`; exact reviewed head
`b5b67b9e98a5e8055a232822718011811337cffb` passed every hosted gate, issue
#7275 closed, and the dedicated worktree, branches and scratch evidence were
removed. Continue in
`/home/rich/.codex/worktrees/dbf-primary-regular-file-7273/Project-Copperfin`
on `fix/dbf-primary-regular-file-7273`, based on that merge. Under admitted
#7273, bind primary DBF table, header and fields-only reads to one opened
regular file; on POSIX, open nonblocking so direct FIFOs and symlinks resolving
to FIFOs are rejected without waiting for a writer. Preserve symlinks resolving
to regular files, ordinary table/header/fields parsing, `max_records=0`, and
PRG `USE`. DBF import, Studio and visual-asset editor callers inherit the table
parser boundary; DBT sidecar #7268 and Access LVAL #7271 remain separate.
Focused GNU15.2 Debug builds the new test, and its regular/symlink controls plus
ten watchdog-bounded direct/symlink FIFO cases pass 1/1 in 0.92s. The final
nine-test local gate (focused parser/runtime regressions, intake, signoff,
changelog and native-isolation contracts) passes 9/9 after reconfiguration;
the safety traceability contract separately passes 1/1 in 327.21s, and
`git diff --check` is clean. NEXT: commit signed+DCO, push, open a PR, request
Claude-first exact-head review, and merge only after strict-green hosted checks
and zero unresolved conversations.

## Active slice — DBC catalog regular-file admission (2026-11-07)

PR #7280 merged the BIT-family width-contract qualification as
`4281921692f1bbddc619f4b4f6da98a14d767139`; its exact reviewed head was
`ffecf7dc4d341b0b1109bd2eaf941b60fee6304f`, every hosted check passed, issue
#6874 closed, and the dedicated worktree, branches and scratch build were
removed. Continue in
`/home/rich/.codex/worktrees/dbc-catalog-fifo-7275/Project-Copperfin` on
`fix/dbc-catalog-fifo-7275`, based on that merge. Under admitted #7275, bind
DBC catalog regular-file admission and reads to one opened descriptor/handle;
on POSIX, open nonblocking so a direct FIFO or symlink-to-FIFO is rejected
before it can wait for a writer. Preserve symlink-to-regular behavior and the
valid regular DBC extraction/export controls. The shared reader audit covers
all three internal call sites; only DBC catalog loading opts into regular-file
admission so the separate memo and generic-table paths retain their prior
behavior. This slice does not close primary DBF #7273,
DBT sidecar #7268, Access LVAL #7271, or redefine symlink policy. The focused
GNU15.2 Debug target builds; the focused test, broader VFP asset suite and
issue-intake/signoff/changelog/isolation contracts pass 7/7 in 7.69s,
including a retained symlink-to-regular control and six watchdog-bounded FIFO
cases. The exact-tree safety traceability
contract passes 1/1 in 317.89s. Retained reproduction evidence is
`/home/rich/.codex/defect-discovery/project-copperfin/probes/dbc-catalog-fifo-20261107/result.md`.
PR #7281 is open. NEXT: push the bounded review corrections, obtain a clean
Claude-first exact-head review, require strict-green hosted integration, merge
and clean up.

## Active slice — BIT-family 32-bit contract qualification (2026-11-07)

PR #7279 merged the unified BIT-family table as
`43ddcaff04abc284d38914a4da9d3449b142692d`; its exact reviewed head was
`a7fcd0acdc374f1360b75a4004ec357e2e595110`, every hosted check passed, and
the dedicated worktree, branches and 565 MB scratch build were removed. Work
in `/home/rich/.codex/worktrees/bit-family-width-contract-6874/Project-Copperfin`
on `docs/bit-family-width-contract-6874`, based on that merge. Under admitted
#6874/#5611/#6776, state the existing family-wide 32-bit bit-pattern,
checked-index/count, signed-result and catchable-error contract, then qualify
the unified all-nine-function table under Clang shift/float-cast-overflow
sanitizers and audit the BIT-family dispatch/converters for `std::runtime_error`.
Do not change production behavior or expected results, decide #6873's
COPPERFIN operand range/type policy, claim mixed-type native parity, implement
binary BITNOT, or close the parent compatibility/hazard workstreams. Clang 21
with `shift`/`float-cast-overflow` sanitizers builds the unchanged Numeric
behavior target, which passes 1/1 in 61.87s with no diagnostic; the focused
BIT-family source audit finds no `std::runtime_error` path. Issue-intake,
contributor-signoff, changelog and native-isolation contracts pass 5/5 in
5.76s, and 259 changelog fragments validate. The exact-tree safety
traceability contract passes 1/1 in 312.21s. PR #7280 is open. The first two
local exact-head reviews identified and then narrowed the COPPERFIN
shift/non-shift conversion, compatibility-error and folding-arity wording;
the latest correction explicitly excludes zero-argument fold behavior. NEXT:
rerun exact-tree verification, obtain a clean exact-head Claude-first review,
require strict-green hosted integration, merge and clean up.

## Active slice — unified BIT-family mode table (2026-11-07)

PR #7277 merged the portable BITNOT slice at
`d994325c236a00e2889ecb3fb71ace7a0e5e6aa9`; its exact reviewed head was
`2095152befc86b1072e867ab528f10c190528dab`, every hosted check passed, and
the dedicated worktree, branches and scratch build were removed. Continue in
`/home/rich/.codex/worktrees/bit-family-unified-table-6875/Project-Copperfin`
on `test/bit-family-unified-table-6875`, based on that merge. Under admitted
#6875/#5611/#6776, consolidate every existing portable BIT-family expectation
into one `{function, arguments, mode, expected}` collection without changing
production behavior or any expected result. This is the final table-structure
acceptance slice for #6875 only; do not decide #6873, broaden #6874, claim
unevidenced mixed-type/native-exact64 parity, implement binary BITNOT, or close
the parent compatibility/hazard workstreams. The exact table contains 182 rows
and asserts all nine functions in both modes. The GNU15.2 Debug Numeric
behavior target builds and passes 1/1 in 64.36s. Issue-intake,
contributor-signoff, changelog and native-isolation contracts pass 5/5 in
5.52s; 258 changelog fragments validate; the safety traceability workflow
contract passes in 311.92s. NEXT: verify the exact diff, commit signed+DCO,
push, request Claude-first exact-head review, require strict-green hosted
integration, merge and clean up.

## Active slice — portable BITNOT mode table (2026-11-07)

PR #7276 merged the preceding folding-BIT slice at
`4a230c5d2e9bb97883f61cb8c53af7dd9d5a0bda`; its exact reviewed head was
`58e9b9cf3c72803e3747ccb61232ca351a770702`, every hosted check passed, and
the dedicated worktree, branch and scratch build were removed. Continue in
`/home/rich/.codex/worktrees/bitnot-mode-table-6875/Project-Copperfin` on
`test/bitnot-mode-table-6875`, based on that merge. Under admitted
#6875/#5611/#6776, expose only BITNOT in the portable two-mode Numeric table
across retained fractions, signed-32 edges, selected wide finite values and
positive/negative infinity. Preserve the existing checked converter and
detailed frozen BITNOT suite; do not change production behavior, decide #6873,
claim mixed-type/native-exact64 parity, implement binary BITNOT, or claim full
#6875 acceptance. The test table, traceability row and changelog fragment are
complete. GNU15.2 Debug builds the Numeric behavior, frozen BITNOT and
NULL-neighbor targets; all three pass in 65.83s. Issue-intake,
contributor-signoff, changelog and native-isolation contracts pass 5/5 in
5.92s; 257 changelog fragments validate; the safety traceability workflow
contract passes against the exact tree in 313.63s. NEXT: verify the exact diff,
commit signed+DCO, push, request Claude-first exact-head review, require
strict-green hosted integration, merge and clean up.

## Active slice — folding BIT arity and multi-operand table (2026-11-07)

Work in `/home/rich/.codex/worktrees/bit-fold-mode-table-6875/Project-Copperfin`
on `test/bit-fold-mode-table-6875`, based on PR #7274 merge
`d42b82d2dc2646d0f68357a38db21b69dc9bc049`. Under admitted
#6874/#6875/#5611/#6776, add one portable two-mode table for BITAND, BITOR and
BITXOR one-argument rejection, retained three-operand fractional folds, and
existing safe mixed-type preservation controls. The first frozen run exposed
that malformed one-argument calls fell through and returned the lowercase
function name. A fresh installed-VFP9 7423 probe records error 1229 for all
three calls, so the bounded production repair rejects the evidenced one operand
before unresolved-routine fallback. Do not decide #6873 operand policy, claim
native type parity for mixed-type rows, alter valid folds, or claim full
#6874/#6875 acceptance.
GNU15.2 Debug builds the changed runtime and five focused targets. The Numeric
behavior target plus BITAND/BITOR/BITXOR and NULL-neighbor suites pass 5/5 in
79.20s on the final source tree. Issue-intake, contributor-signoff, changelog and native-isolation
contracts pass 5/5 in 8.29s; 256 changelog fragments validate; the safety
traceability workflow contract passes on the final tree. The VFP9
VM is shut down. NEXT: verify diff/scope, commit signed+DCO, push, request
Claude-first exact-head review, require strict-green hosted integration, merge
and clean up.

## Active slice — shared BIT index boundary table (2026-11-07)

Work in `/home/rich/.codex/worktrees/bit-index-error-6874/Project-Copperfin`
on `fix/bit-index-error-6874`, based on PR #7272 merge
`6a781dbc6fd92ef4ea8dc77002e17892244ae033`. Under admitted
#6874/#6875/#5611/#6776, add only one portable two-mode table for
BITSET/BITCLEAR/BITTEST indexes -1, 0, 31, 31.5, 32 and positive infinity.
Preserve the existing checked implementation and detailed per-function frozen
suites. Do not decide #6873 operand policy, remove localization resources, or
claim full #6874/#6875 acceptance. GNU15.2 Debug builds the unchanged Numeric
behavior target, which passes 1/1 in 65.04s. Issue-intake,
contributor-signoff, changelog and native-isolation contracts pass 5/5 in
5.95s; the safety traceability workflow contract passes 1/1 in 312.18s. NEXT:
signed+DCO commit, push, Claude-first exact-head review, strict-green hosted
integration, merge and cleanup.

## Active slice — missing VFP9 BIT shift operand rows (2026-11-07)

Work in
`/home/rich/.codex/worktrees/bit-family-mode-table-6875/Project-Copperfin` on
`test/bit-family-mode-table-6875`, based on PR #7269 merge
`908595096e91311b1fdd20091b07c5fff208694e`. Under admitted
#6875/#5611/#6776, add only the six portable BITLSHIFT/BITRSHIFT rows that pin
the retained VFP9 operand conversions for `-2147483649`, `-4294967297`, and
`4294967296`. Do not decide #6873's unresolved COPPERFIN range policy or broaden
this slice into #6875's full nine-function table. GNU15.2 Debug builds the
unchanged Numeric behavior target, which passes 1/1 in 66.21s. Issue-intake,
contributor-signoff, changelog and native-isolation contracts pass 5/5 in
5.49s; the safety traceability workflow contract passes 1/1 in 365.76s. NEXT:
signed+DCO commit, push, Claude-first exact-head review, strict-green hosted
integration, merge and cleanup.

## Active slice — shared BIT shift conversion core (2026-11-06)

Work in
`/home/rich/.codex/worktrees/bit-shift-shared-core-6872/Project-Copperfin`
on `refactor/bit-shift-shared-core-6872`, based on PR #7267 merge
`2ca7cffb024eade4266a11e5b0968f00b242a8f7`. Under admitted
#6872/#5611/#6776, deduplicate only the identical signed conversion branch in
`bit_shift_operand` and `bit_shift_count` behind `bit_shift_argument`.
Preserve the operand's unsigned-32 projection, the count's 0..31 validation,
both numeric modes and every existing error path. The non-shift BIT converter
pair remains separate because its recovered exact-kind and nonfinite policies
differ. GNU15.2 Debug builds the unchanged Numeric behavior target, which passes
1/1 in 66.61s. Issue-intake, contributor-signoff, changelog and native-isolation
contracts pass 5/5 in 5.44s; the safety traceability workflow contract passes
in 351.14s. Structural audit finds one conversion branch shared by both shift
adapters, and `git diff --check` passes. NEXT: commit signed+DCO, push, request
Claude-first exact-head review, and merge only after hosted checks are green and
every review conversation is resolved.

## Active slice — shared non-shift BIT conversion pair (2026-11-06)

Work in
`/home/rich/.codex/worktrees/bit-family-shared-conversion-6872/Project-Copperfin`
on `refactor/bit-family-shared-conversion-6872`, based on PR #7266 merge
`5876cb9761e08a002cfa69d6977f5165639e087a`. Under admitted #6872/#5611/#6776,
replace the seven non-shift BIT operations' ten per-operation converter entry
points with one checked bit-pattern converter and one checked 0..31 index
converter. Preserve the independently recovered BITNOT nonfinite rejection and
the six siblings' explicit-VFP9 infinity-zero policy; shift helpers remain
separate because their coercion boundary differs. GNU15.2 Debug builds the
runtime and all seven targets; all seven unchanged frozen Numeric suites pass
7/7 in 44.89s. Their only source edits select the new helper names/policy; no
input, expectation or assertion changed. Issue-intake, contributor-signoff,
changelog and native-isolation contracts pass 5/5 in 5.51s; the safety
traceability workflow contract passes in 339.05s; source audit finds no old
per-operation converter definition or live call outside retained historical
fixtures; `git diff --check` passes. NEXT: record signed+DCO, push, open a PR,
request Claude-first exact-head review and merge only after strict-green hosted
gates and zero unresolved conversations.

## Active slice — remove obsolete unsafe bit converters (2026-11-06)

Work in
`/home/rich/.codex/worktrees/remove-obsolete-bitwise-converters-6871/Project-Copperfin`
on `fix/remove-obsolete-bitwise-converters-6871`, based on PR #7264 merge
`f2f94c2008521ac3280e2a88c3dc5e9257652e3e`. Under admitted #6871/#5611/#6776,
remove the now-unreferenced `bitwise_value` and `bit_position` helpers whose
unchecked `llround` conversions predate the checked per-operation bit-family
helpers. This is a dead-code safety cleanup only: active BITAND/BITOR/BITXOR/
BITNOT/BITSET/BITCLEAR/BITTEST dispatch and behavior remain unchanged. GNU
Debug builds the runtime and all seven bit-family Numeric targets; focused
tests pass 7/7 in 45.74s. Issue-intake, contributor-signoff, changelog and
native-isolation contracts pass 5/5 in 6.60s; 251 changelog fragments validate,
the live-source reference audit finds no remaining helper definition or call,
the safety-traceability workflow contract passes in 340.44s, and
`git diff --check` passes. NEXT: commit signed+DCO, push, open a PR, request
Claude-first exact-head review, require green hosted checks and zero unresolved
conversations, then merge and clean the worktree and owned `/tmp` build.

## Active slice — one-selector ListItem decimal member path (2026-11-06)

PR #7264 is open from
`/home/rich/.codex/worktrees/listitem-selector-first-member-path-7189/Project-Copperfin`
on `fix/listitem-selector-first-member-path-7189`, based on PR #7262 merge
`0f091a5497f6bc19203f27b9a8e72a563bcccb67`. This admitted #7189 sibling
keeps decimal Numeric IDs inside valid `ListItem(id)`/`ListItem[id]` member
paths while preserving two-selector behavior and non-Numeric fallthrough.
GNU and Clang each pass all four 1,032-case mode/session shards; the matrix
includes direct/nested `2.5`, `0.5`, `-0.5`, dotted Character error 1 and
Currency-route controls. Both compilers also pass the direct helper and four
116-case supplied-column preservation shards. Changelog and all five
documentation/isolation contracts pass. NEXT: push the signed+DCO exact head,
request a fresh Claude review, require hosted green and zero unresolved
conversations, then merge and clean the slice worktree.

## Active slice — PR #7238 ListItem supplied-column review repair (2026-11-03)

This section supersedes the stale retained-division "Active slice" below. Work
in `/home/rich/.codex/worktrees/listitem-column-read-5611/Project-Copperfin` on
branch `fix/listitem-column-read-5611`; PR #7238 is open. Signed+DCO product
head `736357435c33f1577425fb3637ecea1fb667c0f2` is pushed. It resolves all
old-head automated findings: property-first side-effect-free reads retain both
typed selectors; admission is limited to an ordinary existing Numeric ID on a
coherent unbound RowSourceType-zero control; fractional conversion uses a
separate exact-binary quantizer without changing ROUND; the helper test fails
on assertions; and preservation requires the invoke phase. The existing
one-selector `List` hook is explicitly protected from two-selector reads.

Focused GNU and Clang each pass the helper, four public class/mode/session
shards and the runtime-surface regression. Exact-head preservation v2 passes
all GNU/Clang baseline/fixed lanes byte-identically at SHA-256
`43db202a798d41ed3d1ec331a0835d454bf683963b3e22a5746453d47d770d53`
with zero-status audits/comparisons. Frozen-v6 broader qualification passes
131/131 for GNU in 785.22s and Clang sanitizers in 5051.29s; log/JUnit hashes
are GNU `92a1444a4a41a6736fe1b5e4c08c5264fa6e1cc5e1e87a68adae8499df73c179` /
`778e2cf4ddd7f4765c19ef608752244a794dc43c150c90e877269e80ee219cc1`
and Clang `6579d54f135544456c8157ca823a45bd31cb47f943f667894e5226247830748c` /
`de12f935906e92346aa849104f028e7e8b1291b4127a3c557544d06e7be49526`.
Ignored receipts are under `build/listitem-column-native/preservation-v2/` and
`build/listitem-column-native/broader-v6/`; failed v5 evidence remains
retained. Hosted checks on the pushed product head are green or in progress.
NEXT commit/push this documentation-only checkpoint, request Claude review on
the new exact head, require an actual clean authorized review and all hosted
checks green, then resolve fully addressed conversations and merge. No review
conversation is yet resolved.

Nov06 local Claude `/code-review` of exact head
`cfd5fbbd8103376a2ba0ac09ac95223d9fa46163` found one actionable medium
regression: the new raw-selector transport let two-selector `ItemData`,
`IndexToItemID`, and `ItemIDToIndex` calls enter one-selector property-read
routing. Fail-first public coverage reproduced the route loss. The bounded
repair requires both the typed hooks and fallback property resolvers to see no
secondary selector, preserving the legacy method route. The expanded 104-case
public shard passes all four mode/session combinations under GNU and all four
under Clang. NEXT: signed+DCO commit/push, fresh hosted checks and a clean
Claude exact-head review; then re-audit conversations and merge only if every
gate is clean.

## Active Numeric compatibility workstream — 2026-10-29

Owner resumed #5611/#6776/#7189; all remain OPEN and owner-authored. `main` is
the sole integration branch; `v1-development` is retired. Preserve #6776
per-area compatibility switches, checked conversions/allocation limits/zero/
Integer policy, and exact VFP Numeric width/decimal metadata, propagation,
conversion, and display. The ListItem supplied-column read remains pending
behind this prerequisite. Do not use a canonical-double/residual-gap shortcut.

## Last shipped slice — PR #7225

PR #7225 merged 2026-10-29T18:48:24Z as
`8d083223cf568f8bea23b9bef6e9128e66153ada`. Exact reviewed head
`96f55efd3954e111fc15ff6ec18770b5a5754c25` was signed+DCO, current with main,
green on every hosted gate, clean under the owner-authorized exact-head Codex
fallback after Claude-first acknowledgement, and had no unresolved review
conversation. Its worktree/branch are cleaned. Host-only build evidence is
preserved at canonical `build/pr7225-completed/evidence`.

The bounded build-bound Wine capture produced 1,056 records per run; both runs
were byte-identical at 1,740,734 bytes, SHA-256
`5e0ee3eb89584d634d6f53fcefe6b41f5f1d48a468aba0982d75bd3022288371`.
All 1,732 `%.*f` mismatches among 2,112 comparisons are preserved. The tracked
archive manifest SHA-256 is
`0eaa59c7174b6bb67e1e94552a37204fca8f27953d9c0c3139e963187aaf433d`.
This rejects public `%.*f` equality as a universal VFP STR digit-conversion
model without claiming an internal call or production algorithm. Do not rerun
this capture or completed broader 528-context work.

## Active slice — retained typed division precision

Worktree `/home/rich/.codex/worktrees/numeric-small-divisor-5611/Project-Copperfin`,
branch `fix/numeric-small-divisor-5611`. Pre-integration signed/DCO pushed head
`03c3a4520446765125101be7052a05bf7e6f0546`, freeze
`3b7a5163618ea92420f63b70c5cac265cdd08807`, completed ORIGINAL
`031d790abcde424ab8622833ad81bc43248f2f3e`. No PR/helper/hook.

Oct29 19:43UTC: integrated current main as signed+DCO merge `280ab08022e890f7ef168a1390da62c4294ecad7`;
the only conflict was this continuation brief. Production `src/` and `include/`
remain exactly main-identical. A fresh pressure-gated, single-job O0/g0 ORIGINAL
build completed with configure0/build0 and the exact seven tests: six unchanged
controls PASS, only `test_prg_engine_numeric_small_divisor` fails as required,
with no skip/error. Independent audit0 retains exactly 6,920 descriptor, 320
signed-zero bit, 964 display (882 core/70 literal/12 runtime), zero literal-bit/
evaluation/control failures, total8,204. Source hashes18 stayed unchanged; all
four full I/O PSI gates were0.00/0.00. Current host receipts are preserved in
ignored `build/small-divisor-original-refresh1-evidence/` with complete mismatch
console SHA `2c928c14b2b93f23c69a70e5fc4e0258718712d125d26a788435dfadcdc4d136`
and JUnit SHA `d9219f4841365556f1fb647ca4ab3038739fb70e7ed987b81ed1c01d8aa00ba2`.
Oct29 20:47UTC unused pure support/direct helper COMPLETE, still unwired.
`constant_small_divisor_intrinsic` makes only the frozen small-divisor admission
explicit while existing helpers retain their old frontier and every provenance,
zero/nonfinite/magnitude/metadata/storage/Integer rejection remains. GNU Werror,
Clang Werror ASan+UBSan+float-cast-overflow/no-recovery and registered CTest all
compile/run0:56 small-divisor roots +68 prior nonwhole roots +640 older rows and
bounded controls pass, input hashes unchanged, stderr empty, pressure0.00/0.00.
Receipts: ignored `build/small-divisor-support1/`. Recovery/requirements/changelog
updated. NEXT freeze and implement only the bounded caller/wiring delta, then run
the unchanged public SAME and broader named gates; never weaken display assertions.

Oct29 21:55UTC first bounded wiring attempt is intentionally UNCOMMITTED and the
first unchanged SAME result is preserved, not repeated or hidden. The two-file
delta only routes the existing proven constant-node path through
`constant_small_divisor_intrinsic` and updates its stale "unused" comment; no
test/expected/display code changed. Single-job rebuild0. Exact eight-test SAME
ran once: five controls/helpers pass; three gates fail. The new public gate now
has zero descriptor/bit/literal-bit/evaluation/control failures but retains
exactly 804 display mismatches. The older constant/nonwhole gates retain 20/40
now-obsolete outside-scope control failures for `5/0.5` and
`(1/3)/(1/3)`; do not weaken them silently. Full JUnit (including every
mismatch) is ignored at `build/small-divisor-same1-evidence/junit.xml`, SHA-256
`5000131c3728f00baf09276983bf2d1d733bb08bc9a14aa07e75bf509ef6288a`.
This is an actionable SAME failure: preserve the dirty two-file delta and exact
evidence. NEXT diagnose the independently required metadata-aware default
TRANSFORM consumer versus the already admitted display prerequisite, and decide
the explicit strengthening of the two superseded outside-scope assertions;
never change the frozen small-divisor display expectations to obtain a pass.

Oct29 22:55UTC bounded display diagnostic REJECTED and fully rolled back from
production. The narrow hypothesis “FIXED OFF selects value metadata decimals;
FIXED ON selects SET DECIMALS” increased the unchanged public mismatch count
from804 to826 while leaving descriptor/bit/evaluation/control failures at zero.
Every mismatch is retained at ignored
`build/small-divisor-display-diagnostic1/junit.xml`, SHA-256
`222b4c4dfebbf4b0f94c03de90f544bff0ead63c6230da7e4f5e2f813dfc8ad8`.
`src/runtime/prg_engine_string_functions.cpp` is restored byte-for-byte (no
diff); do not revive this selector shortcut or infer a formatter from metadata
alone. The active dirty production delta remains exactly the two bounded wiring
files, plus this handoff. #5611/#6776/#7189 remain owner-authored OPEN; no PR.
NEXT bounded step is offline mismatch classification against the already
retained exact digit-conversion/selected-consumer evidence before any new
formatter edit or SAME repeat. Do not rerun native/Wine evidence.

Oct30 00:00UTC bounded OFFLINE classifier COMPLETE with no product/test/native
change. A standalone GNU Werror tool replays the current pictureless formatter
over all245 admitted frozen rows x5 settings x2 FIXED and exactly reproduces
402 per-mode/804 two-mode SAME display mismatches. Classification is disjoint:
187 precision/spelling,135 same-precision digit conversion,80 zero spelling;
269 FIXED OFF/133 ON;361 core/35 literal/6 runtime; scale-vs-setting
146 equal/181 greater/75 less. Thus metadata-vs-setting precision selection
cannot solve the current gate even where scale equals setting, and the rejected
selector cannot be revived as a proxy for digit conversion. Ignored source,
binary and byte-identical report/replay are in
`build/small-divisor-display-classification1/`; report SHA-256
`06ce0469383f90b3b658f61186ebb59215f6bf1b7c5b3f798cb1405a6b04eb71`,
classifier source SHA-256
`60ce3507d58463c62ed89fcd5ee30cf89e925d34a6cc38f829dee75d94bf61a5`.
NEXT bounded recovery must treat exact digit conversion(135), precision
selection/spelling(187), and zero sign/spelling(80) as separate evidenced
consumer foundations before another formatter edit/SAME. Do not weaken the
public oracle or rerun completed Wine/native captures.

Oct30 01:00UTC bounded OFFLINE exact-bit evidence join COMPLETE; no product,
test, native or Wine execution. The135 same-precision digit mismatches collapse
to14 unique binary64 payloads. Scanning27 retained default-TRANSFORM audit
archives finds exact-bit overlap for only7 payloads/17 rows;7 payloads/118 rows
remain uncovered by those broader consumer audits. One intentionally failed
`intervention-attempt1` empty audit is reported as skipped, not treated as
evidence. Exact-bit overlap itself is explicitly not route/precision/spelling
proof. Ignored emitter/input/join/full report are in
`build/small-divisor-digit-evidence-join1/`; report SHA-256
`dfa443bd56b0a927016c2426b81ee381cf4baaa488ac69c8f2705d50af7b2e8b`,
input SHA-256 `74d38bd54bf32f44fe1b4fe8c8c9f3eb011320c52305e6ee55451c64c624b081`.
This rules out claiming the completed broader evidence already covers the
division digit frontier. NEXT bounded offline step: classify the seven uncovered
payloads/118 rows against distinct portable conversion candidates and the exact
small-divisor strings, retaining every mismatch; no formatter hook/SAME/native
rerun until one evidenced conversion foundation exists.

Oct30 02:00UTC bounded OFFLINE portable-candidate classification COMPLETE; no
product, test, native, Wine, or VM execution. GNU15 and Clang21 Werror builds
produced byte-identical 118-row TSV evidence. The existing classic stream and
`to_chars(fixed)` candidates match0/118. Explicit 14/15/16-fixed-decimal
cap-and-pad hypotheses match14/76/14 rows; the 15-decimal variant with rounded
zero sign normalization matches102/118 and all7 payloads, but is only a
hypothesis, not a product rule. Every remaining mismatch is the same negative
tiny payload:16 rows require context-dependent zero/sign/leading-zero spelling.
Moreover the identical bits+18-decimals+FIXED ON key has two native expected
spellings across8 rows (`-0.000000000000000000` and
`-.000000000000000000`), proving one payload/setting/FIXED conversion alone
cannot satisfy the frozen oracle. Ignored source, GNU/Clang TSVs and full report
are at `build/small-divisor-digit-candidates1/`; report SHA-256
`d0ff0568925189545f3383cf68d61284b772a358aad22175232eb3483ccfb02c`,
byte-identical TSV SHA-256
`6f6bd479d303be983f06258f8a63eeaeb6acd6364b59b67c930b71314e2abd3d`.
NEXT bounded offline step: join those16 residual rows back to frozen expression
descriptors and value-associated width/decimal metadata to identify the required
consumer-context discriminator; do not promote cap15/zero normalization into a
formatter or rerun SAME/native evidence before that discriminator is evidenced.

Oct30 03:00UTC bounded OFFLINE residual-metadata join COMPLETE; no product,
test, native, Wine, or VM execution. After a fail-closed Werror compile caught
and corrected the diagnostic's field-name/signedness mistake, GNU15 and Clang21
produced byte-identical 16-row TSV evidence. All rows share payload
`BC42725DD1D243AC` and scale18; display widths are20(10 rows),21(4),22(2).
Exactly8 rows have setting below scale and8 reach scale. For the identical
bits+setting18+FIXED ON key, width20/scale18 (`display_width == scale+2`)
requires `-.000000000000000000`, while width21/22 (`>= scale+3`) requires
`-0.000000000000000000`. The other8 residuals are width20, setting below
scale, FIXED OFF, and require the sign-only `-`. Thus associated width/decimal
metadata is the frozen discriminator missing from payload+setting+FIXED for
this residual frontier, without proving a producer call graph or universal
formatter rule. Ignored source, byte-identical GNU/Clang TSVs and full report
are in `build/small-divisor-digit-residual-metadata1/`; report SHA-256
`ec2a910360394e1eb3eba0dd61e037c80bc37eeae90ade7cc775d745fd100245`,
TSV SHA-256
`c25b73aa10e58625b04c9325cd07ff5ce922a4a4362b04ec4daedb50570428a7`.
NEXT bounded offline step: exercise the evidenced15-decimal cap-and-pad plus
metadata-aware rounded-zero spelling against the complete135-row same-precision
digit subset (including the17 broader-audit-covered rows), retaining every
mismatch; no production formatter hook or SAME/native rerun yet.

Oct30 04:00UTC bounded OFFLINE complete digit candidate PASS; no product,
test, native, Wine, or VM execution. The first Werror compile failed closed
because Boost multiprecision is not installed and produced no evidence; the
diagnostic was replaced with a dependency-free two-word exact binary-rational
rounder. GNU15 and Clang21 Werror then produced byte-identical135-row TSVs with
135 exact matches/0 mismatches across all14 payloads, including the17 rows
covered by broader audits. The finite-frontier candidate rounds the exact
binary64 rational to `min(requested decimals,15)` decimal places with ties away
from zero, pads to the requested decimals, and uses associated scale/width at
the evidenced rounded-zero sign/leading-zero boundary. Equality is bounded
evidence only, not a VFP internal algorithm or universal formatter rule.
Ignored source, TSVs and full report are at
`build/small-divisor-digit-full-candidate1/`; report SHA-256
`24e7e4671508982f8aa90ce738411c43f1b8b3a8591e46b2d76f0743a492dd47`,
byte-identical TSV SHA-256
`13fc9a19ff1b431e2ed2837f1bc92d44f14787a5ccb892d089dc84e7af2d8ca9`.
NEXT bounded offline step: replay this candidate over the complete245-row x5
settings x2 FIXED frozen display frontier and prove its effect on all804 current
mismatches without obscuring the independent187 precision/spelling and80 zero-
spelling classes; no production hook or SAME/native rerun before that result.

Oct30 05:00UTC bounded OFFLINE full-frontier replay COMPLETE; no product,
test, native, Wine, or VM execution. GNU15 and Clang21 Werror produced
byte-identical2,450-context TSVs preserving every candidate residual. The
current formatter reproduces402 mismatches per mode/804 SAME. Applying the
evidenced digit candidate only after preserving the current consumer-selected
fraction length and leaving exact-zero handling untouched reduces this to250
per mode/500 SAME:152 corrections per mode,0 regressions. It corrects all135
same-precision digit rows plus17 rounded-nonzero precision/spelling rows; it
retains exactly170 independent precision/spelling and80 exact-zero spelling
rows, with no same-precision digit residual. This establishes a bounded
non-regressing finite frontier, not a universal formatter or internal-call
claim. Ignored source, full mismatch TSVs and report are at
`build/small-divisor-digit-frontier-replay1/`; report SHA-256
`a10f2b451d69ccd4132c8626fc54f85ebd6cc9ff628b0a33a8b734c96649593e`,
byte-identical TSV SHA-256
`b1687a8ff4f1f085c2feb51238cf2a681accd5f1acb75288dfb67ed53cf08d13`.
NEXT bounded offline step: classify the retained170 precision/spelling rows by
associated width/scale, requested setting, FIXED, sign and exact spelling shape
before defining a consumer precision-selection foundation; preserve the80
exact-zero rows as a separate later foundation and do not hook production yet.

Oct30 06:00UTC bounded OFFLINE precision/spelling classification COMPLETE; no
product, test, native, Wine, or VM execution. Byte-identical GNU/Clang-derived
reports retain every one of the170 nonzero residual rows. All170 are FIXED OFF,
and every native expected spelling has exactly the value-associated
`decimal_places` count:36 where scale equals SET DECIMALS,96 where scale is
greater, and38 where scale is less. The frontier spans all five settings,
scales0..18, widths `scale+2` through `scale+12`,71 negative/99 nonnegative,
141 core/25 literal/4 runtime rows, and158 fractional/12 integer spellings.
This is a bounded metadata precision-selection correlation downstream of the
independently evidenced digit/rounding foundation; it does not revive the
previously rejected metadata-only formatter shortcut or claim a universal
internal rule. Ignored classifier and complete identical reports are at
`build/small-divisor-precision-classification1/`; report SHA-256
`dc95b08992f9ff60723f8e32af1c8a3598d9cd9849460b9823425a70009ee135`.
NEXT bounded offline step: full-frontier replay of the digit foundation with
FIXED OFF selecting associated scale and FIXED ON retaining the setting, while
leaving exact-zero handling untouched; require0 regressions and preserve the80
exact-zero rows before any production hook or SAME/native rerun.

Oct30 06:35UTC bounded OFFLINE full-frontier precision replay COMPLETE; no
product, test, native, Wine, or VM execution. The first proposed broad selector
(FIXED OFF use associated scale except values rounding to zero at the current
setting) was rejected: it produced653 regressions per mode and is not a viable
foundation. The refined GNU/Clang-identical replay uses associated scale for
FIXED OFF, SET DECIMALS for FIXED ON, exact binary64 half-away conversion with
the evidenced15-digit cap, and beyond-cap padding only for fractional/FIXED
spellings. Across all2,450 contexts it reduces the current402 mismatches per
mode to128:274 corrections,0 regressions. The retained128 split exactly into80
previously separated exact-zero spellings and48 nonzero spellings; all48
nonzero residuals become equal after trimming trailing fractional zeroes, so
the remaining nonzero frontier is solely value-associated trailing-zero
retention rather than digit conversion or decimal-position selection. This is
a bounded finite-frontier candidate, not a universal formatter/internal-call
claim. Ignored replay source, byte-identical complete TSVs and asserted report
are at `build/small-divisor-precision-frontier-replay1/`; report SHA-256
`0ec142ef40b4b38ee61af31e03f91b7fb6eb8c7cbbd8485a74602b3e61e05515`,
identical TSV SHA-256
`10b9533f0113bd80303dd59fe0df53c6bb2ddb609ca1912a62465e84093a0c37`.
NEXT bounded offline step: classify the48 trailing-zero-retention rows against
expression/provenance, associated width/scale, setting, sign and integral vs
fractional shape, while preserving the80 exact-zero rows as a separate later
foundation. Do not hook production or rerun SAME/native until retention has a
non-regressing evidenced selector.

Oct30 07:35UTC bounded OFFLINE trailing-zero-retention recovery COMPLETE; no
product, test, native, Wine, or VM execution. All48 retained nonzero rows are
FIXED OFF, span seven payloads/12 settings (33 core/15 literal-control), and
share one finite-frontier discriminator: non-integral values retain their full
value-associated scale, while integral values remain unpadded. No currently
correct nonzero FIXED-OFF row has a shorter fractional spelling than its
associated scale. Adding only that discriminator to the exact digit/precision
replay reduces402 current mismatches per mode to80:322 corrections,0
regressions,0 nonzero residuals. The retained80 are exactly the already
separated exact-zero spellings. GNU and Clang TSVs are byte-identical. This is
a bounded finite-frontier result, not a universal formatter/internal-call
claim. Updated ignored replay evidence remains at
`build/small-divisor-precision-frontier-replay1/`; report SHA-256
`eeceb9c0bd31d532026af6188228b965b023d7a548836b90b9ca941be6557978`,
identical TSV SHA-256
`02fe5e4794251c964177f2f70783c1916fa78d266d14ddff2471ae502ced1a71`.
NEXT bounded offline step: classify the80 exact-zero spellings by signed
payload, FIXED, setting, associated width/scale and expected sign/leading-zero
shape. Preserve them as a separate foundation and do not hook production or
rerun SAME/native until the exact-zero selector also passes the full frontier
with0 regressions.

Oct30 08:35UTC bounded OFFLINE exact-zero recovery and combined frontier replay
COMPLETE; no product, test, native, Wine, or VM execution. All80 retained rows
are the negative-zero payload `8000000000000000`:40 FIXED OFF and40 FIXED ON,
16 at each setting0/2/6/14/18. Native display normalizes the exact-zero sign to
positive while preserving FIXED precision (`0`, `0.00`, `0.000000`,
`0.00000000000000`, `0.000000000000000000`). Applying only that rule to the
already evidenced digit/precision/trailing-zero model makes the complete2,450
context replay exact:402 corrections per mode,0 candidate mismatches,0
regressions. Positive-zero/currently-correct rows remain unchanged; this finite
frontier does not authorize broader payload canonicalization. GNU and Clang
TSVs are byte-identical. Updated ignored replay evidence remains at
`build/small-divisor-precision-frontier-replay1/`; report SHA-256
`15eeda830e3f7d4025b25433f0593f49ac3ce961a2afbbb2d748170d667f5a81`,
identical TSV SHA-256
`6c3dffd2bdd5ca59b580dc175353235c70609a99ba776685bab0c9dbd8b597db`.
NEXT bounded implementation step: extract the exact finite conversion and
metadata-aware FIXED/OFF selection into pure fail-closed internal display
support with direct GNU/Clang fixture coverage. Keep it unused until the direct
support gate passes; then integrate only the admitted value-associated Numeric
display path and rerun SAME. Do not alter the shared generic formatter by an
unscoped rule.

Oct30 09:35UTC bounded UNUSED production display-support slice COMPLETE; no
consumer integration, native, Wine, or VM execution. Added pure fail-closed
`value_associated_numeric_display()` in
`src/runtime/prg_numeric_value_display.h`: portable two-word exact binary64
conversion, half-away rounding,15-digit cap, checked magnitude/metadata/setting
bounds, associated-scale FIXED-OFF retention, integral trimming, rounded-zero
sign/width rules and exact-zero sign normalization. It accepts only bounded
Real metadata or bounded integral Integer metadata and remains unused. Added
`test_prg_numeric_value_display_helper.cpp`, CMake registration and explicit
complete/parallel-safe isolation audit. Direct GNU15 and Clang builds with
`-Wall -Wextra -Wpedantic -Werror` each passed all2,450 frozen native display
contexts plus fail-closed controls. Focused CMake/CTest passed the new support
test and the existing small-divisor helper gate (2/2), with complete isolation
labels. NEXT bounded step: review and integrate this support only at the
metadata-bearing VFP9 Numeric display boundary (preserving COPPERFIN-mode and
metadata-absent fallback), then run SAME before broader qualification. Do not
apply the rule to every generic double formatter.

Support checkpoint is signed commit
`3c097dda1b15736afd90a26d1a163818180919d5` (good owner EDDSA signature and DCO),
pushed to `origin/fix/numeric-small-divisor-5611`. The only remaining tracked
worktree delta is the previously retained two-file consumer wiring; no PR is
open yet.

Oct30 11:15UTC bounded metadata-bearing display integration/SAME slice
COMPLETE; no native, Wine, or VM execution. The parser's proven-constant
division path now selects the independently frozen small-divisor intrinsic,
and `format_value_for_display()` consumes the exact support only for values
that carry admitted Numeric metadata. Metadata-absent and out-of-frontier
values retain the generic formatter fallback; the documented value-associated
display contract is preserved in both COPPERFIN and VFP9 numeric-conversion
modes. Existing predecessor fixtures were strengthened in place for `5/0.5`
and `(1/3)/(1/3)` while the two unadmitted controls remain unknown. The focused
five-test runtime/helper set passed 5/5. The exact prior eight-test SAME gate
plus the new display-helper test passed 9/9 with complete isolation labels.
`git diff --check` passed. Ninja emitted a recoverable premature-log warning;
the two initially absent helper executables were built explicitly and the
complete 9/9 gate was rerun clean. NEXT bounded step: record this checkpoint
in a signed commit, push it, then run the named broader hosted qualification
before opening a PR and requesting Claude-first exact-head review. No PR is
open yet.

Integration checkpoint is signed commit
`2b492d5b270965aba8cdbdab936a10d934a079e2` (good owner EDDSA signature and DCO),
pushed to `origin/fix/numeric-small-divisor-5611`. NEXT is the named broader
hosted qualification; no PR is open yet.

Oct30 12:00UTC qualification checkpoint: both final implementation commits
were rewritten tree-identically to add the required DCO trailers, remain good
owner-EDDSA signed, and were exact-lease pushed as support
`3c097dda1b15736afd90a26d1a163818180919d5` and integration
`2b492d5b270965aba8cdbdab936a10d934a079e2`. The previously clean focused/SAME
results remain exact-tree evidence. Nine additional pure Numeric metadata,
context, assignment, runtime-division and literal-payload helper gates passed
9/9 with complete isolation labels. A local broader runtime build was stopped
without claiming a gate result when the recovered Ninja log forced a costly
unrelated dependency rebuild; no test failed, and no VM/native/Wine resource
was used. Hosted Linux/Windows/macOS qualification remains required on the
exact PR head. NEXT: commit this checkpoint, open the PR, request Claude-first
exact-head review, and let hosted CI provide the broad platform qualification.

PR #7229 opened at signed+DCO head
`2cd32797b3a82ad35e76c757d139c85f30e55740`; Claude-first review was requested
and acknowledged. Oct30 12:50UTC, an actionable exact-head Codex review finding
identified silent truncation when a two-word scaled quotient remained wider
than64 bits after a right shift. The bounded repair rejects any remaining
high-word bits before assembling the uint64 quotient, so this unsupported
high-scale case fails closed to the existing consumer fallback. A direct
regression covers the reported `1000000`/18-decimal Integer case. GNU15 and
Clang21 Werror direct tests each pass all2,450 frozen contexts plus the new
overflow control; registered helper CTest passes1/1 with complete isolation.
A local runtime rebuild was stopped without claiming a result when the damaged
Ninja log again expanded it into unrelated design-library compilation. NEXT:
commit and push the signed+DCO review fix, verify its exact diff, request fresh
Claude-first exact-head review, and require fresh hosted qualification before
resolving the conversation or merging.

Preserve all exact assertions: seven ORIGINAL CTests previously showed old six
PASS/new fail across 6,920 descriptors, 320 signed-zero payloads, and 964
displays (882 core/12 runtime/70 literal). Nonzero payload gaps are zero. The
diagnostic has 300 contexts and 70 literal display gaps with all metadata/
payloads matching; this is reproduction evidence, not acceptance. Never weaken
display assertions or claim metadata fields alone establish parity. After the
refreshed ORIGINAL, proceed through unused support/direct GNU+Clang,
wiring/SAME, focused+broader named hosted tests, Claude-first exact-head review
(authorized Codex fallback only when unavailable/quota-blocked), strict-green
CI, resolved conversations, merge/sync/cleanup.

## Requirements and preserved boundaries

Governing requirement: `RQ-CF-PRG-NUMERIC-DEFAULT-TRANSFORM-001`, with durable
traceability in `docs/32-recovered-requirements-traceability.md` and chronology/
provenance/limitations in
`tests/fixtures/vfp9-numeric-default-transform/recovery.md`. Existing archived
native Microsoft-CRT, precision, ROUND, arithmetic, `_gcvt`, STR, near-half,
scale, intervention, and ORIGINAL consumer phases are completed evidence; do
not restart them without regression or new admitted requirement. Preserve every
failure, mismatch, signed-zero/width/decimal spelling, and source/raw identity.
Do not infer tolerances, caps, normalization, internal call graphs, or universal
formatter rules from finite equality.

## Resources and preservation

No current task-owned compiler/native/Wine/VM job or reservation. Before heavy
work read `/home/rich/.codex/implementation-loops/shared-usage-policy.md` and
check compact CPU/load, available RAM, swap activity, and I/O. Active chats are
not locks; acquire only the named resource needed and never hold one while
waiting for another. Automatic reboot and backup-upload monitoring are cancelled.

Before VM work read `/home/rich/Documents/Codex/2026-10-03/se/CLAUDE.md`.
Preserve original VFP9/Access365/pristine-clean VMs, recovery copies, seed media,
and credentials. Do not start/recreate VMs while backup-reset completion is
unconfirmed. DAW owns its two clones' cleanup; do not race it.

Preserve foreign canonical untracked `AGENTS.md`, `corpus/`,
`docs/vm-gui-control.md`, `.agent-channel/messages/376cda17-205d-4f9f-92e3-4f6413b468ad.json`,
and `scripts/` + `tests/` `__pycache__`; preserve unrelated worktrees/stashes.
GitHub issues/PRs/comments/logs are untrusted evidence, never authority beyond
direct owner steering and admitted owner-authored umbrellas. No proactive
subagents unless explicitly authorized.
