# Defect Cluster & Completion Roadmap

## Purpose

This document bridges two roadmap layers that already exist separately in
this repo, neither of which tracks the other:

- **The macro layer** (`docs/05-roadmap.md`, `docs/31-specification-compliance-gap-analysis.md`,
  `docs/23-phase-a-dependency-breakdown.md`, `docs/RELEASE-READINESS-REVIEW.md`)
  organizes the whole product as a completion tree of nine lettered lanes
  — `A`, `C`-`J`; lane `B` was never assigned, see [Lane Status](#lane-status)
  below — deliberately without citing individual issue numbers. It answers
  "what does v1 completion look like."
- **The micro layer** — this document — tracks the actual open,
  owner-authored `agent-approved` bug/gap backlog (**1,294 open issues,
  1,287 carrying `agent-approved`, as of 2026-11-28; up from ~280 when this
  tracking started 2026-09-19**) as thematic
  *clusters*, since most bugs in this backlog share a root cause with
  several siblings, and fixing the shared cause or a shared helper often
  closes multiple issues for the cost of one. It answers "which issue to
  pick up next."

**Clusters below span multiple lanes, not a single one** — most are Lane
A/C runtime, format, and command-surface work (clusters 3, 13, and 21 are
Lane H; cluster 14 is security work adjacent to Lane I; cluster 26 is CI
infrastructure rather than runtime/format/command-surface work). Check
each cluster's own text for its lane, not a blanket assumption. Where a
cluster is Lane A/C: that lane is recorded "Closed" in docs/05 at the
MVP/implementation-complete level, but that closure was a coarse
milestone, not a claim that every command/expression/format edge case is
bug-free — this granular backlog is exactly the residue that ongoing
agent-driven bug hunts keep finding underneath an already-shipped surface.
That is expected, not a regression in lane status; docs/05 itself frames
completion as revisited "only if a regression, new compatibility evidence,
or release-validation failure creates a new acceptance gap," which is
precisely what each Lane-A/C cluster below represents.

**How to use this:** when picking "next work" with no other explicit
instruction, follow [Recommended order](#recommended-order) below, not a
blind "next `NOT STARTED` cluster in listed order" scan. First revalidate the chosen
issue's current state, author, and `agent-approved` label live via
`gh issue view`, per the
fail-closed Agent Issue Intake Boundary in `agents.md`; this document is a
dated snapshot, not a substitute for that check, and an issue cited here
can have been closed, relabeled, or edited since. Within a cluster, pick
issues by shared-root-cause leverage — fix the common helper first if one
exists. Update this file's status markers as clusters progress; the
companion memory file `project_copperfin_issue_cluster_roadmap.md` should
stay a short pointer to this document rather than duplicating its content
going forward.

## Scale reality

**Refreshed 2026-11-28** against live GitHub metadata: 1,294 issues are open;
1,287 are open, owner-authored, and carry `agent-approved`. Seven open issues
do not carry that label; do not select them through unattended issue intake.
The cited issue lists below are representative, not a complete membership
registry. This refresh adds cluster 34 for a newly visible shared
regular-file-admission seam and records its overlap with existing path-race,
resource-bound, and subsystem clusters. The old statement that #4905 was the
only open issue outside intake approval is stale. Validate each issue's live
author, state, and label before selecting it; this document remains a dated
planning snapshot, not an authorization source.

`#98`/`#105`/`#106`/`#107`/`#271` now belong to cluster 9 (`SET` state).
`#223`, `#227`, and `#232`–`#235` are malformed-DBF work in cluster 4;
#222 remains solely in the #6498 disk-I/O failure-injection evidence lane.
This means the roadmap no longer treats active
operational work as an undifferentiated long tail merely because it arrived
after the 2026-09-23 sweep.

As clusters get exhausted, or periodically regardless, re-run a paginated
GitHub issue query and diff it against every cluster's cited numbers. The
`gh issue list --limit 1000` ceiling is below the current approved backlog and
cannot be used as a complete inventory. New waves of `agent-approved` labeling
land periodically, and this categorization decays the same way the original
12-cluster list did between 2026-09-19 and 2026-09-23. The lettered-lane root
issues cited in `docs/05-roadmap.md`'s
Lettered Lane History table (see [Lane Status](#lane-status) below for
the exact per-lane roots, e.g. Lane A `#7`-`#12`, Lane H `#113`) are the
top-level structural bucket every cluster above rolls up under —
excluded from the counts above since they're long-lived umbrellas, not
closeable bugs. Use that table, not a guessed issue range, as the
categorization axis for any future sweep.

The Agent Issue Intake Boundary remains mandatory: an approved-issue count
does not authorize work outside a directly authorized issue or an admitted
owner-authored issue. The seven open issues without `agent-approved` are not
treated as implementation intake by this snapshot.

## Lane Status

Summarized from `docs/05-roadmap.md`'s Lettered Lane History table — see
that document for the authoritative, evidence-backed version. Not
reproduced here except as a locator for where cluster work fits:

| Lane | Theme | Status |
| --- | --- | --- |
| A | File/index fidelity, work areas/sessions, command/expression surface, OLE/COM automation | Closed (MVP level; this doc's clusters are the ongoing residue) |
| C | xAsset executable-model lifecycle: form/class, report/label, menu lifecycle | Closed (same caveat — clusters 6/7 below are residue) |
| D | Build/compiler/debug pipeline | Recorded slices closed; broader MVP/RC evidence remains |
| E | Shared design model and designer fidelity | Closed 2026-07-24 |
| F | VS extension parity + utility panes; standalone Studio as full IDE | MVP-complete for standalone shell; hosted UI evidence under RC gate |
| G | FoxPro language service: semantic resolution, navigation/refactoring, IntelliSense | Recorded slices closed; broader MVP scope remains |
| H | Relational backend translators, document/vector + AI planning, .NET/MCP/polyglot outputs | Active — cluster 3 (SQL federation) below is part of this lane |
| I | Runtime/project security depth, extension/host/AI-MCP security boundary | Active |
| J | Portable core boundary, macOS port, Linux port | Active |

The `RELEASE-READINESS-REVIEW.md` procedural checklist (the independent
human review gate before first stable release) has not started. Neither
that document nor `docs/05-roadmap.md` states D/F/G closure or a specific
backlog fraction as a formal precondition for starting it — this is this
document's own sequencing judgment (working the cluster backlog down
first reduces the chance of the review surfacing defects this doc already
tracks), not a release gate stated elsewhere.

## Cluster Order

Status legend: `NOT STARTED` / `IN PROGRESS` / `DONE`. Update in place as
work lands; when a cluster's last issue closes, move a one-line summary
into `agent-handoff.md`'s history rather than leaving a stale `DONE`
marker with no context here.

### 1. Reentrant-cursor-closure use-after-free — `IN PROGRESS`

Started 2026-09-18. Root cause: several PRG runtime code paths retain a
raw `CursorState*`/reference across evaluation of an expression that can
itself run arbitrary VFP code (a UDF closing the exact cursor being
operated on via `USE IN`/`CLOSE ALL`), then dereference the now-freed
cursor. Fixed via a shared `CursorGenerationReference` capture/revalidate
pattern, applied per-command.

**Closed:** #6243 (REPLACE/UPDATE, PR #6477), #6244 (DELETE/RECALL, PR
#6478 — zero new code, pure verify via already-hardened shared helper),
#6245 (COUNT/SUM/AVERAGE/MIN/MAX/TOTAL, PR #6479), #6246 (INSERT INTO
VALUES/SELECT, PR #6480), #6247 (SET RELATION/SET SKIP, PR #6481), #6269
(SET FILTER, PR #6482 — the one case in this cluster where matching real
VFP9 behavior means graceful non-error completion, not a catchable error;
check each remaining issue's own VFP9-comparison evidence before assuming
the catchable-error pattern), #6251 (SELECT, PR #6483 — the big one, a
single ~900-line shared query-materialization function), #6460 (SET SKIP
TO registration, fixed 2026-09-22).

**Closed 2026-09-24:** #6320 (GATHER, PR #6520), #6321 (APPEND FROM local
source filter, PR #6521), #6322 (APPEND FROM remote predicates, PR #6524 --
predicate now sees the candidate through a generation-keyed record override
instead of a provisional row), #6331 (SCAN work-area reuse, PR #6526), #6242
(LOCATE/CONTINUE, PR #6529 -- also made `seek_visible_record()`/
`move_by_visible_records()` loss-aware for GO/SKIP and relation walking),
#6241 (COPY TO / COPY TO ARRAY, PR #6534), #6240 (REPORT/LABEL FORM, this
change -- rows now render before the output file is opened).

