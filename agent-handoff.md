# Agent Handoff

## Last shipped slice

PR #7373, the `_NullFlags` descriptor-ownership slice under #6094, merged to
`main` as `d94b0f5a3ac0287ee06c5c4e136af87b7cdcb3f8` from exact head
`3b242057044116aff63eb791ed9864286f5b5dc9`. Its clean Codex review and all
required hosted checks matched that head. #6094 remains open for its broader
field-layout and sidecar-preservation acceptance criteria.

## Active bounded slice — ordinary DBF field overlap under #6094

Worktree `/home/rich/.codex/worktrees/dbf-field-layout-overlap-6094/Project-Copperfin`,
branch `fix/dbf-field-layout-overlap-6094`, is based on exact `origin/main`
`d94b0f5a3ac0287ee06c5c4e136af87b7cdcb3f8`. This slice shares the field-range
overlap calculation across asset inspection, full/fields-only parsing,
mutation preflight, and staged raw-record admission. The owner-authored issue
reproduction (`FIRST C(8)` at byte 1, `SECOND C(8)` at byte 5) is rejected with
both names and inclusive range `5..8`; malformed layouts expose no partial
parse result and all covered mutation failures preserve the DBF bytes.

Implementation, regression tests, traceability, localization entries, and a
changelog fragment are prepared. The six focused/broader GNU 15.2 Release
CTest targets passed: `test_dbf_null_hardening`, `test_vfp_assets`,
`test_localization`, `test_locale_review_status`,
`test_locale_review_status_negative`, and
`test_locale_catalog_install_contract`. Locale review-status and changelog
validation passed; new es-419 and pt-BR strings are candidate translations,
not human-reviewed. The compile log also records a missing-field-initializer
warning in existing `prg_engine_dispatch.inl`; it did not fail the build.
Evidence is under
`/mnt/build-artifacts/copperfin/evidence/issue-6094-field-overlap/`.

## Active pull request — #7374

PR #7374 is open from `fix/dbf-field-layout-overlap-6094`. The implementation
commit `2e1086a4decf4c410985c4fa436be970cf97a084` is signed with DCO and GPG.
This handoff update changes the PR head; request Codex review and use hosted
check results only for the resulting live PR head. #6094 is intentionally not
closed by this PR. Source fingerprint and local logs are under
`/mnt/build-artifacts/copperfin/evidence/issue-6094-field-overlap/`.

## Next action

Request Codex review on the current exact PR head. Resolve any actionable
feedback, and merge only after clean exact-head review, all required hosted
checks, and resolved review conversations.

This slice does not complete #6094. Descriptor-type mixes, deletion-marker
and bounds validation, sidecar preservation for DBF/memo/index files, and
broader mutation-path qualification remain open.

## Deferred admitted issues

- #7235: reject `_NullFlags` capacity overflow before create/rewrite I/O.
- #7372: reject missing, short, and out-of-record bitmaps at mutation boundaries.
- #7282: defer until fresh exact failure or owner steering.
