# VFP9 CDX order and seek fixture (#6334)

This task-owned synthetic table and compound CDX were created by the installed
Visual FoxPro 9 COM server on the owner's `copperfin-vfp9-win11` VM on
2026-11-28. The recorded native version is `09.00.0000.7423`. No customer data
is present. `capture.prg` generates the table, six tags, complete ordered-scan
rows, and SEEK observations; `order-probe.prg` records missing-order,
rollback, numeric-range, and `OF` results. `run-capture.ps1` selects a fresh
task-specific directory before invoking the two programs through COM.

The table has 4,096 rows inserted by a deterministic coprime stride rather
than ID order. It varies character-key length and shared prefixes, contains
32-way duplicate groups, 250 distinct balance keys repeated across rows, 3,650
date values, five regions, and logical values. Its compound CDX has six tags: ascending and
descending account names, duplicate group codes, integer IDs, duplicate
balances, and dates. The native scan capture contains 24,576 data rows (4,096
for each tag), plus its header.

The captured scan endpoints are:

| Tag | Key | VFP9 first ID | VFP9 last ID |
| --- | --- | ---: | ---: |
| `NAMEASC` | `acct_name` ascending | 4 | 4094 |
| `NAMEDESC` | `acct_name` descending | 4094 | 4 |
| `GROUPDUP` | `group_code` ascending, ties by physical record | 1184 | 415 |
| `IDASC` | integer `id` ascending | 1 | 4096 |
| `BALASC` | numeric `balance` ascending | 2250 | 2277 |
| `DATEASC` | `opened` ascending | 3650 | 3649 |

## Native observations

The full ordered rows are retained in `order-scan.tsv`, and boundary/duplicate
SEEK probes are in `seek.tsv`. With `SET COLLATE TO "MACHINE"`, `SET EXACT OFF`,
and `SET NEAR OFF`, VFP9 found the exact character, numeric, and duplicate
keys shown in `seek.tsv`. Missing character keys and numeric keys below and
above the indexed range returned false and moved to EOF. The duplicate-group
SEEK returned the first native tie at physical RECNO 12 (ID 1184). The full
captures are preserved to compare every runtime row, not only the endpoints.

`set-order.tsv` preserves native VFP9 results as a frozen reference: a bare
missing order and an explicit missing tag raise error 12, while numeric order
7 raises error 1683; all three leave active `NAMEASC` and RECNO 1772 unchanged.
This first Copperfin slice verifies that missing-designator diagnostics are
catchable and preserve order/RECNO, but retains Copperfin's existing generic
diagnostic and does not claim native error-number or message parity. The
captured codes/messages remain acceptance evidence for later work. The
documented `TAG NAMEDESC OF cdx6334.cdx IN Indexed` form succeeds and changes
the active order to `NAMEDESC` without moving RECNO. This only probes `OF` on
the table's own compound CDX; implementation of `OF` and selection/precedence
across independent CDXs remain separate.

These are native reference observations, not claims that Copperfin passes the
same behaviors. The fixture is a data-and-oracle baseline for bounded #6334
runtime regression work; it does not complete the issue's IDX precedence,
independent-CDX path rules, callback rollback, or full VFP9 order-numbering
acceptance criteria.

VFP9's captured text files retain their original CRLF line endings. The
terminal empty columns in the final `set-order.tsv` row represent the empty
error-number and error-message fields for a successful command; they are
preserved as empty TSV columns.

## Reproduction

On the authorized VFP9 VM, place `capture.prg`, `order-probe.prg`, and
`run-capture.ps1` in one new task-specific directory under the test account's
Documents folder. `run-capture.ps1` invokes VFP9 through
`VisualFoxPro.Application`; the runner explicitly sets VFP's default folder
because this COM server's `USERPROFILE` is the system profile. It should report
`complete=TRUE`, 4,096 rows, and six tags before the captured files are
accepted. The frozen files in this fixture are the result of the recorded run.

## Frozen input and observation hashes

`SHA256SUMS.txt` pins the exact files used by tests. In particular, the native
DBF/CDX pair must not be regenerated or edited when comparing test outcomes;
reruns are new captures and must be kept separately until their differences
are understood.