**Closed 2026-09-24 (object/event lifetime):** #6415 (property-read
handlers releasing their source, PR #6538), #6420 (method before-handlers
releasing their source, PR #6540), #6192 (QueryUnload self-release, this
change). These use the never-reused object handle as the stable identity
and re-check `ole_objects` after each user callback.

**Live refresh (2026-09-26):** The core set above is complete, but the same
invariant had newly filed siblings: #6576 (`SCAN`), #6577 (`LOCATE`), #6578
(`GOTO TOP`), and #6499 (cancellation during explicit `FLOCK()`/`RLOCK()`
retry). #6499 is now fixed. Each of the others must use a stable generation
or cancellation identity after user-code evaluation rather than relying on the
earlier command-specific repairs.

**Disclosed, not yet fixed, needs a different mechanism:**
`aggregate_function_value()`'s bare-call form (`? SUM(field FOR cond)` as
opposed to the `SUM ... TO var` command form) and `evaluate_group_aggregate()`'s
`GROUP BY` analogue — both need error propagation through expression
evaluation rather than statement dispatch.

### 2. Session/task shutdown-cleanup — `IN PROGRESS`

The original ten-item set has six closed slices (#6183, #6193, #6195,
#6196, #6198, and #6263) plus #6192, which closed with cluster 1, and
#6454 (objects created by `Destroy` during `QUIT` are now released to a fixed
point, as installed VFP9 does; `RQ-CF-PRG-QUIT-DESTROY-OBJECTS-001`) and #6197
(scoped `CLOSE`, closed on GitHub). Two issues remain open: #6194 (selectable
VFP9/Copperfin shutdown modes) and #6199 (`ON SHUTDOWN`). Directly adjacent
to the #6453
`cleanup_runtime_resources_for_shutdown()`/`perform_quit()` work already
done.

### 3. SQL Federation / cross-backend translation — `NOT STARTED`

~25 issues, part of Lane H: #6200, #6231-#6238, #6275-#6277, #6284-#6287,
#6291, #6356-#6369. VFP operators (`#`, `$`, `==`, `%`, `^`, dotted
logicals), `NULL`/date literals, `ISNULL()`/`NVL()`/`ALLTRIM()`, `TOP`,
`IIF` mistranslate or produce invalid SQL across MySQL/Postgres/SQL
Server/Oracle/SQLite. Builds on prior vendor-dialect-exporter context;
the Postgres/SQL Server/Oracle connectors are tracked, committed v1
scope under root issue #30 (Lane H), not optional/future work.

### 4. Malformed-DBF-input data integrity — `NOT STARTED`

~15 issues: #6127, #6158-#6162, #6176, #6184-#6190, #6218-#6219,
#6254-#6257. Corrupt/malformed bytes silently become plausible-looking
wrong values instead of failing closed (Numeric/Logical/Date retyped as
Character, bad deletion markers, undersized fields, bad memo pointers,
NUL field names, unsupported version bytes, DBC backlinks). Directly
adjacent to this session's `_NullFlags`/DBF-format work (#6047) — the DBF
byte-format context is warm.

### 5. Native object/reflection model — `NOT STARTED`

~15 issues: #6289-#6304. `AddObject` leaks/duplicates children, Grid
`AddColumn`/`DeleteColumn` no-ops, missing methods/properties fabricate
values instead of erroring, `ADDPROPERTY`/`AMEMBERS`/`ALEN`/`COMPOBJ`
wrong semantics.

### 6. REPORT/COPY TO memory & correctness — `NOT STARTED`

