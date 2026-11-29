- 2026-11-28: Unresolved `SET ORDER TO` designators now raise the existing
  catchable missing-order error without changing the cursor's active order or
  position (#6334). Copperfin's temporary-expression extension remains
  available through the explicit `SET ORDER TO EXPRESSION <expr>` form. Added
  a frozen 4,096-row, six-tag VFP9 CDX fixture and native scan/SEEK reference
  observations. Runtime regression coverage checks sorted top/bottom navigation,
  numeric and duplicate-key SEEK, and missing-order rollback against the native
  table. The remaining #6334 selection rules are not claimed complete.
  `RQ-CF-PRG-SET-ORDER-DESIGNATOR-001`.
