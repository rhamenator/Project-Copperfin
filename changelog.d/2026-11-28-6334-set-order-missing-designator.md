- 2026-11-28: Unresolved `SET ORDER TO` designators now raise the existing
  catchable missing-order error without changing the cursor's active order or
  position (#6334). Copperfin's temporary-expression extension remains
  available through the explicit `SET ORDER TO EXPRESSION <expr>` form, and a
  tag named `EXPRESSION` remains selectable with standard clauses. Explicit
  `SEEK ... TAG` rejects a missing tag instead of treating its name as a field
  expression. Added a
  frozen 4,096-row, six-tag VFP9 CDX fixture and native scan/SEEK reference
  observations. Runtime regression coverage checks sorted top/bottom
  navigation, formatted numeric and duplicate-key SEEK, missing-order rollback,
  missing explicit SEEK-tag rejection, and the `EXPRESSION` tag-name case
  against native and synthetic inputs. The
  remaining #6334 selection rules are not claimed complete.
  `RQ-CF-PRG-SET-ORDER-DESIGNATOR-001`.