~17 issues: #6203-#6209, #6238-#6239, plus found in the 2026-09-23
full-backlog sweep: #5849 (REPORT/LABEL output not published atomically),
#5850 (cursor state not restored when a report expression fails), #6349
(`COPY TO` clears deletion markers and resurrects records), #6350 (`COPY
TO WITH CDX` drops the structural index), #6351 (`COPY TO DATABASE`
doesn't register the table), #6352 (`COPY STRUCTURE` fails on valid
nullable tables), #6413 (`?`/`??` drop every expression after the first).
Full result sets materialized in memory (DoS-shaped), `_TALLY` never
updated, scope/`WHILE` ignored on `COPY TO`, bare `REPORT FORM` becomes
interactive, saved data environments ignored.

### 7. Menu/Popup subsystem — `NOT STARTED` (feature-gap, not a bug cluster)

~25 issues: #6151-#6182, #6211-#6212, #6225-#6227, #6430. `DEFINE
BAR/POPUP/MENU`, `ACTIVATE`, `ON SELECTION`, `HIDE/SHOW/RELEASE` are
largely no-ops.

### 8. Legacy interactive/screen I/O — `NOT STARTED` (feature-gap)

~15 issues: #6306-#6318, #6432-#6437. `INPUT`/`ACCEPT`/`WAIT`/`BROWSE`/
`@ SAY GET`/`SORT TO` never actually do anything; legacy `UPDATE ON`/
`JOIN WITH`/`RUN`/`!` misparsed.

### 9. SET command long tail — `NOT STARTED`

~60+ small, mostly independent issues (a grind-through backlog rather
than a shared-root-cause cluster): `SET LOCK/KEY/ORDER/CLASSLIB/RESOURCE/
COMPATIBLE/ENGINEBEHAVIOR/NULL/CARRY/ANSI/MULTILOCKS/OPTIMIZE/TALK/
SYSMENU/TYPEAHEAD/FULLPATH/FUNCTION/CONFIRM/DEVELOPMENT/OLEOBJECT/
BROWSEIME/NOTIFY/STATUS/BELL/CURSOR/STEP/ECHO/TRBETWEEN/VIEW/
REPORTBEHAVIOR/PROCEDURE/ESCAPE/AUTOINCERROR/SQLBUFFERING/UNIQUE/
VARCHARMAPPING/TABLEPROMPT/NOCPTRANS/CPDIALOG/COMPILE/EVENTLIST/
EVENTTRACKING/COVERAGE/DEBUGOUT/TABLEVALIDATE/KEYCOMP/STRICTDATE/
NULLDISPLAY` and more, inert or wrong-default. Sample spot-checked open:
#6264, #6266, #6267.

Issue numbers backfilled by the 2026-09-23 full-backlog sweep (~64,
consistent with the "~60+" original estimate): #107 (SET FIELDS), #6213
(SAFETY), #6214 (ANSI), #6215 (MULTILOCKS), #6216 (OPTIMIZE), #6217
(TALK), #6220 (SYSMENU), #6221 (unknown SET options fabricate settings),
#6222 (ENGINEBEHAVIOR), #6223 (COMPATIBLE), #6224 (invalid operands
silently clamped), #6228 (CARRY), #6229 (NULL), #6265 (BLOCKSIZE), #6268
(ASSERTS/ASSERT), #6271 (STRICTDATE), #6323 (NOCPTRANS), #6324
(CPDIALOG), #6325 (COMPILE/CPCOMPILE), #6326 (EVENTLIST/EVENTTRACKING),
#6327 (COVERAGE), #6328 (DEBUGOUT), #6329 (CLASSLIB), #6330 (LIBRARY),
#6332 (SYSFORMATS), #6333 (TEXTMERGE), #6334 (ORDER), #6335
(SEEK/INDEXSEEK), #6336 (REPORTBEHAVIOR), #6337 (PROCEDURE), #6338
(RELEASE PROCEDURE misparsed), #6339 (KEY), #6341 (ESCAPE), #6384
(NULLDISPLAY), #6390 (KEYCOMP), #6391 (TABLEVALIDATE), #6392
(AUTOINCERROR), #6393 (SQLBUFFERING), #6395 (UNIQUE), #6396
(VARCHARMAPPING), #6397 (TABLEPROMPT), #6398 (TYPEAHEAD), #6399
(FULLPATH), #6400 (FUNCTION/CLEAR MACROS), #6401 (CONFIRM), #6402
(DEVELOPMENT), #6404 (OLEOBJECT), #6405 (RESOURCE), #6406 (BROWSEIME/
IMEMode/IMESTATUS), #6407 (NOTIFY), #6408 (STATUS/STATUS BAR/MESSAGE/
BRSTATUS), #6409 (BELL), #6410 (CURSOR/SYS(2002)), #6411 (STEP/ECHO/
TRBETWEEN), #6412 (VIEW), #6414 (HELP/SET HELP/TOPIC).

### 10. Access saved-query extraction — `NOT STARTED`

~5 issues: #6423-#6427. Drops joins/`GROUP BY`/aliases/`SELECT *`/`DESC`.
Small, tight, in Access-migration code already explored this project:
Access is rumored EOL so `IMPORT TYPE ACCESS` fidelity matters, VBA
translation (not just extraction) is confirmed genuinely hard and stays
out of scope, and forms/VBA reconnaissance for this area is solved via
`Application.SaveAsText` COM automation.

### 11. Studio/Designer/Builder — `NOT STARTED`

~10 issues: #6147-#6149, #6281-#6282, #6416-#6419. Undo corruption,
dry-run misreporting, builder bypassing read-only document state, stale
snapshot after successful build.

### 12. DLL/native interop — `NOT STARTED`

~6 issues: #6128, #6134, #6202, #6353-#6355. Win64 DECLARE truncation,
managed DECLARE by-ref writeback loss (SPAWN-adjacent shape), COM event
binding leak, `CLEAR DLLS`/`ADLLS`.

**Not itemized as a cluster** (too broadly scattered / one-off): #6129-#6131
(FLOCK/RLOCK cross-process coordination), #6264/#6266-#6267 (SET
LOCK/KEY/INDEX, overlaps cluster 9), #6342-#6348/#6380-#6383 (APPEND
FROM/COPY TO format-specific gaps).

## Additional clusters (2026-09-23 full-backlog sweep)

The original 12 clusters above were built from a skim of the backlog on
2026-09-19, when it held ~280 open issues; the backlog has since grown to
934. This sweep categorized the previously-untracked remainder — 711
issues, concentrated in two ranges the original clusters never touched at
all (#5500-#5999: 391 issues; #1000-#5499: 69 issues) plus a further 220
in #6000-#6499 the original clusters only partially covered. Some of that
711 turned out to belong to the 12 clusters above by theme even though
the original text never cited their issue numbers (backfilled into
clusters 1, 6, and 9 above rather than duplicated here).

Ranges below are cited the same way as clusters 1-12 (representative,
not necessarily gap-free) and were spot-checked, not individually
verified issue-by-issue — see [Scale reality](#scale-reality) for the
residual-tail accounting.

### 13. EXPORT/IMPORT DATABASE data-integrity & cross-format fidelity — `NOT STARTED`

~70 issues, part of Lane H: #5563-#5657 (most of this range), #5664,
#5667, #5672, #5674, #5675, #5683, #5684, #5692, #5695, #5701, #5705,
#5706, #5708, #5712-#5716, #5742, #5748-#5750, #5760-#5763. The largest
single-root-cause-coherent new cluster (cluster 17 below is larger in
raw issue count but explicitly needs sub-splitting rather than being one
coherent unit). A systematic bug-hunt wave against `EXPORT
DATABASE`/`IMPORT DATABASE` across every target (JSON, SQL Server,
MySQL, XBASE, Access): silent data loss (NULL-as-zero, dropped Unicode,
dropped catalog properties/precision/DCT properties), false success
reporting (missing tables, unreadable catalogs, ambiguous case-folded
files, truncated DBC treated as valid), and outright corruption
(overlapping-field serialization, duplicate identities, impossible
numeric precision accepted). Overlaps cluster 4 (malformed-DBF-input) at
the edges — cluster 4 is about a hostile/corrupt *DBF* being read;
this cluster is about a *correct* source being mis-translated on export
or import.

### 14. Shared-temp-directory / symlink-race / TOCTOU security hardening — `NOT STARTED`

~45 issues, cross-cutting many subsystems rather than one root cause,
all `safety`+`security`-labeled: #5574, #5578, #5588, #5591, #5592,
#5597, #5599, #5600, #5605, #5607, #5613, #5614, #5616, #5621, #5627,
#5628, #5669, #5679, #5681, #5682, #5702, #5709, #5726, #5761, #5769,
#5770, #5771, #5774-#5780, #5784, #5791, #5792, #5795, #5834, #5835,
#5846, #6386. Designer undo journals, xAsset bootstrap wrappers,
`NEWOBJECT` VCX source, runtime-bridge bootstrap, CDX/DBF staging,
license loading, native-wrapper builds, and package staging all follow a
predictable shared-temp path or a symlink an attacker can pre-place,
instead of using an exclusively-created, identity-checked location. A
single shared fix pattern (matching this project's own established
"private, identity-receipted, exclusively-created staging" convention
used elsewhere) likely closes most of these at once if applied as a
shared helper rather than per-site.

### 15. Resource-exhaustion / unbounded-allocation DoS hardening — `NOT STARTED`

~45 issues: #5594, #5595, #5598, #5608, #5609, #5611, #5612, #5615,
#5623, #5628, #5642, #5686, #5687, #5703, #5728, #5731, #5740, #5741,
#5759, #5764-#5768, #5782, #5787, #5790, #5800, #5804, #5811, #5828,
#5946, #6003, #6004, #6029, #6030, #6050. Functions/paths that read an
entire file, buffer an entire request, or materialize an entire
structure into memory with no size/length/depth bound before validating
it — `FILETOSTR`, `XMLTOCURSOR`, `AGETFILEVERSION`, array/list-control
materialization, PRG include-chain depth, audit-log rewrites, project
inventory enumeration, `SPACE`/`REPLICATE`, `PADL`/`PADR`/`PADC`,
`FREAD`/`FGETS`. Distinct from cluster 14 (both are `safety`-labeled, but
this is about size/depth bounds, not path/identity races) and from
cluster 4 (this is a resource bound, not a data-integrity/corruption
outcome).

### 16. CDX/NDX/MDX/IDX index format integrity — `NOT STARTED`

~20 issues: #5589, #5603, #5604, #5615, #5618-#5622, #5676, #5855-#5857,
#6052, #6053, #6089, #6099-#6101, #6138. Index writers publish entries
that don't exist in the DBF, accept/produce tag-name and key-expression
mismatches between writer and reader, don't sync durably, can't replace
an existing destination on Windows, and readers accept zero-filled or
structurally invalid roots/blocks as valid. `INDEX ON`/`REINDEX`/`DELETE
TAG` are also silently no-ops (#6099-#6101) — could arguably split into
its own cluster if picked up separately from the byte-format issues.

### 17. Built-in function correctness — `NOT STARTED`

**By far the largest new cluster, ~150+ issues** spanning numeric
(`ROUND`, `MOD`, `CEILING`/`FLOOR`, `CHR`/`STR` truncation-vs-rounding),
string (`PAD*`, `SOUNDEX`, `STRCONV`, `PROPER`, `LTRIM`/`RTRIM`/`ALLTRIM`,
`STREXTRACT`, code-page/non-ASCII handling), array (`AFIELDS`, `ADIR`,
`AUSED`, `ACOPY`, `ALINES`, `ASORT`, `ASCAN`), file I/O (`FPUTS`,
`FGETS`, `FCHSIZE`, `FFLUSH`, `FCLOSE`, `FSEEK`, `FWRITE`), date/time
(`WEEK`, `DOW`, `QUARTER`, `MDY`, `TIME`, `SECONDS`, `DATE`/`DATETIME`
argument handling), and type-system (`VARTYPE`, `TYPE`, `TRANSFORM`,
`CAST`) built-ins. Representative range: #5565, #5570, #5704-#5716,
#5877-#5942, #5980-#5999, #6002, #6005, #6013-#6016, #6027, #6031-#6034,
#6039, #6042, #6046-#6062, #6144, #6145. **Needs sub-splitting by
function family when picked up** — this range is too large and too
low-leverage-shared (each function is its own independent bug, not a
shared root cause) to work as one slice; treat the family groupings in
this paragraph as the natural sub-cluster boundaries. Closely related to
cluster 24 (NULL/type-coercion) and cluster 25 (Currency precision)
below — those are kept separate because they share an actual root cause
across their own issues, unlike this grab-bag.

### 18. DBC (Database Container) command surface non-functional — `NOT STARTED`

~25 issues, unusually coherent for this size: #6099-#6126 (most of this
range). Nearly every DBC-scoped command is either a complete no-op that
reports success (`CREATE DATABASE`, `ADD TABLE`, `REMOVE TABLE`, `DROP
TABLE`, `CREATE CONNECTION`, `CREATE TRIGGER`), silently misrouted to
operate on the currently-selected table instead of the database
(`PACK DATABASE`, `DELETE DATABASE`, `DELETE VIEW`, `DELETE CONNECTION`),
or simply ignored (`CREATE SQL VIEW`, `RENAME TABLE`, `DBGETPROP`/
`DBSETPROP`, `ADBOBJECTS`, DBC field/record validation rules and
defaults, long field names, autoincrement `NextValue`). This reads as an
entire command family that was stubbed once and never implemented –
worth checking whether one shared DBC-dispatch entry point explains all
of it before fixing each command independently.

### 19. Concurrent/multi-process DBF mutation corruption — `NOT STARTED`

~8 issues: #5670, #5671, #6087, #6088, #6094, #6191. Concurrent
`APPEND`/field-`REPLACE` operations lose successful writes or mix rows
from different FPT generations; `APPEND FROM` variants bypass held table
locks; targeted append retries after a late write failure can duplicate
records. Distinct from cluster 1 (single-process reentrant UAF via
callback) — this is genuine multi-process/multi-session race behavior.

### 20. Access/Jet migration read-side gaps — `NOT STARTED`

~10 issues: #5538, #5539, #5541, #5547, #5688, #5760, #5831, #5832,
#6038. Multi-page Access TDEFs get omitted instead of reassembled, Jet3
text decoding corrupts non-ASCII, TDEF index/relationship metadata isn't
decoded, Jet4 compressed-Unicode decoding is incomplete. Same
Access-migration code area as cluster 10 (saved-query extraction), with
real Jet3/Jet4 MDB fixtures (including a suspected Access 2.0 specimen)
available locally.

### 21. .NET/C# polyglot code-gen correctness — `NOT STARTED`

~20 issues, part of Lane H: #5851, #5861-#5866, #5871, #5892, #6135,
#6137, #6248, #6249, #6305, #6378, #6428, #6429, #6431. Two related
sub-themes: generated C# quality (reserved-keyword identifier collisions,
duplicate type names across same-root forms, dropped procedure
arguments/return values, assignments copied instead of lowered, `WAIT`
printed as literal source text) and the LINQ descriptor generator
(empty/duplicated catalogs, syntactically-impossible SELECTs accepted,
`GROUP BY`/`HAVING`/join/`UNION` structure discarded).

### 22. xAsset/Studio real-fixture format-parity gaps — `NOT STARTED`

~20 issues: #5957-#5975, #6078-#6083. Studio flattens real VFP9 MNX menu
hierarchies, misplaces nearly every object in real FRX reports, drops
qualified SCX parent paths, and several generated output formats (APP,
FXP, OCX, FLL) are confirmed byte-format-invalid against real VFP9 via
this project's own fixture-based verification discipline (`bug,
test-coverage` labels). Also Visual Studio project-analysis scanners
corrupting legacy ANSI source and misinterpreting comments/TEXT payloads
as executable. Related to, but distinct from, cluster 11
(Studio/Designer/Builder, which is about designer UNDO/dry-run/read-only
violations rather than output-format fidelity) and cluster 7
(Menu/Popup, which is runtime MNX *behavior* rather than Studio's
MNX *parsing*).

### 23. COM/event/object-lifecycle reentrancy safety — `NOT STARTED`

~12 issues: #5841, #5847, #5858-#5860, #5870, #6098, #6278-#6280, #6375.
Native object construction UAF when `Init` releases the object mid-call,
UI objects and event sources not revalidated after a reentrant handler
releases them, COM event delivery deadlocking on reentrant disconnect,
form `Release()` destroying child controls before `Destroy` fires or
leaving a phantom reference. Thematically adjacent to cluster 1
(reentrant-cursor UAF) and cluster 2 (session/shutdown) but about
native/COM object lifetime rather than `CursorState`.

### 24. Type-coercion / three-valued NULL-logic correctness — `IN PROGRESS`

**Started 2026-10-01:** operator, `BETWEEN`, `INLIST`, `EMPTY`, `ISBLANK`, `NVL` and
`EVL` NULL semantics (#5934, #6140, #5942, #5979) follow
`RQ-CF-PRG-NULL-OPERATOR-SEMANTICS-001`, built on a 73-row retained VFP9 probe
(`~/temp/vfp9-probes/null-semantics-c24/`). Built-in function NULL propagation
(#5936) follows `RQ-CF-PRG-NULL-BUILTIN-PROPAGATION-001`. The operators, `BETWEEN`, `NOT`, unary minus, `IIF` and `ICASE` of #5939, #5940 and
#6141 follow `RQ-CF-PRG-OPERATOR-TYPE-RULES-001`, and the statement conditions of #5939
(`IF`, `DO CASE`, `DO WHILE`, `FOR`/`WHILE` clauses, `SET FILTER`, SQL `WHERE`) follow
`RQ-CF-PRG-STATEMENT-CONDITION-TYPES-001`. The date functions of #6142 follow
`RQ-CF-PRG-DATE-FUNCTION-ARGUMENT-TYPES-001`. The numeric-equality epsilon of #6034
follows `RQ-CF-PRG-NUMERIC-EQUALITY-001` (with `REPLACE` digit loss, #6736, under
`RQ-CF-DBF-NUMERIC-FIELD-STORE-001`). The typed null of #6506 follows
`RQ-CF-PRG-TYPED-NULL-001`. Every issue listed for this cluster now has a fix merged or in
review; what remains are the documented gaps in those rows (the NULL result of an
operation and a variable assigned `.NULL.` stay untyped, VFP9's decimals-based rounding of
computed results is not modelled, `SELECT DISTINCT`/`GROUP BY` keep their tolerance under
#5905, and multi-expression `CALCULATE` is #6738).

~12 issues: #5934, #5936, #5939, #5940, #5942, #5979, #6034, #6140,
#6141, #6142. `EMPTY()`/`ISBLANK()` report `NULL` as empty/blank instead
of `.F.`, logical operators and arithmetic silently truth-test or
coerce non-Logical/NULL operands, `INLIST` coerces null comparisons,
numeric equality merges distinct values within an epsilon. Issue #6506
overlapped this cluster and was handled with its design option 2: `PrgValue` keeps its
kinds and gains `null_declared_type` (the declared type of a NULL read from a field),
which `VARTYPE(x, .T.)` and `TYPE()` use; the other items its text raised (`EMPTY`,
`NVL`, `EVL`, aggregates on NULL) were verified against VFP9 and are covered by
`RQ-CF-PRG-NULL-OPERATOR-SEMANTICS-001` and `RQ-CF-PRG-TYPED-NULL-001`.

### 25. Currency/numeric-precision type fidelity — `DONE`

**Started 2026-10-01:** Currency literals (#6036) and `Y` fields (#6061) follow
`RQ-CF-PRG-CURRENCY-TYPING-001`, and the numeric functions on Currency (#6039) follow
`RQ-CF-PRG-CURRENCY-FUNCTIONS-001`, and Currency overflow (#6037) follows
`RQ-CF-PRG-CURRENCY-OVERFLOW-001`. Exact 64-bit integer arithmetic and ordering on external-function results (#6035) follows
`RQ-CF-PRG-INT64-EXACT-EXPRESSION-001`. Nothing else is open here. Also in this cluster:
exact Currency multiply and divide (#6742) follows `RQ-CF-PRG-CURRENCY-EXACT-MULDIV-001`; Currency `VAL()` (#6728, #5996) follows `RQ-CF-PRG-CURRENCY-VAL-001`; `TRANSFORM` with a currency-only picture (#6168) follows `RQ-CF-PRG-TRANSFORM-CURRENCY-PICTURE-001`; Aggregates keep their operand type (#6040, #6041) under `RQ-CF-PRG-AGGREGATE-TYPES-001`; #6038 (Jet4 Unicode decoding) is an Access-migration
item.

~8 issues: #6035-#6041. `Currency` results from external functions and
aggregates lose fixed-point precision through `double` accumulators,
`CEILING`/`FLOOR` miscompute negative Currency, Date/DateTime/Character
`MIN`/`MAX` aggregates fabricate a Number zero instead of the correct
type. Could be folded into cluster 17 (built-in function correctness) if
picked up together, but kept separate here since these five share one
real root cause (`Currency`'s internal representation not being
preserved through the aggregate/function pipeline).

### 26. CI/build/test infrastructure fixes — `NOT STARTED` (not product bugs)

~15 issues: #5801, #5802, #5805, #5809, #5815, #5816, #5820-#5829.
Windows installer lane aborting on one bad mirror, sanitizer/exporter
coverage gaps, VSIX lifecycle gate failures on VS2026, test fixtures
colliding across concurrent build trees. Lower priority than the
product-facing clusters above — these affect development velocity, not
shipped behavior — but still open and `agent-approved`.

### 27. `[Architecture]` cross-cutting design proposals — `NOT STARTED` (not closeable bugs)

~9 issues: #6017-#6025, #6043. Proposals for durable-publication/
multi-file-recovery contract unification, shared callback/reentrancy/
shutdown ownership rules, legacy-bytes-vs-Unicode boundary separation,
schema-evolution standardization, explicit capability-admission
semantics, and optimizer-correctness/cost-ranking separation. These are
design decisions that would *inform* how several of the clusters above
get fixed, not independently closeable defects — read before starting
cluster 1, 2, 14, or 19 in particular, since their proposals overlap
those clusters' actual fix patterns.

### 28. Native PRG class-system parity residuals (`#3217` umbrella) — `NOT STARTED`

