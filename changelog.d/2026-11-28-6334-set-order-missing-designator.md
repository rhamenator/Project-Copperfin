- 2026-11-28: Unresolved `SET ORDER TO` designators now raise Copperfin's
  existing catchable missing-order error without changing the cursor's active
  order or position (#6334). Copperfin's temporary-expression extension remains
  available through the explicit `SET ORDER TO EXPRESSION <expr>` form, and a
  tag named `EXPRESSION` remains selectable with standard clauses. Explicit
  `SEEK ... TAG/ORDER` rejects a missing explicit order instead of treating its
  name as a field expression, while a normal miss remains nonfatal after a
  handled order error. Unsupported `EXPRESSION OF ...` syntax fails closed.
  Added a frozen 4,096-row, six-tag VFP9 CDX fixture and native scan/SEEK reference
  observations. Runtime regression coverage checks sorted top/bottom
  navigation, formatted numeric and duplicate-key SEEK, missing-order rollback,
  missing explicit SEEK-order rejection and normal-miss behavior, unsupported
  `EXPRESSION OF` rollback, and the `EXPRESSION` tag-name case against native
  and synthetic inputs.
  Native VFP9 error-number/message parity (captured missing-name 12 and
  out-of-range 1683) and the remaining #6334 selection rules are not claimed
  complete.
  `RQ-CF-PRG-SET-ORDER-DESIGNATOR-001`.