~12 issues, all legacy-numbered slices of umbrella #3217: #3223, #3256,
#3263, #3277, #3334, #3754, #3829, #4239, #4431, #4432, #4617, #4618,
#4630, #4686, #4747, #4753, #5123. `NEWOBJECT` forwarding reserved
slots into `Init`, declarative `ADD OBJECT` support, `ACLASS` appending
a nonexistent ancestor, `PageFrame` mutation parity, `SET SKIP OF
BAR`/`MRKBAR` state, one-to-many `SET SKIP` navigation, native list
collection/`ListBox` parity, defined-menu lifecycle.

### 29. Runtime surface stub replacement (`#3249` umbrella) — `NOT STARTED`

~5 issues: #3250, #3252, #3253, #3254, plus #6044 (found in this sweep,
same theme). `GETPICT`/`GETCOLOR`/`GETFONT`/`VARREAD` host-contract
depth, `AFONT`/`APRINTERS` fixed-stub enumeration, `AGETFILEVERSION`
metadata parity.

### 30. Foundational SQL SELECT / buffering-mode gaps (legacy-numbered) — `NOT STARTED`

~5 issues, high severity despite the small count: #3852 (`TABLEUPDATE()`/
`TABLEREVERT()` don't exist; `CURSORSETPROP`/`CURSORGETPROP` are a
complete no-op stub — buffering modes entirely unimplemented at the time
this was filed; note this may already be substantially addressed by this
session's buffered-`REPLACE`/`TABLEUPDATE()` work on #6047's PR #6505 —
verify current state before assuming it's still fully open), #3958
(`COPY STRUCTURE EXTENDED TO` entirely unimplemented), #3960 (`GROUP
BY`/`HAVING` entirely unimplemented, silently corrupts the query
instead), #3966 (`TOP n` not recognized, corrupts the projection clause
instead of limiting rows), #3972 (aggregate functions in `SELECT` don't
work at all). Predates cluster 3 (SQL federation, which is about
*translating* VFP SQL to other backends) — this is the *native* VFP SQL
engine's own foundational gaps.

## Assignment updates from the 2026-09-26 sweep

The following assignments close the operational gap left by the
representative-range sweep. An issue can appear in more than one cluster when
one verified defect crosses a format boundary and a runtime invariant; this is
intentional and does not create duplicate work.

### 31. Text-file interchange: CSV, DELIMITED, and SDF — `IN PROGRESS`

Twenty newly filed or previously ungrouped issues share the text interchange
boundary between `COPY TO` and `APPEND FROM`: #6511, #6512, #6515, #6519,
#6522, #6528, #6572, #6573, #6579, #6591, #6593, #6598, #6599, #6602,
#6603, #6604, #6607, #6609, #6611, #6612, and #6614. They cover CSV headers
and quotes, blank records, numeric rounding/overflow, SDF record terminators
and field widths, Date/DateTime/Logical serialization, Varchar/Varbinary SDF
layout, omitted Memo-family fields, and the explicit Copperfin text-to-Memo
compatibility policy.

This cluster overlaps cluster 6 for `COPY TO` durability/correctness, cluster
13 for external interchange fidelity, cluster 17 for numeric/date conversion,
and cluster 25 for numeric precision. It is a coherent active execution lane:
finish shared parser/formatter invariants before treating its individual issue
numbers as unrelated.

**2026-09-30:** #6512, #6515 and #6528 (CSV/DELIMITED leading whitespace and
lower-case header) follow `RQ-CF-PRG-TEXT-INTERCHANGE-WHITESPACE-001`. Still open
here: nothing. #6572 (numeric overflow policy) was decided on 2026-09-30: Copperfin
keeps rejecting an over-wide numeric instead of copying VFP9's silent zero or
decimal-dropping. #6573 (rounding into the field scale) follows
`RQ-CF-PRG-CSV-NUMERIC-SCALE-001`.

### 32. File-command operand and path lexical semantics — `IN PROGRESS`

**Started 2026-09-30:** `ERASE`/`DELETE FILE` (#6582, #6589), `COPY FILE`
(#6583, #6587) and `RENAME` (#6585, #6586) bare filenames and wildcards
(`RQ-CF-PRG-FILE-COMMAND-OPERANDS-001`; the shared helpers
`is_bare_file_command_operand`, `expand_file_wildcard` and
`map_wildcard_destination` are reusable). `APPEND FROM` (#6562), `COPY TO`
(#6563), `COPY STRUCTURE TO` (#6565), `SAVE TO` (#6567) and `RESTORE FROM`
(#6568) bare filenames follow in `RQ-CF-PRG-BARE-TABLE-FILE-OPERANDS-001`. Still
open in this cluster: nothing in the file-command lane. The `JUST*()`
drive-relative and 259-byte limits (#6580, #6581, #6595) are covered by
`RQ-CF-PRG-PATH-FUNCTION-LIMITS-001` and the leading/trailing-dot names (#5916)
by `RQ-CF-PRG-PATH-DOT-NAMES-001`.

#6562, #6563, #6565, #6567, #6568, #6582, #6583, #6585, #6586, #6587, and
#6589 all expose the same command-parser seam: documented bare operands or
wildcards are evaluated, ignored, or treated as expressions instead of being
resolved as filesystem designators. They overlap cluster 6 when the command is
`COPY TO`/`COPY STRUCTURE`, and cluster 17 for the `JUST*()` function cases
#6580, #6581, and #6595, but should be investigated through the shared
command-operand parser and path resolver.

### 33. PRG lexical admission and recovery — `IN PROGRESS`

**Started 2026-09-30:** the runtime expression parser now rejects unterminated
string, bracket and brace literals with a localized, catchable error before the
statement executes (#6509, `RQ-CF-PRG-LITERAL-TERMINATION-001`; installed VFP9
rejects all four forms). #6509 stays open for its remaining acceptance
criterion: the static-analysis / package source-validation lane does not yet
flag an unterminated literal, and doing so needs a lexer that honors comments,
`TEXT` blocks and line continuations.

**2026-09-30:** a missing active `#INCLUDE` (#5729) and unbalanced
`#IF`/`#ELSE`/`#ENDIF` structure (#5730) now stop the program with a file-and-line
diagnostic (`RQ-CF-PRG-PREPROCESSOR-STRUCTURE-001`). PRG source loading is now
bounded by configurable byte, aggregate, line and include ceilings (#5731,
`RQ-CF-PRG-SOURCE-RESOURCE-LIMITS-001`; the redundant-copy reduction it lists is
not done). Still open here: the static-analysis lane of #6509.

#6509 (unterminated literals executing), #5729 (missing include ignored),
#5730 (unterminated header conditional removing a parent PRG), and #5731
(unbounded PRG source loading) form a parser-admission and recovery cluster.
They also retain their cluster-15 resource-bound overlap where applicable.
The invariant is that malformed or unbounded PRG source must fail before it
changes execution or compilation state.

### 34. Nonblocking regular-file admission for path inputs — `IN PROGRESS`

Recent owner-approved issues expose a shared boundary: path-based readers,
validators, and runtime commands may block on an unpaired POSIX FIFO or process
an unexpected special file before checking its type. Current verified examples
include #7351 (CDX/index probes), #7350 (audit-chain verification), #7333 and
#7332 (locale review/registry validation), #7327 (polyglot artifact admission),
#7326 (`APPEND FROM`), #7309 (Studio PRG static analysis), #7293 (`FOPEN`),
#7268 (DBF memo sidecar), #7271 (Access LVAL), and #7289 (SQLite federation).
This is a representative cross-subsystem list, not a complete issue registry;
revalidate each issue before work.

The first selected implementation slice is owner-approved #7326: promote the
existing descriptor-bound reader into the neutral platform layer and reuse it
for the shared APPEND FROM text-source load path (SDF, JSON, CSV, DELIMITED,
TAB, DIF, SYLK, and XLS). This prioritizes the shared reader serving eight
formats while retaining each caller's own diagnostic and parsing behavior.

The shared acceptance seam is to make the open/type-check/read sequence
nonblocking and identity-safe for the supported platform, then reject an
unsupported non-regular input before an unbounded read or allocation. It
overlaps cluster 14 when a path can be replaced or redirected between checks,
cluster 15 when input size or structure is unbounded, and the owning format or
runtime cluster for compatibility behavior. Keep the failure policy specific
to each caller; do not turn this cluster into one invented global policy.

## Live work and video-baseline refresh (2026-11-28)

The live public default branch is `main` at
`f38b3ab0292ec0815ce4412318e9e72b29c9665e`. PR #7353 merged at
`f13f960e863ea3c1860b564d057827b214864b72`, and PR #7354 merged at the current
`main` head. The compact `agent-handoff.md` still describes #7354 as awaiting a
push and review; that portion is stale and must not be used as live PR status.
Issue #5620 remains open, as do the directly related #6334 and #6413; all three
were verified open, owner-authored, and `agent-approved` at this refresh.

The owner supplied a fresh-build report from the current `main` commit that
the real VFP9 multi-tag fixture is rejected by the #7354 change. This report
has not yet been independently reproduced, so it is a **verification lead**,
not a confirmed regression or an accepted fail-closed result. The next VFP9
slice must positively parse the real fixture and a synthetic valid multi-tag
CDX, then demonstrate the VFP9 tag names (`ASCTAG`, `DESCTAG`), descending
scan order, and `SEEK` result against the fixture's README oracle. Keep #5620
open until its acceptance evidence passes. Follow with #6334's `SET
ORDER`/ordered scan/`SEEK` behavior, then #6413's multi-expression print
behavior. Do not present the video baseline as established before these
checks pass on a fresh build of public `main`.

The pre-existing open pull requests at this snapshot are #7247 and #7248,
excluding this roadmap-refresh PR. #7248 is stacked on #7247, so resolve and
merge #7247 before treating #7248 as independently mergeable. These
localization PRs remain the current in-flight work; the issue priority order
below applies after that work is resolved.

### Reassigned existing long-tail issues

- #6499 and #6576–#6578 → cluster 1; #6548 and #391 → cluster 23; #6558 →
  clusters 3 and 30.
- #223, #227, #232–#235 → cluster 4 and coverage umbrella #6498; #98,
  #105, #106, and #271 → cluster 9.
- #6537, #6539, and #6541 → clusters 6 and/or 13; #6506 and #6525 →
  cluster 24, with #6525 also in cluster 13 and #6498.
- #6531, #6533, #6535, #6543, #6544, #6504, #6580, #6581, #6595 → cluster
  17; #6518, #6527, #6530 → cluster 26; #6523, #6532, #6543, #6567, and
  #6568 → coverage umbrella #6498.

## Umbrella and singleton tracking (outside the 12 clusters)

### Coverage-hunt umbrella #6498 — `IN PROGRESS`

A targeted coverage campaign (not a shared-root-cause cluster) linking 8
issues total: 3 newly-scoped children plus 5 pre-existing "do not
duplicate" issues the umbrella explicitly tracks to closure. Per the
umbrella's own text: "Close this cluster only when each linked issue is
closed with evidence or an explicit, owner-reviewed exclusion is
recorded" — so #6498 itself does not close on the 3 children alone.

Newly-scoped children:

- #6495 (concurrency state-sequence hunt) — `DONE`, PR #6500, merged
  `bac49af30`. Surfaced #6499 (filed, not fixed, see cluster 1 above).
- #6496 (migration fidelity: NULL, deleted rows, memos, multi-file
  recovery) — `DONE`, PR #6516 merged 2026-09-24. Its bounded campaign
  measured peak RSS and surfaced prerequisite defects #5631, #5567, and
  #6047, all merged separately.
- #6497 (release-lifecycle coverage) — `DONE`, PR #6517 merged
  2026-09-24. The bounded campaign closed its package-lifecycle slice; the
  remaining macOS/Linux and VSIX lifecycle evidence is tracked by #6527 and
  #6530 in cluster 26.

Pre-existing linked issues (all confirmed `OPEN` as of 2026-09-23, not
otherwise clustered above):

- #5800 (fuzz coverage for most production parsers beyond the DBF
  header) — `NOT STARTED`.
- #5804 (deterministic allocation-failure coverage for critical
  operations) — `NOT STARTED`.
- #222 (`[gap-03]` disk I/O failure injection / staged-write rollback)
  — `NOT STARTED`.
- #5802 (continuous real-VFP9 interoperability validation provisioning)
  — `NOT STARTED`.
- #4403 (MVP release: archive runtime recovery traceability evidence)
  — `NOT STARTED`.

### Singleton follow-ups

- #6499 (FLOCK/RLOCK cancellation swallowed in retry loop) — fixed by
  the lock-retry cancellation change (`RQ-CF-PRG-LOCK-RETRY-CANCEL-001`); a
  cancelled explicit lock attempt now halts the task. Formerly assigned to
  cluster 1.
- #6506 (`PrgValue`/`VARTYPE()`/`EMPTY()`/`NVL()`/`EVL()`/aggregate-on-NULL
  semantics redesign) — fixed by the typed-null change
  (`RQ-CF-PRG-TYPED-NULL-001`); its open VFP9 questions were verified (aggregates
  skip NULLs, unlike the issue's assumption). Assigned to cluster 24.
- #6492 (`PREVIEW` inside a quoted REPORT/LABEL `TO FILE` path incorrectly
  enters preview mode) — reproduced, not fixed, and assigned to cluster 6
  because it is a REPORT/LABEL output-command parser defect.
- #5680 (staged-import authority) — open, partial, and assigned to cluster
  13 because it governs migration/import publication authority.

## Recommended order

Prioritize shared reach and dependencies while preserving the owner's current
PR queue and video-baseline requirements. Revalidate all issue and PR state
immediately before acting.

1. **Finish the in-flight localization PR chain:** #7247, then its stacked
   child #7248. They are open at this snapshot; #7247 is the base of #7248.
   Do not count either as resolved from earlier review or check evidence on a
   different head.
2. **Establish the VFP9 promotional baseline:** first reproduce or refute the
   reported #7354 real-fixture rejection with a positive real and synthetic
   multi-tag test; continue #5620 until tag decoding is accepted, then #6334
   for tag selection, descending order and `SEEK`, then #6413 for multi-value
   print output. These are the owner's explicit VFP9 priority chain, not a
   claim that any behavior is fixed.
3. **Land high-reach input-boundary work:** cluster 34 (nonblocking regular
   file admission), cluster 14 (path identity and TOCTOU), and cluster 15
   (size/depth bounds). Prefer shared open-and-validate helpers where the
   same invariant truly applies; preserve caller-specific compatibility
   semantics and avoid duplicating cluster membership as separate work.
4. **Protect data and format fidelity:** clusters 4, 13, and 16, with
   cluster 19's concurrent DBF mutation safeguards. These cover hostile DBF
   parsing, import/export translation, index structure, and shared storage
   invariants; select slices where one change protects multiple consumers.
5. **Unblock language and command reuse:** clusters 32 and 33 for path
   operands and PRG lexical admission, then clusters 1, 2, and 24 for shared
   runtime lifecycle, shutdown, and type/coercion invariants. Cross-link
   cluster 17 only when a shared function-family mechanism is evidenced;
   otherwise split by function family as already specified there.
6. **Continue backend and toolchain foundations:** clusters 3, 18, 20, 21,
   26, 27, and 30 according to downstream dependency reach; prioritize a
   prerequisite that unlocks several surfaces over a broad but independent
   feature family.
7. **Schedule larger product-surface work:** clusters 5–12, 22–23, and
   28–29, including Studio/designer, interactive UI, menu, and runtime-surface
   feature gaps. Split each into testable acceptance slices before starting.

Within any step, sort candidates by (a) number of distinct consumers blocked,
(b) data-loss/security/runtime-containment severity, (c) availability of
independent compatibility evidence and a shared regression test, then (d)
implementation cost. This is a planning heuristic, not permission to combine
independent issues or weaken a governing requirement.

Re-survey the full backlog periodically (see [Scale reality](#scale-reality)
for the exact command) — this categorization will itself go stale the
same way the original 12-cluster list did.
