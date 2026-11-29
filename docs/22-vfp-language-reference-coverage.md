# VFP Language Reference Coverage

- PRG `?` / `??` print-expression slice (#6413, 2026-11-29): top-level
  comma-separated expressions are retained as ordered output events; nested
  calls and commas in quoted or bracket-delimited literals stay within their
  expression, including when bracket literals contain quote or grouping
  characters after comparison and containment operators. Events distinguish
  `?` line starts from `??` continuation and
  apply the documented `SET SPACE` ON default and ON/OFF separators. Focused
  Linux control-flow and task-output tests pass. Output-sink routing, formatter
  clauses, full SET scope/save-restore, and error-edge parity remain open; this
  is not full #6413 closure.

- RemoveListItem Numeric/exact stable-ID admission (#5611/#6776,2026-10-13):
  [Independent installed VFP9/help/parent map](../tests/fixtures/vfp9-removelistitem-numeric/README.md)
  preceded helper/assertions/configuration. Stable IDs, NOT display rows:
  sparse2.9 raises1234 while11.9 removesID11; inclusive1..32767 argument
  admission, invalid/nonfinite11 vs admitted absent1234 (also empty controls),
  BOTH-sign definedlow32 aliases only in explicit VFP9 mode. Finite/default
  truncation, lossless exact integers/NaN/binary boundaries derive from named
  parents; no native CAST/NaN syntax claim. Configure RST/binding BEFORE
  population, capture before-count and distinguish evaluation/setup/invocation.
  Native source0.9999999999999999 evaluates1, not a binary-nextafter oracle;
  high-ID setup32768 rejects, not successful lookup evidence.
  Both initial original75 and explicitly refrozen repeated original75 finish
  before wiring. Only the old absent77 catch1234/control-object scaffold was
  corrected, all old state/metadata/selection/Init assertions retained; late
  native12-call pair corroborates original pre-code absence rule, not backdated
  recovery. Initialfive unchanged; wrong-location interrupted130 and missing
  CLI-C++20 compile1 evidence retained as failures, not acceptance.
  Final bounded coherent materialized-unbound exacttypedRST0/trimmed-empty
  binding/one selected Numeric-exact arm uses existing current-session policy
  and unchanged shared slot remover. GNU75/75 PASS555.61s and Clang ASan/UBSan/
  float-cast-overflow75/75 PASS3360.92s/all224direct-four776public/all248hashes;
  both144 NON-NATIVE excluded-scope fullrawcmp0/bothsix preservationgroups0.
  Full raw/status/source/hash chronology is retained in the linked phase audit.
  Five documentation contracts PASS5/5/333.31s; bounded medium delegated
  development DQ-DV self-review/automated walkthrough complete in README,
  not independenthuman/high-hazard qualification. Final result records receive
  a separate fast contract recheck, slow workflow source unchanged. Signed
  exact-head review/postpush/11green/resolved conversations remain integration
  gates. Shared successful state/return/types/binding/otherRST/lifecycle/parser,
  separate7163/7164/7169/7171 and parent/hazard/release closure remain excluded.

- RemoveItem Numeric/exact display-row admission recovery (#5611/#6776,2026-10-12):
  [Independent installed VFP9/help/parent map](../tests/fixtures/vfp9-removeitem-numeric/README.md)
  precedes helper/assertions/configuration. Both native controls, dense/sparse
  identities, two-column cells/payload, fractions truncating to display rows,
  inclusive1..32768 admission/invalid11/absent1234 and BOTH-sign VFP9 low32
  aliases measured in three matching423/297/180-call pairs. Default finite
  truncation/exact1..32768 and NaN11/exact extended integers derive from named
  owner numeric policy/hazards; no native CAST/NaN syntax claim.
  Initial fivefrozen198direct/four556public unchanged. BOTH complete original70
  GNU66/70/516.19s and Clang ASan/UBSan/float-cast-overflow66/70/3218.18s,
  onlyfournewpublicfail/all65previous+newdirect pass/identical4600 failures/
  all33 before-after hashes. Only afterwards bounded materialized-unbound
  RST0/emptyControlSource/coherent storage/one-argument Numeric/exact arm wired,
  current-session behavior reused. Shared removal/focus/text/top/return,
  types/omitted/extras/bound/RowSource/RemoveListItem and parser unchanged.
  Review4252485330 clarifies unbound as trimmed-empty ControlSource: fresh
  paired36-call installedVFP9 observation confirms empty/space/tab-spaces
  equivalence; separate supplemental72 frozen/pre-fix GNU+Clang120failures
  precede one-line guard correction/additive07 hook. Initial five frozen and
  old assertions unchanged. Revised GNU70/70 PASS516.71s/Clang sanitizer70/70
  PASS3213.58s/all34hashes/supplemental72/both144rawcmp/bothsixgroups PASS;
  contracts5/5 PASS345.35s/213fragments, bounded delegated DQ-DV renewed in
  README, not independenthuman/high-hazard. Two relative-root driver failures
  retained; only nonfrozen command corrected, no source/assertion weakening.
  Signedfix/freshactual exactheadreview/postpush70/CI still integration gates.
  Second review4253248168 exact-zero RowSourceType recovery: fresh paired36
  explicit nativeRST0 before NEW72 extension literals. First freeze had16
  object-count scaffold errors/120selected failures; premature local migration
  stopped/restoredf16, evidence retained. Only new scaffold counts matching
  control, explicitrefreeze/BOTH repeats ONLY120 selectedfailures before typed
  Number/int64/uint64 zero guard/additive07 hook. Initialfive/first72 unchanged.
  Revised GNU70/70 PASS514.10s/Clang sanitizer70/70 PASS3202.31s, both144cmp/
  both72 supplemental pairs/sixgroups/all35hashes/contracts5of5 PASS339.04s;
  bounded delegated DQ-DV renewed01:17:02Z, not independenthuman/high-hazard.
  Signed exacthead integration gates remain; no logical/string/Currency/
  nonzeroRS expansion.
  Audit correction01:24Z: original review2 paired36 was EMPTY after postpopulation
  RST0 assignment; it does NOT prove populated removal. Corrected native
  configuration-before-population pair36/before3/rawc92fe8e1 corroborates
  original pre-code literals LATE, without assertion/production changes.
  Separate7171 records native RST0 reassignment clearing versus main retention,
  unadmitted/no lifecycle parity claim. DQ-DV renewed with explicit setup order;
  final current-document contracts remain an integration gate.
  Old-head macOS polyglot failure7169 remains separate/unadmitted; native
  selected RemoveItem subjects passed, no rootcause or old-failure erasure.
  Separate7163 successful-state/return and7164 type-admission gaps remain
  unadmitted; neither is hidden as native acceptance or repaired here.
  Fresh144-call excluded-scope baseline is NON-NATIVE preservation only.
  Local bounded verification complete: fixed GNU70/70 PASS521.24s and Clang
  ASan/UBSan/float-cast-overflow70/70 PASS3230.17s/all198-four556 counters/
  all33 hashes; both144-call NON-NATIVE excluded-scope fullrawcmp0/bothsix
  unchanged listgroupsPASS. Fivecontracts5/5/339.63s/213 valid fragments;
  bounded delegated development documentation self-review/automated walkthrough
  complete, not independenthuman/high-hazard. No frozen weakening/refreeze or
  old assertion correction. Signed exact-head post-push70/hosted checks/
  actual clean external review remain integration gates; separate7163/7164,
  parents/family/hazards/release remain open and outside this completion.

- TopItemID Numeric/exact assignment recovery (#5611/#6776,2026-10-12):
  [Independent installedVFP9/help/parent map](../tests/fixtures/vfp9-topitemid-numeric/README.md)
  precedes helper/assertions/configuration. Unique item-ID addressing, accepted
  absent/empty no-op, top pair only and unchanged focus/bits/payload; readonly
  ComboBox and bound/RowSource exclusions preserved. Default checked32/31,
  explicit VFP9 rawUINT32 ceiling46/definedlow32; exact64/NaN parent-derived.
  All verification/frozen original65/fixed65/integration gates pending.
  UPDATE: BOTH frozen original65 completed61/65 GNU1386.86s/Clang ASan-UBSan-
  float-cast-overflow2784.11s, onlyfournewpublicfail/allold60+newdirect284/
  four1445 counts/identical5036 failures/all input hashes unchanged. ONLY after
  both completed, bounded materialized-unbound native Numeric/exact write arm
  and existing typed SETPEM/PUTPEM alias callback wired. Old writer/TopIndex/
  shared synchronizer/types/excluded routes unchanged; full identicalfixed65/
  both scope comparisons/sixgroups/contracts/DQ-DV/integration still pending.
  Absolute empty-state gap7157 is not acceptance or scope expansion.
  Local completion: firstfixed64/65 failure retained, one independently
  corroborated non-frozen old invalid999 False-to-True literal corrected;
  repeated identical65 GNU1371.49s/Clangsanitizers2731.66s PASS/all284-four1445/
  neighbors/both144 scope comparisons/sixgroups/all31 hashes. Five contracts
  5/5/324.11s/212fragments; bounded delegated development DQ-DV walkthrough
  complete, not independenthuman/high-hazard. Frozen five unchanged; signed/
  exact-head external gates remain. Full chronology/source/raws retained.

- TopIndex Numeric/exact assignment recovery (#5611/#6776,2026-10-12):
  [Independent fresh VFP9/help/parent map](../tests/fixtures/vfp9-topindex-numeric/README.md)
  precedes helper/assertions/config. Relative ROW addressing, admitted invalid
  row no-op/current-top preservation, unchanged focus/bits/text/cells/payload;
  ComboBox staysreadonly. Distinct checked default signed32/31, explicitVFP9
  rawUINT32 ceiling46/definedlow32, exact64/NaN parent derivations. Full60
  originals/fixed/verification stillpending; absolute empty-state mismatch
  explicitly retained as separate gap7157, not a numeric-slice constructor fix.
  BOTH complete originals now56/60 GNU1194.39s/Clangsanitizers2287.22s,
  onlyfournewpublicfail/identical5228 unique prefixed assertions, all55old/
  newdirect284 pass/four1445 counters/allfrozen+production+neighbor hashes OK.
  Then bounded native Numeric/exact write arm/typedalias callback bridge wired;
  original writer/TopItemID/synchronizer/types/readonly remainunchanged.
  First fixedcompile failure preserved/private predicate corrected in engine
  only, no frozenchange. Revised identical fixed60/sixgroups nowrunning;
  acceptance/contracts/DQ-DV/signed/externalintegration gates remainpending.
  First fixedGNU59/60/1157.73s passes allfive TopIndex subjects/allcounters;
  sole oldsmoke invalidrow99 expectedFalse corrected toTrue after fresh
  matching exact VFP top3/input99 acceptedno-op corroboration. Full failure/
  oldsource retained, fivefrozen unchanged; repeated full60/sixgroups GNU/
  Clangsanitizers and queued fivecontracts remainpending, not acceptance.
  Repeated full60 nowPASS GNU1155.06s/Clangsanitizers2242.75s, all284/four1445/
  neighbor counters/both sixgroups/all30 hashes; fivecontracts5/5/333.26s/
  211fragments. Boundedmedium delegated development self-review/automated
  walkthrough complete, not independenthuman/high-hazard qualification.
  Signedpostpush/external exact-head review/allrequiredchecks/threads remain
  integration gates, no parent/family/KBX/hazard/release closure.
  Initial PR7159 exacthead postpush60 passed1127.23s, but actual Codex review
  found excluded RowSource scope leak. Both entry routes now explicitly gated
  to materialized/unbound RowSourceType0; fivefrozen unchanged. Supplemental
  144-case excluded-scope diagnostics reproduce104 changed records against
  retained main. BOTH compiler comparisons and full60/sixgroups/contracts
  repeat pending before new fix push/review resolution; oldhead pass is not
  newhead evidence. Separate7157 closing reference removed via keep-open wording.
  Scopefix subsequently PASS both144-call preservation comparisons/full60
  GNU1139.95s/Clangsanitizers2203.87s/all284-four1445/neighbors/both sixgroups/
  all30hashes/fivecontracts5/5/325.06s. Fiveinitialfrozen unchanged; boundedmedium
  delegated development walkthrough renewed. Signedfix/exactheadreview/CI/
  postpush remainintegration gates; oldhead results retained separately.

- ListItemID Numeric/exact assignment recovery (#5611/#6776,2026-10-12):
  [Independent native/help/parent map](../tests/fixtures/vfp9-listitemid-numeric/README.md)
  recorded01:51:13Z BEFORE helper/assertions/configuration. Fresh matching
  302/300,272/270,146/144 installedVFP9 pairs and441-line shipped help separate
  unique ID from display row; absent ID clears0 BOTH classes, no ComboBox
  count+1 sentinel. Accepted ListBox MultiSelect assignment clears ALL bits,
  including valid focus; error46 preserves initial bits/focus/text/payload.
  RQ-CF-PRG-LISTITEMID-NUMERIC-001 maps signed32 checked default31, explicitVFP9
  rawUINT32 ceiling46/defined signed-low32, lossless exact64/NaN derivations,
  distinct UNUSED helper and frozen VR001/002 BEFORE BOTH full55 originals.
  Only existing direct/SETPEM Numeric/exact inputs selected; full verification/
  integration still pending, no type/lifecycle/callback/persistence/parent closure.
  BOTH full55 originals51/55 retained before bounded setter migration; allfive
  frozen inputs unchanged. First fixed GNU54/55 isolated TWO obsolete missing-ID77
  literals in non-frozen list_controls_02; independent matching two-row VFP9
  diagnostics corroborate pre-code absent0. Only those literals corrected;
  repeated complete GNU/Clang55/sixgroups verification pending, not acceptance.
  Repeated full55 subsequently PASS GNU994.77s/Clangsanitizers1825.00s, all284/
  four1216 and neighbor counters/both sixgroups/all27 hashes complete; initialfive
  frozen unchanged. Five contracts PASS337.08s/210fragments. Boundedmedium
  delegated DQ/DV development self-review/walkthrough complete, not independent
  human/high-hazard qualification; signed exact-head external integration gates
  still apply, no parent/family/KBX/hazard/release closure.
  PR7156 merged2026-10-12T05:17:19Z asd3c1340c4, signed/DCO head8b2d387f21;
  exacthead postpush55/55 PASS915.88s, all11required uniquelySUCCESS/actualclean
  Codex6118002131 afterClaude-FIRST/fallback, threads0. Optional fullplatforms
  pending atmerge, notretroactivegreen; parents/hazards remainopen.
  Later exact-head fullLinux/macOS/Windows SUCCESS with retained raw/status/
  hashes: Linux564subjects/0failed/explicitlauncherSkips/840.93s,
  macOS564subjects/0failed/explicitlauncherSkips/569.87s and fourlocale2/2 groups;
  Windows565/565/2560.16s completed06:31:49Z. This is late-platform evidence,
  not a retroactive merge-gate or whole-parent/hazard qualification claim.

- ListIndex Numeric/exact assignment requirements (#5611/#6776,2026-10-11):
  [Independent installed-VFP9/help map](../tests/fixtures/vfp9-listindex-numeric/README.md)
  recorded19:28Z BEFORE helper/assertions/configuration. Three matching native
  pairs distinguish ListBox absentfocus0, ComboBox ListCount+1 sentinel,
  MultiSelect retained bits, positiveUINT32 raw ceiling/error46 and signed-
  boundary aliases. RQ-CF-PRG-LISTINDEX-NUMERIC-001 maps checked signed32 default,
  lossless exact64/NaN derived policy, VR001/002 and boundedmedium DQ/DV/HZ.
  Direct/SETPEM Numeric assignment only; frozen274direct/four1184public and
  BOTH full49 originals retained BEFORE migration: GNU45/49/759.68s and
  Clangsanitizer45/49/1393.60s, onlyfournewpublicfail/identical16704 assertions,
  all44oldsubjects/newdirect pass. [Phase audit](../tests/fixtures/vfp9-listindex-numeric/baseline-audit.md)
  records bounded native assignment adapter, unchanged frozen inputs/shared
  synchronizer; fixed attempt2 GNU45/49/839.34s retained, all direct cases pass
  with8556 SETPEM-only assertions failing. Bounded SETPEM Numeric/exact callback
  routing repaired without frozen changes; identical full49/sixgroups
  driver46697 subsequently completed: GNU49/49 PASS760.09s and Clang
  ASan/UBSan/float-cast-overflow49/49 PASS1409.70s, all274/four1184 counters
  complete, both six unchanged preservationgroups PASS/all24 hashes checked.
  Boundedmedium delegated development DQ/DV self-review/walkthrough complete,
  not independenthuman/high-hazard qualification. Five contracts PASS332.88s.
  Head967 full Linux/macOS CI subsequently found five obsolete empty-control
  expectations in a non-frozen builtin-property smoke. Corrected only those
  literals to independent ComboBox1/ListBox0 observations; both before
  diagnostics reproduce five failures and both after pass. All five initial
  frozen inputs/all24 runtime-neighbor entries unchanged; broader50-subject
  GNU/Clang verification including full runtime_surface was then repeated.
  Expanded verification subsequently PASS: GNU50/50/769.56s and Clang
  sanitizers50/50/1445.84s, full runtime_surface/all counters/both sixgroups/
  all25 hashes verified; repeated contracts5/5 PASS332.66s. PR7155 merged
  asd8005f994 on2026-10-12 at exact signed1d6f22dbf after postpush50/50/765.73s,
  all11required uniquelySUCCESS, clean verified Codex6115825243 after Claude-
  FIRST/fallback and threads0. Optional fullplatform validations pending atmerge,
  not retroactivegreen or parent/hazard/release closure.
  Types/lifecycle/parser/reflection expansion/callbacks/persistence excluded.

- One-argument List Numeric/exact display-row READ recovery (#5611/#6776,
  2026-10-11): RQ-CF-PRG-LIST-INDEX-NUMERIC-001 mapped16:21Z BEFORE helper/
  assertions/configuration. [Independent native/help map](../tests/fixtures/vfp9-list-index-numeric/README.md)
  retains matching302-line/300-call installedVFP9 pairs. Both sparse/dense
  2.9=>second,22.9=>empty; display row is not item identity. Native positiveRAW
  ceiling/negative signed-low32/nonnegative admission are explicit VFP9 only;
  default checked0..INT32_MAX and lossless exact64/NaN are parent-derived.
  VR001/002 and boundedmedium DQ/DV/HZ map precede code. Frozen248/four944,
  BOTH full44-subject originals40/44 retained BEFORE migration, with identical
  3552 selected assertions and onlyfournewNumericpublicfail. Narrow one-argument
  method/raw-property adapter now wired, parser/frozen tests unchanged; identical
  fixed GNU44/44/594.91s and Clangsanitizer44/44/1068.61s PASS with all248/
  four944 and sevenneighborcounts complete, zeroFAIL/no sanitizerreport.
  Both six unchanged preservationgroups PASS. State/types/neighbors preserved; focused
  Logical/NULL admission gap#7153 separate/unadmitted. Five documentation
  contracts5/5/347.85s PASS; boundedmedium development DQ/DV walkthrough and
  delegated self-review complete, not independenthuman/high-hazard signoff.
  PR7154 merged into main252f70bec after all11required uniquelySUCCESS,
  actual clean exact-head Codex6112438131 (head2b8bb142ea), Claude-FIRST and
  authorized fallback, and zero unresolved conversations. Exact signed-head
  postpush44/44 PASS591.09s; full Linux/macOS554/554 PASS. Optional Windows
  was pending atmerge, not retroactively green; later exact-head555/555
  PASS1838.02s/raw/hash retained, completedwatcher recoverably cleaned.
  Explicit columns/types/writes/lifecycle/parser/callback atomicity excluded;
  no whole family, parent, hazard or release completion claim.

- One-argument ListItem Numeric/exact READ recovery (#5611/#6776,2026-10-11):
  RQ-CF-PRG-LISTITEM-NUMERIC-001 mapped13:18Z before helper/assertions/config.
  [Independent VFP9/help map](../tests/fixtures/vfp9-listitem-numeric/README.md)
  retains matching302-line/300-call dense/sparse controls. Character lookup is
  by unique ID, not row position. Native positiveRAW ceiling and converted-
  negative rejection distinguish ListItem from ItemIDToIndex; negative low32
  aliases/negative huge and Infinity zero are explicit VFP9 only. Default
  checked0..INT32_MAX/exact64/NaN policy is parent-derived. Implicit column1
  only; explicit columns/types/writes/lifecycle/parser remain separate.
  Both full39-subject originals retained before migration, GNU35/39 and Clang
  sanitizer35/39, onlyfournewpublicfail, complete248/four944 counts. Narrow
  one-argument method/raw-property adapter wired; no parser edit. Identical
  fixed GNU39/39/468.01s and Clangsanitizer39/39/821.67s pass with all counts.
  Both six unchanged preservation groups pass. Boundedmedium development DQ/DV
  walkthrough/delegated self-review complete; five documentation contracts
  PASS5/5/333.19s, full raw/hash retained. PR7152 mergedmainf77021174 with
  all11requiredgreen/actualcleanexact-headCodex6110506059/resolvedconversations;
  signed-head postpush39/39 PASS460.36s. Optional fullLinux/macOS549/549 PASS;
  fullWindows pending atmerge, not retroactivegreen.
  Type gap#7151 is separate/unadmitted. No whole-call/high-hazard/release/parent
  closure.

- ItemIDToIndex Numeric/exact item-ID READ recovery (#5611/#6776,2026-10-11):
  RQ-CF-PRG-ITEMIDTOINDEX-NUMERIC-001 mapped before helper/assertions/config.
  [Independent installed VFP9/help recovery](../tests/fixtures/vfp9-itemidtoindex-numeric/README.md)
  retains matching302-line/300-call sparse11/22/33 and dense1/2/3 observations.
  Input is a unique item ID, returned Numeric is its one-based display row;
  fractions truncate, ordinary negative/zero/missing IDs return0. Native
  both-sign low32 aliases and huge/Infinity0 are explicit VFP9 only; default
  signed32/localized31/exact64/NaN boundaries are parent-derived.
  Distinct helper stayed UNUSED through both full original suites: GNU30/34
  and Clang30/34, onlyfournewpublicfail, frozen248/four944 counters complete.
  Bounded method/raw-selector migration follows retained evidence; fixed GNU
  34/34/348.49s and Clang sanitizer34/34/627.52s pass with all counters complete.
  Both pass six unchanged preservation groups. Boundedmedium development DQ/DV
  walkthrough/self-review complete; five documentation contracts PASS334.24s.
  Exact-head integration remains pending. Type gap#7149 is separate.
  No type/write/
  RowSource/lifecycle/general parser/parent or release qualification claim.

- IndexToItemID Numeric/exact row-index read recovery (#5611/#6776,2026-10-11):
  RQ-CF-PRG-INDEXTOITEMID-NUMERIC-001 mapped before code/config.
  [Independent VFP9/help recovery and phase audit](../tests/fixtures/vfp9-indextoitemid-numeric/README.md)
  distinguish row position from sparse IDs11/22/33 and both-sign native low32
  aliases from default checked signed32. Negative/zero/missing rows return
  Numeric0, unlike SelectedID's invalid-negative contract. Exact64/NaN/adjacent
  boundaries are derived, not native extended-syntax claims.
  Frozen194direct/four400public; helper UNUSED through both complete originals:
  GNU25/29/231.64s and Clang25/29/378.38s, onlyfournewpublicfail. Fullraws,
  counters and hashes retained before narrow method/raw reflection migration.
  Fixed GNU29/29 PASS234.05s and Clang sanitizer29/29 PASS378.05s; both pass
  six unchanged preservation groups, frozen inputs/all counters unchanged,
  zero FAIL. Bounded medium development DQ/DV walkthrough/self-review complete;
  five documentation contracts PASS335.83s, full raw/hash retained;
  exact-head integration remains pending.
  Only Numeric/exact READ conversion and its raw property-first route; parser,
  non-Numeric/NULL/Currency/arity, writes/ID lifecycle, RowSource/upstream
  materialization/whole-call atomicity/native64/KBX/parent/release are excluded.

- SelectedID Numeric/exact item-ID read recovery (#5611/#6776,2026-10-11):
  RQ-CF-PRG-SELECTEDID-NUMERIC-001 mapped before helper/assertions/config.
  [Independent installed VFP9/help recovery and phase audit](../tests/fixtures/vfp9-selectedid-numeric/README.md)
  distinguish sparse item IDs from row indices and native raw positive ceiling/
  negative aliases from parent-derived default truncation, exact64 and NaN.
  Frozen200direct/four476public; distinct helper UNUSED through both full
  originals, each19/23 with only four new public runs failing and all counters
  complete. Full raw retained before method-only Numeric/exact read migration;
  fixed GNU23/23 and Clang sanitizers23/23 pass with all200direct/four476public
  and untouched Selected/ItemData/GETCOLOR/numeric/exact/isolation counters.
  Six unchanged preservation groups pass in both builds; bounded medium DQ/DV
  delegated development self-review/walkthrough complete, not independent-human
  signoff. Documentation contracts pass5/5 at the retained checkpoint;
  exact-head external integration remains gated.
  Writes, other types/NULL/Currency/arity,
  ID creation/mutation/lifecycle/general grammar/upstream materialization,
  native extended64 and parent/release closure remain excluded; type gap#7145
  is separate and unadmitted.

- Selected Numeric/exact read-index recovery (#5611/#6776,2026-10-11):
  RQ-CF-PRG-SELECTED-INDEX-NUMERIC-001 mapped before helper/assertions/config.
  [Independent installed VFP9/help recovery and full audit](../tests/fixtures/vfp9-selected-index-numeric/README.md)
  distinguish native raw positive ceiling/negative aliases from parent-derived
  default truncation, exact64 and NaN boundaries. Both final originals retained
  before the method-only Numeric/exact read migration; all five frozen inputs
  unchanged. Fixed GNU18/18 and Clang sanitizers18/18 pass with190direct/four368
  public cases and untouched ItemData/GETCOLOR/numeric/exact/isolation controls.
  The earlier original Clang neighbor timeout remains retained and unexplained.
  Bounded medium DQ/DV development self-review/walkthrough complete; contracts
  pass5/5 at the retained checkpoint, exact-head external integration pending. Writes, other
  types/NULL/Currency/arity, SelectedID, general grammar, whole-call row
  materialization, native extended64 and release/parent closure are excluded.

- Signed32 CAST Numeric/exact recovery (#5611/#6776,2026-10-10):
  RQ-CF-PRG-CAST-INT32-NUMERIC-001 mapped BEFORE helpers/tests/migration.
  [Native fixture](../tests/fixtures/vfp9-cast-int32-numeric/README.md) recovers
  INTEGER/INT/I truncation/low32/huge0 and documents native INT32/LONG absence,
  extension/exact64 derivation and numeric-literal/STR precision boundaries.
  Default signed32/error11 versus explicit VFP9 quirks; four-alias Numeric-only
  architecture, preservation neighbors, hazard/DQ-DV mapping and BOTH original
  baseline gates are defined. BOTH complete originals retained1216selected/zero
  other each (Clang four actual unsafe-cast reports) before Numeric-only dispatch
  migration. Fixed GNU16/16 and Clang sanitizers16/16 PASS with frozen146/4x264
  and all signed64/unsigned64/exact-expression neighbor counters complete.
  Broader GNU11/12 plus dated-fragment repair/check+assembler2/2 verify all12
  planned subjects across runs (not one12/12 invocation); Clang4/4 PASS.
  Bounded development self-review/walkthrough complete; signed-head external
  integration gates remain pending.

- Unsigned64 CAST Numeric/exact extension (#5611/#6776,2026-10-10):
  RQ-CF-PRG-CAST-UINT64-NUMERIC-001 mapped before helper/tests/migration.
  Installed VFP9 controls establish ordinary INTEGER truncation and absence of
  UINT64/ULONGLONG/UBIGINT, not native unsigned64 semantics.
  [Fixture](../tests/fixtures/vfp9-cast-uint64-numeric/README.md) records the
  parent-derived finite truncated Numeric domain[0,2^64), full exact unsigned
  identity/nonnegative signed admission, and localized atomic error11 in both
  modes. Negative fractions in(-1,0) truncate to0; negative exact integers do
  not wrap. Frozen62direct/4x159fresh public literal cases; the distinct helper
  remained unused through BOTH complete originals (960selected/zero other;
  Clang four actual unsafe-cast reports) before unsigned-only migration.
  Fixed GNU11/11 and Clang sanitizer11/11 PASS; all62/4x159 new and56/4x141
  old counters/exact-expression complete. Broader GNU12/12(all7contracts) and
  Clang4/4 PASS, no sanitizer diagnostics/leaks disabled. Full raw hashes and
  completed bounded medium DQ/DV development self-review/automated walkthrough/
  rollback retained. Not native unsigned64/type/Currency/arity/platform/leak/
  independent-human/high-hazard/release/family/parent acceptance. Exact-head
  hosted/clean-review/resolved-conversation gates passed for signedd10f223f35:
  PR#7126 merged8988225cf9 with all36checks/all11required green, actual clean
  Codex6094132735 after Claude-first/fallback and zero unresolved conversations
  (gate6094561264). Windows495/495PASS; signed postpush11/11PASS.

- Signed64 CAST Numeric/exact extension (#5611/#6776,2026-10-10):
  RQ-CF-PRG-CAST-INT64-NUMERIC-001 mapped before helper/tests/migration.
  Three matching installed VFP9 runs establish ordinary INTEGER truncation and
  absence of INT64/LONGLONG/BIGINT, not native64 semantics. Owner-derived
  finite Numeric truncation in[-2^63,2^63), exact signed64 identity/unsigned
  admission throughINT64_MAX and localized atomic error11 apply in both modes.
  [Fixture](../tests/fixtures/vfp9-cast-int64-numeric/README.md) retains explicit
  preservation-control refreeze/incomplete attempt and BOTH complete originals
  with672 selected failures/zero other before signed64-only migration; Clang
  original records four real unsafe-cast diagnostics, not clean acceptance.
  Fixed GNU7/7 and Clang sanitizer7/7 PASS, actual56direct/4x141public each;
  broader GNU11/11 plus portable CLR1/1 and Clang4/4 PASS, no unexpected failures
  or sanitizer diagnostics/leaks disabled. Raw logs/hashes and completed bounded
  medium-misuse delegated self-review/walkthrough/rollback retained. Not native
  signed64/type/Currency/unsigned CAST/arity/persistence/leak/full-platform/
  independent-human/high-hazard/release/family/parent acceptance. Exact-head
  review/hosted gates passed for signed672d344768: PR#7125 merged e2c16c3c2
  with all36checks/all11required green, actual clean Codex6092967948 after
  Claude-first/fallback, and zero unresolved conversations (gate6093226220).

- BIT-family 32-bit contract (#6874/#5611/#6776,2026-11-07): all nine
  `BIT*` functions perform their bit operations on `std::uint32_t` patterns.
  In COPPERFIN mode, the non-shift functions currently reject finite Numeric
  operands outside signed-32, while BITLSHIFT and BITRSHIFT accept int64-range
  operands and project their low 32 bits; #6873 retains the unresolved policy
  decision for the former range. BITAND, BITOR and BITXOR reject a
  one-argument call with error 1229 and fold two or more operands;
  zero-argument behavior remains outside this contract. BITNOT complements
  one pattern; BITSET,
  BITCLEAR and BITTEST validate a converted index in 0..31 before constructing
  a mask; BITLSHIFT and BITRSHIFT validate a converted count in 0..31 before
  shifting. Numeric results are returned using the corresponding signed
  32-bit Integer value, while BITTEST returns Logical. Invalid indexes, shift
  counts plus the table's range/nonfinite rejections use catchable
  compatibility errors; the BIT-family paths do not directly construct a
  plain `std::runtime_error`. The unified two-mode table exercises every function;
  the detailed per-function fixtures retain their independently recovered
  conversion boundaries. This contract does not decide #6873's unresolved
  COPPERFIN operand range/type policy or claim mixed-type native parity.

- BITSET Numeric/exact recovery (#5611/#6776/#6871,2026-10-09):
  RQ-CF-PRG-BITSET-NUMERIC-001 mapped before helpers/tests/migration.
  Independent initial plus3 matching186-line/184call installed VFP9 7423
  observations recover value via positions0/1, position via values0/-1,
  all32 bits, fractional truncation and low32/huge/infinity0 before range checks.
  [Fixture](../tests/fixtures/vfp9-bitset-numeric/README.md) distinguishes
  parent-derived default signed32/error11 and exact64/NaN containment.
  Frozen206direct/792public; BOTH complete originals15.15s/30.00s retain540
  byte-identical selected failures and zero unrelated before BITSET-only migration.
  Earlier disk-backed GNU interruption remains incomplete, separately retained.
  Fixed GNU focused2/2 and broader17/17 PASS503.65s, including localization and
  seven contracts; fixed Clang ASan/UBSan/float-cast-overflow9/9 PASS167.39s,
  no diagnostics/leaks disabled, include older Numeric/NULL/bit siblings/Collection.
  Private RAM-backed test storage reduces fixture disk writes, not persistence/
  disk or timeout-optimum qualification. Validate both arguments even after-1;
  defined signed32 int64 result, all frozen inputs/shared helpers unchanged.
  Bounded medium-misuse development self-review/walkthrough/rollback complete;
  not independent-human/high-hazard or full-native/type/binary/arity/platform/
  leak/release/family/parent acceptance. Exact-head review/hosted gates remain.

- BITXOR Numeric/exact recovery (#5611/#6776/#6871,2026-10-09):
  RQ-CF-PRG-BITXOR-NUMERIC-001 mapped BEFORE helper/tests/migration.
  Initial plus three matching112-line/110call installed VFP9 7423 observations
  recover truncation, both-sign low32/huge/infinity0, all26 fractional slots
  and mixed signed XOR/cancellation. [Fixture](../tests/fixtures/vfp9-bitxor-numeric/README.md)
  distinguishes parent-derived default signed32/error11 and exact64/NaN safety.
  Frozen104direct/488public plus unchanged neighbors; BOTH complete original
  GNU/Clang results retained BEFORE migration:388 identical selected failures/
  zero unrelated,8.13s/365.45s/no diagnostics. Incomplete first180s Clang timeout
  retained separately, not complete evidence or a timing/root-cause claim.
  Fixed GNU16/16 PASS449.11s and Clang sanitizers8/8 PASS180.93s/no diagnostics/
  leaks disabled include older Numeric/NULL/BITOR/BITAND/BITNOT/Collection;
  GNU localization/seven contracts. Every operand checked even after prefix
  cancellation; defined signed32 int64 result; all frozen inputs/shared helpers/
  siblings unchanged. Bounded medium-misuse development self-review/walkthrough/
  rollback complete, not independent-human/high-hazard qualification.
  Postpush exact-head proof/review/hosted checks/resolved conversations remain
  integration gates. Type/Currency/binary/arity#7115 remain separate/unimplemented;
  no full-native/platform/leak/release/family/parent acceptance.

- BITOR Numeric/exact recovery (#5611/#6776/#6871,2026-10-09):
  RQ-CF-PRG-BITOR-NUMERIC-001 mapped BEFORE helper/tests/migration.
  Three matching108-line installed VFP9 7423 observations recover truncation,
  both-sign low32/huge/infinity0, signed OR and all26 fractional operand slots.
  [Fixture](../tests/fixtures/vfp9-bitor-numeric/README.md) distinguishes derived
  default signed32/error11 and exact64/NaN safety. Frozen104direct/472public
  plus unchanged neighbors; both original GNU/Clang logs retained BEFORE
  BITOR-only migration:372 identical selected failures/zero unrelated,
  6.03s/10.80s/no diagnostics. Fixed GNU15/15 PASS429.38s and Clang sanitizers
  7/7 PASS131.91s/no diagnostics/leaks disabled include older Numeric/NULL/
  BITAND/BITNOT/Collection; GNU localization/seven contracts. Every operand
  checked after absorbing -1; defined signed32 int64 result; shared bit helpers
  and siblings unchanged. Bounded medium-misuse development self-review/
  walkthrough/rollback complete, not independent-human qualification.
  Postpush exact-head review/hosted checks/resolved conversations remain gates.
  Type/Currency/binary/other functions and unadmitted arity#7111 separate;
  no full-native/platform/leak/release/family/parent acceptance.

- BITAND Numeric/exact recovery (#5611/#6776/#6871,2026-10-09):
  RQ-CF-PRG-BITAND-NUMERIC-001 mapped BEFORE helper/tests/migration.
  Three matching108-line installed VFP9 7423 observations recover truncation,
  both-sign low32/huge-indefinite0/infinity0, mixed signed masks and all26
  fractional operand positions. [Fixture](../tests/fixtures/vfp9-bitand-numeric/README.md)
  distinguishes derived default signed32/error11 and exact64/NaN containment.
  New unused helper and104direct/472public tests frozen before configuration;
  Both unchanged-dispatch originals retained before BITAND-only migration:
  GNU/Clang368identical selected failures/zero unrelated,5.56s/10.70s,
  no sanitizer diagnostics/leaks disabled. Fixed GNU14/14 PASS426.82s and
  Clang sanitizers6/6 PASS117.38s/no diagnostics include frozen104direct/472public,
  unchanged neighbors, older Numeric/NULL/BITNOT/Collection; GNU also covers
  localization/seven contracts. Shared other-bit helper unchanged. Bounded
  medium-misuse development DQ/DV self-review/walkthrough/rollback retained;
  postpush/exact-head review/hosted checks remain gates. Type/Currency/binary/
  other functions stay separate; arity#7108 unadmitted. No independent-human/
  full-native/platform/leak/release/family/parent acceptance claim.

- BITNOT Numeric/exact recovery (#5611/#6776,2026-10-09): installed VFP9
  truncates Numeric fractions before signed32 complement and returns low32
  aliases/huge-indefinite complements. Default checked signed32 admission and
  explicit VFP9 aliases derive from the owner policy. [Fixture](../tests/fixtures/vfp9-bitnot-numeric/README.md)
  mapped requirements before helper/tests/migration. Frozen original GNU/Clang
  baselines have110 identical selected failures/zero unrelated, totals1.25s/
  1.92s, no sanitizer diagnostics. Only BITNOT's selected-session dispatch
  migrated; shared other-bit helpers unchanged. Fixed GNU13/13 PASS412.64s,
  Clang ASan/UBSan/float-cast-overflow5/5 PASS106.62s/no diagnostics/leaks
  disabled;104direct/156public cases, old neighbors, older Numeric/NULL/
  Collection/localization/contracts and medium-misuse development self-review/
  walkthrough/rollback retained. External exact-head review/CI remain gates.
  Currency/type residual#7106, binary signatures and other bit functions remain
  separate; no full native/platform/release/parent acceptance claim.
- Collection Numeric/exact selector recovery (#5611/#6776,2026-10-09):
  RQ-CF-PRG-COLLECTION-SELECTOR-NUMERIC-001 mapped before helper/tests/migration.
  Three matching78-line installed-VFP9 observations recover ordinary fractional
  truncation and both-sign legacy positive aliases with independent Item/Remove
  identities and surviving Count/order. [Fixture](../tests/fixtures/vfp9-collection-selector-numeric/README.md)
  retains source/output hashes, shipped Collection Item/Remove help and actual
  verification plan. Both frozen original baselines retained before migration:
  GNU/Clang398 identical selected failures/zero other, old neighbors PASS,
  totals2.39s/2.96s and no sanitizer diagnostics (leaks disabled). Narrow
  resolver/caller mode migration: fixed GNU15/15 PASS460.79s, Clang sanitizers
  3/3 PASS74.92s/no diagnostics/leaks disabled, earlier focused2/2 PASS2.90s
  retained without a performance/cause claim. Medium-misuse development DQDV
  self-review/walkthrough/rollback retained; exact-head external gates pending. Native error2061,
  Remove(-1) clear-all and Currency parity remain separately unadmitted#7104;
  soft empty/false is a compatibility gap, not a recovered native requirement.

- GETBAR Numeric/exact-integer position conversion (#5611/#6776/#7096,2026-10-08):
  RQ-CF-PRG-GETBAR-NUMERIC-001 mapped BEFORE helper/production migration.
  Independent installed VFP9 7423 three matching134-line/43-operand controls
  over one/three/five-bar RELATIVE layouts recover truncation and both-sign
  low32 positive aliases. [Fixture](../tests/fixtures/vfp9-getbar-numeric/README.md)
  retains hashes, shipped-help one-based-position contract and encountered
  known structural-order gap#6152. Default safe Numeric/exact1..MAX, explicit
  legacy aliases, parent-derived exact64/nonfinite containment and checked
  other coercions. Preserve zero fallback/lookup/order/session/state; native1612
  remains#7096. Frozen original GNU/Clang have172 identical selected identity
  failures/zero unrelated assertions,5.76s/6.21s; old neighbors passed/no
  sanitizer diagnostics. Only selected-session GETBAR callback migrated.
  Fixed GNU14/14 PASS455.76s and Clang sanitizers5/5 PASS18.84s/no diagnostics;
  frozen112direct/468guarded/148inactive cases/three old neighbors plus shared
  queries, older Numeric/localization/seven contracts. Retained full logs,
  medium-misuse development DQ/DV self-review/walkthrough/rollback complete;
  later callback identities guarded, not an independent invocation counter.
  Bounded requirement defined; exact-head hosted/review gates still apply;
  no broad GETBAR/error/type/system-menu/GUI/release acceptance claim.

- PRMBAR Numeric/exact-integer query conversion (#5611/#6776/#5868/#7096,2026-10-08):
  RQ-CF-PRG-PRMBAR-NUMERIC-001 mapped before helper/production migration.
  Independent installed VFP9 7423 three matching125-line singleton RELATIVE
  prompt controls recover truncation and both-sign low32 positive aliases,
  not setter saturation. [Fixture](../tests/fixtures/vfp9-prmbar-numeric/README.md)
  retains hashes and shipped-help interpretation. Default safe Numeric/exact
  domain1..MAX; explicit legacy aliases; parent-derived nonfinite containment
  and checked other coercions. Preserve lookup/normalization/session/state;
  native1612 and GETBAR under#7096 remain separate. Frozen original GCC/Clang
  callbacks exactly110 matching selected identity failures/zero unrelated,
  4.29s/4.47s/no diagnostics. Only selected-session PRMBAR callback migrated;
  fixed GNU13/13 PASS537.34s and Clang sanitizers4/4 PASS13.93s/no diagnostics,
  shared MRKBAR/SKPBAR/old Numeric/localization/contracts included. Frozen
  helper/tests/CMake, retained logs, completed medium-misuse development
  DQ/DV self-review/walkthrough/rollback; not independent human/full native-
  error/type/GUI/leak/platform/release qualification. Bounded requirement
  defined; hosted CI/exact-head review/resolved conversations remain PR gates.

- SKPBAR Numeric/exact-integer identifier conversion (#5611/#6776/#5868,2026-10-08):
  RQ-CF-PRG-SKPBAR-NUMERIC-001 mapped before migration. Independent installed
  VFP9 7423 three matching paired125-line singleton1/2/MAX enabled/disabled controls
  recover truncation/both-sign low32 positive aliases;4294967297 queries1,
  not SET SKIP positive saturation. [Fixture](../tests/fixtures/vfp9-skpbar-numeric/README.md)
  retains help/source/output hashes. Default Numeric/exact1..MAX/otherwise
  existing safe false; explicit legacy aliases. General native1612 gap#7098
  remains separate from first-pass #4617 false policy; type/system-menu/
  other-query/lifecycle work excluded.96direct/372guarded/three old neighbors;
  original55 selected identity failures per compiler, zero unrelated/no diagnostics;
  fixed GCC12/12 PASS468.93s; Clang sanitizers3/3 PASS95.56s and unchanged
  repeat3/3 PASS9.03s/no diagnostics. Shared MRKBAR regression included; slower
  first sanitizer pass retained. DQ/DV development self-review/walkthrough/rollback
  complete, not independent human/full native-error/type/GUI/leak/platform/release
  qualification. Bounded requirement defined; hosted PR gates remain separate.

- MRKBAR Numeric/exact-integer identifier conversion (#5611/#6776/#5868,2026-10-08):
  RQ-CF-PRG-MRKBAR-NUMERIC-001 mapped before migration. Three matching installed
  VFP9 7423 paired125-line singleton1/2/MAX query controls recover truncation
  and both-sign low32 positive aliases;4294967297 queries1, not SET MARK's MAX.
  [Fixture](../tests/fixtures/vfp9-mrkbar-numeric/README.md) retains hashes/help.
  Numeric/exact-integer default1..MAX/otherwise existing safe false; opt-in
  legacy aliases. General native missing-target1612 gap#7095 remains separate
  from preserved first-pass #4618 false lookup policy; type/system-menu/
  other-query/lifecycle work excluded. Checked helper/single selected-session
  callback implemented;96direct/372guarded/three old neighbors. Original
  callback55 selected failures per GCC/Clang, zero unrelated/no diagnostics;
  fixed GCC11/11 PASS485.79s and Clang sanitizers2/2 PASS4.99s/no diagnostics
  (detect_leaks0). Medium-misuse development DQ/DV self-review/walkthrough/
  rollback complete, not independent human/full native-error/type/system-menu/
  GUI/leak/platform/release qualification; bounded requirement defined.

- SET MARK OF BAR Numeric-literal conversion (#5611/#6776/#5868,2026-10-08):
  RQ-CF-PRG-SET-MARK-BAR-NUMERIC-001 mapped before migration to three matching
  installed VFP9 7423 paired125-line singleton1/2/MAX controls, one bar/noactivation.
  Fractions truncate; negative-wide positive aliases/positive>=2^32 MAX;
  converted-1/-2 raises1612 here, not SET SKIP's accepted no-op. Other invalid
  admitted Numeric167; default finite converted1..MAX.
  [Fixture](../tests/fixtures/vfp9-set-mark-bar-numeric/README.md) retains
  source/output hashes/help/scope. General positive missing-target gap#7093,
  queries/type/expression/system-menu/lifecycle separate. Checked conversion
  precedes flag evaluation/state/event, with localized167/1612 in four catalogs.
  70direct/124guarded/32locale cases and three old neighbors; original
  dispatcher372 selected failures per GCC/Clang, zero unrelated/no diagnostics.
  Fixed GCC11/11 PASS459.68s; Clang sanitizers2/2 PASS2.68s/no diagnostics
  (detect_leaks0). Medium-misuse development DQ/DV self-review/walkthrough
  complete, not independent human/full type/GUI/leak/platform/release
  qualification; bounded requirement defined.

- SET SKIP OF BAR Numeric-literal conversion (#5611/#6776/#5868,2026-10-08):
  RQ-CF-PRG-SET-SKIP-BAR-NUMERIC-001 mapped before migration to three matching
  native125-line/40-operand singleton1/2/MAX controls, one bar/noactivation.
  Fractional truncation, negative-wide aliases and positive>=2^32 MAX;
  converted-1/-2 succeeds without changing seeded user skip state, unlike
  ON BAR/ON SELECTION lookup errors. Other invalid admitted Numeric167;
  default finite converted1..MAX. [Fixture](../tests/fixtures/vfp9-set-skip-bar-numeric/README.md)
  retains hashes/help/scope. Checked conversion precedes flag evaluation/state/
  event; four locales supply catchable167. 70direct/124guarded/16locale cases
  and three old neighbors; unchanged original dispatcher412 selected failures
  per GCC/Clang, zero unrelated/no diagnostics. Fixed GCC11/11 PASS465.86s,
  Clang sanitizers2/2 PASS2.26s/no diagnostics (detect_leaks0). Bounded medium-
  misuse DQ/DV development self-review/walkthrough complete, not independent
  human/full type/GUI/leak/release qualification. SET MARK,
  queries, expression/type/system-menu and lifecycle remain separate.

- ON SELECTION BAR Numeric-literal DO/static-action conversion (#5611/#6776/
  #5868,2026-10-08): RQ-CF-PRG-ON-SELECTION-BAR-NUMERIC-001 mapped before
  migration to three matching installed VFP9 7423 singleton runs,250lines/
  40operands x seeds1/2/MAX x two forms, one bar/noactivation. Ordinary
  fractions truncate; negative-wide legacy aliases/positive>=2^32 MAX match
  observed identities. Converted-1/-2 gives1604 here, not ON BAR1612; other
  invalid admitted Numeric167. Default finite converted1..MAX; direct
  nonfinite helper containment does not admit unchanged unparsed syntax.
  [Fixture README](../tests/fixtures/vfp9-on-selection-bar-numeric/README.md)
  retains source/output hashes,296 selected original-dispatch failures per
  GCC/Clang with zero unrelated failures,70 direct/124 guarded/32 locale cases
  and three old neighbors. Two selected sites checked before map/cache mutation;
  GCC11/11 PASS457.26s and Clang sanitizer2/2 PASS2.30s/no diagnostics.
  Defined bounded conversion; medium-misuse DQ/DV development self-review/
  walkthrough complete, not independent human/full type/GUI/release review;
  #6226 expression/general missing-bar admission and #4630 lifecycle remain
  separate, no ON BAR/skip/mark/query or routing/precedence/system-menu change.

- ON BAR ... ACTIVATE POPUP Numeric-literal conversion (#5611/#6776/#5868,
  2026-10-08): RQ-CF-PRG-ON-BAR-NUMERIC-001 is mapped before migration to
  independent VFP9 7423 singleton RELATIVE parent seeds1/2/MAX, at mosttwo
  total bars/noactivation. Three matching complete125-line native runs recover
  truncation, negative-wide aliases1/2 and positive>=2^32 MAX saturation.
  Default finite converted1..INT32_MAX; invalid admitted Numeric localized167
  before binding mutation. Nonfinite rejection is direct helper containment;
  unchanged parser does not admit NaN/inf/overflowed exponent spellings, so
  these tests do not claim catchable167 for unparsed syntax. VFP9 -1/-2 gives1612,
  never binds an unselectable negative key; no native system-menu claim.
  Original dispatcher128 selected failures per GCC/Clang with zero unrelated
  failures/no sanitizer diagnostics.70 direct/58 fresh guarded/four session2/
  16 four-locale cases plus existing ON BAR/menu neighbors. Fixed GCC11/11
  passed472.21s (focused, older Numeric/localization and seven contracts);
  Clang sanitizer focused2/2 passed1.20s without diagnostics/detect_leaks0.
  [Fixture README](../tests/fixtures/vfp9-on-bar-numeric/README.md) retains
  completed development DQ/DV medium-misuse self-review/walkthrough and
  checksummed baseline audit; this bounded requirement is defined.
  #6227 expression/general missing-bar/target admission and #4630 event-loop
  lifecycle remain unfinished. This does not migrate ON SELECTION/skip/mark/
  query or popup ordinal/relative ordering #6152. No full type/GUI/release claim.

- DEFINE BAR Numeric-literal conversion (#5611/#6776,2026-10-08):
  RQ-CF-PRG-DEFINE-BAR-NUMERIC-001 maps installed VFP9 7423 RELATIVE sparse
  popup observations, including seeded small/maximum identities, to a checked
  default converted1..INT32_MAX domain and explicit VFP9 negative-low32 aliases/
  positive>=2^32 saturation to INT32_MAX. Ordinary fractions truncate in BOTH
  modes; native rejection is catchable167. Nonfinite/NaN reject both as a
  derived safety boundary before PROMPT or map mutation. The fixture README
  records three matching67-line native runs, original-dispatch150 selected
  failures per compiler, final GCC focused/contracts9/9 and Clang sanitizers2/2,
  broader Numeric/localization4/4 and development DQ/DV/hazards.68 direct/
  56 fresh guarded/eight locale/four inline-PROMPT session cases and two old
  neighbors pass; the four session cases were added after the baseline.
  Existing sparse allocation and broader parser/menu commands are unchanged.
  #5868 remains unfinished for other bar-number consumers; #6152 retains
  popup ordinal/RELATIVE/order/count behavior, #6225 expression admission.
  The historical non-RELATIVE timeout source is non-runnable text; never repeat
  large native ordinal allocation. No full native/GUI/platform/release claim.

- SLEEP explicit-duration conversion (#5611/#6776,2026-10-08):
  RQ-CF-PRG-SLEEP-DURATION-NUMERIC-001 is a defined owner-derived extension,
  not a native duration oracle: three matching five-line installed VFP9 safe
  zero-spelling attempts reject10 with healthy INT/session controls. Both
  NUMERICBEHAVIOR modes retain millisecond half-away quantization and exact
  integer precision, rejecting raw negative/nonfinite/NaN or rounded values
  beyond nonnegative signed64 intersect size_t with localized catchable11
  before waiting or blocking/success events.34 helper checks/68 fresh guarded
  cases/eight locale/two default-zero/four resumed-session callbacks and four
  existing sleep/critical/cancellation neighbors pass focused Clang sanitizers;
  full GCC Numeric/localization pass4/4. Fixture README/docs32 retain original
  dispatcher48 selected failures per compiler and completed development
  RQ/VR/DQ/DV self-review/walkthrough/rollback. Scheduler default, YIELD, task/
  cancellation/critical policy and clock accuracy unchanged; representability
  is NOT a latency cap, no invented native aliases or platform/release claim.

- UNLOCK RECORD Numeric conversion (#5611/#6776,2026-10-08):
  RQ-CF-PRG-UNLOCK-RECORD-NUMERIC-001 uses three matching74-line installed
  VFP9 shared-table runs with all three locks verified before each operand.
  Numeric fractions truncate; default checks nonnegative signed32, while
  explicit VFP9 retains negative-to-positive low32 aliases and oversized
  positive wide/non-record targets WITHOUT small-record wrapping. Exact
  integer/NaN/default boundaries are owner-derived safe extensions. Localized
  conversion error10 precedes release/success events and uses captured target
  session policy.82 helper calls/124 fresh selected/IN cases, twelve locale
  metadata/two resumed-session/four dirty-row disk controls and six existing
  neighbors pass focused Clang sanitizers; full GCC older Numeric/localization
  pass4/4. Fixture README/docs32 retain native,
  original/fixed RQ/VR/DQ/DV evidence. Missing-record/type/error-lifecycle#7085
  and two-argument ISRLOCKED alias-query#7086 remain separate; no broader
  UNLOCK/ALL, lock ownership/backend, buffering/navigation or release claim.

- SKIP count Numeric conversion (#5611/#6776,2026-10-08):
  RQ-CF-PRG-SKIP-COUNT-NUMERIC-001 recovers truncation and both-sign wrapped
  counts from three matching100-line installed VFP9 runs plus three
  matching40-line pending-buffer runs. Default checks signed32; explicit
  VFP9 retains both-sign low32/huge-infinite0 aliases; NaN rejects both.
  Exact extended integers retain precision; safe other coercions retain
  checked half-away policy. Localized11 precedes navigation/buffer/relation/
  successful-event mutation on rejection.98 helper/480 guarded cases,
  four dirty-row disk/twelve locale/two default-zero sessions and four
  existing neighbors pass GCC/focused Clang sanitizers; full GCC Numeric
  and localization pass. Unchanged dispatcher292 failures and signed-abs
  sanitizer evidence are retained, with completed RQ/VR/DQ/DV in fixture
  README/docs32. Type-admission parity remains separate#7083; no shared
  navigation/filter/relation/lifetime/GO/UNLOCK expansion.

- GO/GOTO explicit record-number Numeric conversion (#5611/#6776,2026-10-08):
  RQ-CF-PRG-GO-RECORD-NUMERIC-001 recovers Numeric truncation and valid
  negative pending identities from three matching82-line installed VFP9
  observations plus three matching34-line buffering4/5 controls. Default
  checks signed32; only explicit VFP9 retains oversized negative low32
  aliases with a positive result. Exact integers compare without double
  loss; other safe coercions retain checked half-away policy. Conversion
  failure raises localized5 before navigation/buffer commits/relations/
  success events. 122 direct/588 guarded rows, four dirty-row disk cases,
  eight locale cases and four existing neighbors pass GCC/focused Clang
  sanitizers; full GCC older Numeric passes. Fixture README/docs32 retain
  unchanged/fixed RQ/VR/DQ/DV evidence. Conversion admission does not
  establish record existence or native type parity; #7081 remains separate,
  as do TOP/BOTTOM/SKIP/UNLOCK and shared navigation/lifecycle behavior.

- ERROR first-operand Numeric conversion (#5611/#6776,2026-10-08):
  RQ-CF-PRG-ERROR-COMMAND-NUMERIC-001 recovers truncation and the two-stage
  parameter order from three matching66-line installed VFP9 observations
  plus three matching38-line counting-UDF/Currency controls. Default checks
  nonnegative signed32; explicit VFP9 alone retains negative low32/indefinite0
  aliases. Missing conversions raise localized1941 before the parameter;
  converted0 rejects after it. Exact int64/uint64 use derived no-double-loss
  policy, Currency preserves checked half-away coercion. 118 direct checks,
  148 guarded rows/eight locale cases and seven existing ERROR neighbors pass
  GCC/focused Clang sanitizers; full GCC older Numeric passes. Fixture README/
  docs32 retain baseline/fixed RQ/VR/DQ/DV evidence and limits. Positive domain
  admission is not native catalog membership; catalog/type gap#7079, full
  messages/arity, resumable handling and general error lifecycle stay separate.

- CURSORSETPROP BUFFERING Numeric mode (#5611/#6776,2026-10-08):
  RQ-CF-PRG-CURSORSETPROP-BUFFERING-NUMERIC-001 recovers Numeric truncation,
  modes1..5 and catchable1469 on invalid conversion from three matching45-line
  installed VFP9 probes. Default checks the finite domain; explicit VFP9 alone
  retains defined low32/indefinite-zero conversion, with zero invalid. Exact
  int64/uint64 follow derived equivalent policy without double precision loss.
  124 direct calls/172 guarded both-mode explicit/implicit alias cases retain
  boundary/status/message/result/mode/cursor/session/cleanup evidence. Only
  BUFFERING's second-argument conversion changes; broader buffering/pending-
  edit rules, property routing/arity and type gap#7077 remain separate.
  Completed acceptance and limits are retained in fixture README/docs32.

- BINDEVENT object-event flags (#5611/#6776, 2026-10-08):
  RQ-CF-PRG-BINDEVENT-FLAGS-NUMERIC-001 recovers Numeric truncation,
  nonnegative converted admission and bits 0/1 from three matching 49-line
  installed VFP9 7423 probes. Default checks 0..INT32_MAX; explicit VFP9
  alone retains low32/indefinite-zero aliases. Exact integers and the
  intentional routine-delegate extension receive equivalent defined policy.
  Both optional flag paths reject localized 11 before binding/duplicate/
  ordinal/success-event mutation. 132 direct calls and 176 both-form/mode
  cases cover boundary/error/message/timing/suppression, retained duplicate,
  cursor/session/mode, cleanup and event counts. Fixture README/docs32 retain
  original/fixed evidence; type/Currency #7070, handles/messages, lifecycle,
  property-read behavior and general routing/arity stay separate.

- FV/PV unsupported optional-argument conversion boundary (#5611/#6776 and
  admitted #5878, 2026-10-08): RQ-CF-PRG-FINANCIAL-OPTIONAL-ARITY-001 uses
  three matching37-line installed VFP9 7423 probes to recover excess-arity
  rejection1230. Both numeric modes now reject more than three evaluated
  arguments before coercion/llround/narrowing; the two optional integral paths
  are removed. 512 direct calls and240fresh guarded cases/1200PRGrows pin
  errors/messages, exact integers/non-finite bounds, floating exceptions,
  unchanged cursor/session/mode and cleanup. Fixture README/docs32 retain
  negative/fixed evidence and explicitly separate this partial arity fix
  from native three-argument order/sign/zero-rate/domain compatibility gaps
  still tracked by #5878/#6944. Microsoft's modern annuity signature is
  useful extension provenance, not a reason to override the admitted VFP
  builtin contract; future non-conflicting extension design remains separate.

- JTOD/JTOT shared Numeric/exact-integer Julian-day conversion (#5611/#6776,
  2026-10-07): RQ-CF-PRG-JULIAN-NUMERIC-001 derives checked signed64 admission
  and the Gregorian civil-day/midnight interpretation from owner extension
  intent, public USNO provenance and the Microsoft DateTime0001..9999 envelope.
  Both modes reject non-finite/outside-signed64 with localized catchable11;
  admitted out-of-calendar integers return typed empty without low32 aliases.
  Safe int narrowing retains the existing bounded converter/formatting callbacks.
  Three matching47-line installed VFP9 7423 runs in
  tests/fixtures/vfp9-julian-numeric-observation/ corroborate22 equivalent
  Date/midnight DateTime/empty controls, not native extension semantics.
  236 direct calls and156fresh guarded cases/648PRGrows verify calendar/type/
  payload/results/errors/coercions/globalNULL and unchanged cursor/settings/
  session/cleanup. GCC and ClangASan/UBSan/float-cast-overflow five focused
  suites pass5/5; sixcontracts pass6/6. README VR/DQ/DV and docs/32 retain
  independent/derived requirements, negative baseline and completed development
  self-review. DTOJ/TTOJ arithmetic/storage, Date constructors/settings/ranges,
  formatting, routing/type/arity and release qualification stay separate.

- ISLEAPYEAR Numeric/exact-integer year conversion (#5611/#6776,
  2026-10-07): RQ-CF-PRG-ISLEAPYEAR-NUMERIC-001 derives a checked signed-64
  proleptic Gregorian mathematical predicate in both modes from owner extension
  intent and the public USNO leap-year rule. Finite Numeric truncates; exact
  integers avoid double rounding; unsafe inputs reject localized catchable 11.
  Modulo 400 bounds the existing predicate without invented VFP low-32 aliases.
  Three matching installed VFP9 7423 observations in
  tests/fixtures/vfp9-isleapyear-numeric-observation/ confirm ten ordinary
  equivalent February lengths and absence of native extension syntax.
  96 direct checks and 70 fresh guarded cases/292 PRG rows verify results,
  errors, state/date settings, ordinary coercions and global NULL.
  README VR/DQ/DV and docs/32 distinguish derived boundaries, negative baseline
  evidence and completed development self-review. Date/Julian consumers,
  Date ranges, routing, type/arity parity and release qualification stay separate.

- DESCENDING index-file-first ordinal Numeric/exact-integer conversion
  (#5611/#6776, 2026-10-07): independent installed VFP9 7423 source/output in
  tests/fixtures/vfp9-descending-ordinal-numeric-observation/ recovers ordinary
  truncation, raw-positive32767 ceiling and negative-only signed-low32 aliases.
  RQ-CF-PRG-DESCENDING-ORDINAL-NUMERIC-001 derives finite/exact1..32767 default,
  NaN rejection and exact extension safety from the parent/hazards. The checked
  helper is verified directly; fresh synthetic per-CDX ordinal tests distinguish
  active runtime direction, persisted direction, a preceding global IDX and
  indexed/empty states while preserving pointer/payload/alias/session/mode.
  Normal and private-TMPDIR sanitizer focused suites pass5/5; six contracts
  pass6/6. The first fixed sanitizer run's22 older SQL failures are retained,
  not erased or attributed to a proven cause. README VR/DQ/DV and docs/32 map
  native/derived evidence and completed development self-review. Type #7063
  and one-argument alias #7064 gaps, metadata/runtime-override/format parity
  stay separate; this is not independent-human or release qualification.

- KEY ordinal Numeric/exact-integer conversion (#5611/#6776, 2026-10-07):
  checked finite truncation into 1..32767 with the independently observed
  raw-positive ceiling; explicit VFP9 retains negative-only signed-low-32
  aliases. Derived NaN/exact extended integer safety avoids floating round
  trips. Localized catchable 11 precedes key lookup; Numeric first operands
  avoid the shared unsafe formatter without changing it (#6997).
  Three matching installed VFP9 7423 runs in
  tests/fixtures/vfp9-key-ordinal-numeric-observation/ retain 136 calls plus
  omitted/state/cleanup controls, 142 lines. 182 direct checks and
  576 fresh synthetic cases/2652 PRG rows compare both forms on indexed/
  empty cursors, output/error/message/order/pointer/payload/alias/session/mode/
  reset/cleanup. RQ-CF-PRG-KEY-ORDINAL-NUMERIC-001 maps helpers/expression/tests
  and independent native/derived verification in docs/32 and the fixture README.
  Omitted routing (#7060), other-type admission (#7061), index metadata/
  results/backend/arity/lifecycle and TAG/DESCENDING remain separate.
  Current other-type less-than-one empty selection is preserved; unsafe
  coercions reject 11 and representable positives retain checked full-size_t
  conversion. This is not native type/routing/index-format parity.

- TAG ordinal Numeric/exact-integer conversion (#5611/#6776, 2026-10-07):
  checked finite truncation into 1..32767 with the native raw-positive ceiling;
  explicit VFP9 retains negative-only signed-low-32 aliases. NaN rejects and
  extended integers use derived exact admission/modular policy, not native
  extension evidence. Localized catchable 11 precedes index lookup; Numeric
  first operands avoid the shared unsafe formatter without changing it (#6997).
  Three matching installed VFP9 7423 runs in
  tests/fixtures/vfp9-tag-ordinal-numeric-observation/ retain 136 calls plus
  omitted/state/cleanup controls, 142 lines. Independent direct and fresh
  synthetic rows compare both forms on indexed/empty cursors, output/error/
  message, order/pointer/payload/session/mode/reset. RQ-CF-PRG-TAG-ORDINAL-NUMERIC-001
  links helpers/expression/tests and native/derived verification in docs/32
  and the fixture README. Omitted routing (#7057), other-type admission (#7058)
  and index metadata/result/backend/arity/lifecycle remain separate gaps;
  That TAG slice left KEY/DESCENDING casts unchanged; KEY is covered above.

- ALEN optional dimension Numeric/exact-integer conversion (#5611/#6776,
  2026-10-07): default finite truncation into 0..2; explicit VFP9 signed
  low-32 aliases and observed huge/infinite indefinite zero before the same
  admission. NaN rejects in both modes as derived safety; exact extended
  integers avoid a double round trip and use derived exact modular policy
  only in VFP9 mode. Localized catchable 11 precedes the length callback;
  omitted dimension and checked other coercions retain current behavior.
  Installed fixture tests/fixtures/vfp9-alen-dimension-numeric-observation/
  retains three matching 114-call/119-line runs on independent 3x4 and
  one-dimensional arrays. RQ-CF-PRG-ALEN-DIMENSION-NUMERIC-001 maps this
  boundary and native/derived verification in docs/32 and the fixture README.
  Direct and fresh synthetic cases independently compare result/error/message,
  shape/payload, selected guard cursor/count/marker, session, mode and cleanup.
  Array representation/allocation/name/existence/type/arity/result paths and
  other conversions are unchanged. Existing #6302 owns one-dimensional
  dimension2 result; #7055 records native type-admission differences. These
  are preserved gaps, not claims of full ALEN or type compatibility.

- CALLFN first-argument Numeric/exact-integer conversion (#5611/#6776,
  2026-10-07): default finite signed-int32 truncation;
  explicit VFP9 finite in-int64 truncation and low-16 aliases, with exact
  extended integer modular policy. Reject unsafe operands with localized
  catchable 1098 before registered API invocation/events, retaining safe
  original Numeric diagnostics and checked existing other coercions.
  Installed VFP9/FoxTools fixture in
  `tests/fixtures/vfp9-callfn-handle-numeric-observation/` retains three
  matching 58-call/65-line runs. Live handle 1 distinguishes truncation and
  both-sign low-16 aliases; absent converted indices, exact extended integers
  and unsafe rejection remain explicit derived policy, not native recovery.
  RQ-CF-PRG-CALLFN-HANDLE-NUMERIC-001 maps this boundary in docs/32.
  Direct and fresh live/empty-session synthetic cases independently compare
  result/error/original message, guard shape/count/payload, retained registration,
  next handle, invocation/registration counts and mode/library/cursor cleanup.
  Callback/REGFN/session/native ABI/type/arity/return parity remain separate
  #7050; no broader CALLFN completeness or real native ABI claim. Other
  conversion sites and formatter #6997 remain unchanged.

- SQLEXEC first-argument Numeric/exact-integer conversion (#5611/#6776,
  2026-10-07): derived finite signed-int32 truncation in both modes, catchable
  localized 1466 before execution/cursor/count/cancel/action mutation or events,
  exact integers without float rounding and safe original Numeric diagnostics.
  Complete installed-VFP9 48-call/53-line fixture in
  `tests/fixtures/vfp9-sqlexec-handle-numeric-observation/` records absent/type
  errors, first message and unchanged cursor/session, not connected indices.
  RQ-CF-PRG-SQLEXEC-HANDLE-NUMERIC-001 maps the derived policy in docs/32.
  Direct and canceled dirty synthetic cases independently compare DML/SELECT/
  prepared fallback/empty-command controls, status/error/message, prepared
  command, count/connection/cancel/action/alias, guard/prior/result cursors,
  exact exec/SQL events and reset/cleanup. Callback/type/arity/backend/AERROR
  and connected-index parity remain separate #7047; CALLFN/other sites and
  formatter #6997 are unchanged.

- SQLPREPARE first-argument Numeric/exact-integer conversion (#5611/#6776,
  2026-10-07): derived finite signed-int32 truncation in both modes, localized
  catchable 1466 before prepared-command/cancel/action mutation and events,
  safe original Numeric diagnostics and exact integers without double rounding.
  Complete 48-call/52-line installed-VFP9 fixture in
  `tests/fixtures/vfp9-sqlprepare-handle-numeric-observation/` recovers absent
  Numeric 1466/other-type 11, first message and unchanged session, not connected
  indices or aliases. RQ-CF-PRG-SQLPREPARE-HANDLE-NUMERIC-001 maps derived policy
  in docs/32. Direct and canceled DML/SELECT cases with empty/nonempty commands
  independently compare prepared command, status/error/message, count,
  connection/dirty/cancel/action, selected alias, guard/result, exact prepare/
  total SQL events and reset/cleanup. Callback/type/arity/backend and connected
  native indices remain separate #7045; SQLEXEC/CALLFN and formatter #6997
  are unchanged.

- SQLROWCOUNT first-argument Numeric/exact-integer conversion (#5611/#6776,
  2026-10-07): owner-derived extension policy, finite signed-int32 truncation
  in both modes, localized catchable 1466 before row-count reads and safe
  original Numeric diagnostics. Exact integers avoid double rounding.
  Complete 48-attempt/52-line installed-VFP9 presence fixture in
  `tests/fixtures/vfp9-sqlrowcount-handle-numeric-observation/` records
  resolution error 1, recognized native control 1466 and unchanged session,
  not handle/type/row-count semantics. Native absence does not skip an
  extension. RQ-CF-PRG-SQLROWCOUNT-HANDLE-NUMERIC-001 maps owner-derived policy
  in docs/32. Direct and fresh canceled DML/SELECT cases compare return/error/
  message, counts, connection/dirty/cancel/action state, selected alias,
  guard/result preservation, total SQL events and reset/cleanup. Callback
  return/lifecycle/backend, type/arity, other SQL sites and formatter #6997
  remain separate; synthetic result controls are not native backend parity.

- SQLCOLUMNS first-argument Numeric/exact-integer conversion (#5611/#6776,
  2026-10-07): derived finite signed-int32 truncation in both modes, localized
  catchable 1466 before metadata callbacks/cursors/state/success events and
  safe original Numeric diagnostics. Exact integers avoid double rounding.
  Complete 48-call/53-line installed-VFP9 fixture in
  `tests/fixtures/vfp9-sqlcolumns-handle-numeric-observation/` recovers
  absent/type errors, first message and cursor/session state, not connected
  indices or aliases. RQ-CF-PRG-SQLCOLUMNS-HANDLE-NUMERIC-001 maps the derived
  policy in docs/32. Direct and fresh-session FOXPRO/NATIVE tests compare
  cursor shape/payload, preserved guard, connection/dirty/cancel/action state,
  successful column/cursor events, catchability/diagnostics and reset/cleanup.
  Backend metadata/format results, cursor allocation, type/arity, absent
  callback results, other SQL callers and formatter #6997 remain separate.
  #7040 retains native admission parity and connected-index recovery.

- SQLFOREIGNKEYS first-argument Numeric/exact-integer conversion (#5611/#6776,
  2026-10-07): owner-derived extension policy, finite signed-int32 truncation
  in both modes, localized catchable 1466 before metadata/cursor/state/events
  and safe original Numeric diagnostics. Exact integers avoid double rounding.
  Complete native-presence fixture in
  `tests/fixtures/vfp9-sqlforeignkeys-numeric-observation/` retains missing-function
  error 1 and a recognized native SQLTABLES control; it establishes no native
  SQLFOREIGNKEYS conversion/result/type semantics. The owner-directed extension
  remains supported, with no invented VFP9 aliases. Requirement
  RQ-CF-PRG-SQLFOREIGNKEYS-HANDLE-NUMERIC-001 maps helpers/dispatch/direct and
  synthetic verification in docs/32. Tests compare metadata cursor shape/
  payload, preserved guard, connection state, successful events, catchability,
  reset/closure/disconnect. Backend results, cursor allocation, type/arity,
  other SQL callers and formatter #6997 remain outside this bounded scope.

- SQLPRIMARYKEYS first-argument Numeric/exact-integer conversion (#5611/#6776,
  2026-10-07): owner-derived extension policy, finite signed-int32 truncation
  in both modes, localized catchable 1466 before metadata/cursor/state/events
  and safe original Numeric diagnostics. Exact integers avoid double rounding.
  Complete native-presence fixture in
  `tests/fixtures/vfp9-sqlprimarykeys-numeric-observation/` retains missing-function
  error 1 and a recognized native SQLTABLES control; it establishes no native
  SQLPRIMARYKEYS conversion/result/type semantics. The owner-directed extension
  remains supported, with no invented VFP9 aliases. Requirement
  RQ-CF-PRG-SQLPRIMARYKEYS-HANDLE-NUMERIC-001 maps helpers/dispatch/direct and
  synthetic verification in docs/32. Tests compare metadata cursor shape/
  payload, preserved guard, connection state, successful events, catchability,
  reset/closure/disconnect. Backend results, cursor allocation, type/arity,
  other SQL callers and formatter #6997 remain outside this bounded scope.

- SQLDATABASES first-argument Numeric/exact-integer conversion (#5611/#6776,
  2026-10-07): owner-derived extension policy, finite signed-int32 truncation
  in both modes, localized catchable 1466 before metadata/cursor/state/events
  and safe original Numeric diagnostics. Exact integers avoid double rounding.
  Complete native-presence fixture in
  `tests/fixtures/vfp9-sqldatabases-numeric-observation/` retains missing-function
  error 1 and a recognized native SQLTABLES control; it establishes no native
  SQLDATABASES conversion/result/type semantics. The owner-directed extension
  remains supported, with no invented VFP9 aliases. Requirement
  RQ-CF-PRG-SQLDATABASES-HANDLE-NUMERIC-001 maps helpers/dispatch/direct and
  synthetic verification in docs/32. Tests compare metadata cursor shape/
  payload, preserved guard, connection state, successful events, catchability,
  reset/closure/disconnect. Backend results, cursor allocation, type/arity,
  other SQL callers and formatter #6997 remain outside this bounded scope.

- SQLTABLES first-argument Numeric/exact-integer conversion (#5611/#6776,
  2026-10-07): derived finite signed-int32 truncation in both modes, with
  localized catchable 1466 before metadata callbacks/cursors/state/events and
  safe original Numeric diagnostics. Exact integers avoid double rounding.
  Complete native 48-call/51-line fixture in
  `tests/fixtures/vfp9-sqltables-handle-numeric-observation/` recovers absent/
  type errors and absent cursor state, not connected indices or aliases.
  RQ-CF-PRG-SQLTABLES-HANDLE-NUMERIC-001 maps the derived boundary in docs/32.
  Direct and synthetic tests independently verify cursor materialization,
  local guard shape/payload, connection state, table/cursor events, errors,
  mode reset, cursor closure and disconnect. Separate native parity/index
  recovery #7032 and formatter #6997 remain outside scope. No VM/backend/
  system change, argument-sized loop or cursor-allocation change.

- SQLROLLBACK first-argument Numeric/exact-integer conversion (#5611/#6776,
  2026-10-07): derived finite signed-int32 truncation in both modes, with
  localized catchable 1466 before transaction callbacks/state/events and safe
  original Numeric diagnostics. Exact integers avoid double rounding. The
  complete native 48-call/50-line fixture in
  `tests/fixtures/vfp9-sqlrollback-handle-numeric-observation/` recovers absent/
  type errors but cannot distinguish converted indices; no aliases or native
  connected/backend rollback parity are inferred. Requirement
  RQ-CF-PRG-SQLROLLBACK-HANDLE-NUMERIC-001 maps the derived boundary in docs/32.
  Direct and synthetic transaction tests compare dirty/cancel/action flags,
  successful rollback events, catchability, mode reset and disconnect cleanup.
  Separate parity/recovery gap #7030 and formatter #6997 stay outside scope.
  No VM/backend/system change or argument-sized loop added.

- SQLCOMMIT first-argument Numeric/exact-integer conversion (#5611/#6776,
  2026-10-07): derived finite signed-int32 truncation in both modes, with
  localized catchable 1466 before transaction callbacks/state/events and safe
  original Numeric diagnostics. Exact integers avoid double rounding. The
  complete native 48-call/50-line fixture in
  `tests/fixtures/vfp9-sqlcommit-handle-numeric-observation/` recovers absent/
  type errors but cannot distinguish converted indices; no native aliases or
  connected/backend commit parity are inferred. Requirement
  RQ-CF-PRG-SQLCOMMIT-HANDLE-NUMERIC-001 maps the derived boundary in docs/32.
  Direct and synthetic transaction tests compare dirty/cancel/action flags,
  successful commit events, catchability, mode reset and disconnect cleanup.
  Separate parity/recovery gap #7028, SQLROLLBACK and formatter #6997 remain
  outside scope. No VM/backend/system change or argument-sized loop added.

- SQLCANCEL first-argument Numeric/exact-integer conversion (2026-10-07,
  #5611/#6776): checked finite signed-int32 truncation in both modes, with
  localized catchable 1466 before cancellation/state/events and safe original
  Numeric diagnostics. Exact integers avoid double rounding. The complete
  48-call installed-VFP9 fixture in
  `tests/fixtures/vfp9-sqlcancel-handle-numeric-observation/` recovers absent/
  type errors but cannot distinguish converted indices; no speculative
  VFP9 aliases or native connected-cancellation parity are claimed.
  RQ-CF-PRG-SQLCANCEL-HANDLE-NUMERIC-001 maps the derived policy in docs/32.
  Direct and fresh synthetic-session tests verify cancellation flags, action
  metadata, successful events, rejection preservation, mode reset and cleanup.
  Callback/type parity #7025 and shared formatter #6997 remain separate.
  No external connection, VM/system change or argument-sized allocation added.

- SET CENTURY TO/ROLLOVER (#3698, 2026-10-07): retain SET EPOCH as the
  simpler Copperfin extension and give both interfaces one parsing window,
  independent of ON/OFF display. Native-backed syntax, typed queries 1/2/3,
  clock-based defaults/bare-TO reset, private OFF display and session isolation
  replace the old Boolean-only TO implementation. EPOCH's explicit omitted
  reset remains fixed 1950. Windows calendar maximum is a separate read-only
  host observation; non-Windows/unavailable returns Numeric -1, not a hardcoded
  Windows value. Default checked and explicit-VFP9 alias conversion precede
  domain admission; both modes are failure-atomic despite native partial-state
  quirks. Native Wine and original Windows VFP9 evidence, exact hashes,
  693-failure baseline, consumer/boundary/localization regressions and VR/DQ/DV
  are retained in `tests/fixtures/vfp9-set-century-rollover-observation/`.
  RQ-CF-PRG-SET-CENTURY-WINDOW-001, NUMERIC-001 and QUERY-001 map the change in
  docs/32. Earlier EPOCH entries below describe their historical prerequisites;
  the native initial/private defaults recovered here supersede fixed-default
  assumptions, not EPOCH's intentional explicit reset or checked year domain.

- SET EPOCH raw-year query prerequisite (2026-10-06, #7021 under admitted
  #3698 and owner-directed #5611/#6776): preserve the selected year instead of
  Boolean-normalizing 1 to ON and silently using the 1950 parser fallback.
  This is the owner's intentional simpler extension, not native EPOCH parity.
  Sixteen regressions cover readback/consumers, independent display, both
  Numeric modes, session default/restoration and omission reset. Exact-main
  baseline fails ten checks; four focused GCC suites and four contracts pass.
  See RQ-CF-PRG-SET-EPOCH-QUERY-001 in docs/32 and
  `docs/set-epoch-query-7021.md` for completed VR/DQ/DV. Numeric conversion
  remains a separate retained checkpoint; real CENTURY/ROLLOVER is still a
  required admitted #3698 follow-on, not completed by this query correction.

- SET EPOCH extension recovery (2026-10-06, #5611/#6776, admitted #3698):
  the owner explicitly retains both interfaces and delegates missing extension
  design/verification. EPOCH names a two-digit-year window independently of
  CENTURY ON/OFF display. Native rejection provenance is retained, not used to
  skip the extension. Two fresh native CENTURY/ROLLOVER runs match 103 lines
  for three windows and both display modes in
  `tests/fixtures/vfp9-set-epoch-numeric-observation/`. Checked Numeric/exact
  conversion truncates into 1..9999, resets omission to 1950 and raises
  localized catchable error 10 before mutation/events in both modes. The
  separate raw-query dependency #7021 shipped in PR #7022. Original dispatch
  fails 210 assertions; after rebasing onto that prerequisite, all five suites
  pass normally (16.56s) and under ASan/UBSan/float-cast-overflow (73.77s).
  Coverage is 31 direct cases, 104 conversion/locale PRG cases and 96 native-
  equivalent window cases; fresh native output matches all 103 lines.
  Completed VR/DQ/DV and explicit extension boundaries are in the fixture
  README; docs/32 maps CONTRACT, NUMERIC and WINDOW requirements.
  Full CENTURY/ROLLOVER remains a required admitted #3698 follow-on.

- SET FWEEK TO Numeric/exact-integer conversion (2026-10-06, #5611/#6776):
  truncate into 1..3 with checked default COPPERFIN rejection. Explicit VFP9
  admits negative-only low-32 aliases; positive wrapping, zero and huge/infinite
  indefinite zero reject. Localized catchable error 46 precedes mutation or a
  success event; omission resets to 1. Exact integers avoid double rounding,
  while NaN rejection is derived safety policy. The complete 56-line native
  fixture remains unchanged; 50 derived lexical/range/control rows preserve
  Numeric rejection for bare decimal parser overflow/underflow instead of
  Character fallback (238 runtime cases total). Quoted/malformed controls and
  expression-evaluation fallback are unchanged. The fixture and README under
  `tests/fixtures/vfp9-set-fweek-numeric-observation/`
  plus direct/fresh two-mode/locale/WEEK-consumer tests reverse-link to
  RQ-CF-PRG-SET-FWEEK-NUMERIC-001 in docs/32. Other coercions/evaluation fallback
  remain preserved controls, not native type parity. EPOCH/other settings and
  evaluation policy remain separate; admission gap #7010 is against exact main.
  No argument-sized allocation or backend/VM change is introduced.

- SET FDOW TO Numeric/exact-integer conversion (2026-10-06, #5611/#6776):
  truncate into 1..7 with checked default COPPERFIN rejection. Explicit VFP9
  admits negative-only low-32 aliases; positive wrapping, zero and huge/infinite
  indefinite zero reject. Localized catchable error 46 precedes mutation or a
  success event; omission resets to 1. Exact integers avoid double rounding,
  while NaN rejection is derived safety policy. The complete 53-line native
  fixture and README under `tests/fixtures/vfp9-set-fdow-numeric-observation/`
  plus direct/fresh two-mode/locale/DOW-consumer tests reverse-link to
  RQ-CF-PRG-SET-FDOW-NUMERIC-001 in docs/32. Other coercions/evaluation fallback
  remain preserved controls, not native type parity. FWEEK/EPOCH and evaluation
  policy remain separate; other-type admission gap #7008 is against exact main.
  No argument-sized allocation or backend/VM change is introduced.

- SET DECIMALS TO Numeric/exact-integer conversion (2026-10-06, #5611/#6776):
  fractions truncate to 0..18; default COPPERFIN rejects non-finite/out-of-domain
  operands. Explicit VFP9 preserves both-sign signed-low-32 aliases and
  huge/infinite integer-indefinite zero. Rejection raises catchable localized
  error 10 before setting mutation/success events; omitted operand resets to 2.
  Exact extended integers avoid double rounding; NaN follows derived policy.
  Complete 53-line installed-VFP9 fixture/README and direct/fresh two-mode
  regression evidence are retained in
  `tests/fixtures/vfp9-set-decimals-numeric-observation/`, mapped to
  RQ-CF-PRG-SET-DECIMALS-NUMERIC-001. Existing non-Numeric rounding/clamping and
  evaluation fallback are preserved without native type-parity claims;
  the encountered non-Numeric admission gap is #7006 against exact main.
  FDOW/FWEEK/EPOCH, other settings and evaluation semantics remain separate.
  No argument-sized allocation, table/backend/VM or system change is introduced.

- SET DATASESSION TO Numeric/exact-integer selector conversion
  (2026-10-06, #5611/#6776): default COPPERFIN admits finite positive signed-int32
  selectors after truncation; explicit VFP9 applies signed-low-32 conversion
  before the positive domain. Conversion rejection raises localized catchable
  1540 before changing the active session, creating session state or emitting
  success. Exact integers avoid double rounding; NaN rejects both modes as
  derived safety policy. The complete 61-command native fixture/README in
  `tests/fixtures/vfp9-set-datasession-numeric-observation/` recovers fractions,
  both-sign aliases and error/state preservation in live sessions 1/2.
  Other positive IDs are derived checked-domain policy, not native evidence
  of session existence. Existing missing-session creation and other operand
  type/coercion parity remain separate (#7003, reported against exact main
  667b6fd619 without implementation admission). Non-Numeric conversions retain
  checked rounding and minimum-1 clamping without native type-parity claims.
  Normal/sanitizer tests cover selectors, session-local settings, resumable
  operands, catchability, successful-event suppression and all shipped locales.
  No argument-sized allocation/loop, persistent table, VM or backend is added.

- SQLDISCONNECT first-argument Numeric/exact-integer handle conversion
  (2026-10-06, #5611/#6776): default COPPERFIN checks finite signed-int32
  admission after truncation; explicit VFP9 additionally preserves negative
  low-32 aliases and huge/infinite zero, never positive aliases. Rejection
  raises catchable localized 1466 before disconnect callbacks/events; Numeric
  diagnostics use the existing safe decimal formatter. Exact integers and NaN
  use derived safety policy. The complete 48-call native fixture/README in
  `tests/fixtures/vfp9-sqldisconnect-handle-numeric-observation/` retains
  evidence, completed normal/sanitizer results and scope boundaries.
  Fresh synthetic sessions at handle 1 check removal, preserved connection/
  last-action metadata on rejection, mode reset and cleanup without ODBC/network.
  Disconnect-all/absent-handle results, type admission, backend/session lifecycle
  and other SQL callers are separate; existing other coercions retain checked
  half-away rounding without native type parity. Encountered callback/type gaps
  are #7001, reported against exact main 4aef3ae305 without implementation
  admission. The shared Numeric formatter gap #6997 is unchanged.

- SQLSETPROP first-argument Numeric/exact-integer handle conversion
  (2026-10-06, #5611/#6776): default COPPERFIN checks finite signed-int32
  admission after truncation; explicit VFP9 additionally preserves negative
  low-32 aliases and huge/infinite zero, never positive aliases. Rejection
  raises catchable localized 1466 before setter callbacks; Numeric diagnostic
  text uses the existing safe decimal formatter. Exact integers and NaN use
  derived safety policy. The complete 48-call native fixture/README in
  `tests/fixtures/vfp9-sqlsetprop-handle-numeric-observation/` retains evidence,
  normal/sanitizer results and limits. Synthetic Boolean-property resets check
  setter mutation as well as return values, without an ODBC/network connection.
  Other SQL callers, property-value conversions, default/invalid-setter results,
  backend/session/connection behavior and non-Numeric admission are separate.
  Existing other coercions retain checked half-away rounding; neither those
  controls nor connected synthetic comparisons claim native setter parity.
  The encountered default/invalid-setter and type-admission gap is #6999,
  reported against exact main e3bdb6458 without implementation admission.
  The shared Numeric formatter gap #6997 is not changed.

- SQLGETPROP first-argument Numeric/exact-integer handle conversion
  (2026-10-06, #5611/#6776): default COPPERFIN checks finite signed-int32
  conversion after truncation; explicit VFP9 additionally preserves negative
  low-32 aliases and huge/infinite zero, never positive aliases. Conversion
  rejection raises catchable 1466 before query callbacks. Exact integers and
  NaN follow derived safety policy. The complete 48-call native fixture and
  README in `tests/fixtures/vfp9-sqlgetprop-handle-numeric-observation/`
  retain evidence and boundaries. Canonical synthetic-connection tests isolate
  conversion, not native backend/default-query/invalid-handle result parity.
  Other SQL callers, property values, backend/session/connection behavior and
  non-Numeric admission remain separate; other coercions keep checked rounding.
  The newly encountered default/invalid-query and other-type gaps are #6996,
  reported against current main without admitting that separate scope.
  Rejected Numeric diagnostic text uses the existing safe decimal formatter;
  the general shared-formatter gap #6997 remains outside this slice.

- SELECT() first-argument Numeric/exact-integer selector conversion
  (2026-10-06, #5611/#6776): default COPPERFIN truncates finite values and
  admits converted 0..32767; explicit VFP9 keeps signed-low-32 aliases and
  huge/infinite zero before the same domain. Rejection raises catchable error
  17 before query callbacks. Exact int64/uint64 avoid double rounding and NaN
  rejects both modes as derived safety policy. The complete 60-call native
  fixture and README in
  `tests/fixtures/vfp9-select-selector-numeric-observation/` retain evidence,
  boundaries, normal/sanitizer verification and recovery limits.
  Existing other coercions retain checked half-away rounding. Command SELECT,
  aliases/session state, omitted arguments and COMPATIBLE routing are unchanged.
  Current/unused work-area query semantics remain #6013; canonical SELECT
  comparisons verify conversion, not full native result parity. Currency and
  Logical/NULL admission observations remain the separate gap #6994.

- `FSIZE()` first-argument Numeric/exact-integer admission (2026-10-06,
  #5611/#6776): installed VFP9 rejects all Numeric inputs with error 11,
  including ordinary field numbers, fractions, huge values and infinities.
  Both numeric modes now reject Numeric and derived exact int64/uint64/NaN
  inputs before conversion or lookup; FIELD's wrapping model does not apply.
  The complete 64-call fixture in
  `tests/fixtures/vfp9-fsize-index-numeric-observation/` also preserves
  named-field widths and alias/work-area controls. The README records direct,
  PRG, table-structure, SQL-cursor and sanitizer verification.
  Two old Numeric-index width tests now use their actual Character names
  and separately assert catchable error 11. Existing other coercions retain
  checked rounding. Omitted arguments, non-Numeric type admission, Character
  lookup/routing and SET COMPATIBLE/file-size behavior (#6014) are unchanged;
  #6990 retains the separate omitted/Currency/Logical/NULL admission gap.
  Full FSIZE parity is not claimed.

- `FIELD()` first-argument Numeric/exact-integer index conversion (2026-10-06,
  #5611/#6776): default COPPERFIN truncates finite values behind signed-int64
  and positive size_t admission, clamping admitted negatives to empty lookup.
  Explicit VFP9 preserves negative signed-low-32 aliases but original positive
  values above INT32_MAX stay empty. Invalid conversion raises localized
  catchable error 11 before lookup; exact integers avoid double rounding.
  NaN rejection, exact extended integers and huge/infinite exact conversion
  are derived safety policy, not independently distinguished native values.
  The complete 58-call installed VFP9 fixture in
  `tests/fixtures/vfp9-field-index-numeric-observation/` distinguishes
  fractions and negative aliases from positive oversized empty output; the
  README records direct/PRG, normal and sanitizer verification.
  Other coercions retain checked rounding; lookup, work-area/alias routing,
  cursor/session state, omitted arguments and third flags are unchanged.
  Separate arity/type differences (#6987) and cursor allocation (#6988) remain
  gaps, not admitted fixes or full FIELD parity claims.

- `AFONT()` third-argument Numeric/exact-integer size conversion (2026-10-05,
  #5611/#6776): default COPPERFIN admits finite values truncating to signed
  int32, including negative sizes; explicit VFP9 retains the shared low-32-bit
  model. Invalid conversion raises localized catchable error 11 before font
  enumeration or destination mutation. Exact integers avoid double rounding;
  other existing coercions retain checked half-away rounding. The 54-call
  installed VFP9 fixture in `tests/fixtures/vfp9-afont-size-numeric-observation/`
  distinguishes fractional -1 and wrapped -1 sentinels; most other converted
  integers (including huge/infinite zero) are not independently distinguished
  by its scalable font. NaN/extended-integer policy is derived, not native
  evidence. The fixture README records direct/PRG and sanitizer verification.
  Host font discovery, current MVP size/result/array behavior, type admission
  and fourth size/charset flag semantics are unchanged. Their existing gaps
  remain #3252/#6955/#6958/#6963; this is not full AFONT result parity.

- `ADIR()` optional Numeric/exact-integer display-flag conversion (2026-10-05,
  #5611/#6776): default COPPERFIN admits finite values truncating to 0..3;
  explicit VFP9 retains signed-low-32-bit aliases and huge/infinite-to-zero
  conversion before the same admission. Native flag 3 and 3.9 are valid.
  Invalid admission raises localized catchable error 11 before enumeration
  or destination-array mutation. Exact integers avoid double rounding; NaN
  handling is derived safety policy, not native evidence. The complete
  46-result installed VFP9 fixture is retained under
  `tests/fixtures/vfp9-adir-display-numeric-observation/`.
  Other coercions retain checked rounding. Enumeration, skeleton/attributes,
  filename/8.3 rendering, volume labels, output-array semantics and other
  array functions are unchanged; native flag-two text is not a newly selected
  cross-platform rendering contract. The fixture README records verification.

- `ALINES()` optional Numeric/exact-integer flag conversion (2026-10-05,
  #5611/#6776): default COPPERFIN admits finite values truncating to 0..31;
  explicit VFP9 retains signed-low-32-bit aliases and huge/infinite-to-zero
  conversion before that admission. Invalid flags raise localized catchable
  error 11 before destination-array mutation. Exact integers avoid double
  rounding; NaN behavior is derived safety policy, not a native observation.
  The complete 36-result installed VFP9 fixture is retained under
  `tests/fixtures/vfp9-alines-flags-numeric-observation/`.
  Other coercions retain checked rounding; omitted flags, splitting, parse
  tokens, full flag semantics and other array functions remain outside this
  conversion slice. The fixture README records focused verification.

- `SET('TEXTMERGE', n)` Numeric query-variant conversion (2026-10-05,
  #5611/#6776): default COPPERFIN requires finite values truncating to 1..4;
  explicit VFP9 retains installed positive/negative signed-low-32-bit wrapping
  before the same admission. Invalid converted variants raise localized
  catchable error 11 before querying state; exact integers avoid double
  rounding. NaN and exact-integer behavior are derived safety policy.
  The complete 34-result installed VFP9 fixture is retained under
  `tests/fixtures/vfp9-set-textmerge-numeric-observation/`; 66 direct boundary
  calls, 14 preservation controls and 20 PRG rows cover both modes.
  Currency rounding, other coercions, omitted variants and other SET options
  are unchanged. Query-result parity is not claimed: #6973 retains delimiter
  concatenation, output-destination and Numeric recursion-level gaps, while
  #6333 separately owns TEXTMERGE output routing.

- `RELATION()` / `TARGET()` Numeric-index conversion (2026-10-05,
  #5611/#6776): default COPPERFIN admits finite raw Numeric values in
  [1, 9999], truncating toward zero after checking the ceiling. Explicit VFP9
  retains negative signed-low-32-bit wrapping, then requires an index in
  [1, 9999]; oversized positive values never wrap. Rejection is localized,
  catchable error 11 before relation-state lookup. Exact integers avoid double
  rounding; NaN rejection is derived safety policy. The 68-result installed
  Windows VFP9 COM fixture is retained in
  `tests/fixtures/vfp9-relation-index-numeric-observation/`.
  148 direct calls and 40 catchable PRG rows cover both modes/functions.
  Other coercions retain checked rounding; their type parity is not recovered.
  Optional work-area designators and relation state remain unchanged.
  Additive relation order disagrees with the fresh native probe and is tracked
  separately by #6971, not rationalized from the existing relation tests.

- `CPCURRENT()` Numeric-selector conversion (2026-10-05, #5611/#6776): both
  settings reject fractional, non-finite and out-of-signed-32-bit Numeric
  inputs with localized catchable error 11 before reading configured code-page
  state. Exact int64/uint64 inputs are checked without double rounding. Other
  coercions retain existing rounding behind a checked boundary. The 32-row
  installed VFP9 table is retained in
  `tests/fixtures/vfp9-cpcurrent-numeric-observation/`; 80 direct boundary calls,
  six query controls and 16 catchable PRG rows cover both settings. Numeric,
  locale/code-page and string/math suites pass normally and under sanitizers.
  This is conversion safety, not full CPCURRENT parity: the probe rejects
  explicit zero, unknown integral selectors and tested nonnumeric arguments,
  while their existing Copperfin behavior remains unchanged (#6968).
  Startup configuration and host/OEM queries are outside this slice.

- Primary `SYS()` Numeric-selector conversion (2026-10-05, #5611/#6776):
  default COPPERFIN truncates Numeric inputs toward zero only within signed
  64-bit range, otherwise raising localized catchable error 11 before dispatch.
  Explicit VFP9 preserves recovered negative signed-low-32-bit conversion and
  clamps negative converted selectors to zero; oversized positive selectors
  remain unrecognized, never wrapping to an operation. Exact int64/uint64
  selectors avoid double rounding; NaN rejection is derived safety policy.
  Existing Currency/Character/Logical/Empty coercions keep their rounding but
  now check representability before conversion. The retained 24-row installed
  Numeric probe is in `tests/fixtures/vfp9-sys-selector-numeric-observation/`.
  Optional SYS parameters and individual operation/return behavior are not
  changed: SYS(0)/negative identity #6945, and SYS(7)/unknown-selector returns
  #6966 remain gaps. Currency/type parity is not claimed by the Numeric probe.

- `HEX()` extension numeric boundaries (2026-10-05, #5611/#6776): derived
  Copperfin safety policy is identical in both numeric modes because HEX is
  not a VFP9 builtin. Finite negative operands become zero, positive fractions
  truncate toward zero, and the result is uppercase hexadecimal without a
  prefix. Non-finite operands or positive truncated values outside signed
  64-bit range raise localized catchable error 11 before conversion/formatting.
  Exact int64/uint64 operands are checked without a double round trip;
  Currency truncates its scaled integer exactly. Existing nonnumeric coercion
  is unchanged. This is not VFP9 parity: extension name/precedence remains
  separately tracked by #5880. Tests cover both settings, exact boundaries,
  NaN/infinities, large finite values and catchable PRG errors under sanitizers.

- `FCHSIZE()` size numeric boundaries (2026-10-05, #5611/#6776): default
  COPPERFIN admits only exact numeric integers in [0, 2147483647]. Fractions,
  negative, non-finite, out-of-range and nonnumeric sizes raise localized
  catchable error 11 before handle lookup, flush or resize; rejection preserves
  FERROR, position and bytes. Explicit VFP9 shares FSEEK's recovered Numeric
  truncation/low-32-bit conversion and Currency restrictions, then rejects a
  negative converted size. Thus Numeric negative sub-units and huge/infinite
  values become zero, while Currency nonzero sub-units are rejected. NaN
  rejection and exact int64/uint64 conversion are derived owner safety policy.
  The 101-call installed probe (161 output lines) is retained under
  `tests/fixtures/vfp9-fchsize-numeric-observation/`. Native and admitted-byte
  streams share size admission; verified streams remain read-only. Small
  resizes preserve position. Success still returns zero instead of VFP9's new
  size: the remaining #5912 return gap is not part of this conversion slice.

- Low-level file-handle numeric boundaries (2026-10-05, #5611/#6776): all
  ten callers (FCLOSE, FREAD, FWRITE, FGETS, FPUTS, FSEEK, FTELL, FEOF,
  FFLUSH, FCHSIZE) share checked admission. Default COPPERFIN accepts exact
  signed-32-bit numeric handles; fractions, non-finite and out-of-range values
  raise catchable error 11 before lookup, closing, reading, writing, seeking,
  flushing or resizing. Explicit VFP9 preserves observed Numeric truncation
  and low-32-bit wrapping, with huge/infinite values becoming invalid handles.
  Currency truncates but treats nonzero sub-unit values and whole units outside
  [-4294967296, 4294967295] as invalid handles. Logical, Character, NULL and
  Empty always follow invalid-handle FERROR 6 without coercion. NaN rejection,
  exact extended integer conversion and FTELL's shared policy are derived
  safety requirements, not VFP9 claims. The 380-row installed probe is retained
  under `tests/fixtures/vfp9-file-handle-numeric-observation/`. Return gaps
  #5912/#5913/#5914/#5887/#5911/#6956/#6959 remain separate; FCHSIZE's size
  argument is governed by the bounded size policy above.

- `FSEEK()` offset/origin numeric boundaries (2026-10-05, #5611/#6776):
  default `COPPERFIN` requires exact signed-32-bit offsets and exact origins
  0, 1, or 2. Invalid values/types raise catchable error 11 before seeking.
  Explicit `VFP9` truncates Numeric offsets through signed low-32-bit
  conversion, with out-of-int64 values and infinities converting to zero.
  Currency rejects nonzero sub-unit magnitudes and whole units outside
  [-4294967296, 4294967295], then uses the same low bits. Origins additionally
  reject raw Numeric above 2 or whole Currency above 2 and require a converted
  0/1/2 result. NaN is rejected in both modes as a derived safety policy.
  Native and verified-byte paths share admission; rejected operands preserve
  position. File-handle conversion follows the shared policy above. The separate
  failed-seek return gap is tracked by #6956. The complete 82-case installed
  probe is retained under `tests/fixtures/vfp9-fseek-numeric-bounds-observation/`.

- `FCREATE()` attribute numeric boundaries (2026-10-05, #5611/#6776):
  installed VFP9 accepts converted attributes 0 through 7. Numeric operands at
  or below the raw positive ceiling of 7 truncate toward zero and then use
  signed low-32-bit conversion; a raw positive value above 7 raises error 11
  before wrap. Currency rejects a nonzero sub-unit magnitude, otherwise
  truncates to whole units, rejects a positive whole value above 7, and applies
  the same conversion and range rule. Logical, Character, Empty, and NULL
  attributes raise error 11. Default `COPPERFIN` mode accepts only exact integer
  attributes 0 through 7 and rejects every other value before file creation or
  integer conversion. Attribute zero permits writes and every accepted nonzero
  attribute blocks writes on the created handle. Complete probe source and
  output are retained under
  `tests/fixtures/vfp9-fcreate-attribute-bounds-observation/`.

- `FOPEN()` mode numeric boundaries (2026-10-05, #5611/#6776): installed
  VFP9 accepts converted modes 0, 1, 2, 10, 11, and 12. Numeric operands at
  or below the raw positive ceiling of 12 truncate toward zero and then use
  signed low-32-bit conversion; only the six supported results are admitted.
  A raw positive Numeric value above 12 raises error 11 before wrap, while
  negative values can wrap to a supported result and negative values outside
  signed 64-bit range, including negative infinity, convert to zero. Currency
  rejects a nonzero sub-unit magnitude, otherwise truncates to whole units,
  rejects a positive whole value above 12, and applies the same conversion and
  admission rule. Default `COPPERFIN` mode accepts only exact documented modes
  and rejects every other value before filesystem lookup or integer
  conversion; the existing Character mode extension remains unchanged.
  Complete probe source and output are retained under
  `tests/fixtures/vfp9-fopen-mode-bounds-observation/`.

- `FDATE()` type-flag numeric boundaries (2026-10-05, #5611/#6776):
  installed VFP9 rejects a raw positive Numeric value above 1, otherwise
  truncates through its signed low-32-bit conversion and admits only converted
  0 (Date) or 1 (DateTime). Currency rejects a nonzero sub-unit magnitude,
  otherwise truncates to whole units and applies the same admission rule,
  rejecting a positive whole value above 1 before low-32-bit conversion.
  Logical, Character, Empty, and NULL flags raise error 11 rather than being
  coerced to numeric zero or one.
  Consequently negative out-of-range and negative-infinity Numeric values that
  convert to zero return Date, while their positive counterparts raise error
  11. Default `COPPERFIN` mode accepts only exact documented numeric 0 and 1
  values and rejects every other value and type before filesystem lookup or
  integer conversion.
  Complete probe source and output are retained under
  `tests/fixtures/vfp9-fdate-type-bounds-observation/`.

- `FILE()` / `DIRECTORY()` visibility-flag numeric boundaries (2026-10-05,
  #5611/#6776): installed VFP9 treats zero as false and every probed nonzero
  finite flag as true, including fractions, negative one, and magnitudes of
  `1E300`; it does not round the flag to an integer. Default `COPPERFIN` mode
  accepts only the documented 0 and 1 values and raises catchable error 11 for
  another value or a non-finite value. Explicit `VFP9` mode preserves the
  recovered finite nonzero rule while still rejecting non-finite values, for
  which no installed-VFP9 expression evidence was available. Complete probe
  source and output are retained under
  `tests/fixtures/vfp9-file-directory-visibility-flags-observation/`.

- `RAND()` seed numeric boundaries (2026-10-04, #5611/#6776): installed
  VFP9 truncates a positive fractional seed toward zero, uses the seed's low
  32 bits, maps a positive value outside signed 64-bit range to seed zero, and
  treats zero or any negative seed as the same deterministic reset request.
  Default `COPPERFIN` behavior accepts the truncated positive seed through
  `UINT32_MAX` and rejects a larger truncated or non-finite value with error
  11; explicit `VFP9` behavior preserves the recovered positive low-32-bit and
  signed-infinity behavior. Exact integer and Currency seeds avoid a floating
  round trip. Complete probe source and output are retained under
  `tests/fixtures/vfp9-rand-seed-bounds-observation/`.

- Currency-first `MOD()` Numeric-divisor boundaries (2026-10-04, #5611/#6776):
  installed VFP9 computes the modulo using the Numeric divisor at its full
  precision, rounds the Currency result to four decimal places, and preserves
  the divisor's sign. Default `COPPERFIN` behavior rejects a non-finite divisor
  with error 11 and a finite result outside Currency range with error 1988;
  explicit `VFP9` behavior retains the recovered integer-indefinite zero for
  those cases. Exact Currency and exactly representable four-place divisors
  stay on scaled-integer arithmetic. Complete probes are retained under
  `tests/fixtures/vfp9-currency-mod-numeric-divisor-observation/`.

- `RGB()` component numeric boundaries (2026-10-04, #6938 under #5611/#6776):
  each red, green, and blue component truncates toward zero and then must be a
  byte. Installed VFP9 rejects a positive raw value above 255 before its
  signed-32-bit conversion, but converts negative values first; negative
  low-32-bit wraps and integer-indefinite zero therefore remain available only
  under explicit `SET NUMERICBEHAVIOR TO VFP9`. Default `COPPERFIN` behavior
  uses defined truncated byte validation and rejects non-finite/out-of-range
  values with error 11. Complete probes are retained under
  `tests/fixtures/vfp9-rgb-component-bounds-observation/`.

- `WEEK()` option semantics and numeric boundaries (2026-10-04, #6933 under
  #5611/#6776): the documented signature is
  `WEEK(date, nFirstWeek, nFirstDayOfWeek)`. Omitted options independently
  default to 1; an explicit zero uses `SET FWEEK` or `SET FDOW`. Installed
  VFP9 truncates options toward zero, accepts 0 through 3 and 0 through 7,
  raises catchable error 11 outside those converted ranges, defines mode 2 as
  the first week with at least four days in the year, and defines mode 3 as
  the first full seven-day week. Weeks spanning either year boundary can use
  the adjacent year's numbering. Default `COPPERFIN` behavior rejects
  non-finite and raw out-of-range values before conversion; explicit `VFP9`
  behavior retains signed-32-bit wrap and integer-indefinite zero. Complete
  probe sources and output are retained under
  `tests/fixtures/vfp9-week-option-semantics-observation/`.

- `DOW()` optional first-day numeric boundaries (2026-10-04, #5611 under
  #6776): installed VFP9 truncates the option toward zero, accepts 0 through
  7, uses `SET FDOW` when an explicit option truncates to zero, and raises
  catchable error 11 after signed-32-bit conversion when the result is outside
  that range. Default `COPPERFIN` behavior rejects non-finite and raw
  out-of-range values before conversion; explicit `VFP9` behavior retains the
  observed low-32-bit wrap and integer-indefinite zero. Exact int64/uint64
  operands remain exact through validation. The complete probe and output are
  retained under `tests/fixtures/vfp9-dow-first-day-bounds-observation/`.
  The same probe pass exposed the separate `WEEK()` option-order defect #6933;
  this slice does not expand into that independent compatibility correction.

- `DATE()` / `DATETIME()` numeric component boundaries (2026-10-04, #5611
  under #6776): fresh installed-VFP9 evidence shows that constructor components
  truncate toward zero, the supported year range is 100 through 9999, and an
  invalid calendar or time component raises catchable error 11 rather than
  producing an empty typed value. Default `COPPERFIN` numeric behavior rejects
  non-finite or raw out-of-range components before conversion. Explicit `VFP9`
  behavior retains the recovered negative signed-32-bit conversion quirk, so a
  wrapped year/time component can become valid and a negative integer-
  indefinite time component becomes zero; positive values above a component's
  maximum remain errors. Exact int64/uint64 operands are handled without an
  undefined or lossy floating-to-integer cast. The complete 42-case probe and
  output are retained under
  `tests/fixtures/vfp9-date-time-constructor-bounds-observation/`.

- `BINTOC()` / `CTOBIN()` binary representation (2026-10-04, #5766 under
  #5611/#6776): VFP9's documented 1-, 2-, and 4-byte signed-integer forms now
  use most-significant-byte-first sortable bytes with the high sign bit
  transformed by default, with `R` and `S` providing byte reversal and raw
  signed layout. The 8-byte sortable Numeric/Double and exact scaled Currency
  layouts, native little-endian `F`/`B` floating layouts, inverse `N`/`B`/`Y`
  conversions, NULL propagation, and result types match retained installed-
  VFP9 byte probes. Although VFP9 Help describes `S` as additive generally,
  installed VFP9 accepts but ignores it for `BINTOC()`'s `8`, `F`, and `B`
  floating/Currency encodings; Copperfin preserves the observed bytes and pins
  this documentation discrepancy explicitly. Widths, source lengths, value
  ranges, source types, and the documented mutually-exclusive base selector
  are validated before conversion or allocation; malformed, nonfinite, huge, or ambiguous inputs raise
  catchable localized error 11. Focused portable canonical-vector and script-
  level boundary coverage passes locally under normal and sanitizer builds;
  hosted evidence remains part of the active slice.

- `SET POINT` display punctuation (2026-08-08, #4913/#4914): shipped VFP9
  Help establishes that the setting controls the decimal-point character used
  to display numeric and Currency expressions, defaults and resets to period,
  and is scoped to the current data session. Copperfin now applies session
  `POINT`/`SEPARATOR` state to exact scaled-int64 Currency text for runtime
  print and no-picture `TRANSFORM()` while leaving invariant Currency
  stringification and all machine-readable numeric contracts period-decimal.
  Focused string/math and control-flow targets pass under the default Linux
  locale and explicit `C` (4/4 executions). Exact implementation-head Windows
  Native Validation run `31275114419` passed all 322 tests, including both
  mapped targets; protected review remains before closure.

- VFP work-area allocation boundary (2026-07-30, #4861 under #3217): the
  runtime now keeps automatic allocation within VFP's 1..32767 work-area
  range. Reserving area 32767 wraps the allocation cursor to the lowest
  available area instead of performing signed overflow; selectors above the
  boundary fail through the existing localized target diagnostic. When all
  bounded areas are occupied, failed `SELECT 0`/`USE ... IN 0` operations
  preserve the current selection instead of exposing the internal zero
  sentinel. Focused work-area coverage fills all 32,767 areas and preserves
  explicit-boundary selection, automatic `USE ... IN 0` placement, alias state,
  exhaustion state, and stable reselection under default, `pt_BR.UTF-8`, and
  `de_DE.UTF-8` on Linux and macOS/AppleClang. Hosted Windows/MSVC run
  `30511406940` passes the focused target in `79.23s` and the complete native
  inventory `315/315`; #4861 is closed as implementation-complete.

- Numeric work-area designator culture boundary (2026-07-29, #4860 under
  #3217): mutable and const cursor lookup, `USE ... IN`, `SELECT`, and numeric
  `SET ORDER` now require complete range-checked invariant integers.
  Oversized all-digit selectors fail through established localized
  target-work-area or missing-order behavior instead of throwing or aliasing
  another area; targeted `RECCOUNT()` and `RECNO()` retain zero for invalid
  targets. Focused tests pass under default, `pt_BR.UTF-8`, and `de_DE.UTF-8`
  on Linux, macOS/AppleClang, and Windows/MSVC; #4860 is closed.

- `RESTORE FROM` array-dimension culture boundary (2026-07-29, #4859 under
  #109): persisted rows and columns now require complete invariant nonnegative
  integer tokens, and cell-count multiplication is checked before allocation.
  Grouped, decimal, trailing, negative, parser-overflow, and product-overflow
  shapes fail closed without materializing a prefix-derived array. Valid
  arrays, element types/order, scope, additive semantics, invariant SAVE
  output, localization, verified-file admission, and public contracts remain
  unchanged. Focused tests pass under default, `pt_BR.UTF-8`, and
  `de_DE.UTF-8` on Linux, macOS/AppleClang, and Windows/MSVC; #4859 is closed.

- xAsset object-type metadata culture boundary (2026-07-29, #4858 under
  #109): executable-model routing now requires complete invariant integer
  `OBJTYPE` tokens. Grouped, decimal, trailing, malformed, and overflowing DBF
  text fails closed to the established fallback instead of aliasing a valid
  menu/object type. Valid SCX/VCX/MNX routing, deleted-record handling, paths,
  method/action extraction, localization, and public contracts remain
  unchanged. Focused tests pass under default, `pt_BR.UTF-8`, and
  `de_DE.UTF-8` on Linux, macOS/AppleClang, and Windows/MSVC; #4858 is closed.

- `SET REPROCESS` retry-policy culture boundary (2026-07-29, #4857 under
  #3217): numeric retry budgets now require complete invariant integer tokens.
  Grouped, decimal, trailing, negative, and overflowing policy text fails
  closed with zero retries instead of using a valid numeric prefix. Automatic
  aliases, zero, valid positive budgets, per-data-session state, localized
  timeout errors, and invariant lock telemetry remain unchanged. Focused tests
  pass under default, `pt_BR.UTF-8`, and `de_DE.UTF-8` on Linux,
  macOS/AppleClang, and Windows/MSVC; #4857 is closed.

- Asset-inspector JSON culture boundary (2026-07-29, #4853 under #109): DBC
  record indices and DBF numeric metadata now serialize through a classic
  locale, keeping machine-readable JSON integers invariant when the host uses
  grouped punctuation. The asset-inspector regression exercises record index
  1234 and rejects grouped `1.234` while preserving JSON keys, schema, values,
  and localized display boundaries. Default, `C`, `pt_BR.UTF-8`, and
  `de_DE.UTF-8` Linux focused runs pass; macOS/AppleClang and Windows/MSVC
  review remains required.

- Native list-control selector culture boundary (2026-07-29, #4855 under
  #3217): `Selected()`, `SelectedID()`, `List()`, `ListItem()`, `ItemData()`,
  `IndexToItemID()`, and `ItemIDToIndex()` now require complete invariant
  integer selectors. Decimal numeric literals are rejected rather than rounded
  into another row or item, while valid positive selectors, default columns,
  variable/arithmetic expressions, and out-of-range behavior remain unchanged.
  Focused runtime-surface tests pass under default, `pt_BR.UTF-8`, and
  `de_DE.UTF-8` on Linux, macOS/AppleClang, and Windows/MSVC; #4855 is closed.

- Internal native list-item ID culture boundary (2026-07-29, #4856 under
  #3217): stored `collection_item_keys` now require complete invariant integer
  tokens across list state synchronization, top-index writes, item-id lookup,
  method reflection, and generated-ID allocation. Grouped, decimal,
  malformed, or trailing keys cannot be truncated into a different valid item
  ID; valid positive keys and empty-key allocation remain unchanged. Focused
  runtime-surface tests pass under default, `pt_BR.UTF-8`, and `de_DE.UTF-8`
  on Linux, macOS/AppleClang, and Windows/MSVC; #4856 is closed.

- Strict runtime integer culture boundary (2026-07-29, #4854 under #3217):
  runtime configuration limits/code pages and SYS(2326/2327) string handle
  arguments now require complete invariant base-10 tokens. Grouped or trailing
  punctuation is rejected instead of being truncated into a different integer;
  valid signs, defaults, range checks, and public contracts remain unchanged.
  Linux control-flow and runtime-surface focused tests pass under default,
  `pt_BR.UTF-8`, and `de_DE.UTF-8`; macOS/AppleClang and Windows/MSVC review
  remains required.

- Numeric culture boundary (2026-07-29, #4824/#4835 under #3217): VFP
  literals, machine-readable numeric fields, runtime conversions, and
  serialized values use invariant period-decimal parsing/serialization.
  Display formatting and localized messages remain separate presentation
  boundaries. Comma-decimal host culture must not reinterpret VFP or machine
  values; malformed/trailing input is rejected according to each existing
  contract rather than silently normalized.

- Expression exponent grammar follow-up (2026-07-29, #4824 under #3217): PRG
  numeric literals now preserve invariant `e`/`E` exponents and optional
  exponent signs through expression parsing before shared conversion. The
  end-to-end parser-class CTest covers positive, negative, and signed
  exponents; the complete focused #4824 matrix passes `10/10` across PRG,
  control flow, string/math, data I/O, runtime surface, DBF, visual assets,
  Studio host, SQL metadata, and index optimization. Locale-sensitive
  separators remain rejected, and malformed `1e`, `1e+`, and `1e-` forms
  fault directly through PRG execution.

- SYS(2022) Windows missing-path correction (2026-07-29, #4823 under #3217):
  normalized nonexistent file/directory inputs now return character `0`
  before volume-root resolution, while valid file, nested, drive-root, UNC,
  and mounted-volume inputs retain allocation-unit behavior.

- Culture-invariant RESTORE currency boundary correction (2026-07-29, #4824
  under #3217): `Y:` values now use exact decimal-to-scaled-`int64` conversion
  with VFP-style half-away-from-zero rounding, preserving exact signed bounds
  and rejecting one-unit overflow/underflow and rounding carry independently
  of the host ABI. Focused data-I/O CTest coverage passes `1/1`.

- DBF Currency (`Y`) storage-boundary correction (2026-07-30, #4866 under
  #109): text-to-storage scaling admits the exact positive maximum and negative
  minimum without signed overflow, rejects one scaled unit beyond either edge
  before file creation or replacement, and preserves invariant four-decimal
  display plus the existing localized invalid-currency diagnostic.

- Report/label fixed-decimal metadata correction (2026-07-30, #4867 under
  #111): Studio snapshots and layout summaries require complete fixed-decimal
  integer metadata before truncation, so malformed fractional suffixes cannot
  prefix-classify FRX/LBX objects/sections or fabricate page-setup state while
  valid signed/fractional values retain existing behavior.

- SYS(2022) Windows path correction (2026-07-29, #4823 under #3217): existing
  file and nested-path inputs now resolve to their volume root before the
  Windows allocation-unit query, preserving character return and unavailable
  path boundaries while covering the file-path defect identified by hosted
  review.

- Culture-invariant RESTORE FROM follow-up (2026-07-29, #4824 under #3217):
  serialized `N:` numeric and `Y:` currency values now use the shared
  locale-independent parser. Comma-decimal input is rejected, malformed input
  still restores as zero, and out-of-range currency scaling is contained
  before narrowing. Focused data-I/O CTest coverage passes `1/1`.

- Culture-invariant runtime value follow-up (2026-07-29, #4824 under #3217):
  `VAL()`, aggregate/TOTAL conversion, DBF numeric-field materialization, and
  TXNLEVEL callback parsing now use the shared invariant parser. Currency,
  malformed/overflow, and DBF `B` nonfinite boundaries remain unchanged.
  Focused PRG/string/control-flow CTest matrix passes `3/3`.

- Culture-invariant index-planning follow-up (2026-07-29, #4824 under #3217):
  numeric literal recognition used by seek optimization now uses the shared
  locale-independent parser without changing index selection contracts.
  Focused index-optimization CTest passes `1/1`.

- Culture-invariant parser consolidation (2026-07-29, #4824 under #3217): the
  shared portable `cf_platform_support` parser now serves runtime, native
  visual assets, DBF, and Studio. DBF `B` fields explicitly preserve
  `NaN`/`+/-INF`; finite machine/VFP values remain locale-independent. Focused
  VFP/DBF/Studio/runtime-surface CTest matrix passes `4/4`.

- Culture-invariant SQL metadata follow-up (2026-07-29, #4824 under #3217):
  SQLGETPROP numeric and numeric-looking raw-property values now use the
  locale-independent parser. Missing numeric properties remain zero, malformed
  raw values remain text, and property names/return contracts are unchanged.
  Focused SQL metadata CTest passes `1/1`.

- Culture-invariant runtime-surface follow-up (2026-07-29, #4824 under #3217):
  strict PRG SYS argument handling and SYS(2030), SYS(2040), and CPCurrent
  callback values now use locale-independent numeric parsing. A comma-decimal
  SYS(2030) string preserves the session state; existing invalid/default
  boundaries and public return contracts remain unchanged. Focused runtime
  surface CTest passes `1/1`.

- Culture-invariant launch-contract follow-up (2026-07-29, #4824 under #3217):
  VSIX/Studio floating command arguments now use locale-independent
  `std::from_chars`, preserving invariant decimal/exponent/leading-plus forms
  and rejecting comma-decimal/trailing-input forms. Option names, diagnostics,
  and JSON contracts remain unchanged; `test_studio_host` CTest passes `1/1`.
  SQL and runtime-property numeric conversions remain separate follow-up work.

- Culture-invariant native asset parsing follow-up (2026-07-29, #4824 under
  #3217): FRX/LBX HPOS, VPOS, WIDTH, and HEIGHT now parse invariant fractional
  text with locale-independent `std::from_chars`. Comma-decimal and
  trailing-input forms are rejected without changing serialized fields or
  display formatting. `test_visual_asset_editor` CTest passes `1/1`; SQL and
  launcher numeric call sites remain separate follow-up work.

- `STR()` argument bounds (2026-10-04, #5611/#6776): installed VFP9 SP2
  accepts widths 0 through 237 and decimal counts 0 through 18 after
  truncation, returns empty for width 0, and raises error 1908 for an invalid
  converted argument. Copperfin validates before setting stream precision or
  allocating padding. Default `SET NUMERICBEHAVIOR TO COPPERFIN` rejects raw
  non-finite and out-of-range values; explicit `VFP9` mode preserves the
  observed negative low-32-bit conversion and negative-infinity
  integer-indefinite result, while positive infinity remains error 1908.
  Reproducible source and complete black-box output are retained in
  `tests/fixtures/vfp9-str-argument-bounds-observation/`.

- Culture-invariant numeric parsing slice (2026-07-29, #4824 under #3217):
  PRG preprocessor literals, expression literals, string-to-number coercion,
  and numeric index evaluation now use a shared locale-independent parser.
  VFP period-decimal and exponent forms remain stable under host display
  culture; comma-decimal and trailing-input forms are rejected. Focused
  `test_prg_engine` and `test_prg_engine_parser_classes` CTests pass `2/2`.
  Asset, SQL, and launcher numeric call sites remain separate follow-up work.

- Current SYS(2022) status (2026-07-28, #4823 under #3217): the runtime now
  returns the default or supplied disk/path allocation-unit size as character
  text, using native Windows and POSIX filesystem seams. Unavailable paths
  return character `0`; focused runtime-surface CTest coverage passes `1/1`.

- SYS(2021) review correction (2026-07-28, #4821): filtered-index lookup now
  preserves one slot per physical order, so an unfiltered order does not shift
  later 1-based positions. Remote and synthetic cursors do not expose order
  metadata. Mixed unfiltered/filtered IDX regression coverage passes `1/1`.

- SYS(2030) review correction (2026-07-28, #4820): setter inputs are validated
  before the session-local switch is changed. Only exact binary values are
  accepted; nonnumeric, empty, fractional, and other invalid values preserve
  the current state. Focused runtime-surface CTest coverage passes `1/1`.

- Current SYS(2012) status (2026-07-28, #4822 under #3217): the runtime now
  returns the resolved DBF memo sidecar block size as character text for the
  selected open memo table, including explicit alias lookup. Missing, non-memo,
  synthetic, remote, ambiguous, and unavailable tables return character `0`;
  cursor position and portable cursor XML remain unchanged. Focused
  runtime-surface CTest coverage passes `1/1`.

- Current SYS(2021) status (2026-07-28, #4821 under #3217): the runtime now
  returns the 1-based filtered index/tag `FOR` expression for the selected
  open cursor as character text, using the existing parsed order metadata.
  Explicit aliases use the same cursor-resolution seam; invalid, missing,
  remote, synthetic, and out-of-range requests return empty text without
  changing cursor position. The metadata remains runtime-only and is not added
  to portable cursor XML. Focused runtime-surface CTest coverage passes `1/1`.

- Current SYS(2030) status (2026-07-28, #4820 under #3217): the runtime now
  implements the mounted VFP9 contract as a numeric, session-local
  debug-feature switch. `SYS(2030)` starts at `0`; `SYS(2030, 1)` enables the
  state and `SYS(2030, 0)` disables it, while unsupported setter values leave
  the current state unchanged. The portable implementation does not enable
  or alter the host debugger or UI. Focused runtime-surface CTest coverage
  passes `1/1`, including return-kind and fresh-session isolation checks.

- Current SYS(2024) status (2026-07-28, #4819 under #3217): the runtime now
  returns character `N` when no report/label is active or the current report
  has not been interrupted, and records character `Y` when active report
  execution is cancelled or quit/async cleanup interrupts it. Starting a new
  report or explicitly closing the report event loop clears the state. Focused
  work-area/report CTest coverage passes `1/1`, including a stepped active-
  preview `CANCEL` path that directly asserts public character `Y` and the
  invariant `report.interrupted=Y` event; full ReportListener parity remains
  separate.

- Current SYS(2040) status (2026-07-28, #4818 under #3217): the runtime now
  returns numeric report state per PRG runtime session: `0` when no report or
  label is active, `1` while a preview is in its event loop, and `2` while
  report/label output is being rendered. `CLEAR EVENTS` resets preview state,
  and output resets the status on both success and failure. Focused
  work-area/report CTest coverage passes `1/1`; SYS(2024) interruption and
  broader ReportListener parity remain separate boundaries.

- Current modeled-window status (2026-07-28, #4808/#4809 under #3217): the
  shared headless PRG runtime implements the VFP9 `WVISIBLE(WindowName)` and
  `WEXIST(WindowName)` contracts for modeled windows. An empty name reports
  the modeled main VFP application window; case-insensitive named
  Form/ToolBar/ListBox/ComboBox windows remain discoverable through
  `WEXIST()` after `Hide()`, while `WVISIBLE()` reflects live `Visible` state
  after `Show()`, `Hide()`, or direct property assignment. Unknown names and
  non-visual objects are absent, without native OS-window enumeration. The
  focused runtime-surface CTest passes `1/1`; hosted window-manager behavior
  remains separate evidence.

- Current codepage status (2026-07-28, #4810 correction under #3217): the
  following is the retained Copperfin startup contract, not complete native
  CPCURRENT selector parity. Fresh installed evidence on 2026-10-05 rejects
  explicit `CPCURRENT(0)`; that discrepancy is tracked by #6968. VFP9
  treats `CODEPAGE` as a startup item in `CONFIG.FPW`, not as a live
  `SET CODEPAGE TO n` command. Copperfin reads supported numeric `CODEPAGE`
  values from that file, treats `CODEPAGE=AUTO` and an absent item as the host
  code page, and keeps the value stable for the runtime session. `CPCURRENT()`
  and `CPCURRENT(0)` return that configured value, while `CPCURRENT(1)` and
  `CPCURRENT(2)` remain host and OEM queries. Invalid or unsupported explicit
  configuration exposes sentinel `0` through `SET('CODEPAGE')`, makes
  `ISLEADBYTE()` fail closed, and leaves `CPCURRENT()`/`CPCURRENT(0)` on the
  established host-code-page fallback. A live `SET CODEPAGE TO n` does not
  mutate the value. Focused runtime-surface and locale-codepage tests pass
  locally; DBF encoding, `CPCONVERT()`, and other machine contracts are
  unchanged.

- Current `ISLEADBYTE()` status (2026-07-29, #4831 under #3217): the runtime
  reads the effective configured VFP code page through the existing
  `SET('CODEPAGE')` contract and applies the documented lead-byte ranges for
  CP932, CP936, CP949, and CP950. Single-byte and UTF-8 pages, unsupported
  effective pages, empty input, and bytes outside those ranges return false.
  Explicitly invalid or unsupported `CONFIG.FPW CODEPAGE` uses deterministic
  sentinel `0` and therefore fails closed; absent or `AUTO` configuration
  continues to fall back to the host code page. The invalid-configuration
  regression is covered by #4833 and its CPCURRENT follow-up #4836.
  Focused direct range and configured `CONFIG.FPW` PRG tests pass under the
  default environment, `pt_BR.UTF-8`, and `de_DE.UTF-8`; numeric parsing,
  display-locale behavior, and machine contracts are unchanged.

- Current SYS(3) status (2026-07-28, #4811 under #3217): the runtime returns
  an extension-free eight-digit numeric temporary filename component, matching
  VFP9's legal-file-name contract and the temp alias/file composition used by
  FFC and VFPSource. Values now derive from a once-seeded monotonic atomic
  sequence, so concurrent calls remain distinct until the finite 90-million
  value space is exhausted. `SYS(2015)` remains separate procedure-name
  semantics. The focused `test_prg_engine_runtime_surface_functions` CTest
  passes `1/1`, including concurrent generator coverage.

- Current visual-asset undo status (2026-07-29, #4845 under #109): undo-root
  hash names and fixed-width journal stems now serialize with the classic
  locale, and existing stems require complete ASCII-digit parsing rather than
  unchecked-prefix conversion. New entries avoid collisions and unsigned-index
  overflow. The public visual-editor regression performs 1001 real edits under
  grouped punctuation, preserves the first journal bytes, keeps latest history
  available, and undoes the post-boundary entry to its prior value. Focused
  Linux validation passes; Windows/MSVC and macOS/AppleClang review remains
  separate evidence.

- Current SYS(3004)/SYS(3006) status (2026-07-28, #4816 under #2348): the
  runtime models VFP9's automation locale state per PRG runtime session.
  `SYS(3004)` returns the current LCID as character text, defaulting to
  `1033`; `SYS(3006, nLanguageID)` preserves the supplied FFC-compatible
  language/LCID identity and returns an empty character value. This portable
  model does not mutate the Linux, macOS, or Windows process locale and keeps
  native OLE/ActiveX localization as a separate host-integration boundary.
  The focused runtime-surface CTest covers save/restore and fresh-session
  isolation.

- Current SYS(2019) status (2026-07-28, #4817 under #3217): the runtime now
  exposes the already-discovered external `CONFIG.FPW` path for `SYS(2019)`
  and `SYS(2019, 1)` as character text. `SYS(2019, 2)` returns empty text
  because Copperfin has no internal executable-bound configuration source;
  missing configuration files also return empty text. The operation does not
  reopen or mutate the file and does not add the path to package/debug machine
  contracts. The focused runtime-surface CTest passes `1/1`, including a
  fresh no-config session.

- Current SYS(2015) status (2026-07-28, #4812 under #3217): the runtime now
  returns a unique ten-character identifier beginning with `_` and followed
  by nine ASCII base-36 characters, matching VFP9's documented procedure,
  alias, cursor, and file-name contract. FFC uses this surface extensively for
  generated names. Values now derive from a once-seeded monotonic atomic
  sequence, removing clock rollback and interleaving collision paths until
  the finite nine-character base-36 space is exhausted. The focused
  runtime-surface CTest passes `1/1`, including concurrent generator
  coverage.

- Current SYS(2014) status (2026-07-28, #4814 under #3217): the runtime now
  returns a lexical path relative to the current runtime default directory or
  an optional relative/absolute comparison directory, using normalized host
  separators and parent traversal. The operation does not require the target
  file to exist and does not mutate `SET DEFAULT` or other session state. FFC
  uses this surface for portable report, web-service, automation, and data
  paths. The focused runtime-surface CTest passes `1/1`.

- Current SYS(2000) status (2026-07-28, #4815 under #3217): the runtime now
  enumerates regular files matching VFP `*`/`?` skeletons in deterministic
  case-insensitive filename order. A fresh call returns the first match and
  the optional `1` returns subsequent matches until exhaustion; a new
  skeleton or default directory resets the enumeration. Continuation state is
  isolated per data session, and missing directories or non-matches return an
  empty string. The focused runtime-surface CTest passes `1/1`.

- Current SYS(2029) status (2026-07-28, #4813 under #3217): the runtime now
  returns a numeric `PrgValue` containing the DBF header table type for the selected physical cursor
  or a case-insensitive alias, including the VFP table value `48` for a normal
  VFP DBF. No table, unknown aliases, invalid or unavailable physical bytes,
  and remote/synthetic cursors return `0`. The type is runtime metadata only;
  it is not added to the portable cursor XML contract. The focused
  `test_prg_engine_runtime_surface_functions` CTest passes `1/1`.

- Current fault-context status (2026-07-28, #4800 under #3217): native PRG
  diagnostic evaluation now keeps `PROGRAM()`, `SYS(16)`, `AERROR()`, and
  related error metadata bound to the original fault procedure while an
  `ON ERROR` handler or `TRY/CATCH` block is active. Outside an active error
  context, current-frame behavior is unchanged. The focused control-flow and
  runtime-surface CTest targets pass locally, and Windows validation seq888
  passes `2/2` at tested descendant `a404b4038`; #4800 is
  implementation-complete. Broader VFP9 parity remains separate.

- Current native PRG form-sizing status (2026-07-28, #4797 under #3217): the
  shared headless runtime surface exposes VFP9 `MinWidth`, `MinHeight`,
  `MaxWidth`, and `MaxHeight` for `Form` and `_SCREEN`/`_VFP`, with `-1`
  meaning no limit. Direct and PEM access, alias synchronization, derived
  initialization, numeric normalization, `AMEMBERS`, and built-in
  shadow/removal protection are covered by the focused runtime-surface CTest,
  which passes `1/1`. Actual window resizing, layout enforcement, and hosted
  platform UI remain separate boundaries.

- Current native PRG ShowTips status (2026-07-28, #4796 under #3217): the
  shared headless runtime surface now exposes the documented logical
  `ShowTips` property for `Form`, `ToolBar`, and the `_SCREEN`/`_VFP`
  application surface, with a `.F.` default and synchronized direct/PEM
  writes. Built-in reflection protection, derived-class initialization, and
  unsupported-control rejection are covered by the focused runtime-surface
  CTest, which passes `1/1`. Tooltip rendering, hover timing, and hosted UI
  remain separate implementation and evidence boundaries.

- Current ReportBuilder compatibility status (2026-07-28): runtime children
  #4791 and #4792 under #3217 are implemented at product head `89c669593`.
  `PROGRAM()` reports the active routine name, `PROGRAM(-1)` reports the active
  heap-backed program-stack depth, and the parser accepts the VFP singular
  `LPARAMETER` abbreviation used by `frxsetup.prg`. A clean VFPSource
  ReportBuilder setup probe completes in normal and debug launches with 210
  statements; the two expected missing project assets remain warnings. Claude
  review seq851 and Windows validation seq852 corroborate the implementation;
  #4791 and #4792 are closed. Broader VFP9 runtime parity and macOS evidence
  remain separate boundaries.

- Current indexed stack-introspection status (2026-07-28): runtime child #4793
  under #3217 is implemented at product head `a796a31dc`. Native PRG
  `PROGRAM(nLevel)` and `SYS(16,nProgramLevel)` resolve master (`0/1`), nested,
  and out-of-range levels through the heap-backed frame machine. The focused
  runtime-surface CTest passes `1/1`, and a fresh clean VFPSource ReportBuilder
  package completes in normal and debug launches with 210 statements. Windows
  validation seq861 passed the corrected exact focused target at tested
  descendant `d18d9d1fc`; #4793 is closed as implementation-complete. Follow-up
  child #4794 tracks the remaining VFP-compatible `SYS(16)` procedure-context
  return shape, which can include `PROCEDURE <routine> <file>`.

- Current SYS(16) context status (2026-07-28): runtime child #4794 is
  implemented at product head `e842e4e1e`. Entry frames retain plain file paths;
  procedure and method frames preserve VFP's `PROCEDURE <routine> <file>` form
  for both current and indexed `SYS(16)` calls. The focused runtime-surface
  CTest passes `1/1`. The #4793 nested-stack regression fixture was also
  corrected to declare its cross-frame captures `PUBLIC` after Windows seq856
  and Claude seq857 identified a test-scoping defect; this was not a runtime
  implementation failure. Windows validation seq861 passed the exact focused
  target for both children, and #4794 is closed as implementation-complete.
  Broader VFP9 parity and macOS evidence remain separate boundaries.

- Current runtime-safety and strict-reader status (2026-07-28): #4623 is
  implementation-complete and closed after focused containment and debugger
  recovery coverage for PRG, SCX/VCX, MNX, FRX, and LBX fault paths. Product
  head `f9f44a786` contains the final #4770 strict index-snapshot correction
  and the #4771 keyboard-action correction; the three focused POSIX targets
  pass `3/3`. Exact-head Windows validation seq778 also passes the three
  targets `3/3`, closing #4770; #4771 is also closed after exact-head macOS
  Native Validation `30353802078` and Claude review. No broader RC gate is
  claimed here.

- Strict PRG source-admission correction #4772 is closed at product head
  `71ac05cac`. Direct source loading, strict `#INCLUDE`, and DO admission now
  reject multiple folded-only source overrides rather than selecting an
  arbitrary body, and unadmitted includes still fail closed when a same-named
  disk file exists. Local PRG, dynamic-xAsset security, and runtime-surface
  targets pass `3/3`; Claude's independent repro and exact-head native Windows
validation seq785 and macOS Native Validation `30356725909` corroborate the
correction; the macOS run passed the full native matrix at the exact corrected
product commit. Remaining release-matrix evidence is separate.

- Current test-slice status (2026-07-28): implementation head `b07d30d9c` adds the managed language-service regression coverage for sibling-project procedure completions; it does not change native runtime sources. Windows Native Validation `30324522773` passed `315/315` at that head with no failures or skips. Generated Launcher Validation `30326599223`, Windows Environment and Executable Path Validation `30326600206`, and Windows DECLARE ABI Validation `30326601002` also passed; Windows Deep Validation `30326601931` remains pending. The synchronized documentation commits are excluded from the native workflow's product/test path.

- Independent local POSIX validation (2026-07-28, prior native implementation head): at documentation head `d19d1ee6c` and implementation `ff9417a4a`, `ctest --test-dir build --output-on-failure --timeout 180 --parallel 2` passed `316/316` tests in `211.09s`. Only `test_build_host_utf8_launcher_paths` and `test_generated_launcher_process` were skipped by their expected platform guards. Hosted Windows Native remains the broader release gate.

- Exact-head Windows corroboration for runtime child #4753 (2026-07-28): at synchronized documentation head `b4a5b6cb9` and implementation `ff9417a4a`, VS 2026/MSBuild 18.8.2 Release built `test_localization`, `test_prg_engine`, `test_prg_engine_runtime_surface_functions`, and `test_xasset_methods`; CTest passed `4/4` with no failures. This confirms the defined-menu lifecycle slice on native Windows; the broader current-head matrix remains separate release evidence.

- Runtime menu lifecycle note (2026-07-28, #4753 under #3217): native PRG now
  recognizes session-local `DEFINE MENU` declarations and requires a matching
  case-insensitive definition before `ACTIVATE MENU`. `DEACTIVATE MENU` leaves
  the definition available, while `RELEASE MENU` removes it; missing activation
  uses the localized `Runtime.Prg.Dispatch.Error.MenuNotDefined` diagnostic.
  Generated non-shortcut MNX bootstrap sources declare their synthetic menu
  before the existing activation line, preserving the current xAsset startup
  contract. Menu pads, rendering, selection callbacks, system menus, and
  keyboard interaction remain separate compatibility work.

- Strict file-admission note (2026-07-28, #4770 under #3866):
  `FILETOSTR()`, read-only `FOPEN()`, `XMLTOCURSOR()`, `RESTORE FROM`,
  `APPEND FROM`, xAsset readers, and strict DBF/CDX/FPT component readers now
  reject ambiguous case-folded admitted byte entries instead of selecting an
  arbitrary path. Exact keys remain authoritative and a unique folded match
  preserves existing VFP/Windows compatibility behavior; ordinary non-strict
  filesystem lookup is unchanged. Focused verified-file, database-lifecycle,
  and runtime-surface tests pass `3/3` on POSIX. Exact-head hosted Windows
  validation of the correction remains separate.

- `FILETOSTR()` read-failure note (2026-09-26, #6542/#6569): a missing
  ordinary file raises catchable VFP error 1 (`File does not exist.`), while
  an existing directory or another non-regular input raises error 1705
  (`File access is denied`). A readable empty file still returns an empty
  string. Focused file-I/O CTest covers `TRY/CATCH`, post-call execution, and
  `FERROR()`; mid-read failure behavior remains #6543.

- Native `CommandButton` keyboard-action note (2026-07-28, #4771 under #3217):
  the modeled `WM_KEYDOWN` path now selects the owning Form's deterministic
  `Default = .T.` button for ENTER or `Cancel = .T.` button for ESC after
  `KeyPress` permits default processing. The selected ordinary no-argument
  `Click` handler runs through the heap-backed frame path, missing handlers are
  skipped, and `NODEFAULT`, event-loop restoration, and invariant click
  telemetry remain intact. This is a headless default-action boundary; focus
  traversal, keyboard buffering, toolbar arbitration, pixel UI, and hosted
  Windows validation remain separate. Focused runtime-surface CTest passes
  locally; the correction also filters disabled candidates and gives a focused
  CommandButton ENTER target precedence when a host supplies that target's
  window handle. The headless synthetic-window model currently exposes handles
  for Forms and selected list/combobox surfaces, not ordinary CommandButtons,
  so focused-button routing still requires hosted handle integration evidence;
  hosted Windows/macOS review remains pending.

- Runtime follow-up closure evidence (2026-07-28): #4751, #4752, and #4725 are closed at exact synchronized head `8718f9076`. Windows MSVC 18.8.2 Release built and passed `test_prg_engine_verified_dbf_security` plus `test_prg_engine_data_io` `2/2` in `5.76s`; Linux corroborated both targets `2/2`. The result confirms strict admitted-byte reads/copy behavior and exclusion of internal `_SCREEN`/`_VFP`/`application` bindings from user-facing memory listings while preserving direct property access. The Apple-specific numeric-parser source remains separate and untouched. The separate full Windows matrix remains release evidence.

- #4750 closure evidence (2026-07-28): hosted Windows validation at `632f0e089` rebuilt the VS 2026/MSBuild 18.8.2 Release `test_runtime_pipeline` target and passed `1/1` in `138.60s`. The result confirms the Windows long-path/UTF-8 identity sequence, trusted external-root normalization, portable forward-slash package-relative paths, and Unicode direct/recursive `#INCLUDE` fixture expectations. #4750 is closed; the Apple-specific numeric-parser source remains separate and untouched. This focused result does not claim completion of the broader synchronized CI matrix.

- #4750 Windows fixture correction (2026-07-28): hosted Native Validation `30311693169` confirmed the product-side portable separator fix and left only the Unicode direct/recursive `#INCLUDE` expected-value construction using native Windows backslashes. The fixture now normalizes those expected relative strings to `/` before exact asset and manifest assertions. Local `test_runtime_pipeline` passes `1/1` in `43.79s`; fresh Windows Native validation remains the closure gate. The Apple-specific numeric-parser source remains separate and untouched.

- #4750 package-contract correction (2026-07-27): hosted Windows revalidation `30310587391` passed the focused environment path workflow and reduced the runtime-pipeline failures to the two trusted external FFC relative-name assertions. The planner now converts admitted dependency relative strings to UTF-8 and replaces native separators with `/` before assigning the portable `RuntimePackageAsset.relative_path` contract. Local `test_runtime_pipeline` passes `1/1` in `42.40s`; fresh Windows Native validation remains the closure gate. The Apple-specific numeric-parser source remains separate and untouched.

- #4750 follow-up (2026-07-27): hosted Windows Native Validation `30300477904` reduced the prior 57 runtime-pipeline failures to 15. The remaining test-side path checks now use Copperfin's UTF-8 path conversion and weak canonicalization for staged paths whose files do not yet exist; dependency admission also normalizes source and trusted-root identities before deriving `content/external/...` paths. Local `test_runtime_pipeline` passes `1/1` in `44.28s`; fresh hosted Windows validation remains the closure gate. The Apple-specific numeric-parser source remains separate and untouched.

- Current evidence reconciliation (2026-07-27): #4750 is open again. Focused Windows Environment and Executable Path Validation `30295274124` passed `7/7` at `13228bbc4`, but full Windows Native Validation `30295273528` completed `314/315` because `test_runtime_pipeline` still compared Windows 8.3 aliases as raw strings across startup, xAsset, external-include, and DLL/FLL provenance paths. The current correction adds Windows long-path expansion and alias-safe shared runtime assertions; local `test_runtime_pipeline` passes `1/1` in `45.43s`, and hosted Windows rerun remains the closure gate. The pending Apple-specific numeric-parser change remains separate and untouched.

- #4750 Windows root-identity correction: the generated-launcher process test exposed that canonicalizing a resolved source without canonicalizing the document/workspace root produced a bogus `runneradmin\\AppData...` relative path. Existing Windows comparison roots and admitted external roots now use the shared host-spelling normalizer; focused Linux `test_runtime_pipeline` passes 1/1 in 43.78s, and fresh hosted validation remains required. The Apple numeric-parser source remains separate and untouched.

- #4750 final-path namespace correction: Windows final path results are normalized after `GetFinalPathNameByHandleW`: ordinary drive `\\?\\` and UNC `\\?\\UNC\\` prefixes are converted to the runtime path form, while other device namespaces fail closed. Focused Linux `test_runtime_pipeline` passes 1/1 in 40.45s; fresh Windows validation remains required. The Apple numeric-parser source remains separate and untouched.

- #4750 Windows path-spelling follow-up: workflow `30285953343` at `63f2fb659` passed `314/315` native tests and failed only `test_runtime_pipeline`. The initial Windows alias fast path preserved `RUNNER~1` instead of the normalized long spelling, so #3953/#3905 and trusted external-include assertions failed. The resolver now uses `GetFinalPathNameByHandleW` for an existing Windows candidate; focused Linux `test_runtime_pipeline` passes 1/1 in 44.02s, and a fresh Windows rerun remains required. The Apple numeric-parser file remains separate and untouched.

- Corrected-head hosted native evidence: Linux workflow `30285953284` passed `316/316` in `174.85s`, and macOS workflow `30285953392` passed `316/316` in `208.09s`, with only documented platform-conditional skips. Windows workflow `30285953343` remains in progress; no Windows evidence is claimed until it resolves. The Apple numeric-parser file remains separate and untouched.

- #4750 cross-platform correction: the Windows 8.3 alias fast path is guarded by `_WIN32` after hosted macOS workflow `30283890467` showed that an unconditional host-exists return preserved `/var` rather than the canonical `/private/var` spelling and violated #3953/#3905. Focused Linux `test_runtime_pipeline` passes 1/1 in 40.25s; fresh Windows workflow `30283890422` remains the required Windows proof. The pending Apple numeric-parser source remains separate and untouched.

- #4750 Windows path-identity correction note: hosted Windows workflow `30279144571` at `f65eb7186` passed `313/315` native tests and exposed only the trusted external-include failure caused by an 8.3 temporary-path alias. The resolver now accepts an OS-confirmed existing candidate before VFP case-fold traversal; focused Linux `test_runtime_pipeline` passes `1/1`, and hosted Windows rerun remains required. The Apple numeric-parser source remains separate and untouched.

- Hosted current-head reconciliation note: Linux workflow `30279150037` and macOS workflow `30279145192` both passed `316/316` at `f65eb7186`; Windows workflow `30279144571` remains in progress. Do not claim Windows evidence until that run resolves. The pending `src/runtime/prg_engine_numeric_functions.cpp` Apple change remains separate.

- Hosted Linux validation note: workflow `30279150037` passed the complete native matrix at `f65eb7186` with `316/316` tests passing in `172.81s`; only the two expected conditional launcher tests were skipped. This confirms the portable runtime and #4725 memory-listing fix independently of the local build.

- Hosted macOS validation note: workflow `30279145192` passed the complete native matrix at `f65eb7186` with `316/316` tests passing in `225.07s`; only the two expected conditional launcher tests were skipped. This confirms the portable runtime and memory-listing fix on macOS, while the separate Apple numeric-parser change remains pending.

- Current-head validation note: after the #4725 regression fix, a full rebuild and Linux CTest run at `f65eb7186` passed `316/316` entries in `287.28s`. `DISPLAY MEMORY` and `LIST MEMORY` now pass with the internal application-surface aliases excluded; hosted macOS is recorded above and hosted Windows remains separate.

- #4725 regression note: the #4691 `application` alias is an internal application-surface binding, like `_screen` and `_vfp`, and must not appear in user-facing `DISPLAY MEMORY` or `LIST MEMORY` output. The shared projection excludes all three aliases before filtering/counting/serialization while preserving direct property access. Focused Linux data-I/O and runtime-surface tests pass; hosted macOS passed and hosted Windows remains separate.

- Strict `COPY FILE` note: security-enabled runtime sessions now copy from the admitted immutable source snapshot, so tampered pathname content is ignored and missing admission fails closed through a localized diagnostic under #3866/#4752. Ordinary copy behavior, destination semantics, and runtime event fields remain unchanged; hosted macOS passed and hosted Windows remains separate.

- Strict `AGETFILEVERSION()` note: security-enabled runtime sessions now extract the seven-row version array from the admitted immutable file snapshot, so tampered pathname content is ignored and missing admission fails closed through the existing localized verified-byte diagnostic under #3866/#4751. Ordinary filesystem behavior and the array shape remain unchanged; hosted macOS passed and hosted Windows remains separate.

- 2026-07-27: #4750 under #110/#3217 closes the external FFC include package/runtime boundary for the current MVP sample. Trusted roots are explicit build inputs, literal PRG #INCLUDE dependencies are resolved recursively and staged under a contained content/external/<root>/... namespace, and the runtime host maps admitted assets back to logical VFP include paths without changing machine contracts. Missing, unavailable, and ambiguous roots/includes are surfaced through localized warnings. The real VFPSource webservice package now expands FOXWSDBF from ffc\_ws3.h and completes its PRG execution on Linux; the remaining SOAP/IIS behavior is a documented Windows-specific capability boundary, not an unreported package fault. The pending Apple numeric-parser file remains untouched.

- #4749 under #3217 covers a common VFP expression composition used by VFPSource Builder: suppressed short-circuit parsing now consumes postfix members after array subscripts, and unparenthesized `NOT` applies after its comparison operand. Focused runtime-surface coverage passes; the packaged VFPSource Builder project builds with zero warnings and runs to `status: ok` and `debug.reason: completed` with 117 executed statements. This closes the former line-100 expression boundary, not complete Builder UI parity; the pending Apple numeric-parser change remains separate.

- #4748 under #3217 covers VFP procedure-state restoration: the `OFF` value returned by `SET("PROCEDURE")` is now accepted by direct and macro-expanded `SET PROCEDURE TO` and clears the active procedure list. The focused control-flow test and real VFPSource Wizard startup pass. Builder's later array-element/property boundary was cleared by #4749.

- #4747 under #3217 covers the VFP `PARAMETERS()` argument-count spelling used by VFPSource Builder and Wizard startup code. It now shares `PCOUNT()`'s active-frame count behavior, and the focused runtime-surface test plus real package builds pass the former arithmetic boundary. Wizard's later procedure-state boundary is covered by #4748; Builder's later function-argument/property boundary was cleared by #4749. This does not claim complete builder or wizard UI parity.

- #4746 under #3217 covers VFP preprocessor constants used in array dimensions. Identifiers inside identifier-led array subscripts now expand from included `#DEFINE` values, while standalone bracket string literals remain unchanged. The focused parser/array tests pass, and the real VFPSource `convert/convert.pjx` package now builds without warnings and completes its headless startup path. This does not claim complete Converter UI parity; hosted platform evidence remains separate.

- #4745 under #3217/#4691 covers a common VFPSource path idiom: no-argument `HOME()` now returns the configured directory with a platform-native trailing separator, allowing expressions such as `HOME()+"userlbls.dbf"` to resolve as intended. Dynamic `CREATE TABLE (expression) (fields)` is accepted alongside the `FREE` form. Focused runtime-surface and control-flow tests pass, and the packaged VFPSource `addlabel/addlabel.pjx` build/runtime reaches its normal `READ EVENTS` loop. This is an MVP compatibility slice, not a claim of complete `HOME()` overload or VFP runtime parity; the pending Apple numeric-parser change remains separate.

- Runtime parenthesized dynamic `DO` note: common VFP code uses `DO (cTarget)` and nested macro forms such as `DO (&cTargetHolder)`. Copperfin now evaluates these target expressions through the heap-backed iterative frame machine, including same-file and admitted project-local PRG dispatch with `WITH` arguments, under #3217/#4722. Static package dependency discovery remains literal-only, strict admission still fails closed for unadmitted files, and dynamic xAsset/control-flow forms remain separate.

- Runtime ReportListener initialization/configuration note: VFPSource UtilityReportListener calls `DODEFAULT()` and reads `HadError` during initialization, then invokes `GetConfigTable()` and `VerifyConfigTable()` for an existing `_ReportOutputConfig.dbf`. Copperfin now supplies the inherited initialization default, resolves the existing configuration file case-insensitively, validates the supported five-field configuration schema, and creates that schema on demand through `CreateConfigTable()` under #3217/#4717/#4718/#4719/#4739. The PRG parser also recognizes VFPSource's bare `NULL` sentinels under #3217/#4721, allowing the packaged ReportOutput sample to complete in normal and debugger-host modes. Missing, malformed, and unsupported tables return deterministic failure state; error-object parity and complete report configuration semantics remain separate.

- Runtime ReportListener configuration-table creation note: `CreateConfigTable()` is limited to ReportListener-derived objects and the portable five-field DBF schema. It creates missing tables, preserves existing tables unless the caller requests overwrite, and refuses writes in strict verified-byte sessions because a new destination is not an admitted immutable input. Index creation, generated sample records, and complete VFP report-configuration behavior remain separate under #3217/#4739.

- Runtime ReportOutput acceptance note: the real VFPSource `ReportOutput/reportoutput.PJX` builds with zero warnings and launches successfully in both normal and debug-host modes after the `CreateConfigTable()` slice. Normal execution reports `runtime.completed: true`; debug execution reaches completion with the generated event stream and exit 0. Exact-head Windows confirmation passed under closed issue #4739.

- Runtime strict ReportListener admission note: when verified-byte mode is enabled, `GetConfigTable()` resolves only admitted logical DBF bytes and `VerifyConfigTable()` parses an admitted temporary snapshot, including an admitted `.fpt` sidecar when present. A valid admitted table wins over tampered disk content, an admitted table can run with its physical files absent, and an unadmitted physical table is ignored under #3217/#4720. Ambiguous admission fails closed; non-strict lookup remains case-insensitive filesystem lookup.

- Runtime strict database admission note: `OPEN DATABASE` and local DBF reads now require exact normalized verified-byte override keys on POSIX under #3217/#4726, preventing a differently cased entry from being borrowed for a distinct case-sensitive path. Windows keeps case-insensitive verified matching; non-strict VFP path resolution remains case-insensitive.

- Runtime bare `NULL` note: VFPSource uses both `NULL` and `.NULL.` as null sentinels in assignments and `STORE` commands. Copperfin now maps the exact case-insensitive bare identifier `NULL` to the same null value as `.NULL.`, preserving `ISNULL()` and `VARTYPE() = 'X'` while leaving unknown identifiers uninitialized. Focused control-flow coverage and the real ReportOutput package validate the contract under #3217/#4721.

- Runtime literal `DO` dependency note: VFPSource projects may invoke a beside-project PRG that is not listed in the PJX, such as `DO wzastart` from `Wizards/wzapp/wzapp.PRG`. Copperfin now discovers and stages contained literal targets with VFP case-insensitive resolution under #110/#4714. The real `wzapp.PJX` package completes normal and debug Linux launches; dynamic DO expressions and xAsset forms remain separate.

- Runtime routine declaration note: VFP9 accepts `PROC name` as an abbreviation for `PROCEDURE name`. Copperfin now registers that form for same-file `DO` dispatch under #3217/#4715. The real VFPSource `ReportOutput/reportoutput.PJX` package reaches `PROC ReportOutputCleanup` in both normal and debug modes; the sample's caught OLE `Collection.Count` behavior remains a separate compatibility boundary.

- Runtime indirect STORE target note: VFPSource ReportOutput uses a preprocessor-defined target in `STORE ... TO ([OUTPUTAPP_REFVAR])`. Copperfin now expands only defined bracketed indirect STORE targets, preserving ordinary array targets under #3217/#4716. The real ReportOutput package reaches `Collection.Count` in normal and debug modes; the next caught boundary is the separate Utility/XML listener `GetConfigTable()` method path.

- Runtime control-flow terminator note: VFPSource uses whitespace-delimited trailing annotations after block terminators, including `ENDIF set('TALK') = 'ON'` and `ENDFOR nLoop = 1 TO 2`. Copperfin now recognizes these as terminators and does not execute the annotation suffix, preserving token-boundary behavior for lookalike identifiers under #3217/#4707. Linux and hosted Windows focused suites pass, and the real VFPSource `MemberDataEditor` package completes normally and in debug mode without a fault at `memberdataeditor.prg:38`; #4707 is closed.

- Runtime preprocessor whitespace note: VFP headers commonly separate `#define` names and values with tabs. Copperfin now treats all whitespace as a `#define` token separator, preserving lowercase directives and expanding tab-delimited constants inside class methods and TRY/CATCH error formatting. Hosted Windows seq384 confirms the real VFPSource ReportBuilder package stages the complete header chain and completes normal and debug launches under #4698; the issue is closed.

- Runtime typed-local object note: VFPSource `foxrefstart.prg` declares `oFoxRef AS FoxRef OF foxref.prg` and invokes it through `m.oFoxRef`. Copperfin now strips the declaration type suffix for local binding and resolves `m.name.Method()` against the local object under #3217/#4691. The local `foxref.PJX` package completes `SetProject()`, `SearchCount()`, and `ShowResults()` without a runtime fault. Full FoxRef project/editor integration and hosted UI behavior remain separate.

- Runtime `_SCREEN.MousePointer` note: VFPSource `foxrefstart.prg` reads and writes this application property during startup. Copperfin now exposes a shared headless `_SCREEN` / `_VFP` state contract with numeric `0` default, direct and `GETPEM()` / `SETPEM()` reflection, nonnegative integer normalization, and built-in protection under #3217/#4690. The local VFPSource `foxref.PJX` run advances through the property and typed-local object startup boundaries. OS cursor selection, rendering, hit testing, and hosted UI behavior remain separate.

- Runtime `SET RELATION`/`SET SKIP` note: the local relation path now supports multiple `expression INTO child` clauses, `ADDITIVE` composition, explicit parent targets with `IN`, bare `SET RELATION TO` clearing, refresh after successful parent `REPLACE`/`UPDATE` mutations, and VFP relation introspection through `RELATION()`, `TARGET()`, `SET("RELATION")`, and `SET("SKIP")` under #3217/#4687/#4688/#4741. Introspection preserves declaration order, supports work-area/alias lookup, emits a restorable relation clause, and remains isolated by data session. VFP9 one-to-many skip state remains data-session scoped: `SET SKIP TO` marks existing links, supports multiple child aliases, clears only skip behavior, and advances the parent when child-side `SKIP` leaves the current matching group under #3217/#4686. Focused relation and forward/reverse headless navigation tests pass. Persistent DBC relations, child-side mutation policy, DELETE/RECALL behavior, interactive `BROWSE` row repetition, and broader multi-level behavior remain separate.

- Strict `DO FORM` xAsset note: security-enabled form startup now reaches the verified SCX/SCT snapshot path when the logical physical files are absent, consuming admitted immutable bytes and preserving the logical `form.open` event; missing admission still fails closed. Non-strict and explicitly authorized debug-manifest behavior remains unchanged under #3866/#4682. Report/label entry-point presence gates remain separate.

- Strict external PRG command-loading note: security-enabled `DO` and `CALL` now honor non-empty admitted source overrides even when the external `.PRG` path is absent, while missing admission fails closed through the existing verified-source diagnostic. Non-strict and explicitly authorized debug-manifest launches remain pathname-based; command tokens, stack-frugal frame behavior, and machine-readable contracts are unchanged under #3866/#4681.

- Strict external native PRG loading note: when a security-enabled runtime session has admitted source bytes for an external `.PRG`, `CREATEOBJECT()` and `NEWOBJECT()` now use that immutable source even when the logical file is absent from disk; missing admission still fails closed through the existing verified-source diagnostic. Non-strict and explicitly authorized debug-manifest launches retain their existing pathname behavior. This protects the stack-frugal native class activation path without changing VFP command tokens or machine-readable contracts under #3866/#4680.

- Runtime Grid `View` note: the mounted VFP9 topic `html/42a511bd-c4c8-4d25-b5f1-3928c7dcf9d3.htm` documents writable numeric `Grid.View` state, using Browse/Change combinations for unsplit and split panes. Copperfin now exposes a deterministic Browse (`0`) default through direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` writes, reflection, derived initialization, built-in protection, and normalization to `0..1` for an unsplit Grid or `0..3` when a positive partition state is present under #3217/#4663. Split-pane layout, painting, navigation/editing behavior, and designer serialization remain separate; the focused native runtime-surface target passes locally.

- Runtime Column dynamic font-style note: the mounted VFP9 topic `html/847b1aa1-69ea-41a4-8b27-2639684e6d96.htm` documents writable raw logical expressions for `Column.DynamicFontItalic`, `Column.DynamicFontStrikeThru`, and `Column.DynamicFontUnderline`, with false defaults. Copperfin now exposes these native PRG properties through direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` writes, reflection, explicit and derived declarations, and the materialized `Grid.Column1` path under #3217/#4661. Focused Linux runtime-surface CTest and exact-head Windows validation passed in coordination seq164; artifacts are under `artifacts/windows-validation-9fa13d61/`. Expression evaluation, grid refresh, per-row style resolution, font lookup, layout, rendering, host UI integration, and designer serialization remain separate.

- Runtime Column `DynamicFontBold` note: the mounted VFP9 topic `html/847b1aa1-69ea-41a4-8b27-2639684e6d96.htm` documents a writable raw character expression for `Column.DynamicFontBold` and identifies it as the true-default exception in the dynamic font-style family. Copperfin now exposes the native PRG property with a raw `.T.` default through direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` writes, reflection, explicit and derived declarations, and the materialized `Grid.Column1` path under #3217/#4660. Expression evaluation, per-row bold resolution, font lookup, layout, rendering, host UI integration, and designer serialization remain separate; focused Linux runtime-surface CTest and exact-head Windows validation passed at `fc499174`, with corrected artifacts under `artifacts/windows-validation-fc499174/`.

- Runtime `Column.DynamicBackColor`/`DynamicForeColor` note: the mounted VFP9 topic at `html/5292275a-0311-412d-bf39-caa0e3476815.htm` documents both writable runtime properties for `Column` as raw character expressions. Copperfin now exposes native PRG `Column.DynamicBackColor` and `Column.DynamicForeColor` through direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` writes, reflection, explicit and derived declarations, and the materialized `Grid.Column1` path under #3217/#4659. Expression evaluation, grid refresh, per-row color resolution, rendering, and designer serialization remain separate; focused Linux runtime-surface CTest and exact-head Windows validation passed at `31c19fb7`, with artifacts under `artifacts/windows-validation-31c19fb7/`.

- Runtime `Column.Format` note: the mounted VFP9 `Format Property` topic at `html/e1c96289-3368-4546-84ce-8b1bd6163e43.htm` documents a writable runtime property for `Column` with a raw string contract and empty default. Copperfin now exposes native PRG `Column.Format` through direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` writes, reflection, explicit and derived declarations, and the materialized `Grid.Column1` path under #3217/#4658. Format-code evaluation, display conversion, editing behavior, rendering, and designer serialization remain separate; focused Linux runtime-surface CTest and exact-head Windows validation passed at `e6ede3db`, with artifacts under `artifacts/windows-validation-e6ede3db/`.

- Runtime `Column.InputMask` note: the mounted VFP9 `InputMask Property` topic at `html/1547a42a-e88f-4549-a82c-231a921ec689.htm` documents a writable runtime property for `Column` with a raw string contract and empty default. Copperfin now exposes native PRG `Column.InputMask` through direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` writes, reflection, explicit and derived declarations, and the materialized `Grid.Column1` path under #3217/#4657. Focused Linux runtime-surface CTest and exact-head Windows validation passed at `7783baef`, with artifacts under `artifacts/windows-validation-7783baef/`. Mask parsing, editing behavior, rendering, and designer serialization remain separate.

- Runtime `Column.Enabled` note: the mounted VFP9 `Enabled Property` topic at `html/9a192728-f031-4ce5-8df2-5deef9789892.htm` documents writable logical `Enabled` for `Column` with a `.T.` default. Copperfin now exposes deterministic native PRG `Column.Enabled` through direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` writes, reflection, explicit and derived declarations, and the materialized `Grid.Column1` path under #3217/#4656. Focused Linux runtime-surface CTest and exact-head Windows validation passed at `2ba69cdc`, with artifacts under `artifacts/windows-validation-2ba69cdc/`. Event suppression/routing, child propagation, hit testing, rendering, and designer serialization remain separate.

- Runtime `Header`/`Column` `MouseIcon` note: mounted VFP9 topics `html/3c14b80c-e72b-4553-915f-ff0703a9ccd1.htm`, `html/06f61f21-26e4-4f20-bc92-ab1afe4ad18c.htm`, and `html/3718abe1-8993-4f74-82be-a69e417fd16f.htm` document the writable property for Header and Column. Copperfin now exposes deterministic empty-string defaults, raw filename preservation through direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` writes, reflection, derived initialization, and built-in protection under #3217/#4655, including lazily materialized `Grid.Column.Header` objects. Focused Linux runtime-surface CTest and exact-head Windows validation passed at `41ac354b`, with artifacts under `artifacts/windows-validation-41ac354b/`. Cursor/icon loading, rendering, host UI integration, and designer serialization remain separate.

- Runtime `Header`/`Column` `StatusBarText` note: mounted VFP9 topics `html/3c14b80c-e72b-4553-915f-ff0703a9ccd1.htm`, `html/06f61f21-26e4-4f20-bc92-ab1afe4ad18c.htm`, and `html/b4095677-c42c-4670-8672-76cfe0401b32.htm` document the writable property for Header and Column. Copperfin now exposes deterministic empty-string defaults, direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` writes, reflection, derived initialization, and built-in protection under #3217/#4654, including lazily materialized `Grid.Column.Header` objects. Status-bar rendering, host UI integration, and designer serialization remain separate.

- Runtime `Header`/`Column` `ToolTipText` note: mounted VFP9 topics `html/3c14b80c-e72b-4553-915f-ff0703a9ccd1.htm`, `html/06f61f21-26e4-4f20-bc92-ab1afe4ad18c.htm`, and `html/9d437667-66ed-40ef-b324-eb5852ffb086.htm` document the writable property for Header and Column. Copperfin now exposes deterministic empty-string defaults, direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` writes, reflection, derived initialization, and built-in protection under #3217/#4653, including lazily materialized `Grid.Column.Header` objects. Tooltip rendering, host UI integration, and designer serialization remain separate.

- Runtime `Header`/`Column` `Tag` note: mounted VFP9 topics `html/3c14b80c-e72b-4553-915f-ff0703a9ccd1.htm` and `html/06f61f21-26e4-4f20-bc92-ab1afe4ad18c.htm` document the writable property for Header and Column. Copperfin now exposes deterministic empty-string defaults, direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` writes, reflection, derived initialization, and built-in protection under #3217/#4652, including lazily materialized `Grid.Column.Header` objects. Tooltip/status-bar behavior, UI rendering, and designer serialization remain separate.

- Runtime `Header`/`Column` `MousePointer` note: mounted VFP9 topics `html/3c14b80c-e72b-4553-915f-ff0703a9ccd1.htm` and `html/06f61f21-26e4-4f20-bc92-ab1afe4ad18c.htm` document the writable property for Header and Column. Copperfin now exposes deterministic numeric `0` defaults, direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` writes, nonnegative integer normalization, reflection, derived initialization, and built-in protection under #3217/#4651, including lazily materialized `Grid.Column.Header` objects. OS cursor selection, MouseIcon assets, hit testing, rendering, and designer serialization remain separate.

- Runtime `Header`/`Column` font-style note: mounted VFP9 topics `html/3c14b80c-e72b-4553-915f-ff0703a9ccd1.htm` and `html/06f61f21-26e4-4f20-bc92-ab1afe4ad18c.htm` document `FontBold`, `FontItalic`, `FontUnderline`, `FontStrikeThru`, `FontOutline`, and `FontShadow` for Header and Column. Copperfin now exposes deterministic logical `.F.` defaults, direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` writes, reflection, derived initialization, and built-in protection under #3217/#4650, including lazily materialized `Grid.Column.Header` objects. Platform font lookup, glyph rendering, layout, `FontCondense`/`FontExtend`, and designer serialization remain separate.

- Runtime `Header`/`Column` base-font note: mounted VFP9 topics `html/3c14b80c-e72b-4553-915f-ff0703a9ccd1.htm` and `html/06f61f21-26e4-4f20-bc92-ab1afe4ad18c.htm` document `FontName`, `FontCharSet`, and `FontSize` for Header and Column. Copperfin now exposes deterministic headless `Arial`/`1`/`10` defaults, direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` writes, existing font-size/charset normalization, reflection, derived initialization, and built-in protection under #3217/#4649, including lazily materialized `Grid.Column.Header` objects. Platform font lookup, glyph rendering, layout, font styles, `FontCondense`/`FontExtend`, and designer serialization remain separate.

- Runtime `CommandButton` picture-layout note: the extracted VFP9 topics `html/bca6735a-4f1d-4621-a988-9f058f589e24.htm`, `html/04869a3c-dbab-46f3-983f-d4576348731c.htm`, and `html/a374a3ff-5ea9-4c0c-9547-2038dfbb2c47.htm` document read/write `PictureMargin` and `PictureSpacing` values from `0..65535` with `0` defaults, plus `PicturePosition` values from `0..14` with `13` as the default. Copperfin now exposes the native PRG CommandButton contracts under #3217/#4612 through direct access, `GETPEM()` / `SETPEM()` / `PUTPEM()`, `PEMSTATUS()` / `AMEMBERS()`, deterministic integer normalization, derived-class initialization, and built-in reflection protection. Image loading, picture/caption placement, sizing, alignment, Style interaction, keyboard behavior, and rendering remain separate host/UI work.

- Runtime Column `DynamicFontOutline` note: the generated VFP9 help manifest includes the documented `DynamicFontOutline Property` topic at `html/d83ead15-fc16-47cf-a15a-f6e12af76d87.htm`, and VFP9 applies it to `Column`. Copperfin exposes native PRG `Column.DynamicFontOutline` as a protected raw string with an empty default through direct access, `GETPEM()` / `SETPEM()` / `PUTPEM()`, `PEMSTATUS()` / `AMEMBERS()`, and derived `Init` under #3217/#4586. The runtime preserves expression text without evaluating it, resolving outline state, or claiming font layout/rendering; ordinary visual controls, nonvisual objects, and OLE hosts remain separate.
- Runtime Column `DynamicFontShadow` note: the generated VFP9 help manifest includes the documented `DynamicFontShadow Property` topic at `html/6fd4815f-4b1d-4586-b1ba-25c8d3ca591e.htm`, and VFP9 applies it to `Column`. Copperfin exposes native PRG `Column.DynamicFontShadow` as a protected raw string with an empty default through direct access, `GETPEM()` / `SETPEM()` / `PUTPEM()`, `PEMSTATUS()` / `AMEMBERS()`, and derived `Init` under #3217/#4585. The runtime preserves expression text without evaluating it, resolving shadow state, or claiming font layout/rendering; ordinary visual controls, nonvisual objects, and OLE hosts remain separate.
- Runtime Column `DynamicFontSize` note: the generated VFP9 help manifest includes the documented `DynamicFontSize Property` topic at `html/a90c3969-b7f4-4567-ab2a-8b534a8d4996.htm`, and VFP9 applies it to `Column`. Copperfin exposes native PRG `Column.DynamicFontSize` as a protected raw string with an empty default through direct access, `GETPEM()` / `SETPEM()` / `PUTPEM()`, `PEMSTATUS()` / `AMEMBERS()`, and derived `Init` under #3217/#4584. The runtime preserves expression text without evaluating it, resolving point sizes, or claiming font layout/rendering; ordinary visual controls, nonvisual objects, and OLE hosts remain separate.
- Runtime Column `DynamicFontName` note: the generated VFP9 help manifest includes the documented `DynamicFontName Property` topic alongside `FontName`, and VFP9 applies it to `Column`. Copperfin exposes native PRG `Column.DynamicFontName` as a protected raw string with an empty default through direct access, `GETPEM()` / `SETPEM()` / `PUTPEM()`, `PEMSTATUS()` / `AMEMBERS()`, and derived `Init` under #3217/#4583. The runtime preserves expression text without evaluating it, resolving fonts, or claiming rendering; ordinary visual controls, nonvisual objects, and OLE hosts remain separate.
- Runtime Column `DynamicInputMask` note: the generated VFP9 help manifest includes the documented `DynamicInputMask Property` topic alongside `InputMask`, and VFP9 applies it to `Column`. Copperfin exposes native PRG `Column.DynamicInputMask` as a protected raw string through direct access, `GETPEM()` / `SETPEM()` / `PUTPEM()`, `PEMSTATUS()` / `AMEMBERS()`, and derived `Init` under #3217/#4582. The runtime preserves expression text without evaluating it or claiming UI mask application; editor/host serialization and platform UI behavior remain separate.
- Runtime list-control `ColumnWidths` note: the extracted VFP9 `ColumnWidths Property` topic defines a string of comma-separated column widths for ComboBox/ListBox controls, interpreted in the form's `ScaleMode` units. Copperfin now preserves that built-in string contract across direct/PEM writes and derived-class initialization under #3217/#4579; width parsing, multi-column layout, scale conversion, and rendering remain separate work.

- Runtime visual `BorderStyle` note: the extracted VFP9 `BorderStyle Property` topic documents runtime control/family ranges for ComboBox, CommandGroup, EditBox, Image, Label, Line, OptionGroup, Shape, Spinner, and TextBox. Copperfin now exposes native PRG coverage for the non-Form/non-TextBox classes with evidence-backed defaults (Image/Label `0`; other covered classes `1`), family-specific normalization (`0..1` or `0..6`), direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` access, derived-class preservation, and built-in reflection protection under #3217/#4578. Border drawing, line-pattern rasterization, theme behavior, layout effects, and designer serialization remain separate work.

- Runtime visual `SpecialEffect` note: the extracted VFP9 `SpecialEffect Property` topic documents runtime values `0..2` and applies them to CheckBox, ComboBox, CommandButton, CommandGroup, Container, EditBox, ListBox, OptionButton, OptionGroup, PageFrame, Shape, and TextBox. Copperfin now exposes native PRG coverage for the non-TextBox classes with documented defaults (`Container = 1`, others `0`), direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` access, `0..2` normalization, derived-class preservation, and built-in reflection protection under #3217/#4577. Three-dimensional rendering, flat/hover tracking, platform theme behavior, and pointer/event semantics remain separate work.

- Runtime `CommandButton` `Default`/`Cancel` note: the extracted VFP9 topics `html/832cc48f-03fd-457f-bd9d-bbbe4fd3e581.htm` and `html/c13ed199-94ba-4bf5-b33b-ef073fd6820a.htm` document both properties as read/write logical values with `.F.` defaults. Copperfin exposes their native PRG property contracts under #3217/#4610 through direct access, `GETPEM()` / `SETPEM()` / `PUTPEM()`, `PEMSTATUS()` / `AMEMBERS()`, logical normalization, derived-class initialization, and built-in reflection protection. The modeled ENTER/ESC default-action boundary is implemented under #4771; focus traversal, toolbar restrictions, pixel UI, and hosted Windows validation remain separate.

- Runtime `CommandButton.Style` note: the extracted VFP9 `Style Property` topic `html/21a57d42-ae88-432c-8240-72f185a5d56c.htm` documents `0` (Standard) and `1` (Invisible) as read/write values with `0` as the default. Copperfin now exposes the native PRG property contract under #3217/#4611 through direct access, `GETPEM()` / `SETPEM()` / `PUTPEM()`, `PEMSTATUS()` / `AMEMBERS()`, `0..1` normalization, derived-class initialization, and built-in reflection protection. Actual visibility, rendering, layout, focus, and designer serialization remain separate host/UI work.

- Runtime visual `FillColor` note: the extracted VFP9 `FillColor Property` topic documents runtime color state for Form, `_SCREEN`, and Shape, with default `0` (Black), and notes that Shape uses `BackColor` for object fill. Copperfin now exposes native PRG Form/Shape `FillColor` with default `0`, direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` access, finite-value integer color normalization, derived-class preservation, and built-in reflection protection under #3217/#4576. `_SCREEN` host state, graphics methods, rasterization, actual fill behavior, and Shape `BackColor` interaction remain separate work.

- Runtime visual `BorderColor` note: the extracted VFP9 `BorderColor Property` topic documents runtime read/write color state for ComboBox, CommandGroup, Container, Control, EditBox, Image, Line, ListBox, OptionGroup, PageFrame, Shape, and TextBox objects. Supplied `FFC-master.zip` sources use `BorderColor` on real controls and shapes. Copperfin now exposes native PRG non-Form, non-OLE visual `BorderColor` state with deterministic default `0`, direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` access, integer color normalization, derived-class preservation, and built-in reflection protection under #3217/#4575. Form and `_SCREEN` state, system-color translation, border rendering, and `BorderStyle` interaction remain separate work.

- Runtime Form `DrawWidth` note: the extracted VFP9 `DrawWidth Property` topic documents runtime read/write line width for Form and `_SCREEN`, with default `1` pixel and values `1..32767`. Copperfin now exposes native PRG Form `DrawWidth` with default `1`, direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` access, `1..32767` normalization, derived-class preservation, and built-in reflection protection under #3217/#4574. Graphics methods, rasterization, `_SCREEN` host state, and platform rendering remain separate work.

- Runtime visual `BorderWidth` note: the extracted VFP9 `BorderWidth Property` topic documents runtime read/write values from `0..8192` for Container, Control, Line, PageFrame, and Shape objects, with `0` meaning no visible border. Supplied `FFC-master.zip` sources use `BorderWidth` on Container, PageFrame, Line, and other control-family objects. Copperfin now exposes native PRG non-Form visual `BorderWidth` state with deterministic default `1`, direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` access, `0..8192` normalization, derived-class preservation, and built-in reflection protection under #3217/#4573. Border rendering, layout, `_SCREEN`, Form applicability, and `BorderStyle` interaction remain separate work.

- Runtime visual `FillStyle` note: the extracted VFP9 `FillStyle Property` topic applies the read/write numeric property to Form, Shape, and `_SCREEN`, documents values `0..7`, and defines `1` (Transparent) as the default. Supplied `FFC-master.zip` `_reportlistener.vc2` uses it on Shape report/control visuals. Copperfin now exposes native PRG Form/Shape `FillStyle` with default `1`, direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` access, `0..7` normalization, derived-class preservation, and built-in reflection protection under #3217/#4572. Graphics methods, fill-pattern rasterization, `_SCREEN` host state, and platform rendering remain separate work.

- Runtime Form `DrawStyle` note: the extracted VFP9 `DrawStyle Property` topic applies the read/write numeric property to Form and `_SCREEN`, documents values `0..6`, and defines `0` (Solid) as the default. Supplied `FFC-master.zip` `_ui.vc2` saves/restores the host property and sets it to `0` while drawing control highlights. Copperfin now exposes native PRG Form `DrawStyle` with default `0`, direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` access, `0..6` normalization, derived-class preservation, and built-in reflection protection under #3217/#4571. Graphics methods, line-pattern rasterization, `_SCREEN` host state, and platform rendering remain separate work.

- Runtime visual `BackStyle` note: the extracted VFP9 `BackStyle Property` topic documents the read/write numeric property for CheckBox, CommandGroup, Container, EditBox, Image, Label, OptionButton, OptionGroup, Page, Shape, and TextBox, with `0` (Transparent), `1` (Opaque), and default `1`. Supplied `FFC-master.zip` sources use it extensively for transparent labels, shapes, and controls. Copperfin now exposes native PRG BackStyle state for those classes with direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` access, binary normalization, derived-class preservation, and built-in reflection protection under #3217/#4570. Transparency compositing, theme interaction, painting, and designer serialization remain separate work.

- Runtime visual `DrawMode` note: the extracted VFP9 `DrawMode Property` topic applies the read/write numeric property to Form, Line, and Shape, documents modes `1..16`, and defines mode `13` (Copy Pen) as the default. FFC `_ui.vc2` and `_reportlistener.vc2` use it while drawing control highlights and report visuals. Copperfin now exposes native PRG Form/Line/Shape `DrawMode` with default `13`, direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` access, `1..16` normalization, derived-class preservation, and built-in reflection protection under #3217/#4569. Bitwise compositing, graphics methods, and platform rendering remain separate work.

- Runtime/Form `ScaleMode` note: FFC `_ui.vc2`, `_movers.vc2`, `_html.vc2`, `_dialogs.vc2`, and `_therm.vc2`, plus VFPSource `Wizards/wzform/wizform.prg`, read or set `Form.ScaleMode` and commonly force mode `3` while performing pixel-coordinate layout before restoring the prior value. Copperfin now exposes native PRG Form `ScaleMode` with default `0`, direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` access, `0..3` normalization, derived-class preservation, and built-in reflection protection under #3217/#4568. Coordinate conversion, geometry recomputation, drawing, and platform rendering remain separate work.

- Report-header binary-protection note: the VFP9 FRX/LBX schema defines header-only `ORDER` as a memo containing 32 binary protection flags. Copperfin now preserves the exact memo bytes and exposes them as a stable uppercase `hex:` value with field/memo provenance through the shared report/label model under #24/#4543; edits decode only that contract, raw bytes bypass text code-page conversion, and clear/undo preserve byte identity. Flag interpretation, report-builder behavior, rendering, and hosted Windows VFP9 validation remain separate. Reference: [VFP9 FRX/LBX schema](https://files.engineering.com/files/a54184ab-b7c8-4641-bfd9-c653a16588c7/90frx.pdf).
- Report-header uniqueness note: the VFP9 FRX/LBX schema defines header-only `UNIQUE` as the marker for a temporary or wizard-generated report. Copperfin now preserves the logical value and field/memo provenance and exposes a localized editable setting through the shared report/label model under #24/#4542. Report-generation/wizard behavior, rendering, hosted Windows VFP9 validation, and binary `ORDER` protection-flags interpretation remain separate. Reference: [VFP9 FRX/LBX schema](https://files.engineering.com/files/a54184ab-b7c8-4641-bfd9-c653a16588c7/90frx.pdf).
- Report-header position-state note: the VFP9 FRX/LBX schema uses header-only `CURPOS` for the saved Report Designer “Show Position” state; non-header records reserve it for Report Builder/runtime selection state. Copperfin now preserves the header value and field/memo provenance and exposes a localized editable setting through the shared report/label model under #24/#4541. Non-header builder/runtime semantics, cursor overlays, rendering, and hosted Windows VFP9 validation remain separate. Reference: [VFP9 FRX/LBX schema](https://files.engineering.com/files/a54184ab-b7c8-4641-bfd9-c653a16588c7/90frx.pdf).
- Report-header alias-option note: the VFP9 FRX/LBX schema defines header-only `ADDALIAS` as the logical setting for adding field aliases. Copperfin now preserves its invariant value and field/memo provenance and exposes it as a localized editable setting through the shared report/label model under #24/#4540; Expression Builder alias behavior, `PLAIN`, `ORDER`, `CURPOS`, rendering, printer behavior, and hosted Windows VFP9 validation remain separate. Reference: [VFP9 FRX/LBX schema](https://files.engineering.com/files/a54184ab-b7c8-4641-bfd9-c653a16588c7/90frx.pdf).
- Report-header printer-override note: the VFP9 FRX/LBX schema uses header `PICTURE` name/value pairs as printer overrides that take precedence over duplicate `EXPR` settings. Copperfin now preserves the effective pairs with source field/memo/line provenance and routes edits and clears to the selected backing memo under #24/#4539; object/image/expression `PICTURE` meanings and printer execution remain separate. Reference: [VFP9 FRX/LBX schema](https://files.engineering.com/files/a54184ab-b7c8-4641-bfd9-c653a16588c7/90frx.pdf).
- Report-header ruler-line note: the VFP9 FRX/LBX schema defines header-only `RULERLINES` for showing ruler lines. Copperfin now preserves the numeric value and field/memo provenance and exposes it as a localized editable setting through the shared report/label model under #24/#4538; expression-object `RULERLINES` remains the separate string-trimming field. Ruler-line rendering and measurement behavior remain separate work. Reference: [VFP9 FRX/LBX schema](https://files.engineering.com/files/a54184ab-b7c8-4641-bfd9-c653a16588c7/90frx.pdf).
- Report-header view-settings note: the VFP9 FRX/LBX schema defines header-only `GRID` as the snap-to-grid flag and `RULER` as the ruler measurement-unit value. Copperfin now preserves these existing fields through the shared report/label settings model with invariant host settings, source-field provenance, localized editable property-grid fields, and generic edit/clear/reopen transport under #24/#4537. Grid/ruler rendering, snapping, measurement conversion, layout recalculation, printer behavior, and hosted Windows VFP9 validation remain separate work. Reference: [VFP9 FRX/LBX schema](https://files.engineering.com/files/a54184ab-b7c8-4641-bfd9-c653a16588c7/90frx.pdf).
- Report/label font-charset note: the VFP9 FRX/LBX schema defines `DOUBLE` as the explicit font-charset flag for picture, header, text/label, and expression records, and `RESOID` as the charset value for header, text/label, and expression records when applicable. Copperfin now preserves these existing fields through the shared report/label model with invariant host highlights, field/memo provenance, localized editable property-grid fields, and generic round-trip updates under #24/#4536. Font lookup, charset interpretation, glyph fallback, rendering, font-resource records, and hosted Windows VFP9 validation remain separate work. Reference: [VFP9 FRX/LBX schema](https://files.engineering.com/files/a54184ab-b7c8-4641-bfd9-c653a16588c7/90frx.pdf).
- Report line/shape styling note: the VFP9 FRX/LBX schema defines `PENSIZE` and `PENPAT` for Line and Shape objects (`OBJTYPE` 6 and 7), and `FILLPAT` for Shape objects (`OBJTYPE` 7). Copperfin now preserves live/deleted values and source field/memo provenance and exposes localized editable numeric styling fields through the shared report/label model under #24/#4535; rendering, enum validation, painting, print behavior, and hosted Windows VFP9 validation remain separate work. Reference: [VFP9 FRX/LBX schema](https://files.engineering.com/files/a54184ab-b7c8-4641-bfd9-c653a16588c7/90frx.pdf).
- Report-control color-channel note: the VFP9 FRX/LBX schema stores foreground RGB channels in `PENRED`, `PENGREEN`, and `PENBLUE` for text/label and expression objects, and expression background RGB channels in `FILLRED`, `FILLGREEN`, and `FILLBLUE`. Copperfin now preserves live/deleted channel values and source field/memo provenance and exposes localized editable numeric channels through the shared report/label model under #24/#4534; color interpretation, picker UX, rendering, dynamic color expressions, and hosted Windows VFP9 validation remain separate work. Reference: [VFP9 FRX/LBX schema](https://files.engineering.com/files/a54184ab-b7c8-4641-bfd9-c653a16588c7/90frx.pdf).
- Report/label band-event note: the VFP9 FRX/LBX schema defines memo-backed `TAG` as a band On Entry run expression and `TAG2` as a band On Exit run expression. Copperfin now preserves live/deleted section values and source field/memo provenance and exposes localized editable band event expressions through the shared report/label model under #24/#4533; control-object `TAG2` tooltip storage, event execution/compilation, and hosted Windows VFP9 validation remain separate work. Reference: [VFP9 FRX/LBX schema](https://files.engineering.com/files/a54184ab-b7c8-4641-bfd9-c653a16588c7/90frx.pdf).
- Report/label optional-band note: the VFP9 FRX/LBX schema defines `EJECTBEFOR` and `EJECTAFTER` for Title/Summary optional-band page-header/page-footer choices, and `PLAIN` for constant band height. Copperfin now preserves live/deleted section values and source field/memo provenance and exposes localized editable optional-band flags through the shared report/label model under #24/#4532; optional-band execution, page emission, constant-height layout, and hosted Windows VFP9 validation remain separate work. Reference: [VFP9 FRX/LBX schema](https://files.engineering.com/files/a54184ab-b7c8-4641-bfd9-c653a16588c7/90frx.pdf).
- Report/label section-pagination note: the VFP9 FRX/LBX schema defines `PAGEBREAK`, `COLBREAK`, and `RESETPAGE` as logical band fields for starting on a new page, starting on a new column, and resetting page numbering. Copperfin now preserves live/deleted section values and source field/memo provenance and exposes localized editable pagination flags through the shared report/label model under #24/#4531; pagination execution, page/column break rendering, and hosted Windows VFP9 validation remain separate work. Reference: [VFP9 FRX/LBX schema](https://files.engineering.com/files/a54184ab-b7c8-4641-bfd9-c653a16588c7/90frx.pdf).
- Report-control `TAG2` note: the VFP9 FRX/LBX schema reserves memo-backed `TAG2` for tooltip text on text, line, shape, expression, picture, and group records (`OBJTYPE` 5, 6, 7, 8, 10, and 17). Copperfin now preserves live/deleted values and field/memo provenance and exposes localized editable `ToolTip Text` through the shared report/label model under #24/#4530; variable records remain excluded, while tooltip rendering and report runtime behavior remain separate work. Reference: [VFP9 FRX/LBX schema](https://files.engineering.com/files/a54184ab-b7c8-4641-bfd9-c653a16588c7/90frx.pdf).
- Report image `OFFSET` note: the VFP9 FRX/LBX schema uses `OFFSET` on picture/bound records (`OBJTYPE=17`) to select the image source: `0` filename from `PICTURE`, `1` General field from `NAME`, and `2` expression from `NAME`. Copperfin now preserves live/deleted raw values and source field/memo provenance and exposes localized editable `Image Source Mode` through the shared report/label model under #24/#4529; path resolution, General-field loading, expression evaluation, image loading/rendering, and hosted Windows validation remain separate work. Reference: [VFP9 FRX/LBX schema](https://files.engineering.com/files/a54184ab-b7c8-4641-bfd9-c653a16588c7/90frx.pdf).
- Report image `GENERAL` note: the VFP9 FRX/LBX schema uses `GENERAL` on picture/bound records (`OBJTYPE=17`) for `0` clip, `1` scale while retaining shape, and `2` scale and fill frame. Copperfin now preserves live/deleted raw values and source field/memo provenance and exposes localized editable `Image Scale Mode` through the shared report/label model under #24/#4528; image loading/scaling/rendering and path resolution remain separate work. Reference: [VFP9 FRX/LBX schema](https://files.engineering.com/files/a54184ab-b7c8-4641-bfd9-c653a16588c7/90frx.pdf).
- Report/label `SPACING` note: the VFP9 FRX/LBX schema uses `SPACING` on text/label objects (`OBJTYPE=5`) for `0` single, `1` 1.5, and `2` double line spacing; expression records (`OBJTYPE=8`) store zero. Copperfin now preserves live/deleted label values and source field/memo provenance and exposes localized editable `Line Spacing` through the shared report/label model under #24/#4527; expression records remain excluded and text measurement, line layout, and rendering remain separate work. Reference: [VFP9 FRX/LBX schema](https://files.engineering.com/files/a54184ab-b7c8-4641-bfd9-c653a16588c7/90frx.pdf).
- Report-expression `RESETTOTAL` note: the VFP9 FRX/LBX schema uses `RESETTOTAL` on calculated fields for reset timing: `1` end of report/innermost group, `2` end of page, `3` end of column, group values `6+`, and VFP9 detail-band values `80+`. Copperfin now preserves live/deleted raw values and source field/memo provenance and exposes localized editable `Reset Total` through the shared report/label model under #24/#4526; reset execution, aggregation, pagination, and rendering remain separate work. Reference: [VFP9 FRX/LBX schema](https://files.engineering.com/files/a54184ab-b7c8-4641-bfd9-c653a16588c7/90frx.pdf).
- Report-expression `TOTALTYPE` note: the VFP9 FRX/LBX schema defines calculated field/report-expression totals as `0` none, `1` count, `2` sum, `3` average, `4` lowest, `5` highest, `6` standard deviation, and `7` standard variance. Copperfin now preserves live/deleted raw values and source field/memo provenance and exposes localized editable `Calculation Type` through the shared report/label model under #24/#4525; `RESETTOTAL`, aggregation execution, pagination, and rendering remain separate work. Reference: [VFP9 FRX/LBX schema](https://files.engineering.com/files/a54184ab-b7c8-4641-bfd9-c653a16588c7/90frx.pdf).
- Report-expression `FILLCHAR` note: the VFP9 FRX/LBX schema reserves `FILLCHAR` on `OBJTYPE=8` fields for the expression data type (`N` numeric, `C` character, or `D` date). Copperfin now preserves live/deleted values and source field/memo provenance and exposes localized editable `Expression Data Type` through the shared report/label model under #24/#4524; blank values remain blank, while expression evaluation, formatting, and rendering remain separate work. Reference: [VFP9 FRX/LBX schema](https://files.engineering.com/files/a54184ab-b7c8-4641-bfd9-c653a16588c7/90frx.pdf).
- Report-expression `OFFSET` note: the VFP9 FRX/LBX schema uses `OFFSET` on `OBJTYPE=8` expressions for justification: `0` left, `1` right, and `2` center. The same field has separate shape-curvature and image-source meanings for other object types. Copperfin now preserves the invariant report-expression value and source field/memo provenance and exposes localized editable `Expression Alignment` in the shared report/label model under #24/#4523; native alignment rendering and text measurement remain separate work. Reference: [VFP9 FRX/LBX schema](https://files.engineering.com/files/a54184ab-b7c8-4641-bfd9-c653a16588c7/90frx.pdf).
- Report-expression `RULERLINES` note: the VFP9 FRX/LBX schema reserves `RULERLINES` on `OBJTYPE=8` report expressions for string trimming. `0` or blank uses the default ellipsis-word behavior, `1` selects character trimming, `2` word trimming, `3` ellipsis-character, `4` ellipsis-word, and `5` ellipsis-path for filenames. Copperfin now preserves the invariant value and source field/memo provenance and exposes localized editable `String Trimming` in the shared report/label model under #24/#4522; native text measurement, trimming, and rendering remain separate work. Reference: [VFP9 FRX/LBX schema](https://files.engineering.com/files/a54184ab-b7c8-4641-bfd9-c653a16588c7/90frx.pdf).
- Report/label image `PICTURE` note: the VFP9 FRX/LBX schema uses `PICTURE` on image objects (`OBJTYPE=17`) for a relative picture filename. Copperfin now preserves and exposes that invariant source value through the shared report/label model with field/memo provenance under #24/#4521, while keeping report-expression formatting, label alignment, and header-printer meanings separate. Path resolution, temporary-file handling, image loading/rendering/scaling, and hosted Windows VFP9 validation remain separate work. Reference: [VFP9 FRX/LBX schema](https://files.engineering.com/files/a54184ab-b7c8-4641-bfd9-c653a16588c7/90frx.pdf).
- Report/label `PICTURE` note: the VFP9 FRX/LBX schema uses `PICTURE` for report-expression (`OBJTYPE=8`) format/input-mask data and for label (`OBJTYPE=5`) alignment, with separate image and header-printer meanings. Copperfin now preserves and exposes the report-expression value through the shared designer model under #24/#4520, including invariant field/memo provenance; formatting evaluation, image rendering, and printer behavior remain separate work. Reference: [VFP9 FRX/LBX schema](https://files.engineering.com/files/a54184ab-b7c8-4641-bfd9-c653a16588c7/90frx.pdf).
- Report/label `MODE` note: the VFP9 FRX/LBX schema defines object `MODE` as a numeric field combining opaque/transparent back-style values with left-to-right, right-to-left, or contextual direction flags. Copperfin now exposes the raw field as localized editable `Back Style / Direction Mode` and preserves native value/field provenance under #24/#4519; rendering, RTL layout, back-style painting, interpretation, and hosted Windows VFP9 validation remain separate work. Reference: [VFP9 FRX/LBX schema](https://files.engineering.com/files/a54184ab-b7c8-4641-bfd9-c653a16588c7/90frx.pdf).
- Report/label `FONTSTYLE` note: the VFP9 FRX/LBX schema defines `FONTSTYLE` as a numeric bitmask whose documented style values may be combined. Copperfin now preserves this object field in native report-layout highlights with invariant value and source-field provenance under #24/#4518, while the existing shared editable property remains unchanged. Font rendering, bit interpretation, fallback, and hosted Windows VFP9 validation remain separate work. Reference: [VFP9 FRX/LBX schema](https://files.engineering.com/files/a54184ab-b7c8-4641-bfd9-c653a16588c7/90frx.pdf).
- Report/label `TOP` note: the VFP9 FRX/LBX schema defines object `TOP` as the logical band-relative positioning flag used with `BOTTOM` and `FLOAT`; true fixes the object relative to the top of its band. The report header reuses the storage column for print area, so Copperfin exposes this field only on object selections in the shared report/label property grid under #24/#4517. Native highlights preserve value and field provenance; layout recalculation, floating behavior, rendering, and band geometry remain separate work. Reference: [VFP9 FRX/LBX schema](https://files.engineering.com/files/a54184ab-b7c8-4641-bfd9-c653a16588c7/90frx.pdf).
- Report/label `BOTTOM` note: the VFP9 FRX/LBX schema defines `BOTTOM` as the logical object-position flag used with `FLOAT` and `TOP`; true fixes the object relative to the bottom of its band. Copperfin now exposes this existing field in the shared report/label property grid with localized display text, invariant `BOTTOM` updates, and preserved field provenance under #24/#4516. Native layout recalculation, floating behavior, rendering, and band geometry changes remain separate work. Reference: https://files.engineering.com/files/a54184ab-b7c8-4641-bfd9-c653a16588c7/90frx.pdf.
- Report/label `SUPOVFLOW` note: the VFP9 FRX/LBX schema defines `SUPOVFLOW` as the logical Print When setting for detail overflow to a new page/column. Copperfin now exposes this existing field in the shared report/label property grid with localized display text, invariant `SUPOVFLOW` updates, and preserved field provenance under #24/#4515. Overflow evaluation, pagination, rendering, page/column breaks, and runtime report events remain separate work. Reference: https://files.engineering.com/files/a54184ab-b7c8-4641-bfd9-c653a16588c7/90frx.pdf.
- Report/label `SUPRPCOL` note: the VFP9 FRX/LBX schema defines `SUPRPCOL` as the numeric Print When setting for the first whole band of a new page/column, with `3` enabled and `0` disabled. Copperfin now exposes this existing field in the shared report/label property grid with localized display text, invariant `SUPRPCOL` updates, and preserved field provenance under #24/#4514. Print When evaluation, page/column breaks, pagination, rendering, and runtime report events remain separate work. Reference: https://files.engineering.com/files/a54184ab-b7c8-4641-bfd9-c653a16588c7/90frx.pdf.
- Report/label `SUPVALCHNG` note: the VFP9 FRX/LBX schema defines `SUPVALCHNG` as the logical Print When flag for printing an object only when its value changes, used with `SUPALWAYS`. Copperfin now exposes this existing field in the shared report/label property grid with localized display text, invariant `SUPVALCHNG` updates, and preserved field provenance under #24/#4513. Suppression evaluation, rendering, pagination, and runtime report events remain separate work. Reference: https://files.engineering.com/files/a54184ab-b7c8-4641-bfd9-c653a16588c7/90frx.pdf.
- Report/label `SUPALWAYS` note: the VFP9 FRX/LBX schema defines `SUPALWAYS` as the logical Print When repeated-values setting. Copperfin now exposes this existing field in the shared report/label property grid with localized display text, invariant `SUPALWAYS` updates, and preserved field provenance under #24/#4512. Repeat-value suppression evaluation, `SUPVALCHNG`, pagination, rendering, and runtime report events remain separate work. Reference: https://files.engineering.com/files/a54184ab-b7c8-4641-bfd9-c653a16588c7/90frx.pdf.
- Report/label `SUPGROUP` note: the VFP9 FRX/LBX schema defines `SUPGROUP` as the numeric group index used by the Print When “When this group changes” setting. Copperfin now exposes this existing field in the shared report/label property grid with localized display text, invariant `SUPGROUP` updates, and preserved field provenance under #24/#4511. Suppression evaluation, pagination, rendering, and runtime report events remain separate work. Reference: https://files.engineering.com/files/a54184ab-b7c8-4641-bfd9-c653a16588c7/90frx.pdf.
- Report/label `SUPEXPR` note: the VFP9 FRX/LBX schema defines `SUPEXPR` as the memo-backed object-level Print When expression. Copperfin now exposes this existing field in the shared report/label property grid with localized display text, invariant `SUPEXPR` updates, and preserved field/memo provenance under #24/#4510. Evaluation, rendering, suppression, pagination, and runtime report events remain separate work. Reference: https://files.engineering.com/files/47fff201-ac82-4da0-9340-ce0517ea76fa/90frx.pdf.
- Runtime/Column `Resizable` note: VFP9 documents a read/write logical `Column.Resizable` property with default `.F.`. Copperfin now exposes the built-in property for native PRG Column objects, including direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` writes, coherent reflection, declarative and derived `Init` support, logical normalization, and built-in property protection under #3217/#4509. Native column hit testing, dragging, painting, layout recalculation, and Resize event dispatch remain separate work. Reference: https://www.yaldex.com/fox_pro_tutorial/html/e1c98cb2-056b-4299-970a-9b88cb6d15a4.htm.
- Report/label stretching note: VFP9 report controls define `Stretch with overflow` and `Stretch relative to top` options. Copperfin now exposes these existing FRX/LBX logical values in the shared report/label property grid with localized display labels and invariant `STRETCH`/`STRETCHTOP` update targets; native stretching, band layout, pagination, and print semantics remain separate implementation work. Reference: https://www.vfphelp.com/help/_5wn12p5a4.htm.
- Report/label control option note: VFP9 report controls define `Float` and `NoRepeat` behavior fields. Copperfin now exposes these existing FRX/LBX logical values in the shared report/label property grid with localized display labels and invariant `FLOAT`/`NOREPEAT` update targets; rendering, layout, pagination, and repetition semantics remain separate implementation work.

This document anchors Copperfin's command/runtime backlog to the official Visual FoxPro reference instead of memory.

This is a reference-coverage document, not the active slice-selection authority. Choose active work from live GitHub issue state, `agents.md`, `agent-handoff.md`, and `docs/23-phase-a-dependency-breakdown.md`; use this file when the chosen slice touches VFP/runtime language coverage.

- Runtime reflection note: documented VFP `PUTPEM(oObject, cPEMName, eValue)` is the canonical write-by-name function. Copperfin accepts `PUTPEM()` on the shared runtime path and retains the historical `SETPEM()` spelling as a compatibility alias; new VFP-facing examples and coverage should use `PUTPEM()`.
- Runtime/Grid `AllowRowSizing` note: VFP9 documents a read/write logical Grid property that defaults to `.T.`, allowing run-time row resizing. Copperfin now exposes the built-in logical property for native PRG Grid objects with direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` coverage, coherent reflection, declarative and derived `Init` support, and built-in property protection under #3217/#4506. This does not claim interactive row dragging, native UI hit testing, painting, layout recalculation, or designer serialization.
- Runtime/Grid `AllowHeaderSizing` note: VFP9 documents a read/write logical Grid property that defaults to `.T.`, allowing run-time header resizing. Copperfin now exposes the built-in logical property for native PRG Grid objects with direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` coverage, coherent reflection, declarative and derived `Init` support, and built-in property protection under #3217/#4505. This does not claim interactive header dragging, native UI hit testing, painting, layout recalculation, or designer serialization.
- Runtime/Grid `HeaderHeight` note: VFP9 documents `Grid.HeaderHeight` as a writable pixel-height property, and real VFP usage commonly sets it to values such as `20` or `0` to hide the header. Copperfin now exposes the built-in numeric property for native PRG Grid objects with deterministic portable headless default `20`, finite integer normalization, direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` coverage, coherent reflection, declarative and derived `Init` support, and built-in property protection under #3217/#4504. This does not claim native header painting, font measurement, layout recalculation, interactive resizing, or designer serialization.
- Runtime/Grid `RowHeight` note: VFPSource uses `Grid.RowHeight` in real tooling, and the VFP9 property is a writable pixel-height state whose `-1` value requests automatic sizing. Copperfin now exposes the built-in numeric property for native PRG Grid objects with default `-1`, finite integer normalization, direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` coverage, coherent reflection, declarative and derived `Init` support, and built-in property protection under #3217/#4503. This does not claim native row painting, font-driven recalculation, interactive resizing, or designer serialization.
- Runtime/Grid `GridLineColor` and `GridLineWidth` note: VFP9 documents a read/write numeric Grid line color with default `0`, and a read/write line width with default `1` constrained to `1..40`. Copperfin now exposes both built-in numeric properties for native PRG Grid objects with direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` coverage, coherent reflection, declarative and derived `Init` support, range normalization, and built-in property protection under #3217/#4603. This does not claim grid-line rendering, hosted hit testing, layout recalculation, or designer serialization. References: [GridLineColor](https://www.yaldex.com/fox_pro_tutorial/html/edb89930-0554-40e8-a0dc-1b0a899b5792.htm), [GridLineWidth](https://www.vfphelp.com/vfp9/_5wn12pk8g.htm).
- Runtime/Grid `HighlightStyle` and `HighlightRowLineWidth` note: VFP9 documents `HighlightStyle` as a read/write numeric property with values `0..2` and default `0`, and `HighlightRowLineWidth` as a read/write numeric property with range `0..7` and default `1`. Copperfin now exposes both built-in numeric properties for native PRG Grid objects with direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` coverage, coherent reflection, declarative and derived `Init` support, range normalization, and built-in property protection under #3217/#4604. This does not claim selected-row focus behavior, color persistence, cell navigation, rendering, or designer serialization. References: [HighlightStyle](https://www.vfphelp.com/help/_5WN12PKCE.htm), [HighlightRowLineWidth](https://www.vfphelp.com/help/_5WN12PKC2.htm).
- Runtime/EditBox `MaxLength` note: real VFPSource Browser code assigns `.MaxLength = 0` on EditBox description controls. Copperfin now exposes the built-in numeric property for native PRG EditBox objects with default `0`, direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` writes normalized to nonnegative finite integers, derived `Init` support, coherent reflection, and built-in property protection under #3217/#4501. This does not claim native input enforcement, truncation, or UI behavior.
- Runtime/EditBox `ScrollBars` note: real VFPSource Browser code sets EditBox `ScrollBars` to `0` for empty descriptions and `2` when vertical scrolling is useful. Copperfin now exposes the built-in numeric property for native PRG EditBox objects with default `0`, direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` writes normalized to `0..3`, derived `Init` support, coherent reflection, and built-in property protection under #3217/#4500. This does not claim native scrollbar painting, viewport measurement, keyboard/mouse behavior, or pixel-level layout.
- Runtime/visual-control `FontShadow` note: Copperfin now seeds a deterministic headless logical default of `.F.` for native PRG visual controls and preserves logical values through direct access, `GETPEM()` / `SETPEM()` / `PUTPEM()`, reflection, and derived `Init` under #3217/#4469. Platform font lookup, rendering, designer serialization, and other font properties remain separate work.
- Runtime/visual-control `FontOutline` note: Copperfin now seeds a deterministic headless logical default of `.F.` for native PRG visual controls and preserves logical values through direct access, `GETPEM()` / `SETPEM()` / `PUTPEM()`, reflection, and derived `Init` under #3217/#4468. Platform font lookup, rendering, designer serialization, and other font properties remain separate work.
- Runtime/visual-control `FontStrikethru` note: Copperfin now seeds a deterministic headless logical default of `.F.` for native PRG visual controls and preserves logical values through direct access, `GETPEM()` / `SETPEM()` / `PUTPEM()`, reflection, and derived `Init` under #3217/#4467. Platform font lookup, rendering, designer serialization, and other font properties remain separate work.
- Runtime/visual-control `FontUnderline` note: Copperfin now seeds a deterministic headless logical default of `.F.` for native PRG visual controls and preserves logical values through direct access, `GETPEM()` / `SETPEM()` / `PUTPEM()`, reflection, and derived `Init` under #3217/#4466. Platform font lookup, rendering, designer serialization, and other font properties remain separate work.
- Runtime/visual-control `FontItalic` note: Copperfin now seeds a deterministic headless logical default of `.F.` for native PRG visual controls and preserves logical values through direct access, `GETPEM()` / `SETPEM()` / `PUTPEM()`, reflection, and derived `Init` under #3217/#4465. Platform font lookup, rendering, designer serialization, and other font properties remain separate work.
- Runtime/visual-control `FontBold` note: Copperfin now seeds a deterministic headless logical default of `.F.` for native PRG visual controls and preserves logical values through direct access, `GETPEM()` / `SETPEM()` / `PUTPEM()`, reflection, and derived `Init` under #3217/#4464. Platform font lookup, rendering, designer serialization, and other font properties remain separate work.
- Runtime/visual-control `FontSize` note: Copperfin now seeds a deterministic headless numeric default of 10.0 for native PRG visual controls, preserves fractional nonnegative values through direct access, `GETPEM()` / `SETPEM()` / `PUTPEM()`, reflection, and derived `Init`, and normalizes invalid writes to 0.0 under #3217/#4463. Platform font lookup, rendering, designer serialization, and other font properties remain separate work.
- Runtime/visual-control `FontName` note: Copperfin now seeds a deterministic headless `Arial` default for native PRG visual controls and preserves string values through direct access, `GETPEM()` / `SETPEM()` / `PUTPEM()`, reflection, and derived `Init` under #3217/#4462. Platform font lookup, rendering, designer serialization, and other font properties remain separate work.
- Runtime/visual-control `FontCharSet` note: the mounted VFP9 `dv_foxhelp.chm` topic `html/8ac09fef-2dc1-44be-86a1-5592d41c4a68.htm` documents this read/write numeric property for Form and multiple font-bearing controls, and specifies value `1` as the default-setting value. Copperfin now exposes native PRG visual `FontCharSet` state under #3217/#4638 with direct and reflective mutation, derived-class preservation, finite nonnegative integer normalization, and built-in reflection protection. OS font lookup, charset substitution, glyph rendering, font-dialog behavior, and full Page/`_SCREEN` applicability remain separate evidence-backed work.
- Runtime/visual-control `MousePointer` note: VFP visual controls expose a numeric, writable `MousePointer` property with default 0. Copperfin now seeds and reflects that property for native PRG visual controls, normalizes direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` writes to nonnegative integer state, and preserves derived `Init` values under #3217/#4461. OS cursor selection, MouseIcon assets, and pixel-level UI behavior remain separate work.
- Runtime/list-control focus note: native ListBox multi-select now preserves `ListIndex` as the focused row when `Selected(n) = .F.` clears that row, even when another row remains selected. Focused-row `ListItemID`, `Value`, and `DisplayValue` remain coherent with independent selection bits, while single-selection controls retain their existing fallback behavior; focused and derived-Init regressions are covered under #3217/#4420.
- Runtime/list-control `Value` assignment note: mounted VFP9 samples assign `ListBox.Value` directly to select an existing value. Copperfin now routes populated ComboBox/ListBox `Value` and `SETPEM()` / `PUTPEM()` writes through live selection state, matching the effective `BoundColumn` for multicolumn rows and preserving the existing numeric index-value mode. Unmatched values leave the prior selection unchanged; empty controls retain raw Value assignment behavior under #3217/#4436. This slice does not claim native incremental-search, popup, or UI selection behavior.
- Runtime/list-control `ItemData` note: the mounted/extracted VFP9 help topic documents numeric, read/write `ItemData(nIndex)` values for ComboBox/ListBox rows. Copperfin now preserves that per-row state through ordinary and bracket selectors, `GETPEM()` / `SETPEM()`, reflection, add/sort/remove/clear operations, and derived-class `Init` flows under #3217/#4426. This slice does not claim `TopItemID`/scrolling behavior.
- Runtime/list-control `TopItemID` note: the mounted/extracted VFP9 help topic documents the item ID shown in the top-most list position, with ComboBox read-only behavior and ListBox runtime writes. Copperfin now keeps the modeled item-ID state coherent through add, sorted reorder, removal, clear, reflection, `GETPEM()` / `SETPEM()`, custom IDs, and derived `Init` under #3217/#4427. This slice does not claim pixel-level scrolling, viewport painting, keyboard navigation, or `TopIndex` parity.
- Runtime/list-control `TopIndex` note: the mounted/extracted VFP9 help topic documents the 1-based index shown in the top-most list position, with the same ComboBox read-only/ListBox runtime-write rule as `TopItemID`. Copperfin now keeps `TopIndex` and `TopItemID` mutually coherent through add, sorted reorder, removal, clear, reflection, `GETPEM()` / `SETPEM()`, custom IDs, and derived `Init` under #3217/#4428. This slice does not claim pixel-level scrolling, viewport painting, keyboard navigation, or scroll-event parity.
- Runtime/list-control `RowSourceType` correction: the field-structure lane is implemented under #3217/#4430. `Requery()` supports values 1 through 8, including selected-cursor or explicit open-alias field-name materialization for type 8.
- Runtime/list-control collection correction: `RowSourceType = 10` is implemented under #3217/#4431. `Requery()` evaluates the collection expression, preserves keyed and unkeyed member order, displays scalar members in the first column, uses `(Object)` for object members without requested properties, and exposes requested object-property columns.
- Runtime/list-control popup correction: `RowSourceType = 9` now has a first-pass static lane under #3217/#4595 plus bounded macro-backed popup-name resolution under #3217/#4605. `DEFINE POPUP` plus numeric `DEFINE BAR ... PROMPT ...` declarations materialize prompt rows in bar-number order, with same-name replacement, `RELEASE POPUP` cleanup, re-evaluation of simple or nested memory-variable indirection at `Requery()` time, and empty missing-popup behavior. Static `ON SELECTION BAR n OF popup DO routine` declarations now register session-local callbacks, while static `ON SELECTION POPUP popup DO routine` provides the documented fallback when a valid bar has no bar-specific callback; `ON SELECTION BAR` retains precedence and the no-command popup form clears the fallback under #3217/#4628/#4629. Static literal `ON SELECTION BAR n OF popup <command>` assignments and expression actions now dispatch through the iterative frame path when no `DO routine` callback takes precedence under #3217/#4633. First-pass `DEACTIVATE POPUP` and `DEACTIVATE MENU` now end the waiting surface without clearing definitions, callbacks, skip/mark state, or prompt rows under #3217/#4630; `RELEASE` remains destructive cleanup. Static `ON BAR n OF popup ACTIVATE POPUP submenu` declarations now activate a defined child popup when no selection callback takes precedence under #3217/#4631. The headless runtime rejects missing, separator, skipped, or unregistered bars and emits stable selection/lifecycle telemetry. `ALL`, dynamic/macro command expressions, `ACTIVATE MENU`, arbitrary commands beyond the deactivation, static submenu, and static action forms, deeper nested activation, keyboard/UI interaction, and UI rendering remain separate.
- Runtime/menu `PRMBAR()` note: VFP9 documents `PRMBAR(cMenuName, nMenuItemNumber)` as a character lookup over defined popup bars. Copperfin now resolves the existing session-scoped `DEFINE POPUP` / `DEFINE BAR ... PROMPT ...` table, preserves one-based bar numbering, strips access-key and disabled markers, and returns an empty string for separators, missing menus, or out-of-range bars under #3217/#4614. System-menu lookup, menu rendering, and broader menu APIs remain separate.
- Runtime/menu `CNTBAR()` note: VFP9 documents `CNTBAR(cMenuName)` as a numeric count for defined popup bars. Copperfin now counts the existing session-scoped bar table, including sparse bar numbers, and returns zero for missing menus under #3217/#4615. System-menu counts, activation-time prompt menus, rendering, and broader menu APIs remain separate.
- Runtime/menu `GETBAR()` note: VFP9 documents `GETBAR(cMenuName, nMenuPosition)` as the actual bar number occupying a one-based popup position. Copperfin now maps sorted session-scoped popup bars to their sparse bar numbers and returns zero for missing or out-of-range positions under #3217/#4616. System-menu lookup, menu reordering commands, rendering, and broader menu APIs remain separate.
- Runtime/menu `SET SKIP OF BAR` / `SKPBAR()` note: VFP9 documents `SET SKIP OF BAR n OF menu lExpression` as the disabled-state setter and `SKPBAR(cMenuName, nMenuItemNumber)` as its logical query. Copperfin now stores that state per session, popup, and actual bar number, clears it on popup redefinition/release, and returns false for enabled or missing bars under #3217/#4617. Menu rendering, dimming, interactive selection, system menus, and PAD/POPUP/MENU variants remain separate.
- Runtime/menu `SET MARK OF BAR` / `MRKBAR()` note: VFP9 documents `SET MARK OF BAR n OF menu TO lExpression` as the marked-state setter and `MRKBAR(cMenuName, nMenuItemNumber)` as its logical query. Copperfin now stores that state per session, popup, and actual bar number, clears it on popup redefinition/release, and returns false for unmarked or missing bars under #3217/#4618. Checkmark rendering, system menus, and MENU/POPUP variants remain separate.
- Runtime/list-control `MoveItem` note: the mounted VFP9 help topic documents `ListBox.MoveItem(nItemIndex, nMoveBy)` and limits movement to `RowSourceType` 0 or 1. Copperfin now moves the complete row bundle by a signed, clamped offset while preserving item IDs, `ItemData`, selection, `ListIndex`, `NewIndex`, and modeled `TopIndex`/`TopItemID` under #3217/#4432; popup and pixel-level UI behavior remain separate work.
- Runtime/list-control `OnMoveItem` note: the mounted VFP9 help topic documents `nSource, nShift, nCurrentIndex, nMoveBy`; programmatic `MoveItem()` calls use `8, 0,` followed by the method arguments, raise the event once even for unsupported or invalid movement, and allow a false result to veto movement. Copperfin now passes those parameters to same-PRG handlers and bound delegates through the iterative frame path under #3217/#4433/#4434; stable row state and machine contracts remain invariant.
- Runtime/list-control `MoverBars` note: the mounted VFP9 help topic documents a logical, read/write `ListBox.MoverBars` property that defaults to false and is available only for `RowSourceType` 0 and 1. Copperfin now seeds and reflects the built-in property for plain and derived ListBox objects, rejects writes for unsupported row-source modes, and keeps the value logical under #3217/#4435. This property-contract slice does not claim mover-bar painting or interactive mouse/keyboard behavior.
- Runtime/list-control `AutoHideScrollBar` note: the mounted VFP9 help topic documents a read/write integer `ListBox.AutoHideScrollBar` property, defaulting to 0 (always show) with 1 meaning show only when the list cannot fully display its items. Copperfin now seeds and reflects the ListBox-only built-in property, normalizes writes to 0/1 through direct assignment and `GETPEM()` / `SETPEM()` / `PUTPEM()`, and blocks `ADDPROPERTY()` / `REMOVEPROPERTY()` shadowing under #3217/#4437. This property-contract slice does not claim scrollbar painting, viewport measurement, or native visibility behavior.
- Runtime/list-control array-range note: mounted VFP9 help documents `FirstElement` and `NumberOfElements` for array-backed ComboBox/ListBox sources. Copperfin now exposes both built-in numeric properties, normalizes their direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` writes, and applies the requested start/count window during one-column `RowSourceType = 5` `Requery()` while leaving multicolumn rows intact under #3217/#4438. This state slice does not claim popup sizing, viewport painting, or keyboard/scroll behavior.
- Runtime/combobox `DisplayCount` note: the mounted VFP9 help topic documents a read/write ComboBox property defaulting to 0. Copperfin now exposes the logical built-in numeric property, normalizes direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` writes, and blocks reflection shadowing under #3217/#4439. This property-contract slice does not claim popup sizing, scroll-arrow painting, or native UI behavior.
- Runtime/list-control `NullDisplay` note: the mounted VFP9 help topic documents a read/write ComboBox/ListBox text property defaulting to `.NULL.`. Copperfin now preserves the underlying null `Value` while using the object-specific `NullDisplay` text for selected-row `DisplayValue`, with direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` reflection protection under #3217/#4440. Global `SET NULLDISPLAY`, native UI painting, and unrelated database null propagation remain separate work.
- Runtime/list-control `ColumnLines` note: the mounted VFP9 help topic documents a read/write logical ComboBox/ListBox property defaulting to `.T.`. Copperfin now seeds and reflects the built-in value, normalizes direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` writes, and blocks property shadowing under #3217/#4441. Column-separator painting remains separate UI work.
- Runtime/list-control `ItemTips` note: the mounted VFP9 help topic documents a read/write logical ComboBox/ListBox property defaulting to `.F.`. Copperfin now seeds and reflects the built-in value, normalizes direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` writes, and blocks property shadowing under #3217/#4448. Tooltip rendering and hover behavior remain separate UI work.
- Runtime/list-control `IncrementalSearch` note: the mounted VFP9 help topic documents a read/write logical ComboBox/ListBox property defaulting to `.T.`. Copperfin now seeds and reflects the built-in value, normalizes direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` writes, and blocks property shadowing under #3217/#4451. Keyboard/prefix-search behavior and native UI interaction remain separate work.
- Runtime/text-entry `SelectOnEntry` note: the mounted VFP9 help topic documents a read/write logical Column/EditBox/TextBox property, defaulting to `.T.` for Column and `.F.` for EditBox/TextBox. Copperfin now seeds and reflects those class-specific defaults, normalizes direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` writes, and blocks property shadowing under #3217/#4452. Focus, highlighting, and text-selection behavior remain separate UI work.
- Runtime/ListBox `IntegralHeight` note: the mounted VFP9 help topic documents a logical ListBox property defaulting to `.F.` and read-only at run time. Copperfin now seeds and reflects the built-in property, reports read-only reflection, and rejects direct assignment, `GETPEM()` / `SETPEM()` / `PUTPEM()`, and property shadowing under #3217/#4449. Pixel-level height adjustment and the EditBox/TextBox surfaces remain separate work.
- Runtime/text-control `IntegralHeight` note: the same mounted VFP9 help topic also applies the logical, run-time read-only property to EditBox and TextBox, with default `.F.`. Copperfin now seeds and reflects those two built-in surfaces and rejects direct assignment, `GETPEM()` / `SETPEM()` / `PUTPEM()`, and property shadowing under #3217/#4453. Pixel-level height adjustment and native layout remain separate work.

## Primary Sources

- Microsoft Learn language index:
  - <https://learn.microsoft.com/en-us/previous-versions/visualstudio/foxpro/dd5f4hyy(v=vs.71)>
- Microsoft Learn general reference:
  - <https://learn.microsoft.com/en-us/previous-versions/visualstudio/foxpro/h9f898ae(v=vs.71)>
- Microsoft Learn VFP home page:
  - <https://learn.microsoft.com/en-us/previous-versions/visualstudio/foxpro/mt490117(v=msdn.10)>
- Local fallback when Learn coverage is incomplete or too terse:
  - [`C:\vDosPlus\FPD26\FOXHELP.DBF`](C:/vDosPlus/FPD26/FOXHELP.DBF)
  - companion memo file in the same directory

## Generated Inventory

The generated command inventory lives here:

- [`docs/generated/vfp-language-reference-summary.json`](generated/vfp-language-reference-summary.json)
- [`docs/generated/vfp-language-reference-commands.json`](generated/vfp-language-reference-commands.json)
- [`docs/generated/vfp-language-reference-commands.txt`](generated/vfp-language-reference-commands.txt)
- [`docs/generated/vfp-chm-index-summary.json`](generated/vfp-chm-index-summary.json)
- [`docs/generated/vfp-chm-command-topics.json`](generated/vfp-chm-command-topics.json)
- [`docs/generated/vfp-foxtools-topics.json`](generated/vfp-foxtools-topics.json)
- [`docs/generated/vfp-chm-topic-manifest.json`](generated/vfp-chm-topic-manifest.json)

Refresh it with:

```powershell
powershell -ExecutionPolicy Bypass -File .\scripts\export-vfp-reference-index.ps1
powershell -ExecutionPolicy Bypass -File .\scripts\export-vfp-chm-topic-index.ps1
```

Current official index snapshot from the Learn language-reference page:

- `429` command entries
- `413` function entries
- `323` property entries
- `83` method entries
- `72` system variable entries
- `69` event entries
- `22` object entries
- `4` preprocessor-directive entries
- `3` operator entries

Current local CHM snapshot from the installed VFP help set:

- `dv_foxhelp.chm` is the main product help and the command-behavior source that matters most
- `foxtools.chm` is supplemental and much smaller
- the local indexer now emits both a command-topic view and a broader topic manifest, so it can capture `foxtools` functions that are not indexed as `Command` topics
- the generated CHM outputs give local keyword-to-HTML mappings for offline behavior lookup, including `RegFn()`, `RegFn32()`, and `CallFn()`

## Current Copperfin Runtime Surface

The native runtime/parser currently has first-pass support for these command families:

- Runtime/parser note: first-pass preprocessor handling now follows nearby `#INCLUDE` headers recursively with cycle protection, tolerates Windows-style backslash include paths, captures local and included `#DEFINE` constants, expands bare identifier constants outside string/bracket/brace literals, and now honors nested `#IF`, `#ELSE`, `#ENDIF`, `#IFDEF`, and `#IFNDEF` selection before ordinary PRG parsing. This intentionally covers common header-driven constant and guard/debug-selection paths such as `WINDOWTYPE_MODAL`, `DEFAULT_MBOX_TITLE_LOC`, and `COMPILEBEFORE` evidenced in mounted/extracted VFP9 and FFC sources, but it does not yet claim full FoxPro conditional-preprocessor parity or arbitrary compile-time function evaluation.
- Runtime/parser build-hardening note: the native PRG parser's common IF/ELSEIF/FOR/TRY/CATCH recognition now lives in a separate helper under #110/#4632. This preserves statement kinds and expressions while keeping the remaining dispatch below the MSVC C1061 nested-block limit; the change is a compiler-structure fix only and does not alter PRG tokens, machine contracts, or the iterative stack-frugal execution model.
- Runtime string-compatibility note: #4744 adds the VFP9 C-suffixed character-safe family `LENC()`, `LEFTC()`, `RIGHTC()`, `ATCC()`, `RATC()`, `SUBSTRC()`, and `STUFFC()`, #4825 adds `AT_C()`, and #4826 adds `LIKEC()`. The character-safe positions, lengths, and wildcard `?` matches count validated UTF-8 scalar sequences rather than raw bytes; `AT_C()` and `LIKEC()` are case-sensitive while `ATCC()` is case-insensitive, `AT_C()` returns zero for empty/out-of-range searches but raises localized VFP error 11 for zero, negative, or nonfinite occurrences and truncates positive fractional occurrences, zero/negative `SUBSTRC()` starts (below 1 after truncation) return an empty string, as installed VFP9 SP2 does (#3704 follow-up, probes in `~/temp/vfp9-probes/numconv-6776`), and a `STUFFC()` start below 1 acts as 1 while still replacing the requested count, a start past the end appends, and a count of 0 or less inserts (the same rule as `STUFF()`), ASCII case folding does not corrupt multibyte data, invalid UTF-8 bytes remain one safely sliceable unit, and the existing byte-oriented `AT()`/`ATC()`/`LIKE()` paths remain unchanged. The slices are grounded by the mounted VFP9 help inventory and `genmenu.prg` use of `SUBSTRC()`; focused ASCII/multibyte/occurrence/replacement/start-boundary/wildcard tests pass on Linux. Exact-head Windows and later macOS validation remain separate platform evidence.
- Runtime/buffering note: `GETNEXTMODIFIED()` now traverses the existing buffered-record state in ascending record-number order under #4827/#3217. It supports the selected cursor and explicit alias/work-area targets, accepts the compatibility `lNoFire` flag, includes pending record changes already represented by the buffer map, and returns zero when no pending record remains. Only table-buffered modes 4/5 are eligible; modes 1/2/3 raise VFP error 1596, missing arguments raise 1229, and missing aliases raise 13, matching the reviewed VFP9 contract.
- Runtime/buffering note: `GETFLDSTATE()` recovers the local buffered-record inspection surface from mounted VFP9 help. For row- or table-buffered local cursors it accepts a field name, 1-based field number, `0` for deletion status, or `-1` for deletion-plus-all-field state; selected and explicit alias/work-area cursors are supported. It returns `1`/`2` for existing rows and `3`/`4` for appended rows, and preserves the changed state after a value is restored or a row is deleted then recalled. EOF returns `.NULL.`. `SETFLDSTATE()` now assigns a named/numbered/deletion state `1` through `4`, returns logical success, and controls whether an existing buffered field or deletion reaches `TABLEUPDATE`; appended-record materialization remains mandatory. `OLDVAL(cExpression [, cTableAlias | nWorkArea])` now evaluates its character expression against the retained original local buffered record after a pending mutation, preserving the expression data type; the original record is unavailable after `TABLEREVERT()` or `TABLEUPDATE()`. `CURVAL(cExpression [, cTableAlias | nWorkArea])` evaluates that expression against the local current on-disk DBF record; a pending optimistic buffer is therefore not visible until `TABLEUPDATE()`. Both expression evaluators retain a stable cursor-generation reference across synchronous PRG callbacks and nested expression continuation: closing or replacing the source work area before a later field read raises catchable VFP error 12, while changing the active data session does not redirect the in-flight evaluation. Remote cursor behavior, view refresh timing, validation/default-field semantics, rule/trigger firing, conflict resolution, and unmodified-record `OLDVAL()` semantics remain separate work.
- Runtime/buffering note: installed VFP9 help topic `html/8d95aef2-00d6-4a21-ba50-af1ba979eee7.htm` documents table-buffer appended rows as sequential negative `RECNO()` identities. Copperfin now exposes `-1`, `-2`, and so on for pending local mode-4/mode-5 appends, and accepts `GO <negative recno>` to revisit the matching buffered row. Its internal mutation, lock, verified-byte-admission, commit, and rollback paths deliberately retain positive DBF-oriented positions, so a public negative identity is never interpreted as a physical record index. `TABLEUPDATE()` materializes ordinary positive record numbers and `TABLEREVERT(.T.)` removes pending rows; a deterministic second-append write failure proves the pending ordinals and `GO -n` targets remain stable after only the first append has materialized. Row buffering, remote cursors, views, UI grids, scrolling, and other UI behavior remain separate work.
- Runtime/data-navigation note: local `SET RELATION` forms register relations per data session and synchronize children after parent `GO`, `SKIP`, `SEEK`, and successful parent `REPLACE`/`UPDATE` commands under #109/#4673/#4687/#4688. The path covers replacement and `OFF INTO <child>`, multiple clauses, `ADDITIVE`, explicit parent targets, and mutation refresh; the child uses its active order or first available order, exact-key behavior remains bounded by the existing seek contract, and missing child orders deterministically leave the child at EOF. This slice does not claim persistent DBC relations, child-side mutation policy, DELETE/RECALL refresh policy, interactive BROWSE repetition, or broader multi-level relation graphs.
- Runtime/navigation reentrancy note: expression-driven `GO`, `SKIP`, `SEEK`, and record-specific `UNLOCK` now preserve the target cursor generation through direct PRG routine suspension and nested `EVALUATE()` under #6319. A callback that closes or replaces the target produces a catchable localized command error before navigation, lock mutation, relation synchronization, or success-event emission; a data-session switch alone continues against the still-open origin, uses that session's navigation `SET` state and table-backed/source-less cursor lock ownership, synchronizes that session's relations, and then restores the callback-selected session. Filter/index/relation expressions executed inside lower-level navigation helpers remain governed by their own tracked lifetime work and are not broadened by this command-argument slice.
- Runtime `RemoveObject()` lifecycle note: under #6288, a successful removal destroys the selected native child subtree immediately in child-first order, dispatches each `Destroy` exactly once, removes runtime handles and event/window bindings, and invalidates aliases plus array, collection, property, invocation-argument, and suspended continuation references to the retired identities. Runtime-created references retain provenance separate from their character encoding, so identical handle-shaped application text remains ordinary text. The owner and unrelated siblings remain live. Missing, empty, runtime-hidden, and caller-inaccessible declared member names preserve the graph and raise localized VFP-compatible error 1925. A release-in-progress guard lets `Destroy` code release the owner while the active child's `THIS` remains valid, without recursively destroying or unreserving that child; explicitly releasing a queued sibling runs its lifecycle synchronously, while an already-completed sibling remains retired until outer cleanup and cannot dispatch `Destroy` twice. `AddObject()` rejects a child added to an owner whose release traversal is already active, preventing a late orphan from escaping the retired subtree. Direct native method dispatch retains a stable source handle across the method call, allowing a method to remove itself before after-source `BINDEVENT()` delegates run without dereferencing erased object storage.
- Runtime/query note: direct `SELECT ... INTO ARRAY` command forms now route through the shared query materializer under #4691/#3217. The current slice covers `CNT(*)`, `WHERE` predicates, object-backed `(THIS.RefTable)` sources, `_TALLY`, selected-work-area preservation, source cursor snapshot restoration, and array assignment without changing machine-readable contracts. Focused control-flow coverage passes, and the packaged VFPSource FOXREF run completes after this path. Grouped/joined query parity and broader INSERT query coverage are separate work.
- Runtime/list-control note: first-pass native `ComboBox`/`ListBox` list-control row-state support now exists on the iterative PRG runtime path, directly evidenced by mounted VFP9 sample `samples/solution/forms/graphics/fdproc.prg`, extracted FFC usage in `_controls.vc2`, `_table.vc2`, `_internet.vc2`, `_ws3utils.vc2`, `_movers.vc2`, and extracted VFP source usage in `VFPSource/builders/wbgrid.prg`, plus the local VFP9 help topics for `AddItem Method (Visual FoxPro)`, `AddListItem Method`, `Clear Method`, `ItemData Property`, `ListCount Property`, `List Property`, `ListItemID Property`, `NewIndex Property`, `NewItemID Property`, `RemoveItem Method`, `RemoveListItem Method`, `Selected Property`, `SelectedID Property`, `TopIndex Property`, and `TopItemID Property`. The shipped baseline covers same-session single-column runtime population, explicit 1-based indexed insertion, representative multicolumn `AddItem(..., nIndex, nColumn)` row insertion into the requested representative column, `RowSourceType` values 1 through 10 through `Requery()` including value, alias, SQL, query-file, array, field, file-mask, field-structure, static popup, macro-backed popup-name, and collection materialization, builtin `Clear()` behavior for `RowSourceType = 0` with a no-op gate on other row-source modes, read-only `ListCount`, read-only `NewIndex`, read-only `NewItemId`, representative single-column and multicolumn `List(nIndex, nColumn)` reads, representative writable `List(NewIndex, nColumn)` addressing across row insert/remove churn, writable `ListItemID` selection routing, representative `ListBox.Selected(nIndex)` reads/writes over preserved per-row selection bits, representative `SelectedID(nItemID)` reads/writes over the same live item-id row state, numeric per-row `ItemData(nIndex)` reads/writes through ordinary and bracket selectors plus `GETPEM()` / `SETPEM()`, modeled `TopItemID`/`TopIndex` paired reads/writes with documented ComboBox/ListBox read-only behavior, representative `RemoveListItem(nItemID)` removal by stable row id, built-in reflection for `BoundTo`, `ListBox.BoundColumn`, `ListBox.ColumnCount`, `ListBox.ColumnWidths`, `ItemData`, `TopItemID`, `TopIndex`, `AddItem()` / `AddListItem()` / `Clear()` / `RemoveItem()` / `RemoveListItem()` plus `ListItemID`, `SETPEM(..., 'Selected(n)', ...)`, and `SETPEM(..., 'SelectedID(n)', ...)` through `GETPEM()` / `SETPEM()` / `PEMSTATUS()` / `AMEMBERS()`, and coherent `ListIndex` / `NewIndex` / `ListItemID` / `DisplayValue` synchronization when rows are inserted, shifted, selected, removed, re-queried, or cleared. It intentionally does not yet claim popup interaction or selection callbacks, separators, pixel-level top-row scrolling, viewport painting, keyboard navigation, scroll-event parity, or complete sorted-list semantics outside the covered per-row state; unresolved sources remain empty instead of fabricating partial state.
- Runtime/pageframe note: representative same-session native `PageFrame` collection parity now exists on the iterative PRG runtime path, evidenced by the local VFP9 help topics for `Pages Property`, `PageCount Property`, and `ActivePage Property` together with repo-local extracted-source citations that use `Pages[m.j]`. The shipped baseline now synthesizes a hidden read-only `Pages` collection over live `Page` children, preserves `Pages.Count`, default-item `Pages(n)` access, bracket `Pages[n]` access, and `FOR EACH ... FOXOBJECT` iteration without leaking the synthetic `Collection` object into exported runtime state, keeps read-only `PageCount` synchronized through same-session page add/remove flows, and now exposes first-pass writable `ActivePage` selection with 1-based bounded page indexes, deterministic empty-page `0` behavior, and reflection coverage through `GETPEM()` / `SETPEM()` / `PEMSTATUS()` / `AMEMBERS()`.
- Runtime/tab-order note: first-pass native `TabIndex` property parity now exists on the iterative PRG runtime path for the documented VFP9 help applies-to set that Copperfin currently models as same-session native visual controls. Evidenced by the mounted VFP9 `TabIndex Property` topic from `dv_foxhelp.chm`, the shipped baseline seeds built-in `TabIndex` values by add-order, preserves class-defined overrides, keeps ordinary reads/writes and `GETPEM()` / `SETPEM()` / `PEMSTATUS()` / `AMEMBERS()` coherent for plain, child, nested-child, and derived controls, and blocks `ADDPROPERTY()` / `REMOVEPROPERTY()` from shadowing or erasing the built-in surface. This slice is intentionally property-surface-only and does not yet claim full keyboard-navigation or tab-stop traversal parity.
- Runtime/tab-order note: first-pass native `TabStop` property parity now exists on the iterative PRG runtime path for the documented VFP9 help applies-to set that Copperfin currently models as same-session native visual controls. Evidenced by the mounted VFP9 `TabStop Property` topic from `dv_foxhelp.chm`, the shipped baseline seeds built-in `TabStop = .T.` state by default, preserves class-defined overrides, keeps ordinary reads/writes and `GETPEM()` / `SETPEM()` / `PEMSTATUS()` / `AMEMBERS()` coherent for plain, child, nested-child, and derived controls, and blocks `ADDPROPERTY()` / `REMOVEPROPERTY()` from shadowing or erasing the built-in surface. This slice is intentionally property-surface-only and does not yet claim full keyboard-navigation or focus-traversal parity.
- Runtime/tab-order interaction note: the modeled `WM_KEYDOWN` path now performs default forward Tab traversal under #3217/#4773 after `KeyPress` permits it. The owning Form's direct focusable children are ordered by `TabIndex` with a stable handle tie-break, duplicate collection references are deduplicated, and `TabStop`, `Visible`, and `Enabled` exclude candidates before wraparound selection. Destination focus reuses the existing `Valid`, `LostFocus`, `ActiveControl`, and `GotFocus` path, while `NODEFAULT` preserves the current control. The focused runtime-surface test passes `1/1` on Linux at product head `d2c6d525e`; Claude review seq790 and exact-head Windows validation seq789 also pass. Reverse Shift+Tab is not claimed because the current dispatch contract does not carry Shift state, and nested-container, keyboard-buffering, popup, scroll, and pixel UI parity remain separate.
- Runtime/tab-order Container note: #4774 extends default forward Tab traversal through nested `Container` descendants using an explicit worklist. Ancestor `Visible` and `Enabled` state is conjunctively propagated, duplicate collection references are deduplicated, and eligible descendants retain the existing `TabIndex`/`TabStop` ordering and focus transition. The strengthened runtime-surface test passes `1/1` on Linux at product head `29391e3d2`; Claude seq795 and exact-head Windows validation seq794 also pass. This is intentionally Container-only and does not claim PageFrame, OptionGroup, CommandGroup, reverse Shift+Tab, keyboard buffering, popup, scroll, or pixel UI parity.
- Runtime/tab-order PageFrame note: #4775 extends default forward Tab traversal through only the active page of a native `PageFrame`. The iterative worklist uses the existing 1-based `ActivePage`/`Pages` model, excludes inactive pages and `Page` objects as candidates, and preserves ancestor `Visible`/`Enabled`, `TabStop`, deterministic ordering, deduplication, and focus-transition behavior. The focused runtime-surface test passes `1/1` locally at product head `bdd033690`; Claude seq797 and exact-head Windows validation seq799 also pass. macOS/full-RC evidence remains separate.
- Runtime/tab-order CommandGroup note: #4776 is closed at product head `73408bfff`. Default-forward Tab enters eligible CommandGroup children using the group-parent plus child-local TabIndex path, excludes the group frame as an extra candidate, preserves ancestor filtering and child TabStop behavior, and routes windowless CommandButton keypress completion through the owning Form active-control fallback. Linux, Claude, and exact-head Windows focused validation pass.
- Runtime/tab-order hierarchy note: #4778 is closed at product head `b642f81c5`. Container and active PageFrame parent TabIndex values now prefix descendant sort paths, so a nested child cannot bypass a sibling with a smaller local index. Linux, Claude, and exact-head Windows focused validation pass at coordination descendant `c16ca4aa1`, including the standalone repro.
- Runtime/OptionGroup keyboard note: #4777 is implementation-complete at product head `5b43e7a26` for the Windows-compatible boundary. OptionGroup is one parent-level Tab stop; OptionButton children are excluded from Tab traversal; arrow keys select enabled/visible children by local TabIndex, preserve declaration-stable group Value ordinals, synchronize child values, and raise InteractiveChange. The focused runtime-surface test passes `1/1` on Linux; Claude and Windows focused behavior is corroborated. Full current-head Windows/macOS workflows remain separate RC evidence. DOS-compatible KEYCOMP behavior and hosted rendering are not claimed.
- E3 designer/tooling mounted real-sample root sort-setting round-trip guard note — Studio host regression coverage now runs against writable copies of the mounted VFP9 `invoice.frx` / `invoice.frt` and `cust.lbx` / `cust.lbt` samples, proving root `TAG` updates persist through the shared FRX/LBX host, refresh selected-settings JSON with stable record/field/memo provenance, raise live root-setting counts from five to six after set, and clear back to five live settings while removing `TAG` from selected settings without fabricating deleted settings. The same mounted-sample guard also documents the current memo-backed clear contract explicitly: a set-then-clear cycle leaves the visible `TAG` value empty but still advances the memo allocation path, so primary and sidecar hashes do not rewind to the original sample bytes.
- E3 designer/tooling deleted detail header/footer object vertical distribution JSON guard note — Studio host report/label layout JSON has regression coverage proving stable-selected deleted Detail Header/Footer FRX/LBX objects distributed by `--distribute-object --distribution-mode vertical --distribute-target-unique-id ... --json` preserve deleted state, persist refreshed vertical geometry, preserve horizontal geometry and size, keep selected containing-section availability false/null instead of fabricating live section membership, refresh selected deleted-object JSON, keep inspection non-failing, and retain label identity.
- E3 designer/tooling detail header/footer object vertical distribution JSON guard note — Studio host report/label layout JSON has regression coverage proving stable-selected live Detail Header/Footer FRX/LBX objects distributed by `--distribute-object --distribution-mode vertical --distribute-target-unique-id ... --json` persist refreshed vertical geometry, preserve horizontal geometry and size, keep containing-section ids/record indexes, section-relative coordinates, object indexes/counts, selected containing-section JSON, non-failing inspection, and label identity.
- E3 designer/tooling deleted detail header/footer object distribution JSON guard note — Studio host report/label layout JSON has regression coverage proving stable-selected deleted Detail Header/Footer FRX/LBX objects distributed by `--distribute-object --distribution-mode horizontal --distribute-target-unique-id ... --json` preserve deleted state, persist refreshed horizontal geometry, preserve vertical geometry and size, keep selected containing-section availability false/null instead of fabricating live section membership, refresh selected deleted-object JSON, keep inspection non-failing, and retain label identity.
- E3 designer/tooling detail header/footer object distribution JSON guard note — Studio host report/label layout JSON has regression coverage proving stable-selected live Detail Header/Footer FRX/LBX objects distributed by `--distribute-object --distribution-mode horizontal --distribute-target-unique-id ... --json` persist refreshed horizontal geometry, preserve vertical geometry and size, keep containing-section ids/record indexes, section-relative coordinates, object indexes/counts, selected containing-section JSON, non-failing inspection, and label identity.
- E3 designer/tooling deleted detail header/footer object nudge JSON guard note — Studio host report/label layout JSON has regression coverage proving stable-selected deleted Detail Header/Footer FRX/LBX objects nudged by `--nudge-object --nudge-mode both --delta-hpos ... --delta-vpos ... --nudge-target-unique-id ... --json` preserve deleted state, persist refreshed position geometry, keep selected containing-section availability false/null instead of fabricating live section membership, refresh selected deleted-object JSON, keep inspection non-failing, and retain label identity.
- E3 designer/tooling detail header/footer object nudge JSON guard note — Studio host report/label layout JSON has regression coverage proving stable-selected live Detail Header/Footer FRX/LBX objects nudged by `--nudge-object --nudge-mode both --delta-hpos ... --delta-vpos ... --nudge-target-unique-id ... --json` persist refreshed position geometry, preserve size geometry, keep containing-section ids/record indexes, section-relative coordinates, object indexes/counts, selected containing-section JSON, non-failing inspection, and label identity.
- E3 designer/tooling deleted detail header/footer object snap JSON guard note — Studio host report/label layout JSON has regression coverage proving stable-selected deleted Detail Header/Footer FRX/LBX objects snapped by `--snap-object --snap-mode both --grid-width ... --grid-height ... --snap-target-unique-id ... --json` preserve deleted state, persist refreshed position geometry, keep selected containing-section availability false/null instead of fabricating live section membership, refresh selected deleted-object JSON, keep inspection non-failing, and retain label identity.
- E3 designer/tooling detail header/footer object snap JSON guard note — Studio host report/label layout JSON has regression coverage proving stable-selected live Detail Header/Footer FRX/LBX objects snapped by `--snap-object --snap-mode both --grid-width ... --grid-height ... --snap-target-unique-id ... --json` persist refreshed position geometry, preserve size geometry, keep containing-section ids/record indexes, section-relative coordinates, object indexes/counts, selected containing-section JSON, non-failing inspection, and label identity.
- E3 designer/tooling deleted detail header/footer object resize JSON guard note — Studio host report/label layout JSON has regression coverage proving stable-selected deleted Detail Header/Footer FRX/LBX objects resized by `--resize-object --resize-mode size --anchor-unique-id ... --resize-target-unique-id ... --json` preserve deleted state, persist refreshed size geometry, keep selected containing-section availability false/null instead of fabricating live section membership, refresh selected deleted-object JSON, keep inspection non-failing, and retain label identity.
- E3 designer/tooling detail header/footer object resize JSON guard note — Studio host report/label layout JSON has regression coverage proving stable-selected live Detail Header/Footer FRX/LBX objects resized by `--resize-object --resize-mode size --anchor-unique-id ... --resize-target-unique-id ... --json` persist refreshed size geometry, preserve position geometry, keep containing-section ids/record indexes, section-relative coordinates, object indexes/counts, selected containing-section JSON, non-failing inspection, and label identity.
- E3 designer/tooling deleted detail header/footer object alignment JSON guard note — Studio host report/label layout JSON has regression coverage proving stable-selected deleted Detail Header/Footer FRX/LBX objects aligned by `--align-object --alignment-mode left --anchor-unique-id ... --align-target-unique-id ... --json` preserve deleted state, persist refreshed geometry, keep selected containing-section availability false/null instead of fabricating live section membership, refresh selected deleted-object JSON, keep inspection non-failing, and retain label identity.
- E3 designer/tooling detail header/footer object alignment JSON guard note — Studio host report/label layout JSON has regression coverage proving stable-selected live Detail Header/Footer FRX/LBX objects aligned by `--align-object --alignment-mode left --anchor-unique-id ... --align-target-unique-id ... --json` persist refreshed geometry, preserve containing-section ids/record indexes, section-relative coordinates, object indexes/counts, selected containing-section JSON, non-failing inspection, and label identity.
- E3 designer/tooling deleted detail header/footer object reorder JSON guard note — Studio host report/label layout JSON has regression coverage proving stable-selected deleted Detail Header/Footer FRX/LBX objects reordered by `--reorder-object --unique-id ... --placement ... --target-unique-id ... --json` preserve deleted state, expression and geometry metadata, selected-object JSON, null selected containing-section JSON, and label identity after physical record movement.
- E3 designer/tooling detail header/footer object reorder JSON guard note — Studio host report/label layout JSON has regression coverage proving stable-selected live Detail Header/Footer FRX/LBX objects reordered by `--reorder-object --unique-id ... --placement ... --target-unique-id ... --json` preserve containing-section membership, expression and geometry metadata, selected-object and selected containing-section JSON, and label identity while same-geometry objects in the same Detail Header/Footer section report section object indexes/counts according to the reordered record order.
- E3 designer/tooling deleted detail header/footer object rename JSON guard note — Studio host report/label layout JSON has regression coverage proving stable-selected deleted Detail Header/Footer FRX/LBX objects renamed by `--rename-object --unique-id ... --new-unique-id ... --json` replace the requested identity without appending records, preserve deleted state, expression, and geometry metadata, keep selected containing-section availability false/null instead of fabricating live section membership, refresh deleted-object and selected-object JSON, keep inspection non-failing, and retain label identity.
- E3 designer/tooling detail header/footer object rename JSON guard note — Studio host report/label layout JSON has regression coverage proving stable-selected live Detail Header/Footer FRX/LBX objects renamed by `--rename-object --unique-id ... --new-unique-id ... --json` replace the requested identity without appending records, preserve expression and geometry metadata, preserve containing-section ids/record indexes plus section object indexes/counts, refresh selected-object and selected containing-section JSON, keep inspection non-failing, and retain label identity.
- E3 designer/tooling deleted object duplicate JSON guard note — visual-object duplication now preserves the source DBF deleted flag for appended duplicates, and Studio host report/label layout JSON has regression coverage proving stable-selected deleted Detail Header/Footer FRX/LBX objects duplicated by `--duplicate-object --unique-id ... --new-unique-id ... --json` append deleted replacement records, preserve expression and geometry metadata, keep selected containing-section availability false/null instead of fabricating live section membership, refresh deleted-object/selected-object JSON, keep inspection non-failing, and retain label identity.
- E3 designer/tooling ambiguous stable report-selection JSON guard note — Studio host report/label stable selector resolution now refuses duplicate `UNIQUEID` matches instead of selecting an arbitrary row, with regression coverage proving ambiguous FRX/LBX object, section, and settings selectors, including duplicates split across live/deleted rows and duplicate rows split between the default preview window and deeper layout/section/settings records, keep inspection non-failing, expose explicit no-selection metadata, clear selected object/section/settings/containing-section JSON to false/null, preserve live/deleted layout and page/setup counts, and retain label identity.
- E3 designer/tooling out-of-range record-selection JSON guard note — Studio host report/label explicit `--record` selection now clears launch-selection record availability when the requested FRX/LBX record is beyond the available table records, preserves the requested record index for diagnostics, avoids falling back to a conflicting stable `--unique-id`, and exposes explicit no-selection report metadata while preserving layout counts and label identity.
- E3 designer/tooling negative layout-dimension JSON guard note — Studio host report/label layout JSON now has regression coverage proving negative section heights and negative live/deleted object WIDTH/HEIGHT values keep FRX/LBX inspection non-failing, clamp selected-object and preview geometry to non-inverted zero-size bounds, preserve live/deleted counts, and retain label identity.
- E3 designer/tooling malformed numeric layout JSON guard note — Studio host report/label layout JSON now has regression coverage proving malformed section VPOS/HEIGHT and malformed live/deleted object HPOS/VPOS/WIDTH/HEIGHT values keep FRX/LBX inspection non-failing, default selected-object and preview geometry to non-inverted zero-origin zero-size bounds, preserve live/deleted counts, and retain label identity.
- E3 designer/tooling oversized numeric layout JSON guard note — Studio host report/label layout JSON now has regression coverage proving out-of-range section VPOS/HEIGHT and out-of-range live/deleted object HPOS/VPOS/WIDTH/HEIGHT values keep FRX/LBX inspection non-failing, default selected-object and preview geometry to non-inverted zero-origin zero-size bounds, preserve live/deleted counts, and retain label identity.
- E3 designer/tooling invalid classification JSON guard note — Studio host report/label layout JSON now has regression coverage proving malformed and out-of-range OBJTYPE/OBJCODE values keep FRX/LBX inspection non-failing, avoid creating false report sections or layout objects, degrade explicit record selection to no selected report metadata, preserve root settings, and retain label identity.
- E3 designer/tooling invalid direct page-setup JSON guard note — Studio host report/label layout JSON now has regression coverage proving malformed direct ORIENTATION/PAPERSIZE/TOPMARGIN values on FRX/LBX root settings rows keep inspection non-failing, preserve raw setting provenance in summary and selected-settings JSON, keep page setup availability false with inert default numeric summary values, and retain label identity.
- E3 designer/tooling invalid direct column-setup JSON guard note — Studio host report/label layout JSON now has regression coverage proving malformed direct COLS/COLWIDTH/COLSPACING values on FRX/LBX root settings rows keep inspection non-failing, preserve raw setting provenance in summary and selected-settings JSON, keep column setup availability false with inert default numeric summary values, and retain label identity.
- E3 designer/tooling invalid direct margin/grid JSON guard note — Studio host report/label layout JSON now has regression coverage proving malformed direct BOTMARGIN/GRIDV/GRIDH values on FRX/LBX root settings rows keep inspection non-failing, preserve raw setting provenance in summary and selected-settings JSON, keep page setup availability false with inert default numeric margin/grid summary values, and retain label identity.
- E3 designer/tooling unresolved report memo placeholder JSON guard note — Studio host report/label layout JSON now has regression coverage proving unresolved FRX/LBX memo placeholder text in root settings and layout-object expression/font/mode fields keeps inspection non-failing, stays suppressed from summary and selected metadata, does not fabricate settings/page setup availability, preserves selected-object metadata with empty expression/highlight state, and retains label identity.
- E3 designer/tooling unresolved report section memo placeholder JSON guard note — Studio host report/label layout JSON now has regression coverage proving unresolved FRX/LBX section EXPR memo placeholder text keeps summary and selected-section inspection non-failing, suppresses section expression text/provenance, avoids leaking placeholder text, preserves live/deleted section counts, heights, and band metadata, and retains label identity.
- E3 designer/tooling unresolved deleted report object memo placeholder JSON guard note — Studio host report/label layout JSON now has regression coverage proving unresolved FRX/LBX deleted layout-object EXPR/FONTFACE/FONTSIZE/MODE memo placeholder text keeps deleted-object summary and selected-object inspection non-failing, suppresses expression/highlight text, avoids leaking placeholder text, preserves deleted object geometry and metadata, keeps containing-section metadata unavailable/null, and retains label identity.
- E3 designer/tooling unresolved unplaced report object memo placeholder JSON guard note — Studio host report/label layout JSON now has regression coverage proving unresolved FRX/LBX live unplaced layout-object EXPR/FONTFACE/FONTSIZE/MODE memo placeholder text keeps unplaced-object summary and selected-object inspection non-failing, suppresses expression/highlight text, avoids leaking placeholder text, preserves object geometry and metadata, keeps containing-section metadata unavailable/null, and retains label identity.
- E3 designer/tooling unresolved report geometry memo placeholder JSON guard note — Studio host report/label layout JSON now has regression coverage proving unresolved FRX/LBX section and layout-object HPOS/VPOS/WIDTH/HEIGHT memo placeholder text keeps summary and selected-object inspection non-failing, defaults geometry to zero-origin zero-size non-inverted bounds with field provenance, avoids leaking placeholder text, preserves live/deleted object counts, and retains label identity.
- E3 designer/tooling unresolved report direct-setting memo placeholder JSON guard note — Studio host report/label layout JSON now has regression coverage proving unresolved FRX/LBX direct page setup, margin/grid, and column setup memo placeholder text keeps summary and live/deleted selected-settings inspection non-failing, suppresses live/deleted settings, avoids fabricating page or column setup availability, avoids leaking placeholder text, and retains label identity.
- E3 designer/tooling mixed report direct-setting memo placeholder JSON guard note — Studio host report/label layout JSON now has regression coverage proving valid FRX/LBX direct page setup, margin/grid, and column setup fields keep producing summary setup availability and live/deleted selected-settings metadata when sibling fields contain unresolved memo placeholder text, while placeholder fields stay suppressed and do not leak into JSON.
- E3 designer/tooling blank report direct-setting JSON guard note — Studio host report/label layout JSON now has regression coverage proving blank and whitespace-only FRX/LBX direct page setup, margin/grid, and column setup fields are skipped from summary settings, selected-settings metadata, and page/column setup availability while inspection remains non-failing and label identity is retained.
- E3 designer/tooling mixed invalid report direct-setting JSON guard note — Studio host report/label layout JSON now has regression coverage proving valid FRX/LBX direct page setup, margin/grid, and column setup fields still produce setup summaries when sibling direct fields contain malformed non-numeric values, while malformed fields remain inspectable as raw live/deleted selected-settings metadata.
- E3 designer/tooling trimmed report direct-setting JSON guard note — Studio host report/label layout JSON now has regression coverage proving leading/trailing whitespace around FRX/LBX direct page setup, margin/grid, and column setup fields is trimmed before summary setup derivation, while live/deleted selected-settings metadata exposes normalized values and label identity is retained.
- E3 designer/tooling fractional report direct-setting JSON guard note — Studio host report/label layout JSON now has regression coverage proving fractional numeric text in FRX/LBX direct page setup, margin/grid, and column setup fields derives summary setup values from integer portions, while live/deleted selected-settings metadata preserves fractional source values and label identity is retained.
- E3 designer/tooling oversized report direct-setting JSON guard note — Studio host report/label layout JSON now has regression coverage proving oversized integer text in FRX/LBX direct page setup, margin/grid, and column setup fields remains inspectable in live/deleted selected-settings metadata without fabricating page or column setup availability, while label identity is retained.
- E3 designer/tooling dot-leading report direct-setting JSON guard note — Studio host report/label layout JSON now has regression coverage proving decimal text without an integer portion in FRX/LBX direct page setup, margin/grid, and column setup fields remains inspectable in live/deleted selected-settings metadata without fabricating page or column setup availability, while label identity is retained.
- E3 designer/tooling detail header/footer object duplicate containment note — Studio host report/label layout JSON now has regression coverage proving stable-selected Detail Header and Detail Footer FRX/LBX objects duplicated by `UNIQUEID` append replacement-`UNIQUEID` records, preserve object metadata, remain placed in the correct containing sections, refresh section object indexes/counts, keep inspection non-failing, and retain label identity.
- E3 designer/tooling detail header/footer object delete/restore containment note — Studio host report/label layout JSON now has regression coverage proving stable-selected live Detail Header FRX/LBX objects delete into the deleted-object collection with containing-section metadata unavailable/null, while stable-selected deleted Detail Footer FRX/LBX objects restore into live containing-section membership with refreshed section-relative metadata, object counts, non-failing inspection, and label identity.
- E3 designer/tooling deleted detail header/footer object geometry edit note — Studio host report/label layout JSON now has regression coverage proving stable-selected deleted Detail Header/Footer FRX/LBX objects support `VPOS` set and `HEIGHT` clear operations by `UNIQUEID`, preserve deleted state, persist refreshed or blank geometry fields, refresh deleted-object and selected-object bounds, keep selected containing-section metadata unavailable/null instead of fabricating live section membership, keep inspection non-failing, and retain label identity.
- E3 designer/tooling detail header/footer object geometry edit note — Studio host report/label layout JSON now has regression coverage proving stable-selected live Detail Header/Footer FRX/LBX objects support `VPOS` set and `HEIGHT` clear operations by `UNIQUEID`, persist refreshed or blank geometry fields, refresh selected-object bounds and section-relative coordinates, preserve containing-section metadata/object counts, keep inspection non-failing, and retain label identity.
- E3 designer/tooling deleted detail header/footer object font-option edit note — Studio host report/label layout JSON now has regression coverage proving stable-selected deleted Detail Header/Footer FRX/LBX objects support `FONTSIZE` set and `MODE` clear operations by `UNIQUEID`, preserve deleted state, persist refreshed field values or blank clears, refresh deleted-object and selected-object highlight provenance, keep selected containing-section metadata unavailable/null instead of fabricating live section membership, remove stale cleared-option highlights, keep inspection non-failing, and retain label identity.
- E3 designer/tooling detail header/footer object font-option edit note — Studio host report/label layout JSON now has regression coverage proving stable-selected live Detail Header/Footer FRX/LBX objects support `FONTSIZE` set and `MODE` clear operations by `UNIQUEID`, persist refreshed field values or blank clears, refresh selected-object highlight provenance, preserve containing-section metadata, remove stale cleared-option highlights, keep inspection non-failing, and retain label identity.
- E3 designer/tooling deleted detail header/footer object-font edit note — Studio host report/label layout JSON now has regression coverage proving stable-selected deleted Detail Header/Footer FRX/LBX objects support `FONTFACE` set/clear operations by `UNIQUEID`, preserve deleted state, persist refreshed or blank memo data, refresh deleted-object and selected-object highlight provenance, keep selected containing-section metadata unavailable/null instead of fabricating live section membership, keep inspection non-failing, and retain label identity.
- E3 designer/tooling detail header/footer object-font edit note — Studio host report/label layout JSON now has regression coverage proving stable-selected live Detail Header/Footer FRX/LBX objects support `FONTFACE` set/clear operations by `UNIQUEID`, persist refreshed or blank memo data, refresh selected-object highlight provenance, preserve containing-section metadata, keep inspection non-failing, and retain label identity.
- E3 designer/tooling deleted detail header/footer object-font selection note — Studio host report/label layout JSON now has regression coverage proving stable-selected deleted Detail Header/Footer FRX/LBX objects expose deleted-object and selected-object highlight counts plus `FONTFACE`, `FONTSIZE`, and `MODE` provenance while preserving deleted state, expression metadata, unavailable/null containing-section metadata, non-failing inspection, and label identity.
- E3 designer/tooling detail header/footer object-font selection note — Studio host report/label layout JSON now has regression coverage proving stable-selected live Detail Header/Footer FRX/LBX objects expose selected-object highlight counts plus `FONTFACE`, `FONTSIZE`, and `MODE` provenance while preserving expression metadata, containing-section metadata, non-failing inspection, and label identity.
- E3 designer/tooling deleted detail header/footer object-expression edit note — Studio host report/label layout JSON now has regression coverage proving stable-selected deleted Detail Header/Footer FRX/LBX objects support `EXPR` set/clear operations by `UNIQUEID`, preserve deleted state, refresh deleted-object and selected-object expression text/provenance, keep selected containing-section metadata unavailable/null instead of fabricating live section membership, keep inspection non-failing, and retain label identity.
- E3 designer/tooling deleted detail header/footer object-expression selection note — Studio host report/label layout JSON now has regression coverage proving stable-selected deleted Detail Header/Footer FRX/LBX objects expose deleted-object and selected-object expression text/provenance, preserve deleted state, keep selected containing-section metadata unavailable/null instead of fabricating live section membership, keep inspection non-failing, and retain label identity.
- E3 designer/tooling detail header/footer object-expression edit note — Studio host report/label layout JSON now has regression coverage proving stable-selected Detail Header/Footer FRX/LBX objects support `EXPR` set/clear operations by `UNIQUEID`, persist refreshed or blank memo data, refresh selected-object expression text/provenance plus containing-section metadata, keep inspection non-failing, and retain label identity.
- E3 designer/tooling detail header/footer object-expression selection note — Studio host report/label layout JSON now has regression coverage proving stable-selected live FRX/LBX objects placed inside Detail Header and Detail Footer bands expose selected-object expression text, field/memo provenance, object kind, containing-section ids/record indexes, section-relative coordinates, containing-section object counts, non-failing inspection, and label identity.
- E3 designer/tooling stable detail header/footer section-expression selection note — Studio host report/label layout JSON now has regression coverage proving live Detail Header and Detail Footer FRX/LBX sections selected by `UNIQUEID` expose selected-section expression text, field/memo provenance, object-code and geometry metadata, null unrelated report-selection surfaces, non-failing inspection, and label identity.
- E3 designer/tooling stable deleted detail header/footer section-selection note — Studio host report/label layout JSON now has regression coverage proving deleted Detail Header and deleted Detail Footer FRX/LBX sections selected by `UNIQUEID` expose deleted-section and selected-section metadata, expression provenance, section counts, null unrelated report-selection surfaces, non-failing inspection, and label identity.
- E3 designer/tooling deleted detail header/footer section-expression edit note — Studio host report/label layout JSON now has regression coverage proving `--set-property` on deleted Detail Header `EXPR` records and `--clear-property` on deleted Detail Footer `EXPR` records refresh deleted-section and selected-section expression JSON, persist/clear EXPR memo data, preserve live Detail sibling metadata, keep inspection non-failing, and retain label identity.
- E3 designer/tooling detail header/footer section-expression edit note — Studio host report/label layout JSON now has regression coverage proving `--set-property` and `--clear-property` refresh Detail Header and Detail Footer selected-section expression JSON, persist/clear EXPR memo data, preserve sibling section expressions, and retain label identity.
- E3 designer/tooling detail header/footer object containment note — Studio host report/label layout JSON now has regression coverage proving stable-selected FRX/LBX objects inside Detail Header and Detail Footer bands retain containing-section ids, section-relative coordinates, section object index/count metadata, selected containing-section JSON, and label identity.
- E3 designer/tooling detail header/footer section-kind note — Studio host report/label layout JSON now has regression coverage proving Detail Header and Detail Footer band rows surface as `detail_header` and `detail_footer` live/deleted section-kind buckets plus stable selected-section title/band-kind/object-code metadata while retaining label identity.
- E3 designer/tooling extended report object-kind note — Studio host report/label layout JSON now has regression coverage proving rectangle, picture, and variable FRX/LBX layout objects surface as distinct live, unplaced, deleted, and stable selected-object `objectKind` values while retaining label identity.
- E3 designer/tooling unsupported OBJTYPE code note — Studio host report/label layout JSON now has regression coverage proving structurally valid but unsupported OBJTYPE values keep inspection non-failing, avoid fabricating root settings, sections, layout objects, preview bounds, or selected report metadata, and retain label identity.
- E3 designer/tooling missing OBJTYPE schema with OBJCODE note — Studio host report/label layout JSON now has regression coverage proving FRX/LBX rows with OBJCODE present but no OBJTYPE field keep inspection non-failing, avoid inferring root settings, sections, layout objects, or preview bounds from OBJCODE-only rows, degrade explicit record selection to no selected report metadata, and retain label identity.
- E3 designer/tooling unknown band-code JSON fallback note — Studio host report/label layout JSON now has regression coverage proving structurally valid FRX/LBX band rows with unknown OBJCODE values keep inspection non-failing, serialize live/deleted sections as `Other Band` / `bandKind: "other"`, preserve section geometry and preview/deleted-preview bounds, populate selected-section metadata, and retain label identity.
- E3 designer/tooling missing root EXPR schema note — Studio host report/label layout JSON now has regression coverage proving FRX/LBX root settings rows without an EXPR column keep inspection non-failing, preserve direct ORIENTATION/PAPERSIZE/TOPMARGIN live and deleted setting metadata, keep page setup summaries available from direct fields, populate selected-settings metadata, and retain label identity.
- E3 designer/tooling missing section EXPR schema note — Studio host report/label layout JSON now has regression coverage proving FRX/LBX section rows without an EXPR column keep inspection non-failing, preserve live/deleted band title/kind metadata and geometry, serialize empty expressions with null field provenance, populate selected-section metadata, and retain label identity.
- E3 designer/tooling fractional layout geometry note — Studio host report/label layout JSON now has regression coverage proving fractional section VPOS/HEIGHT and fractional live/deleted object HPOS/VPOS/WIDTH/HEIGHT values use integer portions consistently for selected-object and preview/deleted-preview geometry while preserving counts and label identity.
- E3 designer/tooling missing layout geometry schema note — Studio host report/label layout JSON now has regression coverage proving FRX/LBX section/object rows without HPOS/VPOS/WIDTH/HEIGHT columns keep inspection non-failing, default selected-object and preview/deleted-preview geometry to zero-origin zero-size bounds, serialize selected-object geometry field provenance as null, and retain label identity.
- E3 designer/tooling missing classification schema note — Studio host report/label layout JSON now has regression coverage proving FRX/LBX rows without OBJTYPE/OBJCODE columns keep inspection non-failing, avoid inferring root settings, sections, layout objects, or preview bounds from unrelated rows, degrade explicit record selection to no selected report metadata, and retain label identity.
- E3 designer/tooling blank stable report-selection JSON guard note — Studio host report/label stable selector resolution now has regression coverage proving whitespace-only `--unique-id` requests are treated as no stable selector, do not match blank stored FRX/LBX `UNIQUEID` fields, keep inspection non-failing, expose explicit no-selection metadata, and retain label identity.
- E3 designer/tooling missing stable report-selection schema note — Studio host report/label stable selector resolution now has regression coverage proving FRX/LBX tables without a `UNIQUEID` field keep `--unique-id` inspection non-failing, expose explicit no-selection metadata, preserve live section/settings/object counts, and retain label identity without arbitrary record selection.
- E3 designer/tooling deep explicit report-record selection note — Studio host report/label `--record` selection now parses through the requested record instead of stopping at the default preview window, with regression coverage proving deep FRX/LBX layout object, section, and root settings records can populate selected JSON by explicit record index while unrelated selected surfaces stay false/null.
- E3 designer/tooling deep stable report-selection JSON note — Studio host report/label stable `--unique-id` selection now loads the full FRX/LBX table for selector resolution instead of only the default preview window, with regression coverage proving deep layout object, section, and root settings rows beyond the first eight records can still populate the matching selected-object, selected-section, or selected-settings JSON while unrelated selected surfaces stay false/null.
- E3 designer/tooling normalized stable report-selection JSON note — Studio host report/label stable selector resolution now has regression coverage proving padded stored FRX/LBX `UNIQUEID` values can be selected by trimmed case-varied `--unique-id` requests across layout object, section, and root settings rows, with the selected object/section/settings JSON populated and unrelated selected surfaces kept false/null.
- E3 designer/tooling record/stable selector precedence note — Studio host report/label JSON now has regression coverage proving explicit FRX/LBX `--record` selections remain authoritative when a conflicting `--unique-id` is also supplied, so record-selected section/settings rows stay selected and the conflicting selected-object surfaces remain false/null.
- E3 designer/tooling missing stable report-selection JSON note — Studio host JSON now has regression coverage proving missing FRX/LBX stable unique-id selectors keep report/label inspection non-failing, expose explicit no-selection metadata, clear selected object/section/settings/containing-section JSON to false/null, preserve live/deleted layout counts, and retain label identity without leaking stale selection data.
- E3 designer/tooling stable-selector deleted summary report-object selection note — Studio host JSON now has regression coverage proving deleted FRX/LBX label objects inside summary-section geometry can be selected by stable unique id with selected-object availability/kind, deleted-object metadata and geometry, live/deleted section and object counts, null selected section/settings metadata, null containing-section metadata, and label identity preserved.
- E3 designer/tooling stable-selector summary report-object selection note — Studio host JSON now has regression coverage proving FRX/LBX label objects inside summary sections can be selected by stable unique id with selected-object availability/kind, summary containing-section metadata, section-relative geometry, live/deleted section and object counts, null selected section/settings metadata, and label identity preserved.
- E3 designer/tooling stable-selector deleted column-header report-object selection note — Studio host JSON now has regression coverage proving deleted FRX/LBX label objects inside column-header geometry can be selected by stable unique id with selected-object availability/kind, deleted-object metadata and geometry, live/deleted section and object counts, null selected section/settings metadata, null containing-section metadata, and label identity preserved.
- E3 designer/tooling stable-selector deleted column-footer report-object selection note — Studio host JSON now has regression coverage proving deleted FRX/LBX label objects inside column-footer geometry can be selected by stable unique id with selected-object availability/kind, deleted-object metadata and geometry, live/deleted section and object counts, null selected section/settings metadata, null containing-section metadata, and label identity preserved.
- E3 designer/tooling stable-selector group-header report-object selection note — Studio host JSON now has regression coverage proving FRX/LBX label objects inside group-header sections can be selected by stable unique id with selected-object availability/kind, group-header containing-section metadata, expression provenance, section-relative geometry, live/deleted section and object counts, null selected section/settings metadata, and label identity preserved.
- E3 designer/tooling stable-selector group-footer report-object selection note — Studio host JSON now has regression coverage proving FRX/LBX label objects inside group-footer sections can be selected by stable unique id with selected-object availability/kind, group-footer containing-section metadata, expression provenance, section-relative geometry, live/deleted section and object counts, null selected section/settings metadata, and label identity preserved.
- E3 designer/tooling stable-selector deleted group-header report-object selection note — Studio host JSON now has regression coverage proving deleted FRX/LBX label objects inside group-header geometry can be selected by stable unique id with selected-object availability/kind, deleted-object metadata and geometry, live/deleted section and object counts, null selected section/settings metadata, null containing-section metadata, and label identity preserved.
- E3 designer/tooling stable-selector deleted group-footer report-object selection note — Studio host JSON now has regression coverage proving deleted FRX/LBX label objects inside group-footer geometry can be selected by stable unique id with selected-object availability/kind, deleted-object metadata and geometry, live/deleted section and object counts, null selected section/settings metadata, null containing-section metadata, and label identity preserved.
- E3 designer/tooling stable-selector summary report-section selection note — Studio host JSON now has regression coverage proving FRX/LBX summary sections can be selected by stable unique id with selected-section availability/kind, summary band metadata, sibling detail metadata, live/deleted section counts, null selected object/settings metadata, and label identity preserved.
- E3 designer/tooling stable-selector deleted summary report-section selection note — Studio host JSON now has regression coverage proving deleted FRX/LBX summary sections can be selected by stable unique id with selected-section availability/kind, deleted summary band metadata, live sibling detail metadata, live/deleted section counts, null selected object/settings metadata, and label identity preserved.
- E3 designer/tooling stable-selector deleted page-footer report-object selection note — Studio host JSON now has regression coverage proving deleted FRX/LBX label objects inside page-footer geometry can be selected by stable unique id with selected-object availability/kind, deleted-object metadata and geometry, live/deleted section and object counts, null selected section/settings metadata, null containing-section metadata, and label identity preserved.
- E3 designer/tooling stable-selector deleted title-band report-object selection note — Studio host JSON now has regression coverage proving deleted FRX/LBX label objects inside title-band geometry can be selected by stable unique id with selected-object availability/kind, deleted-object metadata and geometry, live/deleted section and object counts, null selected section/settings metadata, null containing-section metadata, and label identity preserved.
- E3 designer/tooling stable-selector column-footer report-object selection note — Studio host JSON now has regression coverage proving FRX/LBX label objects inside column-footer sections can be selected by stable unique id with selected-object availability/kind, column-footer containing-section metadata, section-relative geometry, live/deleted section and object counts, null selected section/settings metadata, and label identity preserved.
- E3 designer/tooling stable-selector column-header report-object selection note — Studio host JSON now has regression coverage proving FRX/LBX label objects inside column-header sections can be selected by stable unique id with selected-object availability/kind, column-header containing-section metadata, section-relative geometry, live/deleted section and object counts, null selected section/settings metadata, and label identity preserved.
- E3 designer/tooling stable-selector page-footer report-object selection note — Studio host JSON now has regression coverage proving FRX/LBX label objects inside page-footer sections can be selected by stable unique id with selected-object availability/kind, page-footer containing-section metadata, section-relative geometry, live/deleted section and object counts, null selected section/settings metadata, and label identity preserved.
- E3 designer/tooling stable-selector title-band report-object selection note — Studio host JSON now has regression coverage proving FRX/LBX label objects inside title sections can be selected by stable unique id with selected-object availability/kind, title containing-section metadata, section-relative geometry, live/deleted section and object counts, null selected section/settings metadata, and label identity preserved.
- E3 designer/tooling stable-selector deleted column-footer report-section selection note — Studio host JSON now has regression coverage proving deleted column-footer FRX/LBX sections can be selected by stable unique id with selected-section availability/kind, deleted column-footer band metadata, live sibling column-header/detail metadata, live/deleted section counts, null selected object/settings metadata, and label identity preserved.
- E3 designer/tooling stable-selector deleted column-header report-section selection note — Studio host JSON now has regression coverage proving deleted column-header FRX/LBX sections can be selected by stable unique id with selected-section availability/kind, deleted column-header band metadata, live sibling detail/column-footer metadata, live/deleted section counts, null selected object/settings metadata, and label identity preserved.
- E3 designer/tooling stable-selector deleted page-footer report-section selection note — Studio host JSON now has regression coverage proving deleted page-footer FRX/LBX sections can be selected by stable unique id with selected-section availability/kind, deleted page-footer band metadata, live sibling title/detail metadata, live/deleted section counts, null selected object/settings metadata, and label identity preserved.
- E3 designer/tooling stable-selector deleted title report-section selection note — Studio host JSON now has regression coverage proving deleted title FRX/LBX sections can be selected by stable unique id with selected-section availability/kind, deleted title band metadata, live sibling detail/page-footer metadata, live/deleted section counts, null selected object/settings metadata, and label identity preserved.
- E3 designer/tooling stable-selector column-footer report-section selection note — Studio host JSON now has regression coverage proving column-footer FRX/LBX sections can be selected by stable unique id with selected-section availability/kind, column-footer band metadata, live sibling column-header/detail metadata, live/deleted section counts, null selected object/settings metadata, and label identity preserved.
- E3 designer/tooling stable-selector column-header report-section selection note — Studio host JSON now has regression coverage proving column-header FRX/LBX sections can be selected by stable unique id with selected-section availability/kind, column-header band metadata, live sibling detail/column-footer metadata, live/deleted section counts, null selected object/settings metadata, and label identity preserved.
- E3 designer/tooling stable-selector page-footer report-section selection note — Studio host JSON now has regression coverage proving page-footer FRX/LBX sections can be selected by stable unique id with selected-section availability/kind, page-footer band metadata, live sibling title/detail metadata, live/deleted section counts, null selected object/settings metadata, and label identity preserved.
- E3 designer/tooling stable-selector title report-section selection note — Studio host JSON now has regression coverage proving title FRX/LBX sections can be selected by stable unique id with selected-section availability/kind, title band metadata, live sibling detail/page-footer metadata, live/deleted section counts, null selected object/settings metadata, and label identity preserved.
- E3 designer/tooling stable-selector deleted orphaned detail report-object selection note — Studio host JSON now has regression coverage proving deleted detail FRX/LBX label objects whose containing detail section is also deleted can be selected by stable unique id with selected-object availability/kind, expression provenance, geometry, live/deleted section and object counts, null selected section/settings metadata, null containing-section metadata, sibling page-header metadata, and label identity preserved.
- E3 designer/tooling stable-selector orphaned detail report-object selection note — Studio host JSON now has regression coverage proving live detail FRX/LBX field objects whose containing detail section is deleted can be selected by stable unique id with selected-object availability/kind, expression provenance, geometry, live/unplaced/deleted object counts, null selected section/settings metadata, null containing-section metadata, sibling page-header metadata, and label identity preserved.
- E3 designer/tooling stable-selector orphaned page-header report-object selection note — Studio host JSON now has regression coverage proving live page-header FRX/LBX label objects whose containing page-header section is deleted can be selected by stable unique id with selected-object availability/kind, expression provenance, geometry, live/unplaced/deleted object counts, null selected section/settings metadata, null containing-section metadata, and label identity preserved.
- E3 designer/tooling stable-selector deleted page-header report-object selection note — Studio host JSON now has regression coverage proving deleted page-header FRX/LBX label objects can be selected by stable unique id with selected-object availability/kind, expression provenance, geometry, live/deleted/placed object counts, null selected section/settings metadata, null containing-section metadata, and label identity preserved.
- E3 designer/tooling stable-selector deleted group-footer report-section selection note — Studio host JSON now has regression coverage proving deleted group-footer FRX/LBX sections can be selected by stable unique id with selected-section availability/kind, deleted group-footer band metadata, expression provenance, live/deleted section counts, sibling group-header/detail metadata, null selected object/settings metadata, and label identity preserved.
- E3 designer/tooling stable-selector deleted group-header report-section selection note — Studio host JSON now has regression coverage proving deleted group-header FRX/LBX sections can be selected by stable unique id with selected-section availability/kind, deleted group-header band metadata, expression provenance, live/deleted section counts, sibling detail/footer metadata, null selected object/settings metadata, and label identity preserved.
- E3 designer/tooling stable-selector group-footer report-section selection note — Studio host JSON now has regression coverage proving live group-footer FRX/LBX sections can be selected by stable unique id with selected-section availability/kind, group-footer band metadata, expression provenance, sibling group-header/detail section counts, null selected object/settings metadata, and label identity preserved.
- E3 designer/tooling stable-selector group-header report-section selection note — Studio host JSON now has regression coverage proving live group-header FRX/LBX sections can be selected by stable unique id with selected-section availability/kind, group-header band metadata, expression provenance, sibling detail/footer section counts, null selected object/settings metadata, and label identity preserved.
- E3 designer/tooling stable-selector deleted page-header report-section selection note — Studio host JSON now has regression coverage proving deleted page-header FRX/LBX sections can be selected by stable unique id with selected-section availability/kind, deleted page-header band metadata, live/deleted section counts, unplaced object accounting for former section members, null selected object/settings metadata, and label identity preserved.
- E3 designer/tooling stable-selector page-header report-section selection note — Studio host JSON now has regression coverage proving live page-header FRX/LBX sections can be selected by stable unique id with selected-section availability/kind, page-header band metadata, section object membership, live/deleted section and object counts, null selected object/settings metadata, and label identity preserved.
- E3 designer/tooling stable-selector page-header report-object selection note — Studio host JSON now has regression coverage proving live page-header FRX/LBX layout objects can be selected by stable unique id with selected-object availability/kind, label expression/provenance, page-header containing-section metadata, section-relative geometry, label identity, and live/deleted object counts preserved.
- E3 designer/tooling stable-selector deleted unplaced report-object selection note — Studio host JSON now has regression coverage proving deleted FRX/LBX layout objects can be moved outside section bounds and selected by stable unique id with selected-object availability/kind, live/deleted/unplaced object counts, deleted-unplaced accounting, null containing-section metadata, label identity, geometry, and provenance preserved.
- E3 designer/tooling stable-selector unplaced report-object selection note — Studio host JSON now has regression coverage proving live unplaced FRX/LBX layout objects can be selected by stable unique id with selected-object availability/kind, live/deleted/unplaced object counts, null containing-section metadata, label identity, geometry, and provenance preserved.
- E3 designer/tooling stable-selector report-object selection note — Studio host JSON now has regression coverage proving live FRX/LBX layout objects and deleted FRX/LBX label objects can be selected by stable unique id with selected-object availability/kind, live/deleted object counts, live containing-section metadata, deleted-object null containing-section metadata, label identity, geometry, and provenance preserved.
- E3 designer/tooling stable-selector report-section selection note — Studio host JSON now has regression coverage proving live and deleted FRX/LBX sections can be selected by stable unique id with selected-section availability/kind, live/deleted section counts, unplaced object accounting, null settings/object selections, label identity, and section metadata preserved.
- E3 designer/tooling stable-selector report root-settings selection note — Studio host JSON now has regression coverage proving live and deleted root FRX/LBX settings can be selected by stable unique id with selected-settings availability/kind, live/deleted setting counts, page setup state, null section/object selections, and setting provenance preserved.
- E3 designer/tooling stable-selector deleted report root-settings restore note — Studio host JSON now has regression coverage proving deleted root FRX/LBX settings can be restored by stable unique id with the DBF deleted flag cleared, live setting/page setup summaries restored, deleted setting counts cleared, and selected-settings metadata rehydrated.
- E3 designer/tooling stable-selector report root-settings delete note — Studio host JSON now has regression coverage proving root FRX/LBX settings can be deleted by stable unique id with the DBF deleted flag set, live setting/page setup summaries cleared, and deleted plus selected deleted-settings metadata exposed.
- E3 designer/tooling missing root OBJCODE schema note — Studio host JSON now has regression coverage proving FRX/LBX root/settings rows with valid OBJTYPE but no OBJCODE field keep inspection non-failing, preserve EXPR-derived grid/column settings and direct page setup fields with provenance, populate selected-settings JSON for live/deleted explicit record selection, and retain label identity.
- E3 designer/tooling missing object OBJCODE schema note — Studio host JSON now has regression coverage proving FRX/LBX object rows with valid OBJTYPE but no OBJCODE field keep inspection non-failing, preserve OBJTYPE-derived field/label kinds, serialize default object-code metadata with null provenance, preserve unplaced live/deleted object accounting and selected-object JSON, and retain label identity.
- E3 designer/tooling missing section OBJCODE schema note — Studio host JSON now has regression coverage proving FRX/LBX section rows with OBJTYPE=9 but no OBJCODE field keep inspection non-failing, default to Title band metadata with null object-code/title/band-kind provenance, preserve geometry and selected-section JSON, and retain label identity.
- E3 designer/tooling missing section geometry schema note — Studio host JSON now has regression coverage proving FRX/LBX section rows without VPOS/HEIGHT fields keep inspection non-failing, preserve live/deleted band and expression metadata, default selected-section geometry to zero with null top/height field provenance, and retain label identity.
- E3 designer/tooling missing object title schema note — Studio host JSON now has regression coverage proving FRX/LBX layout object rows without NAME, EXPR, or UNIQUEID fields keep inspection non-failing, synthesize `Record N` titles with null title/expression provenance, preserve live/deleted object geometry, retain selected-object metadata, preserve live containing-section metadata, and keep deleted selected-object containing-section metadata false/null.
- E3 designer/tooling missing object EXPR schema note — Studio host JSON now has regression coverage proving FRX/LBX layout object rows without an EXPR column keep inspection non-failing, preserve live/deleted object metadata and geometry, fall back to UNIQUEID titles, serialize empty expressions with null field provenance, retain selected-object metadata, preserve live containing-section metadata, and keep deleted selected-object containing-section metadata false/null.
- E3 designer/tooling stable-selector report-section delete note — Studio host JSON now has regression coverage proving live FRX/LBX sections can be deleted by stable unique id with the DBF deleted flag set, live/deleted section counts refreshed, former section objects moved to unplaced membership, and selected deleted-section metadata exposed.
- E3 designer/tooling stable-selector deleted report-section restore note — Studio host JSON now has regression coverage proving deleted FRX/LBX sections can be restored by stable unique id with the DBF deleted flag cleared, live/deleted section counts refreshed, formerly unplaced section objects reattached, and selected-section metadata rehydrated.
- E3 designer/tooling stable-selector edited deleted report-layout unplaced restore note — Studio host JSON now has regression coverage proving deleted FRX/LBX layout objects can be edited into out-of-section geometry and restored by stable unique id with the DBF deleted flag cleared, edited unplaced geometry preserved, live preview bounds/counts refreshed, and selected containing-section metadata unavailable/null.
- E3 designer/tooling stable-selector edited deleted report-layout restore note — Studio host JSON now has regression coverage proving deleted FRX/LBX layout objects can be edited and restored by stable unique id with the DBF deleted flag cleared, edited geometry preserved, and live selected-object section metadata rehydrated.
- E3 designer/tooling stable-selector deleted report-layout top-position clear note — Studio host JSON now has regression coverage proving deleted FRX/LBX layout object VPOS fields can be cleared by stable unique id through generic property clears with the DBF deleted flag preserved and stale deleted-object/selected-object top/bottom metadata removed.
- E3 designer/tooling stable-selector deleted report-layout top-position update note — Studio host JSON now has regression coverage proving deleted FRX/LBX layout object VPOS fields can be updated by stable unique id through generic property edits with the DBF deleted flag preserved and deleted-object/selected-object top/bottom metadata refreshed.
- E3 designer/tooling stable-selector deleted report-layout height clear note — Studio host JSON now has regression coverage proving deleted FRX/LBX layout object HEIGHT fields can be cleared by stable unique id through generic property clears with the DBF deleted flag preserved and stale deleted-object/selected-object height/bottom metadata removed.
- E3 designer/tooling stable-selector deleted report-layout height update note — Studio host JSON now has regression coverage proving deleted FRX/LBX layout object HEIGHT fields can be updated by stable unique id through generic property edits with the DBF deleted flag preserved and deleted-object/selected-object height/bottom metadata refreshed.
- E3 designer/tooling stable-selector deleted report-layout left-position clear note — Studio host JSON now has regression coverage proving deleted FRX/LBX layout object HPOS fields can be cleared by stable unique id through generic property clears with the DBF deleted flag preserved and stale deleted-object/selected-object left/right metadata removed.
- E3 designer/tooling stable-selector deleted report-layout left-position update note — Studio host JSON now has regression coverage proving deleted FRX/LBX layout object HPOS fields can be updated by stable unique id through generic property edits with the DBF deleted flag preserved and deleted-object/selected-object left/right metadata refreshed.
- E3 designer/tooling stable-selector deleted report-layout width clear note — Studio host JSON now has regression coverage proving deleted FRX/LBX layout object WIDTH fields can be cleared by stable unique id through generic property clears with the DBF deleted flag preserved and stale deleted-object/selected-object width/right metadata removed.
- E3 designer/tooling stable-selector deleted report-layout width update note — Studio host JSON now has regression coverage proving deleted FRX/LBX layout object WIDTH fields can be updated by stable unique id through generic property edits with the DBF deleted flag preserved and deleted-object/selected-object width/right metadata refreshed.
- E3 designer/tooling stable-selector report-layout top-position clear note — Studio host JSON now has regression coverage proving live FRX/LBX layout object VPOS fields can be cleared by stable unique id through generic property clears with blanked direct fields, refreshed selected-object top/bottom metadata, and restored containing-section metadata.
- E3 designer/tooling stable-selector report-layout top-position update note — Studio host JSON now has regression coverage proving live FRX/LBX layout object VPOS fields can be updated by stable unique id through generic property edits with refreshed preview top/height bounds, selected-object top/bottom metadata, and placed/unplaced counts.
- E3 designer/tooling stable-selector report-layout height clear note — Studio host JSON now has regression coverage proving live FRX/LBX layout object HEIGHT fields can be cleared by stable unique id through generic property clears with blanked direct fields and selected-object height/bottom metadata while removing stale geometry.
- E3 designer/tooling stable-selector report-layout height update note — Studio host JSON now has regression coverage proving live FRX/LBX layout object HEIGHT fields can be updated by stable unique id through generic property edits with refreshed preview bottom/height bounds and selected-object height/bottom metadata while preserving containing-section metadata.
- E3 designer/tooling stable-selector report-layout left-position clear note — Studio host JSON now has regression coverage proving live FRX/LBX layout object HPOS fields can be cleared by stable unique id through generic property clears with blanked direct fields, refreshed preview left/width bounds, and selected-object left/right-edge metadata while removing stale geometry.
- E3 designer/tooling stable-selector report-layout left-position update note — Studio host JSON now has regression coverage proving live FRX/LBX layout object HPOS fields can be updated by stable unique id through generic property edits with refreshed preview left/width bounds and selected-object left/right-edge metadata while preserving containing-section metadata.
- E3 designer/tooling stable-selector report-layout width clear note — Studio host JSON now has regression coverage proving live FRX/LBX layout object WIDTH fields can be cleared by stable unique id through generic property clears with refreshed preview bounds and selected-object width/right-edge metadata while removing stale geometry.
- E3 designer/tooling stable-selector report-layout width update note — Studio host JSON now has regression coverage proving live FRX/LBX layout object WIDTH fields can be updated by stable unique id through generic property edits with refreshed preview bounds and selected-object width/right-edge metadata while preserving containing-section metadata.
- E3 designer/tooling stable-selector report-layout unplacement-transition note — Studio host JSON now has regression coverage proving section-contained live FRX/LBX layout objects can move out of all live sections by stable unique id through generic VPOS edits with placed/unplaced counts refreshed and selected-object containing-section metadata cleared/null.
- E3 designer/tooling stable-selector report-layout placement-transition note — Studio host JSON now has regression coverage proving initially unplaced live FRX/LBX layout objects can move into live sections by stable unique id through generic VPOS edits with placed/unplaced counts refreshed and selected-object containing-section metadata pointing at the moved object.
- E3 designer/tooling live-edited unplaced report-layout object reorder note — Studio host JSON now has regression coverage proving live FRX/LBX layout objects edited outside section bands can be physically reordered with edited HPOS/VPOS/HEIGHT fields preserved, selected reordered-object JSON refreshed, and selected containing-section availability/object JSON kept false/null instead of fabricating section membership.
- E3 designer/tooling stable-selector report-layout object font metadata clear note — Studio host JSON now has regression coverage proving live FRX/LBX layout object FONTFACE memos can be cleared by stable unique id without a record selector with stale font highlight metadata removed and refreshed selected-object highlight JSON pointing at the edited object with containing-section metadata.
- E3 designer/tooling stable-selector report-layout object font metadata update note — Studio host JSON now has regression coverage proving live FRX/LBX layout object FONTFACE memos can be updated by stable unique id without a record selector with the font metadata persisted and refreshed selected-object highlight JSON pointing at the edited object with containing-section metadata.
- E3 designer/tooling stable-selector report-layout object expression clear note — Studio host JSON now has regression coverage proving live FRX/LBX layout object EXPR memos can be cleared by stable unique id without a record selector with the expression blanked and refreshed selected-object JSON pointing at the cleared object with containing-section metadata.
- E3 designer/tooling stable-selector report-layout object expression update note — Studio host JSON now has regression coverage proving live FRX/LBX layout object EXPR memos can be updated by stable unique id without a record selector with the edited expression persisted and refreshed selected-object JSON pointing at the updated object with containing-section metadata.
- E3 designer/tooling live-edited report-layout object distribution note — Studio host JSON now has regression coverage proving live FRX/LBX layout objects edited through host geometry properties can be horizontally distributed by stable ids without a record selector with computed HPOS persisted, edited WIDTH/HEIGHT fields preserved, and refreshed selected-object JSON pointing at the distributed object with containing-section metadata.
- E3 designer/tooling live-edited report-layout object nudge note — Studio host JSON now has regression coverage proving live FRX/LBX layout objects edited through host geometry properties can be nudged by stable ids without a record selector with delta-adjusted HPOS/VPOS persisted, edited WIDTH/HEIGHT fields preserved, and refreshed selected-object JSON pointing at the nudged object with containing-section metadata.
- E3 designer/tooling live-edited report-layout object snap note — Studio host JSON now has regression coverage proving live FRX/LBX layout objects edited through host geometry properties can be snapped to grid by stable ids without a record selector with rounded HPOS/VPOS persisted, edited WIDTH/HEIGHT fields preserved, and refreshed selected-object JSON pointing at the snapped object with containing-section metadata.
- E3 designer/tooling live-edited report-layout object resize note — Studio host JSON now has regression coverage proving live FRX/LBX layout objects edited through host geometry properties can be resized by stable ids without a record selector with edited HPOS preserved, anchor WIDTH/HEIGHT dimensions applied, and refreshed selected-object JSON pointing at the resized object with containing-section metadata.
- E3 designer/tooling live-edited report-layout object align note — Studio host JSON now has regression coverage proving live FRX/LBX layout objects edited through host geometry properties can be aligned by stable ids without a record selector with edited HPOS/WIDTH/HEIGHT fields preserved and refreshed selected-object JSON pointing at the aligned object with containing-section metadata.
- E3 designer/tooling live-edited report-layout object reorder note — Studio host JSON now has regression coverage proving live FRX/LBX layout objects edited through host geometry properties can be physically reordered with edited HPOS/WIDTH/HEIGHT fields preserved and refreshed selected-object JSON pointing at the reordered object with containing-section metadata.
- E3 designer/tooling live-edited unplaced report-layout object rename note — Studio host JSON now has regression coverage proving live FRX/LBX layout objects edited outside section bands can be renamed with edited HPOS/VPOS/HEIGHT fields preserved, selected renamed-object JSON refreshed, and selected containing-section availability/object JSON kept false/null instead of fabricating section membership.
- E3 designer/tooling live-edited report-layout object rename note — Studio host JSON now has regression coverage proving live FRX/LBX layout objects edited through host geometry properties can be renamed with edited HPOS/WIDTH/HEIGHT fields preserved and refreshed selected-object JSON pointing at the renamed identity with containing-section metadata.
- E3 designer/tooling live-edited unplaced report-layout object duplicate note — Studio host JSON now has regression coverage proving live FRX/LBX layout objects edited outside section bands can be duplicated with edited HPOS/VPOS/HEIGHT fields preserved, selected duplicate JSON refreshed, and selected containing-section availability/object JSON kept false/null instead of fabricating section membership.
- E3 designer/tooling live-edited report-layout object duplicate note — Studio host JSON now has regression coverage proving live FRX/LBX layout objects edited through host geometry properties can be duplicated with edited HPOS/WIDTH/HEIGHT fields preserved and refreshed selected-object JSON pointing at the duplicate with containing-section metadata.
- E3 designer/tooling live-edited unplaced deleted report-layout object restore note — Studio host JSON now has regression coverage proving live FRX/LBX layout objects edited outside section bands, deleted, and restored come back as live unplaced objects with edited geometry preserved, preview/unplaced accounting refreshed, and selected containing-section metadata unavailable/null.
- E3 designer/tooling live-edited deleted report-layout object restore note — Studio host JSON now has regression coverage proving live FRX/LBX layout objects edited through host geometry properties, deleted, and restored preserve edited geometry fields and rehydrate selected live containing-section metadata with section-relative geometry.
- E3 designer/tooling edited unplaced report-layout object delete note — Studio host JSON now has regression coverage proving live FRX/LBX layout objects edited into out-of-section geometry can then be deleted while preserving edited geometry fields in deleted preview bounds, deleted placed/unplaced accounting, `deletedObjects`, and `selectedReportObject` JSON without fabricating containing-section metadata.
- E3 designer/tooling edited report-layout object delete note — Studio host JSON now has regression coverage proving live FRX/LBX layout objects edited through host geometry properties can then be deleted while preserving edited geometry fields in `deletedObjects` and `selectedReportObject` JSON and keeping selected containing-section metadata unavailable/null.
- E3 designer/tooling edited deleted report-layout object unplaced restore note — Studio host JSON now has regression coverage proving deleted FRX/LBX layout objects edited outside live section bands restore as live unplaced objects, preserve edited geometry, expand preview bounds, update unplaced accounting, and keep selected containing-section metadata unavailable/null.
- E3 designer/tooling edited deleted report-layout object restore note — Studio host JSON now has regression coverage proving deleted FRX/LBX layout objects can receive geometry edits while deleted, restore to live DBF state with edited geometry preserved, leave `deletedObjects`, and rehydrate selected live containing-section metadata with section object indexes/counts.
- E3 designer/tooling deleted report-layout object top-position clear note — Studio host `--clear-property --record <deleted-layout-object> --property-name VPOS --json` now has regression coverage proving FRX/LBX deleted layout-object top-position clears blank the direct field, refresh deleted-object and selected deleted-object top/bottom-edge metadata, and keep containing-section metadata unavailable/null instead of fabricating live section membership.
- E3 designer/tooling deleted report-layout object top-position edit note — Studio host `--set-property --record <deleted-layout-object> --property-name VPOS --property-value <n> --json` now has regression coverage proving FRX/LBX deleted layout-object top-position edits persist, refresh deleted-object and selected deleted-object top/bottom-edge metadata, and keep containing-section metadata unavailable/null instead of fabricating live section membership.
- E3 designer/tooling deleted report-layout object height clear note — Studio host `--clear-property --record <deleted-layout-object> --property-name HEIGHT --json` now has regression coverage proving FRX/LBX deleted layout-object height clears blank the direct field, refresh deleted-object and selected deleted-object height/bottom-edge metadata, and keep containing-section metadata unavailable/null instead of fabricating live section membership.
- E3 designer/tooling deleted report-layout object height edit note — Studio host `--set-property --record <deleted-layout-object> --property-name HEIGHT --property-value <n> --json` now has regression coverage proving FRX/LBX deleted layout-object height edits persist, refresh deleted-object and selected deleted-object height/bottom-edge metadata, and keep containing-section metadata unavailable/null instead of fabricating live section membership.
- E3 designer/tooling deleted report-layout object left-position clear note — Studio host `--clear-property --record <deleted-layout-object> --property-name HPOS --json` now has regression coverage proving FRX/LBX deleted layout-object left-position clears blank the direct field, refresh deleted-object and selected deleted-object left/right-edge metadata, and keep containing-section metadata unavailable/null instead of fabricating live section membership.
- E3 designer/tooling deleted report-layout object left-position note — Studio host `--set-property --record <deleted-layout-object> --property-name HPOS --property-value <n> --json` now has regression coverage proving FRX/LBX deleted layout-object left-position edits persist, refresh deleted-object and selected deleted-object left/right-edge metadata, and keep containing-section metadata unavailable/null instead of fabricating live section membership.
- E3 designer/tooling report-layout top preview-bounds note — Studio host `--set-property --record <object> --property-name VPOS --property-value <above-section-band> --json` now has regression coverage proving FRX/LBX vertical-position edits can move an object above all live section bands and refreshed `reportLayout` JSON updates selected-object top/bottom metadata, document preview top/height bounds, and unplaced selected-object metadata.
- E3 designer/tooling report-layout height preview-bounds note — Studio host `--set-property --record <object> --property-name HEIGHT --property-value <height> --json` now has regression coverage proving FRX/LBX height edits update selected-object height/bottom-edge metadata and document preview bottom/height bounds while preserving section membership and placed counts.
- E3 designer/tooling report-layout left preview-bounds note — Studio host `--set-property --record <object> --property-name HPOS --property-value <left> --json` now has regression coverage proving FRX/LBX horizontal-position edits update selected-object left/right-edge metadata and document preview left/width bounds while preserving section membership and placed counts.
- E3 designer/tooling report-layout width preview-bounds note — Studio host `--set-property --record <object> --property-name WIDTH --property-value <width> --json` now has regression coverage proving FRX/LBX width edits update selected-object width/right-edge metadata and document preview bounds while preserving section membership and placed counts.
- E3 designer/tooling report-layout unplacement-transition note — Studio host `--set-property --record <object> --property-name VPOS --property-value <outside-section-band> --json` now has regression coverage proving FRX/LBX position edits can move a section-contained object outside all live section bands and refreshed `reportLayout` JSON updates placed/unplaced counts, clears selected containing-section availability, and serializes unplaced selected-object metadata.
- E3 designer/tooling report-layout placement-transition note — Studio host `--set-property --record <object> --property-name VPOS --property-value <section-top> --json` now has regression coverage proving FRX/LBX position edits can move an initially unplaced object into a live section band and refreshed `reportLayout` JSON updates placed/unplaced counts, selected object containing-section metadata, section-relative coordinates, and section object counts.
- E3 designer/tooling report-layout object-font editing note — Studio host `--set-property --record <object> --property-name FONTFACE --property-value <font> --json` now has regression coverage proving FRX/LBX object font memo edits persist through the generic property-edit path and refreshed `reportLayout` JSON updates selected-object highlight metadata while preserving object selection kind and containing-section metadata.
- E3 designer/tooling report-layout object-expression editing note — Studio host `--set-property --record <object> --property-name EXPR --property-value <expr> --json` now has regression coverage proving FRX/LBX object expression memo edits persist through the generic property-edit path and refreshed `reportLayout` JSON updates selected-object expression, title, expression provenance, object selection kind, and containing-section metadata.
- E3 designer/tooling report-layout column-setup editing note — Studio host `--set-property --record 0 --property-name EXPR --property-value <column setup memo> --json` now has regression coverage proving FRX/LBX `COLS`/`COLWIDTH`/`COLSPACING` memo edits persist through the generic property-edit path and refreshed `reportLayout` JSON updates column setup values plus setting provenance without fabricating page setup values.
- E3 designer/tooling report-layout settings-memo editing note — Studio host `--set-property --record 0 --property-name EXPR --property-value <settings memo> --json` now has regression coverage proving FRX/LBX settings memo edits persist through the generic property-edit path and refreshed `reportLayout` JSON updates page setup values plus memo/field setting provenance.
- E3 designer/tooling report-layout section-top editing note — Studio host `--set-property --record <section> --property-name VPOS --property-value <n> --json` now has regression coverage proving FRX/LBX section top edits persist through the generic property-edit path and refreshed `reportLayout` JSON updates section top, bottom edge, section-relative object coordinates, and membership.
- E3 designer/tooling report-layout section-height editing note — Studio host `--set-property --record <section> --property-name HEIGHT --property-value <n> --json` now has regression coverage proving FRX/LBX section height edits persist through the generic property-edit path and refreshed `reportLayout` JSON updates section height, bottom edge, section-height total, and object membership.
- E3 designer/tooling report-layout deleted-preview-bounds note — Studio host `--json` now exposes compact non-mutating report/label deleted preview bounds for `.frx` and `.lbx` assets through `StudioReportLayoutSnapshot`, deriving the bounds from deleted sections and deleted objects while preserving live preview bounds and detailed deleted payloads.
- E3 designer/tooling report-layout deleted-placement summary note — Studio host `--json` now exposes compact non-mutating report/label deleted placed/unplaced counts for `.frx` and `.lbx` assets through `StudioReportLayoutSnapshot`, deriving the split from deleted object geometry against live and deleted section bands while preserving detailed object payloads.
- E3 designer/tooling report-layout placed-object summary note — Studio host `--json` now exposes compact non-mutating report/label placed-object counts for `.frx` and `.lbx` assets through `StudioReportLayoutSnapshot`, deriving the summary from live objects assigned to sections while preserving detailed section/object/settings payloads.
- E3 designer/tooling report-layout section-height summary note — Studio host `--json` now exposes compact non-mutating report/label section height totals for live and deleted sections for `.frx` and `.lbx` assets through `StudioReportLayoutSnapshot`, deriving the totals from existing section snapshots while preserving detailed section/object/settings payloads.
- E3 designer/tooling report-layout section-kind summary note — Studio host `--json` now exposes compact non-mutating report/label section band-kind count buckets for live and deleted sections for `.frx` and `.lbx` assets through `StudioReportLayoutSnapshot`, deriving the summaries from existing section snapshots while preserving detailed section/object/settings payloads.
- E3 designer/tooling report-layout object-kind summary note — Studio host `--json` now exposes compact non-mutating report/label object-kind count buckets for live objects, live unplaced objects, and deleted objects for `.frx` and `.lbx` assets through `StudioReportLayoutSnapshot`, deriving the summaries from existing layout object snapshots while preserving detailed section/object/settings payloads.
- E3 designer/tooling report-layout page setup note — Studio host `--json` now exposes compact non-mutating report/label page setup summary fields for orientation, paper size, top/bottom margins, and vertical/horizontal grid spacing for `.frx` and `.lbx` assets through `StudioReportLayoutSnapshot`, deriving the summary from live settings while preserving the provenance-rich settings arrays.
- E3 designer/tooling report-layout column setup note — Studio host `--json` now exposes compact non-mutating report/label column setup summary fields for column count, column width, and column spacing for `.frx` and `.lbx` assets through `StudioReportLayoutSnapshot`, deriving the summary from live settings while preserving the provenance-rich settings arrays.
- E3 designer/tooling report-layout-preview-bounds note — Studio host `--json` now exposes non-mutating report/label layout preview bounds and live object counts for `.frx` and `.lbx` assets through `StudioReportLayoutSnapshot`, deriving the metrics from live sections plus live placed and unplaced layout objects while excluding deleted layout objects.
- E2 designer/tooling visual-object-duplicate-subtree note — Studio host `--visual-object-duplicate-subtree` JSON now exposes root-plus-descendant duplication through `duplicate_visual_object_subtree`, including copied-root metadata, copied counts, committed mutation state, undo availability state, explicit replacement identity maps, copied child parent rewrites, replacement collision errors, missing replacement-map errors, incomplete replacement identity errors, parser errors, and usage text coverage.
- E2 designer/tooling visual-object-reorder-batch note — Studio host `--visual-object-reorder-batch` JSON now exposes selected-object order mutations through `reorder_visual_objects`, including affected-object counts, committed mutation state, undo availability state, per-item placements, relative target selectors, no-write failure handling for later in-memory reorder failures, missing selected-object and missing target errors, self-relative and unsupported-placement errors, parser errors, and usage text coverage.
- E2 designer/tooling visual-object-rename-batch note — Studio host `--visual-object-rename-batch` JSON now exposes selected-object identity rename batches through `rename_visual_objects`, including affected-object counts, committed mutation state, undo availability state, per-item replacement identities, rollback/no-mutation failure handling for later rename failures, missing selected-object errors, empty replacement identity errors, identity-collision errors, parser errors, and usage text coverage.
- E2 designer/tooling visual-object-duplicate-batch note — Studio host `--visual-object-duplicate-batch` JSON now exposes selected-object duplicate batches through `duplicate_visual_objects`, including affected-object counts, committed mutation state, undo availability state, per-item replacement identities, rollback/no-mutation failure handling for later duplicate failures, missing selected-object errors, identity-collision errors, parser errors, and usage text coverage.
- E2 designer/tooling visual-object-update-batch note — Studio host `--visual-object-update-batch` JSON now exposes multi-object property update batches through `update_visual_object_batch`, including affected-object counts, undo availability, committed mutation state, nested per-object property lists, direct DBF-backed and memo-backed property writes, rollback/no-mutation failure handling for later-object and later-property failures, missing selected-object errors, empty per-object property-list errors, parser errors, and usage text coverage.
- E2 designer/tooling visual-property-update-batch note — Studio host `--visual-property-update-batch` JSON now exposes selected-object property update batches through `update_visual_object_properties`, including affected-object counts, undo availability, committed mutation state, direct DBF-backed and memo-backed property writes, rollback/no-mutation failure handling, missing selected-object errors, missing property-name errors, parser errors, alias dispatch, and usage text coverage.
- E2 designer/tooling visual-object-reparent-batch note — Studio host `--visual-object-reparent-batch` JSON now exposes selected-object reparent batches through `reparent_visual_objects`, including affected-item counts, undo availability, committed mutation state, per-item parent selectors, clear-parent items, rollback/no-mutation failure handling, missing selected-object and missing parent errors, self-parenting rejection, descendant-cycle rejection, parser errors, and usage text coverage.
- E2 designer/tooling selection-toolbox-dispatch-execution-catalog note — Studio host selected-context toolbox dispatch-execution catalog JSON now exposes non-executing toolbox execution-readiness planning with compact ready/blocked item-id summaries and detailed item/readiness metadata.
- E2 designer/tooling visual-property-reorder-batch note — Studio host `--visual-property-reorder-batch` JSON now exposes selected-object memo-backed property reorder batches through `reorder_visual_object_properties`, including affected-item counts, undo availability, committed mutation state, relative placements, value preservation, rollback/no-mutation failure handling, direct-field rejection, missing-relative and self-relative rejection, parser/editor errors, and usage text coverage.
- E2 designer/tooling visual-property-reorder note — Studio host `--visual-property-reorder` JSON now exposes selected-object memo-backed property reorders through `reorder_visual_object_property`, including affected-object counts, undo availability, committed mutation state, relative placements, value preservation, direct-field rejection, missing-relative and self-relative rejection, parser/editor errors, and usage text coverage.
- E2 designer/tooling visual-property-rename-batch note — Studio host `--visual-property-rename-batch` JSON now exposes selected-object memo-backed property rename batches through `rename_visual_object_properties`, including affected-item counts, undo availability, committed mutation state, value preservation, rollback/no-mutation failure handling, direct-field rejection, same-name rejection, target-collision handling, parser/editor errors, and usage text coverage.
- E2 designer/tooling visual-property-rename note — Studio host `--visual-property-rename` JSON now exposes selected-object memo-backed property renames through `rename_visual_object_property`, including affected-object counts, undo availability, committed mutation state, value preservation, direct-field rejection, same-name rejection, target-collision handling, parser/editor errors, and usage text coverage.
- E2 designer/tooling visual-property-move-batch note — Studio host `--visual-property-move-batch` JSON now exposes selected-object property move batches through `move_visual_object_properties`, including affected-item counts, undo availability, committed mutation state, source clearing, explicit replacement, self-move rejection, target-collision handling, rollback/no-mutation failure handling, parser/editor errors, and usage text coverage.
- E2 designer/tooling visual-property-move note — Studio host `--visual-property-move` JSON now exposes selected-object property moves through `move_visual_object_property`, including affected-object counts, undo availability, committed mutation state, source clearing, default target names, explicit replacement, self-move rejection, target-collision handling, parser/editor errors, and usage text coverage.
- E2 designer/tooling visual-property-copy-batch note — Studio host `--visual-property-copy-batch` JSON now exposes selected-object property copy batches through `copy_visual_object_properties`, including affected-item counts, undo availability, committed mutation state, source preservation, explicit replacement, target-collision handling, rollback/no-mutation failure handling, parser/editor errors, and usage text coverage.
- E2 designer/tooling visual-property-clear-batch note — Studio host `--visual-property-clear-batch` JSON now exposes selected-object property clear batches through `clear_visual_object_properties`, including affected-item counts, undo availability, committed mutation state, rollback/no-mutation failure handling, parser/editor errors, and usage text coverage.
- E2 designer/tooling visual-property-copy note — Studio host `--visual-property-copy` JSON now exposes selected-object property copies through `copy_visual_object_property`, including affected-object counts, undo availability, committed mutation state, default target names, source preservation, explicit replacement, target-collision handling, parser/editor errors, and usage text coverage.
- E2 designer/tooling visual-property-clear note — Studio host `--visual-property-clear` JSON now exposes selected-object property clears through `clear_visual_object_property`, including affected-object counts, undo availability, committed mutation state, direct-field clearing, memo-backed assignment removal, idempotent missing-property clear behavior, parser/editor errors, and usage text coverage.
- E2 designer/tooling visual-method-reorder-batch note — Studio host `--visual-method-reorder-batch` JSON now exposes selected-object method reorder batches through `reorder_visual_object_methods`, including affected-item counts, undo availability, committed mutation state, parser/editor errors, rollback/no-mutation failure coverage, multi-object item selectors, relative placements, and usage text coverage.
- E2 designer/tooling visual-method-move-batch note — Studio host `--visual-method-move-batch` JSON now exposes selected-object method move batches through `move_visual_object_methods`, including affected-item counts, undo availability, committed mutation state, parser/editor errors, rollback/no-mutation failure coverage, multi-object source/target item selectors, source deletion, target-collision handling, and usage text coverage.
- E2 designer/tooling visual-method-copy-batch note — Studio host `--visual-method-copy-batch` JSON now exposes selected-object method copy batches through `copy_visual_object_methods`, including affected-item counts, undo availability, committed mutation state, parser/editor errors, rollback/no-mutation failure coverage, multi-object source/target item selectors, target-collision handling, and usage text coverage.
- E2 designer/tooling visual-method-rename-batch note — Studio host `--visual-method-rename-batch` JSON now exposes selected-object method rename batches through `rename_visual_object_methods`, including affected-item counts, undo availability, committed mutation state, parser/editor errors, rollback/no-mutation failure coverage, multi-object item selectors, target-collision handling, and usage text coverage.
- E2 designer/tooling visual-method-delete-batch note — Studio host `--visual-method-delete-batch` JSON now exposes selected-object method delete batches through `delete_visual_object_methods`, including affected-item counts, undo availability, committed mutation state, parser/editor errors, rollback/no-mutation failure coverage, multi-object item selectors, and usage text coverage.
- E2 designer/tooling visual-method-reorder note — Studio host `--visual-method-reorder` JSON now exposes selected-object method reorder mutations through `reorder_visual_object_method`, including affected-object counts, undo availability, committed mutation state, `first`/`last`/`before`/`after` placements, parser/editor errors, no-mutation failure coverage, unrelated object preservation, and usage text coverage.
- E2 designer/tooling visual-method-move note — Studio host `--visual-method-move` JSON now exposes selected-object method move mutations through `move_visual_object_method`, including affected-object counts, undo availability, committed mutation state, target method renames, explicit target replacement, parser/editor errors, target-collision no-mutation coverage, source deletion, and usage text coverage.
- E2 designer/tooling visual-method-copy note — Studio host `--visual-method-copy` JSON now exposes selected-object method copy mutations through `copy_visual_object_method`, including affected-object counts, undo availability, committed mutation state, default target method names, explicit target replacement, parser/editor errors, target-collision no-mutation coverage, source preservation, and usage text coverage.
- E2 designer/tooling visual-method-rename note — Studio host `--visual-method-rename` JSON now exposes selected-object method rename mutations through `rename_visual_object_method`, including affected-object counts, undo availability, committed mutation state, parser/editor errors, target-collision no-mutation coverage, unrelated-method preservation, and usage text coverage.
- E2 designer/tooling visual-method-delete note — Studio host `--visual-method-delete` JSON now exposes selected-object method deletion mutations through `delete_visual_object_method`, including affected-object counts, undo availability, committed mutation state, parser/editor errors, no-mutation failure coverage, unrelated-method preservation, and usage text coverage.
- E2 designer/tooling visual-method-update note — Studio host `--visual-method-update` JSON now exposes selected-object method update/append mutations through `update_visual_object_method`, including affected-object counts, undo availability, committed mutation state, parser/editor errors, no-mutation failure coverage, and usage text coverage.
- E2 designer/tooling visual-method-query note — Studio host `--visual-method-query` JSON now exposes non-mutating selected-object method reads through `query_visual_object_method`, including selected-record metadata, record deleted state, method existence, method snapshot metadata when present, absent-method success, parser/editor errors, and usage text coverage.
- E2 designer/tooling visual-method-list note — Studio host `--visual-method-list` JSON now exposes non-mutating selected-object method listings through `list_visual_object_methods`, including selected-record metadata, record deleted state, method counts, declaration kind, source text, source line, memo-block metadata, parser/editor errors, and usage text coverage.
- E2 designer/tooling visual-object-ancestors note — Studio host `--visual-object-ancestors` JSON now exposes non-mutating selected-object ancestor listings through `list_visual_object_ancestors`, including selected-record metadata, ancestor counts, depth, dry-run/non-mutating state, outline snapshot metadata, parser/editor errors, and usage text coverage.
- E2 designer/tooling visual-object-descendants note — Studio host `--visual-object-descendants` JSON now exposes non-mutating selected-object descendant listings through `list_visual_object_descendants`, including parent record/name metadata, descendant counts, traversal depth, dry-run/non-mutating state, deleted descendant visibility, outline snapshot metadata, parser/editor errors, and usage text coverage.
- E2 designer/tooling visual-object-children note — Studio host `--visual-object-children` JSON now exposes non-mutating selected-object immediate-child listings through `list_visual_object_children`, including parent record/name metadata, child counts, dry-run/non-mutating state, deleted child visibility, outline snapshot metadata, parser/editor errors, and usage text coverage.
- E2 designer/tooling visual-object-list note — Studio host `--visual-object-list` JSON now exposes non-mutating visual object outline listings through `list_visual_objects`, including object count, dry-run/non-mutating state, live/deleted rows, fallback names, stable IDs, hierarchy/path/sibling/ancestor metadata, class/baseclass names, property/method counts, parsed captions, parser/editor errors, and usage text coverage.
- E2 designer/tooling visual-property-list note — Studio host `--visual-property-list` JSON now exposes non-mutating selected-object property-grid listings through `list_visual_object_properties`, including selected-record metadata, record deleted state, property counts, dry-run/non-mutating state, direct-field metadata, memo-backed source-line metadata, parser/editor errors, and usage text coverage.
- E2 designer/tooling visual-property-query note — Studio host `--visual-property-query` JSON now exposes non-mutating selected-object point reads through `query_visual_object_property`, including selected-record metadata, record deleted state, property existence, direct-field status, resolved property name, current value, missing-property success, parser/editor errors, and usage text coverage.
- E2 designer/tooling visual-property-filter note — Studio host `--visual-property-filter` JSON now exposes non-mutating selected-object property-grid filtering through `filter_visual_object_properties`, including record/deleted metadata, search text, filtered counts, dry-run/non-mutating state, direct-field metadata, memo-backed source-line metadata, empty successful results, parser/editor errors, and usage text coverage.
- E2 designer/tooling toolbox-palette-query note — Studio host `--toolbox-palette-query` JSON now exposes non-mutating toolbox descriptor filtering by toolbox context, optional search text, and optional category, including item counts, dry-run/non-mutating state, matching descriptors, empty successful results, parser errors, and usage text coverage.
- E2 designer/tooling selection-builder-dispatch-execution-catalog note — Studio host selected-context builder dispatch-execution catalog JSON now exposes non-executing builder execution-readiness planning with compact ready/blocked builder-id summaries and detailed launch/admission/dispatch readiness entries.
- E2 designer/tooling selection-builder-catalog-status-summary note — Studio host selected-context builder launch, invocation-admission, and dispatch catalog JSON now emits compact ready and blocked builder-id summaries with blocked errors beside detailed per-builder selected-context entries.
- E2 designer/tooling direct-launch-summary note — Studio host direct designer launch-surface JSON now emits compact ready and blocked selected-context summaries with blocked launch errors beside detailed aggregate action, builder, and toolbox launch-surface metadata.
- E2 designer/tooling direct-invocation-summary note — Studio host direct designer invocation-admission JSON now emits compact admission-clean and admission-blocked selected-context summaries with blocked invocation errors beside detailed aggregate action, builder, and toolbox invocation-admission metadata.
- E2 designer/tooling direct-dispatch-summary note — Studio host direct designer dispatch JSON now emits compact dispatch-clean and dispatch-blocked selected-context summaries with blocked dispatch errors beside detailed aggregate action, builder, and toolbox dispatch metadata.
- E2 designer/tooling direct-execution-summary note — Studio host direct designer execution JSON now emits compact execution-ready and execution-blocked selected-context summaries with blocked execution errors beside detailed aggregate child execution metadata.
- E2 designer/tooling direct-toolbox-launch-summary note — Studio host direct toolbox palette launch-plan JSON now emits compact launch-ready and launch-blocked selected-context summaries with blocked launch errors beside detailed selected-context toolbox item metadata.
- E2 designer/tooling direct-toolbox-batch-plan-summary note — Studio host direct toolbox create-batch plan JSON now emits compact plan-ready and plan-blocked item summaries beside detailed direct and selected-context batch create-plan metadata.
- E2 designer/tooling direct-toolbox-create-plan-summary note — Studio host direct toolbox create-plan JSON now emits compact plan-ready and plan-blocked item summaries beside detailed direct and selected-context single create-plan metadata.
- E2 designer/tooling note — aggregate designer dispatch execution catalog planning now reports explicit aggregate execution-admission readiness and per-context preflight errors through `plan_studio_designer_dispatch_execution_catalog` without launching child executors, builders, editors, toolbox processes, or UI, and Studio host exposes that non-mutating readiness through `--designer-dispatch-execution-catalog`; builder dispatch execution catalog planning reports explicit execution-admission readiness and per-builder preflight errors through `plan_studio_builder_dispatch_execution_catalog` without launching builders, Studio host exposes that non-mutating readiness through `--builder-dispatch-execution-catalog`, editor action dispatch execution catalog planning reports explicit execution-admission readiness and per-action preflight errors through `plan_studio_editor_action_dispatch_execution_catalog` without launching editors, Studio host exposes that non-mutating readiness through `--editor-action-dispatch-execution-catalog`, toolbox dispatch execution catalog planning reports explicit execution-admission readiness and per-item preflight errors through `plan_studio_toolbox_dispatch_execution_catalog` without launching toolbox processes, and Studio host exposes that non-mutating readiness through `--toolbox-dispatch-execution-catalog`; selection-context toolbox palette invocation admission catalog planning now resolves Studio selections to toolbox palettes through `plan_studio_toolbox_invocation_admission_catalog_for_selection`, `plan_studio_toolbox_dispatch_catalog_for_selection` composes that admission catalog with non-executing dispatch planning, `plan_visual_object_from_toolbox_selection` resolves selected contexts into non-mutating single-item object create plans, `create_visual_object_from_toolbox_selection` and `create_visual_objects_from_toolbox_selection` execute selected-context single and ordered batch create plans through the existing VFP object append paths, `plan_visual_object_create_dispatch_from_toolbox_selection` composes selected-context single-item create plans with non-executing dispatch planning, `plan_visual_objects_from_toolbox_selection` resolves selected contexts into non-mutating ordered batch object create plans, `plan_visual_object_batch_create_dispatch_from_toolbox_selection` composes selected-context ordered batch create plans with non-executing dispatch planning, `plan_visual_object_catalog_from_toolbox_selection` resolves selected contexts into non-mutating object create-plan catalogs, and Studio host exposes `--selection-toolbox-invocation-admission-catalog`, `--selection-toolbox-dispatch-catalog`, `--selection-toolbox-create`, `--selection-toolbox-create-batch`, and `--selection-toolbox-create-batch-dispatch-plan` selected-context JSON surfaces with deterministic unsupported-context rejection before any UI execution, dispatch execution, or unintended asset mutation
- E2 designer/tooling execution-failure note — Studio host aggregate designer execution JSON preserves child reporting metadata on process-failure paths by using the pre-execution dispatch plan as a reporting-only fallback for child identity, command token, dispatch arguments, and executed command strings while keeping `execute_studio_designer_dispatch` free of stale aggregate success metadata.
- E2 designer/tooling failure-coverage note — aggregate designer execution JSON coverage now explicitly locks the failed editor-action, builder/wizard, and toolbox process-launch paths so all three child categories preserve planned child metadata after non-zero child exits.
- E2 designer/tooling execution-count note — Studio host aggregate designer execution JSON now reports explicit editor-action, builder/wizard, and toolbox child execution entry counts beside aggregate execution/error totals so host consumers do not need to infer category totals from arrays or optional child objects.
- E2 designer/tooling error-count note — Studio host aggregate designer execution JSON now reports explicit editor-action, builder/wizard, and toolbox child error counts beside aggregate error totals so host consumers can distinguish child failure distribution without scanning child result arrays.
- E2 designer/tooling success-count note — Studio host aggregate designer execution JSON now reports explicit editor-action, builder/wizard, and toolbox child successful-execution counts beside aggregate execution totals so host consumers can distinguish partial-success distribution without scanning child result arrays.
- E2 designer/tooling failed-child-summary note — Studio host aggregate designer execution JSON now reports compact failed editor-action ids, failed builder ids, and toolbox failure state beside detailed child execution entries so host consumers can identify failed child categories without scanning every child result.
- E2 designer/tooling failed-child-error-summary note — Studio host aggregate designer execution JSON now reports compact failed editor-action errors, failed builder errors, and toolbox error text beside failed-child summaries so host consumers can diagnose failed child categories without scanning every child result.
- E2 designer/tooling child-exit-code note — Studio host execution JSON now normalizes `std::system(...)` wait statuses before reporting child `observedExitCode` values, so failed builder, editor-action, toolbox, and aggregate designer child launches report portable process exit codes instead of raw platform wait-status encodings.
- E2 designer/tooling child-launch-command note — Studio host aggregate designer execution JSON now emits per-child `launchCommand` values for editor-action, builder/wizard, and toolbox entries beside dispatch arguments, executed commands, and observed exit-code metadata so aggregate child rows are self-contained for external hosts.
- E2 designer/tooling child-target-metadata note — Studio host aggregate designer execution JSON now emits child-level target metadata for editor actions, builders/wizards, and toolbox execution entries, including selected asset/object identity and editor source-position details where applicable.
- E2 designer/tooling aggregate-toolbox-items note — Studio host aggregate designer execution JSON now emits toolbox child `items` descriptors beside toolbox target metadata and execution telemetry, so external hosts can render toolbox child results without joining back to separate toolbox catalog output.
- E2 designer/tooling child-descriptor-metadata note — Studio host aggregate designer execution JSON now emits editor-action label/kind and builder title/kind metadata on child rows, keeping aggregate execution child entries aligned with descriptor metadata needed by external designer hosts.
- E2 designer/tooling child-descriptor-detail note — Studio host aggregate designer execution JSON now emits editor-action descriptions and builder VFP9-equivalent/component/description metadata on child rows, reducing the need for external hosts to join aggregate execution output back to descriptor catalogs.
- E2 designer/tooling failed-child-command-token note — Studio host aggregate designer execution JSON now emits compact failed child command-token summaries for editor-action, builder/wizard, and toolbox failures beside failed ids/errors and detailed child rows.
- E2 designer/tooling failed-child-executed-command note — Studio host aggregate designer execution JSON now emits compact failed child executed-command summaries for editor-action, builder/wizard, and toolbox failures beside failed ids/tokens/errors and detailed child rows.
- E2 designer/tooling failed-child-exit-code note — Studio host aggregate designer execution JSON now emits compact numeric failed child exit-code summaries for editor-action, builder/wizard, and toolbox failures beside failed ids/tokens/commands/errors and detailed child rows.
- E2 designer/tooling dispatch-execution-catalog-readiness-summary note — Studio host designer dispatch execution catalog JSON now emits compact ready and blocked selection-context summaries with blocked execution errors beside detailed per-context readiness entries.
- E2 designer/tooling dispatch-catalog-status-summary note — Studio host designer dispatch catalog JSON now emits compact dispatch-clean and dispatch-blocked selection-context summaries with representative blocked dispatch errors beside detailed per-context dispatch entries.
- E2 designer/tooling invocation-admission-catalog-status-summary note — Studio host designer invocation admission catalog JSON now emits compact admission-clean and admission-blocked selection-context summaries with representative blocked admission errors beside detailed per-context invocation admission entries.
- E2 designer/tooling launch-surface-catalog-status-summary note — Studio host designer launch-surface catalog JSON now emits compact launch-ready and launch-blocked selection-context summaries with representative blocked launch errors beside detailed per-context launch-surface entries.
- E2 designer/tooling builder-launch-catalog-status-summary note — Studio host builder launch catalog JSON now emits compact launch-ready and launch-blocked builder-id summaries with blocked launch errors beside detailed per-builder launch entries.
- E2 designer/tooling builder-launch-plan-status-summary note — Studio host direct builder launch-plan JSON success output now emits compact launch-ready and empty launch-blocked builder-id summaries beside detailed builder launch-plan metadata.
- E2 designer/tooling builder-invocation-admission-status-summary note — Studio host direct builder invocation-admission JSON success output now emits compact admission-ready and empty admission-blocked builder-id summaries beside detailed builder invocation-admission metadata.
- E2 designer/tooling builder-invocation-admission-catalog-status-summary note — Studio host builder invocation-admission catalog JSON now emits compact admission-ready and admission-blocked builder-id summaries with blocked admission errors beside detailed per-builder invocation-admission entries.
- E2 designer/tooling builder-dispatch-status-summary note — Studio host direct builder dispatch JSON success output now emits compact dispatch-ready and empty dispatch-blocked builder-id summaries beside detailed builder dispatch metadata.
- E2 designer/tooling builder-dispatch-catalog-status-summary note — Studio host builder dispatch catalog JSON now emits compact dispatch-ready and dispatch-blocked builder-id summaries with blocked dispatch errors beside detailed per-builder dispatch entries.
- E2 designer/tooling builder-execution-readiness-summary note — Studio host direct builder execution JSON success output now emits compact execution-ready and empty execution-blocked builder-id summaries beside detailed builder execution metadata.
- E2 designer/tooling builder-dispatch-execution-catalog-readiness-summary note — Studio host builder dispatch execution catalog JSON now emits compact execution-ready and execution-blocked builder-id summaries with blocked execution errors beside detailed per-builder execution-readiness entries.
- E2 designer/tooling editor-action-launch-catalog-status-summary note — Studio host editor action launch catalog JSON now emits compact launch-ready and launch-blocked action-id summaries with blocked launch errors beside detailed per-action launch entries.
- E2 designer/tooling editor-action-launch-plan-status-summary note — Studio host direct editor action launch-plan JSON success output now emits compact launch-ready and empty launch-blocked action-id summaries beside detailed editor action launch-plan metadata.
- E2 designer/tooling editor-action-invocation-admission-status-summary note — Studio host direct editor action invocation-admission JSON success output now emits compact admission-ready and empty admission-blocked action-id summaries beside detailed editor action invocation-admission metadata.
- E2 designer/tooling editor-action-invocation-admission-catalog-status-summary note — Studio host editor action invocation-admission catalog JSON now emits compact admission-ready and admission-blocked action-id summaries with blocked admission errors beside detailed per-action invocation-admission entries.
- E2 designer/tooling editor-action-dispatch-status-summary note — Studio host direct editor action dispatch JSON success output now emits compact dispatch-ready and empty dispatch-blocked action-id summaries beside detailed editor action dispatch metadata.
- E2 designer/tooling editor-action-dispatch-catalog-status-summary note — Studio host editor action dispatch catalog JSON now emits compact dispatch-ready and dispatch-blocked action-id summaries with blocked dispatch errors beside detailed per-action dispatch entries.
- E2 designer/tooling editor-action-execution-readiness-summary note — Studio host direct editor action execution JSON success output now emits compact execution-ready and empty execution-blocked action-id summaries beside detailed editor action execution metadata.
- E2 designer/tooling editor-action-dispatch-execution-catalog-readiness-summary note — Studio host editor action dispatch execution catalog JSON now emits compact execution-ready and execution-blocked action-id summaries with blocked execution errors beside detailed per-action execution-readiness entries.
- E2 designer/tooling toolbox-palette-launch-catalog-status-summary note — Studio host toolbox palette launch catalog JSON now emits compact launch-ready and launch-blocked selection-context summaries with blocked launch errors beside detailed per-context toolbox palette launch entries.
- E2 designer/tooling toolbox-invocation-admission-status-summary note — Studio host toolbox invocation-admission JSON now emits compact admission-ready and empty admission-blocked toolbox item-id summaries beside detailed direct toolbox item and palette invocation-admission metadata.
- E2 designer/tooling toolbox-invocation-admission-catalog-status-summary note — Studio host toolbox invocation-admission catalog JSON now emits compact admission-ready and admission-blocked toolbox item-id summaries with blocked admission errors beside detailed toolbox item and palette invocation-admission metadata.
- E2 designer/tooling toolbox-dispatch-status-summary note — Studio host toolbox dispatch JSON now emits compact dispatch-ready and empty dispatch-blocked toolbox item-id summaries beside detailed direct toolbox dispatch metadata.
- E2 designer/tooling toolbox-dispatch-catalog-status-summary note — Studio host toolbox dispatch catalog JSON now emits compact dispatch-ready and dispatch-blocked toolbox item-id summaries with blocked dispatch errors beside detailed toolbox dispatch metadata.
- E2 designer/tooling toolbox-execution-readiness-summary note — Studio host toolbox execution JSON success output now emits compact execution-ready and empty execution-blocked toolbox item-id summaries beside detailed direct toolbox execution metadata.
- E2 designer/tooling toolbox-dispatch-execution-catalog-readiness-summary note — Studio host toolbox dispatch execution catalog JSON now emits compact execution-ready and execution-blocked toolbox item-id summaries with blocked execution errors beside detailed per-item dispatch-execution metadata.
- E2 designer/tooling selection-toolbox-dispatch-catalog-status-summary note — Studio host selection toolbox dispatch catalog JSON now emits compact dispatch-ready and dispatch-blocked toolbox item-id summaries with blocked dispatch errors beside detailed selected-context toolbox dispatch metadata.
- E2 designer/tooling selection-toolbox-invocation-admission-catalog-status-summary note — Studio host selection toolbox invocation-admission catalog JSON now emits compact admission-ready and admission-blocked toolbox item-id summaries with blocked admission errors beside detailed selected-context toolbox invocation-admission metadata.
- E2 designer/tooling toolbox-create-plan-catalog-status-summary note — Studio host toolbox create-plan catalog JSON now emits compact plan-ready and plan-blocked toolbox item-id summaries with blocked plan errors beside detailed toolbox object create-plan metadata.
- E2 designer/tooling selection-toolbox-create-plan-catalog-status-summary note — Studio host selection toolbox create-plan catalog JSON now emits compact plan-ready and plan-blocked toolbox item-id summaries with blocked plan errors beside detailed selected-context toolbox object create-plan metadata.
- E2 designer/tooling toolbox-create-dispatch-catalog-status-summary note — Studio host toolbox create-dispatch catalog JSON now emits compact dispatch-ready and dispatch-blocked toolbox item-id summaries with blocked dispatch errors beside detailed toolbox object create-dispatch metadata.
- E2 designer/tooling selection-toolbox-create-dispatch-catalog-status-summary note — Studio host selection toolbox create-dispatch catalog JSON now emits compact dispatch-ready and dispatch-blocked toolbox item-id summaries with blocked dispatch errors beside detailed selected-context toolbox object create-dispatch metadata.
- E2 designer/tooling toolbox-create-batch-plan-catalog-status-summary note — Studio host toolbox create-batch-plan catalog JSON now emits compact plan-ready and aggregate plan-blocked summaries beside detailed toolbox object batch create-plan metadata.
- E2 designer/tooling selection-toolbox-create-batch-plan-catalog-status-summary note — Studio host selection toolbox create-batch-plan catalog JSON now emits compact plan-ready and aggregate plan-blocked summaries beside detailed selected-context toolbox object batch create-plan metadata.
- E2 designer/tooling toolbox-create-batch-dispatch-catalog-status-summary note — Studio host toolbox create-batch-dispatch catalog JSON now emits compact dispatch-ready and aggregate dispatch-blocked summaries beside detailed toolbox object batch create-dispatch metadata.
- E2 designer/tooling toolbox-batch-create-dispatch-plan-status-summary note — Studio host non-catalog toolbox batch create-dispatch plan JSON now emits compact dispatch-ready and aggregate dispatch-blocked summaries beside existing base and selected-context toolbox object batch create-dispatch metadata.
- E2 designer/tooling toolbox-create-dispatch-plan-status-summary note — Studio host non-catalog toolbox create-dispatch plan JSON now emits compact dispatch-ready and aggregate dispatch-blocked summaries beside existing base and selected-context toolbox object create-dispatch metadata.
- E2 designer/tooling toolbox-batch-create-from-dispatch-result-status-summary note — Studio host dispatch-sourced toolbox batch-create JSON now emits compact created-object and create-error summaries beside existing toolbox object batch create-from-dispatch metadata.
- E2 designer/tooling toolbox-create-from-dispatch-result-status-summary note — Studio host dispatch-sourced toolbox create JSON now emits compact created-object and create-error summaries beside existing toolbox object create-from-dispatch metadata.
- E2 designer/tooling toolbox-batch-create-result-status-summary note — Studio host direct toolbox batch-create JSON now emits compact created-object and create-error summaries beside existing base and selected-context toolbox object batch-create metadata.
- E2 designer/tooling toolbox-create-result-status-summary note — Studio host direct toolbox create JSON now emits compact created-object and create-error summaries beside existing base and selected-context toolbox object create metadata.
- E2 designer/tooling selection-toolbox-create-batch-dispatch-catalog-status-summary note — Studio host selection toolbox create-batch-dispatch catalog JSON now emits compact dispatch-ready and aggregate dispatch-blocked summaries beside detailed selected-context toolbox object batch create-dispatch metadata.
- Runtime-host packaging/security notes — security-enabled package startup now preserves recorded extension-payload relative-path fidelity during digest verification, so same-named files at the package root cannot satisfy nested payload hashes outside the recorded package location
- Native-wrapper scaffold notes — generated DLL/FLL native-wrapper scaffolds now derive sibling `app.cfmanifest` and `copperfin_runtime_host(.exe)` paths from the loaded module location, emit shared `CopperfinRuntimeBridgeDescriptor`, `CopperfinRuntimeBridgeInvocation`, `CopperfinRuntimeBridgeParameter`, `CopperfinRuntimeBridgeCall`, `CopperfinRuntimeBridgeReturn`, `CopperfinRuntimeBridgeResult`, `CopperfinRuntimeBridgeEnvironmentVariable`, `CopperfinRuntimeBridgeLaunchPlan`, `CopperfinRuntimeBridgeObservationPlan`, `CopperfinRuntimeBridgeExecutionPlan`, `CopperfinRuntimeBridgeTransportPlan`, `CopperfinRuntimeBridgeSerializationPlan`, `CopperfinRuntimeBridgeDispatchPlan`, `CopperfinRuntimeBridgeDispatchExecution`, `CopperfinRuntimeBridgeProcessLaunch`, `CopperfinRuntimeBridgeHostFailureEvaluation`, `CopperfinRuntimeBridgeMissingResponseEvaluation`, `CopperfinRuntimeBridgeResponseValidationEvaluation`, `CopperfinRuntimeBridgePayloadPlan`, `CopperfinRuntimeBridgeInterpretationPlan`, `CopperfinRuntimeBridgeFailurePolicyPlan`, `CopperfinRuntimeBridgeResponseValidationPlan`, `CopperfinRuntimeBridgeRequestArtifact`, `CopperfinRuntimeBridgeRequestWritePlan`, `CopperfinRuntimeBridgeResponseReadPlan`, `CopperfinRuntimeBridgeResponseArtifact`, `CopperfinRuntimeBridgeResponseParsePlan`, `CopperfinRuntimeBridgeResponseParseAdmission`, `CopperfinRuntimeBridgeParsedResponse`, `CopperfinRuntimeBridgeInterpretedResultPlan`, `CopperfinRuntimeBridgeInterpretedResultAdmission`, `CopperfinRuntimeBridgeInterpretedResult`, `CopperfinRuntimeBridgeNativeReturnPlan`, `CopperfinRuntimeBridgeNativeReturnAdmission`, `CopperfinRuntimeBridgeNativeReturn`, `CopperfinRuntimeBridgeOutcomeSelectionPlan`, `CopperfinRuntimeBridgeOutcomeSelectionAdmission`, `CopperfinRuntimeBridgeOutcomeSelection`, `CopperfinRuntimeBridgeReturnMaterializationPlan`, `CopperfinRuntimeBridgeReturnMaterializationAdmission`, `CopperfinRuntimeBridgeReturnMaterialization`, `CopperfinRuntimeBridgeReturnEmissionPlan`, `CopperfinRuntimeBridgeReturnEmissionAdmission`, `CopperfinRuntimeBridgeReturnEmission`, `CopperfinRuntimeBridgeFinalReturnAdoptionPlan`, `CopperfinRuntimeBridgeFinalReturnAdoptionAdmission`, `CopperfinRuntimeBridgeFinalReturnAdoption`, `CopperfinRuntimeBridgeReturnActivationPlan`, `CopperfinRuntimeBridgeReturnActivationAdmission`, `CopperfinRuntimeBridgeReturnActivation`, `CopperfinRuntimeBridgeStubReturnPlan`, `CopperfinRuntimeBridgeStubReturnAdmission`, `CopperfinRuntimeBridgeStubReturn`, `CopperfinRuntimeBridgePlaceholderReturnValuePlan`, `CopperfinRuntimeBridgePlaceholderReturnValueAdmission`, `CopperfinRuntimeBridgePlaceholderReturnValue`, `CopperfinRuntimeBridgePlaceholderReturnIntAdmission`, and placeholder-return-int helper surfaces that capture exported routine/source/parameter metadata plus explicit future runtime-host argv, argument-binding, return-binding, working-directory, environment, stdout/stderr log-path, expected-exit-code, executable-path, output-capture, request/response artifact, request/response encoding, final dispatch-argv, payload-shape, return-interpretation, host-failure-policy, response-validation, request-artifact, request-write, response-read, response-artifact, response-parse, response-parse admission, parsed-response, interpreted-result, interpreted-result admission, native-return, native-return admission, outcome-selection, outcome-selection admission, return-materialization, return-materialization admission, return-emission, return-emission admission, final-return-adoption, final-return-adoption admission, return-activation, return-activation admission, stub-return, stub-return admission, placeholder-return-value, placeholder-return-value admission, placeholder-return-int, and placeholder-return-int admission contracts over those package-local bridge paths; the serialization layer now emits the current request/response media-type contracts plus the current schema-version contract through shared helpers instead of repeating those raw inline tokens, the dispatch layer now also emits the current request-path, response-path, request-media-type, response-media-type, and schema-version argv flag contracts through shared helpers instead of repeating those raw inline tokens, the dispatch execution layer now also emits a shared `copperfin_runtime_bridge_execute_dispatch(...)` helper plus a narrow dispatch-execution surface so staged runtime-host executable path, argv, working-directory, log-path, capture-policy, and expected-exit-code contracts flow through one scaffold-only helper before payload construction instead of remaining implicit inside the nested dispatch plan, the process-launch layer now also emits a shared `copperfin_runtime_bridge_launch_process(...)` helper plus a narrow process-launch surface so staged runtime-host executable path, argv, working-directory, log-path, capture-policy, and deterministic launch outcome contracts flow through one scaffold-only helper before payload construction instead of remaining implicit around the dispatch-execution seam, the host-failure evaluation layer now also emits a shared `copperfin_runtime_bridge_evaluate_host_failure(...)` helper plus a narrow host-failure evaluation surface so staged process-launch output and failure-policy contracts flow through one scaffold-only helper before response validation instead of remaining implicit around the failure-policy seam, the missing-response evaluation layer now also emits a shared `copperfin_runtime_bridge_evaluate_missing_response(...)` helper plus a narrow missing-response evaluation surface so staged host-failure output and response-read policy contracts flow through one scaffold-only helper before response artifact handling instead of remaining implicit around the response-read seam, the response-validation evaluation layer now also emits a shared `copperfin_runtime_bridge_evaluate_response_validation(...)` helper plus a narrow response-validation evaluation surface so staged missing-response output and response-validation contracts flow through one scaffold-only helper before response artifact handling instead of remaining implicit around the response-validation seam, the response-parse admission layer now also emits a shared `copperfin_runtime_bridge_admit_response_parse(...)` helper plus a narrow response-parse admission surface so staged response-validation output and response-parse contracts flow through one scaffold-only helper before interpreted-result planning instead of remaining implicit around the response-parse admission seam, the interpreted-result admission layer now also emits a shared `copperfin_runtime_bridge_admit_interpreted_result(...)` helper plus a narrow interpreted-result admission surface so staged response-parse admission output and interpreted-result contracts flow through one scaffold-only helper before native-return planning instead of remaining implicit around the interpreted-result admission seam, the native-return admission layer now also emits a shared `copperfin_runtime_bridge_admit_native_return(...)` helper plus a narrow native-return admission surface so staged interpreted-result admission output and native-return contracts flow through one scaffold-only helper before outcome-selection planning instead of remaining implicit around the native-return admission seam, the outcome-selection admission layer now also emits a shared `copperfin_runtime_bridge_admit_outcome_selection(...)` helper plus a narrow outcome-selection admission surface so staged native-return admission output and outcome-selection contracts flow through one scaffold-only helper before return-materialization planning instead of remaining implicit around the outcome-selection admission seam, the return-materialization admission layer now also emits a shared `copperfin_runtime_bridge_admit_return_materialization(...)` helper plus a narrow return-materialization admission surface so staged outcome-selection admission output and return-materialization contracts flow through one scaffold-only helper before return-emission planning instead of remaining implicit around the return-materialization admission seam, the return-emission admission layer now also emits a shared `copperfin_runtime_bridge_admit_return_emission(...)` helper plus a narrow return-emission admission surface so staged return-materialization admission output and return-emission contracts flow through one scaffold-only helper before final-return-adoption planning instead of remaining implicit around the return-emission admission seam, the final-return-adoption admission layer now also emits a shared `copperfin_runtime_bridge_admit_final_return_adoption(...)` helper plus a narrow final-return-adoption admission surface so staged return-emission admission output and final-return-adoption contracts flow through one scaffold-only helper before return-activation planning instead of remaining implicit around the final-return-adoption admission seam, the return-activation admission layer now also emits a shared `copperfin_runtime_bridge_admit_return_activation(...)` helper plus a narrow return-activation admission surface so staged final-return-adoption admission output and return-activation contracts flow through one scaffold-only helper before stub-return planning instead of remaining implicit around the return-activation admission seam, the stub-return admission layer now also emits a shared `copperfin_runtime_bridge_admit_stub_return(...)` helper plus a narrow stub-return admission surface so staged return-activation admission output and stub-return contracts flow through one scaffold-only helper before placeholder-return-value planning instead of remaining implicit around the stub-return admission seam, the placeholder-return-value admission layer now also emits a shared `copperfin_runtime_bridge_admit_placeholder_return_value(...)` helper plus a narrow placeholder-return-value admission surface so staged stub-return admission output and placeholder-return-value contracts flow through one scaffold-only helper before placeholder-return-int routing instead of remaining implicit around the placeholder-return-value admission seam, the placeholder-return-int admission layer now also emits a shared `copperfin_runtime_bridge_admit_placeholder_return_int(...)` helper plus a narrow placeholder-return-int admission surface so staged placeholder-return-value admission output and placeholder-return-int contracts flow through one scaffold-only helper before final stub emission instead of remaining implicit around the placeholder-return-int admission seam, the request-write, response-read, and response-parse layers now also emit the current write-mode, read-mode, and parser-kind policy contracts through shared helpers instead of repeating those raw inline tokens, the request-write layer now also emits a shared `copperfin_runtime_bridge_execute_write_request(...)` helper so staged request-document writes run through one executable helper path that creates the parent directory when required and writes `plan.request_artifact.request_document` at the planned request artifact path instead of leaving request-write execution implicit, the response-read layer now also emits a shared `copperfin_runtime_bridge_execute_read_response(...)` helper so staged response-document reads run through one executable helper path that falls back to the shared empty-response contract when the staged artifact is missing or unreadable and otherwise streams the response payload from `plan.source_path` instead of leaving response-read execution implicit, the response-parse layer now also emits a shared `copperfin_runtime_bridge_execute_parse_response(...)` helper plus a narrow parsed-response surface so staged response documents run through one scaffold-only field-extraction path for the planned `status`, `return_value`, and `diagnostics` fields instead of leaving response-parse execution implicit, the interpreted-result layer now also emits a shared `copperfin_runtime_bridge_execute_interpreted_result(...)` helper plus a narrow interpreted-result surface so parsed response status can flow through one scaffold-only success/fallback return-value selection path before native-return materialization instead of leaving interpreted-result execution implicit, the native-return layer now also emits a shared `copperfin_runtime_bridge_execute_native_return(...)` helper plus a narrow native-return surface so interpreted success/fallback selection can flow through one scaffold-only native return-value/int-value selection path before outcome selection instead of leaving native-return execution implicit, the outcome-selection layer now also emits a shared `copperfin_runtime_bridge_execute_outcome_selection(...)` helper plus a narrow outcome-selection surface so native-return success/fallback selection can flow through one scaffold-only selected-condition path before return materialization instead of leaving outcome-selection execution implicit, the return-materialization layer now also emits a shared `copperfin_runtime_bridge_execute_return_materialization(...)` helper plus a narrow return-materialization surface so outcome-selection metadata can flow through one scaffold-only success/fallback native return-statement materialization path before return emission instead of leaving return-materialization execution implicit, the return-emission layer now also emits a shared `copperfin_runtime_bridge_execute_return_emission(...)` helper plus a narrow return-emission surface so return-materialization metadata can flow through one scaffold-only emitted-branch-block path before final-return adoption instead of leaving return-emission execution implicit, the final-return-adoption layer now also emits a shared `copperfin_runtime_bridge_execute_final_return_adoption(...)` helper plus a narrow final-return-adoption surface so return-emission metadata can flow through one scaffold-only adopted-return-block path before return activation instead of leaving final-return-adoption execution implicit, the return-activation layer now also emits a shared `copperfin_runtime_bridge_execute_return_activation(...)` helper plus a narrow return-activation surface so final-return-adoption metadata can flow through one scaffold-only active/deferred return-selection path before stub-return handling instead of leaving return-activation execution implicit, the stub-return layer now also emits a shared `copperfin_runtime_bridge_execute_stub_return(...)` helper plus a narrow stub-return surface so return-activation metadata can flow through one scaffold-only placeholder/deferred stub-return path before placeholder-return-value handling instead of leaving stub-return execution implicit, the placeholder-return-value layer now also emits a shared `copperfin_runtime_bridge_execute_placeholder_return_value(...)` helper plus a narrow placeholder-return-value surface so stub-return metadata can flow through one scaffold-only placeholder-return contract before final DLL/FLL stub emission instead of leaving placeholder-return-value execution implicit, the final stub-emission layer now also emits a shared `copperfin_runtime_bridge_execute_placeholder_return_int(...)` helper so final placeholder integer selection flows through one scaffold-only helper before DLL direct return or FLL `_RetInt(...)` surface application instead of staying inline inside the output-specific stub emitters, the shared parsed-int helper layer now also emits the current default integer sentinel through a shared helper instead of repeating the raw inline `-1` token inside the parser, the response-artifact layer now also emits the current empty response-document token through a shared helper instead of repeating the raw inline empty-string literal, the payload layer now emits the current request/response shape contracts plus the current request/response field-name contracts through shared helpers instead of repeating those raw inline tokens, the payload and interpretation layers now emit the current response `status`, `return_value`, and `diagnostics` field-name contracts through shared helpers instead of repeating those raw inline tokens across multiple builders, the failure-policy layer now records non-zero-exit handling, missing-response handling, a deterministic `runtime_host_failure` diagnostics fallback, and the placeholder return fallback value for each stub, and it now emits that diagnostics fallback through a shared helper instead of repeating the raw token inline, the response-validation layer records the expected response media type, schema version, required response fields, and the success-status token expected by the wrapper scaffold before it would accept a host response, and it now emits that success-status token through a shared helper instead of repeating the raw token inline, the request-artifact layer records the serialized request document that would be written to the planned request-path artifact, the request-write layer records the concrete target request path plus overwrite policy that would be used before launch, the response-read layer records the concrete staged response path plus text-read policy that would be used after launch, the response-artifact layer records the raw staged response document payload before any parsing or interpretation, the response-parse layer records the parser kind plus status/value/diagnostics field extraction contract that would be applied to that raw document, the interpreted-result layer records the combined success-status, wrapper-return-surface, and fallback-return contract that would drive the eventual native return path, the native-return layer now also records typed success and fallback integer values alongside the success/fallback native value representations plus final DLL/FLL return surface that would eventually materialize from that interpreted result, reusing `copperfin_parse_runtime_bridge_int_value_representation(...)` to derive those typed values from the existing success/fallback representation metadata instead of hardcoding them again, the return-materialization layer now also emits a shared native-`int` return-surface helper so the current plain-`int` branch no longer repeats that raw inline token, a shared native-`int` placeholder-signature helper so typed `_RetInt(int)`-style matching no longer repeats the raw inline `"(int)"` token, and a shared native return-statement framing helper so the plain-`int`, typed placeholder, and representation fallback branches now all reuse one `return ...;` contract instead of repeating the raw framing tokens before the function falls back to representation-based materialization for any non-`int` surfaces, the outcome-selection layer records the explicit success/fallback branch conditions plus diagnostics field that would govern which native return path is chosen, the return-materialization layer now routes the current `int` / `_RetInt(int)` success/fallback statements through those parsed typed integer values while preserving the existing representation-based fallback path for any non-`int` surfaces, the return-emission layer now records an explicit fallback else-branch statement and composes the emitted return block from the prebuilt success/fallback branch statements instead of re-materializing the fallback return inline, the final-return-adoption layer records how that emitted return block would replace the current placeholder native return in the generated wrapper stub, the return-activation layer now also seeds the future `active_return_block` from that adopted return block while keeping activation disabled so the scaffold still emits the placeholder return today, the stub-return layer now routes its inactive `deferred_return_block` through `return_activation_plan.active_return_block` instead of reaching back to final-adoption metadata, explicitly carries the placeholder fallback integer/value metadata needed by the current helper path, flattens the upstream `activation_mode` / `adoption_mode` contracts for downstream consumption, derives explicit placeholder-helper active/replacement policy booleans from that upstream metadata, and now also emits shared placeholder return-binding and placeholder return-statement helpers so exported stubs, failure-policy fallback metadata, and final-return adoption all consume one shared placeholder return contract instead of repeating raw inline `-1` binding and return-statement literals, while the placeholder-return-value layer carries those activation/adoption mode contracts plus the derived helper-policy booleans alongside the deferred return block, placeholder-emission flag, emitted placeholder return statement, and fallback value metadata so the current helper consumes the full plan-level activation/deferred/emitted/helper-policy contract instead of reconstructing the same policy from string comparisons in the helper body, and the host-toolchain compile check matches the emitted CMake visibility policy so wrapper build checks track only the deliberate callable/data export surface
- Native-wrapper stub-emission admission notes — generated DLL/FLL native-wrapper scaffolds now also emit a shared `copperfin_runtime_bridge_admit_stub_emission(...)` helper plus a narrow `CopperfinRuntimeBridgeStubEmissionAdmission` surface so staged placeholder-return-int admission output and final stub-emission contracts flow through one scaffold-only helper before output-specific stub emission instead of remaining implicit around the final stub-emission seam
- Native-wrapper stub-emission execution notes — generated DLL/FLL native-wrapper scaffolds now also emit a shared `copperfin_runtime_bridge_execute_stub_emission(...)` helper plus a narrow `CopperfinRuntimeBridgeStubEmission` surface so staged placeholder-return-value execution and placeholder-return-int execution flow through one scaffold-only helper before DLL/FLL output-specific stub emission instead of remaining implicit across the final stub-emission execution seam
- Native-wrapper stub-emission return-surface notes — generated DLL/FLL native-wrapper scaffolds now also emit a shared `copperfin_runtime_bridge_build_stub_emission_return_surface(...)` helper plus a narrow `CopperfinRuntimeBridgeStubEmissionReturnSurface` surface so shared stub-emission execution output flows through one scaffold-only helper before DLL/FLL output-specific stub return application instead of remaining implicit across the final stub-emission return-surface seam
- Native-wrapper stub-emission output-application notes — generated DLL/FLL native-wrapper scaffolds now also emit a shared `copperfin_runtime_bridge_apply_stub_emission_output(...)` helper so shared stub-emission return-surface output flows through one scaffold-only helper before the final DLL/FLL return adapter is applied instead of remaining implicit inside the output-specific stub emitters
- Native-wrapper stub-emission emitter notes — generated DLL/FLL native-wrapper scaffolds now also emit a shared `copperfin_runtime_bridge_emit_stub_return_shared(...)` helper so the formerly duplicated DLL/FLL `copperfin_runtime_bridge_emit_stub_return(...)` bodies now flow through one scaffold-only emitter helper before output-specific wrapper forwarding instead of remaining duplicated across the two output-specific emitters
- Native-wrapper stub-emission wrapper notes — generated DLL/FLL native-wrapper scaffolds now also emit a shared `CopperfinRuntimeBridgeStubEmissionWrapper` surface plus `copperfin_runtime_bridge_build_stub_emission_wrapper(...)` so the remaining output-specific `copperfin_runtime_bridge_emit_stub_return(...)` bodies now only construct one wrapper contract before handing off to the shared stub-emission emitter helper instead of forwarding raw return-surface and adapter inputs directly
- Native-wrapper stub-emission wrapper-plan notes — generated DLL/FLL native-wrapper scaffolds now also carry the stub-emission wrapper contract through `CopperfinRuntimeBridgePlaceholderReturnValuePlan`, so exported DLL/FLL stubs now build that wrapper once before constructing the placeholder-return-value plan and then route placeholder returns straight through `copperfin_runtime_bridge_emit_stub_return_shared(...)` instead of keeping separate output-specific stub-return wrapper helpers
- Native-wrapper stub-return wrapper-plan notes — generated DLL/FLL native-wrapper scaffolds now also carry the stub-emission wrapper contract through `CopperfinRuntimeBridgeStubReturnPlan`, so exported DLL/FLL stubs now build that wrapper once before constructing the stub-return plan and then build placeholder-return-value plans straight from the enriched stub-return plan instead of passing the wrapper separately at the placeholder-plan seam
- Native-wrapper return-activation wrapper-plan notes — generated DLL/FLL native-wrapper scaffolds now also carry the stub-emission wrapper contract through `CopperfinRuntimeBridgeReturnActivationPlan`, so exported DLL/FLL stubs now build that wrapper once before constructing the return-activation plan and then build stub-return plans straight from the enriched activation plan instead of passing the wrapper separately at the stub-return-plan seam
- Native-wrapper final-return-adoption wrapper-plan notes — generated DLL/FLL native-wrapper scaffolds now also carry the stub-emission wrapper contract through `CopperfinRuntimeBridgeFinalReturnAdoptionPlan`, so exported DLL/FLL stubs now build that wrapper once before constructing the final-return-adoption plan and then build return-activation plans straight from the enriched final-return-adoption plan instead of passing the wrapper separately at the return-activation-plan seam
- Native-wrapper return-emission wrapper-plan notes — generated DLL/FLL native-wrapper scaffolds now also carry the stub-emission wrapper contract through `CopperfinRuntimeBridgeReturnEmissionPlan`, so exported DLL/FLL stubs now build that wrapper once before constructing the return-emission plan and then build final-return-adoption plans straight from the enriched return-emission plan instead of passing the wrapper separately at the final-return-adoption-plan seam
- Native-wrapper return-materialization wrapper-plan notes — generated DLL/FLL native-wrapper scaffolds now also carry the stub-emission wrapper contract through `CopperfinRuntimeBridgeReturnMaterializationPlan`, so exported DLL/FLL stubs now build that wrapper once before constructing the return-materialization plan and then build return-emission plans straight from the enriched return-materialization plan instead of passing the wrapper separately at the return-emission-plan seam
- Native-wrapper outcome-selection wrapper-plan notes — generated DLL/FLL native-wrapper scaffolds now also carry the stub-emission wrapper contract through `CopperfinRuntimeBridgeOutcomeSelectionPlan`, so exported DLL/FLL stubs now build that wrapper once before constructing the outcome-selection plan and then build return-materialization plans straight from the enriched outcome-selection plan instead of passing the wrapper separately at the return-materialization-plan seam
- Native-wrapper native-return wrapper-plan notes — generated DLL/FLL native-wrapper scaffolds now also carry the stub-emission wrapper contract through `CopperfinRuntimeBridgeNativeReturnPlan`, so exported DLL/FLL stubs now build that wrapper once before constructing the native-return plan and then build outcome-selection plans straight from the enriched native-return plan instead of passing the wrapper separately at the outcome-selection-plan seam
- Native-wrapper interpreted-result wrapper-plan notes — generated DLL/FLL native-wrapper scaffolds now also carry the stub-emission wrapper contract through `CopperfinRuntimeBridgeInterpretedResultPlan`, so exported DLL/FLL stubs now build that wrapper once before constructing the interpreted-result plan and then build native-return plans straight from the enriched interpreted-result plan instead of passing the wrapper separately at the native-return-plan seam
- Native-wrapper response-parse wrapper-plan notes — generated DLL/FLL native-wrapper scaffolds now also carry the stub-emission wrapper contract through `CopperfinRuntimeBridgeResponseParsePlan`, so exported DLL/FLL stubs now build that wrapper once before constructing the response-parse plan and then build interpreted-result plans straight from the enriched response-parse plan instead of passing the wrapper separately at the interpreted-result-plan seam
- Native-wrapper response-artifact wrapper notes — generated DLL/FLL native-wrapper scaffolds now also carry the stub-emission wrapper contract through `CopperfinRuntimeBridgeResponseArtifact`, so exported DLL/FLL stubs now build that wrapper once before constructing the response artifact and then build response-parse plans straight from the enriched response artifact instead of passing the wrapper separately at the response-parse-plan seam
- Native-wrapper response-read wrapper-plan notes — generated DLL/FLL native-wrapper scaffolds now also carry the stub-emission wrapper contract through `CopperfinRuntimeBridgeResponseReadPlan`, so exported DLL/FLL stubs now build that wrapper once before constructing the response-read plan and then build response artifacts straight from the enriched response-read plan instead of passing the wrapper separately at the response-artifact seam
- Native-wrapper request-write wrapper-plan notes — generated DLL/FLL native-wrapper scaffolds now also carry the stub-emission wrapper contract through `CopperfinRuntimeBridgeRequestWritePlan`, so exported DLL/FLL stubs now build that wrapper once before constructing the request-write plan and then build response-read plans straight from the enriched request-write plan instead of passing the wrapper separately at the response-read-plan seam
- Native-wrapper request-artifact wrapper notes — generated DLL/FLL native-wrapper scaffolds now also carry the stub-emission wrapper contract through `CopperfinRuntimeBridgeRequestArtifact`, so exported DLL/FLL stubs now build that wrapper once before constructing the request artifact and then build request-write plans straight from the enriched request artifact instead of passing the wrapper separately at the request-write-plan seam
- Native-wrapper bridge response-contract expectation notes — generated DLL/FLL native-wrapper request JSON now carries expected response media type plus a `response_fields` array serialized from `CopperfinRuntimeBridgePayloadPlan::response_fields`, so runtime-host bridge consumers can produce and validate the matching response envelope from the same wrapper request document
- Native-wrapper response-document validation-routing notes — generated DLL/FLL native-wrapper stubs now pass the executed `response_document` into `copperfin_runtime_bridge_evaluate_response_validation(...)`, and `CopperfinRuntimeBridgeResponseValidationEvaluation` records response-document availability from the response body so response-contract enforcement has the actual bridge payload at the validation seam
- Native-wrapper required response-field validation notes — generated DLL/FLL native-wrapper response validation now checks `response_document` for every field declared by `CopperfinRuntimeBridgeResponseValidationPlan::required_response_fields` and routes to the existing fallback return path when any required response field is absent
- Native-wrapper response media-type validation notes — generated DLL/FLL native-wrapper response validation now extracts the response document's `response_media_type` field and compares it with `CopperfinRuntimeBridgeResponseValidationPlan::expected_response_media_type`, routing to the existing fallback return path when the field is absent or mismatched
- Native-wrapper response schema-version validation notes — generated DLL/FLL native-wrapper response-field contracts now include `schema_version`, and response validation compares the response document's schema-version field with `CopperfinRuntimeBridgeResponseValidationPlan::expected_schema_version`, routing to the existing fallback return path when the field is absent or mismatched
- Native-wrapper runtime-host dispatch execution notes — generated DLL/FLL native-wrapper launch helpers now quote and build a runtime-host command line from `CopperfinRuntimeBridgeDispatchExecution`, execute it through `std::system(...)`, capture the observed exit code, and mark launch success only when that exit code matches the expected exit code instead of returning deterministic launch failure
- Native-wrapper launch-environment dispatch notes — generated DLL/FLL native-wrapper dispatch execution now carries `CopperfinRuntimeBridgeLaunchPlan::environment` into command construction, and runtime-host command lines now apply those environment assignments before launching the host
- Native-wrapper missing-response document-evaluation notes — generated DLL/FLL native-wrapper stubs now pass the executed `response_document` into `copperfin_runtime_bridge_evaluate_missing_response(...)`, and missing-response policy treats the response as missing only when an existing response is required and the read document is empty
- Native-wrapper bridge request-field serialization notes — generated DLL/FLL native-wrapper request JSON now emits a `request_fields` array serialized from `CopperfinRuntimeBridgePayloadPlan::request_fields`, so runtime-host bridge consumers can inspect the exact request contract carried by the wrapper request document
- Native-wrapper bridge request-field contract notes — generated DLL/FLL native-wrapper `CopperfinRuntimeBridgePayloadPlan::request_fields` now declares the same descriptor metadata fields serialized by the bridge request document, so the request-field contract stays synchronized with routine kind, source provenance, parameter declaration style, parameter-name, schema-version, export, arity, media-type, and parameter payload fields
- Studio builder/wizard registry notes — Studio now exposes a context-aware VFP-compatible builder and wizard registry for form, class, control, report, label, project, and data-environment designer surfaces, preserving `builder.app`, `ReportBuilder.app`, and `Wizards` equivalence metadata while giving modern designer shells stable Copperfin entry-point tokens and per-context launch, invocation-admission, dispatch, and injected execution seams to filter and run relevant actions by context; dispatch catalogs now route through the shared admission catalog seam, `copperfin_studio_host --builder-launch-catalog` plus `--builder-invocation-admission-catalog` expose the non-executing launch/admission catalogs as JSON without opening UI, spawning builders, or mutating assets, and `copperfin_studio_host --builder-execute` exposes explicitly admitted builder/wizard dispatch execution with launch-command, executed-command, observed-exit-code, and no-stale-metadata failure reporting. The shared VSIX/standalone Builders pane now invokes that contract only through the explicit `COPPERFIN_BUILDER_LAUNCH_COMMAND` configuration; absent configuration remains a localized no-spawn boundary.
- Studio toolbox palette notes — Studio now exposes a VFP-compatible toolbox palette registry for common form, class, container, and report designer controls, including VFP class/baseclass metadata, default object-name prefixes, container flags, context filtering, and non-mutating launch catalogs across known Studio selection contexts so modern shells can drive toolbox creation without hardcoded UI-only control lists; toolbox dispatch now also has an injected execution seam with explicit admission, item metadata validation, launch observation, executed-state, and no-stale-metadata failure reporting; `copperfin_studio_host --toolbox-palette-launch-catalog` exposes the launch catalog as JSON without opening UI, spawning processes, creating controls, or mutating assets, and `copperfin_studio_host --toolbox-execute` exposes explicitly admitted toolbox dispatch execution with launch-command, executed-command, observed-exit-code, item metadata, and failure reporting.
- Studio context-editor action notes — Studio now exposes selection-context action metadata, non-executing launch catalogs, invocation-admission catalogs, dispatch catalogs, aggregate designer catalogs, toolbox palette admission catalogs, and toolbox dispatch catalogs for property-grid, method-editor, expression-editor, builder, toolbox, data-environment, and project-navigation surfaces so designer hosts can choose relevant editor commands for visual objects, report expressions, project items, and data-environment selections without hardcoded UI conditionals; editor-action dispatch now also has an injected execution seam with explicit admission, launch observation, executed-state, and no-stale-metadata failure reporting; `copperfin_studio_host --editor-action-launch-catalog`, `--editor-action-invocation-admission-catalog`, `--editor-action-execute`, and `--toolbox-invocation-admission-catalog` expose selected catalogs or admitted execution results as JSON.
- Studio designer-context aggregation notes — Studio now exposes a single active-selection context query that combines the context-aware editor action registry, builder/wizard registry, and toolbox palette registry so hosts can populate designer panes and commands from one filtered model for visual objects, report expressions, project items, and data-environment selections; aggregate designer dispatch now also has an execution seam that composes editor-action, builder, and toolbox execution with strict aggregate preflight so invalid aggregate inputs cannot launch partial child executions, `copperfin_studio_host --designer-execute` exposes that admitted aggregate execution path as JSON with child identity metadata, child dispatch argument arrays, child execution-state metadata, child process summaries, and exact child executed-command strings, and both `copperfin_studio_host --designer-dispatch-catalog` and `--designer-dispatch-execution-catalog` preserve nested child dispatch command tokens and dispatch arguments for non-mutating aggregate inspection.
- Studio selection-context builder launch/admission/dispatch notes — Studio now exposes non-executing builder/wizard launch, invocation-admission, and dispatch catalogs for one selected Studio context, so visual-object selections can preserve mixed form/control builder metadata and menu/data-environment selections can expose their context-specific builders without opening UI, spawning builders, or mutating assets; `copperfin_studio_host --selection-builder-launch-catalog`, `--selection-builder-invocation-admission-catalog`, and `--selection-builder-dispatch-catalog` expose the selection-scoped catalogs as JSON.
- Studio opened-document designer-context notes — opened Studio document models now carry default designer-context aggregates derived from asset kind, so form/class, report/label, project, and table/database-container assets expose relevant editor actions, builder/wizard entries, and toolbox entries directly from `open_document`.
- Studio host designer-context JSON notes — `copperfin_studio_host --json` now serializes opened-document designer contexts with stable selection-context tokens, editor action descriptors, builder/wizard descriptors, and toolbox item descriptors so external Studio and Visual Studio shells can consume the same context-aware model as in-process hosts.
- Studio host report-layout provenance JSON notes — `copperfin_studio_host --json` now serializes report/label layout provenance from `StudioReportLayoutSnapshot`, including document-title provenance, live/deleted setting/section/object counts, deleted collections, section/object raw codes, field ordinals, memo block numbers, memo-line indexes, highlight provenance, and unplaced-object counts for external report and label designers.
- Studio host selected report-section JSON notes — `copperfin_studio_host --json --record <section-record>` now exposes `selectedReportSectionAvailable` plus a provenance-rich `selectedReportSection` when the active report/label selection is a band record, and reports false/null for non-section selections.
- Studio host selected report-object JSON notes — `copperfin_studio_host --json --record <layout-object-record>` now exposes `selectedReportObjectAvailable` plus a provenance-rich `selectedReportObject` when the active report/label selection is a layout object record, and reports false/null for non-object selections.
- Studio host selected report-object section JSON notes — `copperfin_studio_host --json --record <layout-object-record>` now exposes `selectedReportObjectSectionAvailable` plus a provenance-rich `selectedReportObjectSection` for section-contained report/label layout objects, and reports false/null for unplaced, deleted, non-object, or unavailable selections.
- Studio host selected report-settings JSON notes — `copperfin_studio_host --json --record <root-settings-record>` now exposes `selectedReportSettingsAvailable` plus provenance-rich `selectedReportSettings` for report/label root settings, and reports false/null for non-settings selections.
- Studio host report-selection kind JSON notes — `copperfin_studio_host --json` now exposes `selectedReportSelectionAvailable` and `selectedReportSelectionKind` (`settings`, `section`, `object`, or `none`) so report/label designer hosts can branch on the active selection without probing each selected report payload.
- Studio host report printer-identity summary JSON notes — `copperfin_studio_host --json` now exposes additive `driverAvailable`/`driver`, `deviceAvailable`/`device`, and `outputAvailable`/`output` fields in the shared report-layout summary for FRX/LBX root settings, so hosts can consume printer identity without re-scanning raw settings arrays.
- Studio report object containing-section metadata notes — report/label layout objects now carry containing section id, containing section record index, and section-relative top coordinates in the core report layout model and Studio host JSON, with explicit null/missing metadata for unplaced or deleted objects.
- Studio report object section-order metadata notes — report/label layout objects now carry zero-based object order and object count within their containing section in the core report layout model and Studio host JSON, with explicit null/missing order metadata for unplaced or deleted objects.
- Studio report section order metadata notes — report/label sections now carry zero-based section order and live section count in the core report layout model, full Studio host report-layout JSON, and selected-section JSON, with explicit null/missing order metadata for deleted sections.
- Studio report layout bottom-edge metadata notes — report/label sections and layout objects now carry explicit bottom-edge coordinates in the core report layout model and Studio host JSON, including section-relative object bottom coordinates for section-contained objects while unplaced or deleted objects avoid fabricating relative section bottoms.
- Studio report layout right-edge metadata notes — report/label layout objects now carry explicit right-edge coordinates in the core report layout model and Studio host JSON so designer clients can consume full horizontal object spans without recomputing from left and width fields.
- Studio report layout nudge mutation notes — Studio host `--nudge-object` now has regression coverage proving stable-selector mutation of FRX report layout object `HPOS`/`VPOS` fields and refreshed report-layout JSON recomputation of absolute, edge, section-relative, and containing-section geometry after the mutation.
- Studio report layout alignment mutation notes — Studio host `--align-object --alignment-mode left` now has regression coverage proving stable-selector alignment of FRX report layout object `HPOS` fields and refreshed report-layout JSON recomputation of horizontal geometry after the mutation while preserving vertical and containing-section metadata.
- Studio report layout resize mutation notes — Studio host `--resize-object --resize-mode size` now has regression coverage proving stable-selector resizing of FRX report layout object `WIDTH`/`HEIGHT` fields and refreshed report-layout JSON recomputation of object spans after the mutation while preserving position and containing-section metadata.
- Studio report layout snap-to-grid mutation notes — Studio host `--snap-object --snap-mode both` now has regression coverage proving stable-selector grid snapping of FRX report layout object `HPOS`/`VPOS` fields and refreshed report-layout JSON recomputation of absolute, edge, section-relative, and containing-section geometry after the mutation.
- Studio report layout delete-state mutation notes — Studio host `--delete-object` now has regression coverage proving stable-selector deletion of FRX report layout object records and refreshed report-layout JSON movement from live section membership into deleted report objects while preserving selected-object metadata and false/null containing-section metadata.
- Studio report layout restore mutation notes — Studio host `--restore-object` now has regression coverage proving stable-selector restoration of deleted FRX report layout object records and refreshed report-layout JSON movement back into live section membership with selected-object and selected containing-section metadata available again.
- Studio deleted report layout object expression edit notes — Studio host `--set-property --record <deleted-layout-object-record> --property-name EXPR` now has regression coverage proving deleted FRX/LBX layout-object expression memo edits persist, refresh deleted-object and selected deleted-object expression metadata, and keep containing-section metadata unavailable/null instead of fabricating live section membership.
- Studio deleted report layout object expression clear notes — Studio host `--clear-property --record <deleted-layout-object-record> --property-name EXPR` now has regression coverage proving deleted FRX/LBX layout-object expression clears blank the memo property, refresh deleted-object and selected deleted-object expression metadata with fallback titles, and keep containing-section metadata unavailable/null instead of fabricating live section membership.
- Studio deleted report layout object font edit notes — Studio host `--set-property --record <deleted-layout-object-record> --property-name FONTFACE` now has regression coverage proving deleted FRX/LBX layout-object font memo edits persist, refresh deleted-object and selected deleted-object highlight metadata, and keep containing-section metadata unavailable/null instead of fabricating live section membership.
- Studio deleted report layout object font clear notes — Studio host `--clear-property --record <deleted-layout-object-record> --property-name FONTFACE` now has regression coverage proving deleted FRX/LBX layout-object font clears remove seeded font highlights, refresh deleted-object and selected deleted-object highlight metadata, and keep containing-section metadata unavailable/null instead of fabricating live section membership.
- Studio deleted report layout object width edit notes — Studio host `--set-property --record <deleted-layout-object-record> --property-name WIDTH` now has regression coverage proving deleted FRX/LBX layout-object width edits persist, refresh deleted-object and selected deleted-object right-edge geometry, and keep containing-section metadata unavailable/null instead of fabricating live section membership.
- Studio deleted report layout object width clear notes — Studio host `--clear-property --record <deleted-layout-object-record> --property-name WIDTH` now has regression coverage proving deleted FRX/LBX layout-object width clears recompute right-edge geometry, refresh deleted-object and selected deleted-object geometry metadata, and keep containing-section metadata unavailable/null instead of fabricating live section membership.
- Studio report layout distribution mutation notes — Studio host `--distribute-object --distribution-mode horizontal` now has regression coverage proving stable-selector redistribution of FRX report layout object `HPOS` fields and refreshed report-layout JSON recomputation of object coordinates while preserving containing-section and section object order/count metadata.
- Studio report layout reorder mutation notes — Studio host `--reorder-object --placement before` now has regression coverage proving stable-selector reorder of FRX report layout object records and refreshed report-layout JSON recomputation of section object indexes for tied-geometry objects.
- Studio report layout duplicate mutation notes — Studio host `--duplicate-object` now has regression coverage proving stable-selector duplication of FRX report layout object records, replacement `UNIQUEID` persistence, and refreshed report-layout JSON membership/index/count metadata for the appended copy.
- Studio report layout rename identity mutation notes — Studio host `--rename-object` now has regression coverage proving stable-selector replacement of FRX report layout object `UNIQUEID` values while preserving record order and refreshed live section membership/index/count metadata.
- Studio report section delete-state mutation notes — Studio host `--delete-object --record <section-record>` now has regression coverage proving FRX section-row delete flags persist and refreshed report-layout JSON moves the section to deleted-section metadata while leaving former section objects unplaced instead of fabricating containing sections.
- Studio report section restore mutation notes — Studio host `--restore-object --record <section-record>` now has regression coverage proving deleted FRX section rows can be restored, refreshed report-layout JSON returns them to live section metadata, and former section objects regain containing-section membership.
- Studio report settings delete-state mutation notes — Studio host `--delete-object --record <settings-record>` now has regression coverage proving FRX root settings delete flags persist and refreshed report-layout JSON moves root settings to deleted-settings metadata without disturbing section/object metadata.
- Studio report settings restore mutation notes — Studio host `--restore-object --record <settings-record>` now has regression coverage proving deleted FRX root settings rows can be restored and refreshed report-layout JSON returns root settings to live settings metadata without disturbing section/object metadata.
- Studio deleted report settings selection notes — Studio host `--json --record <settings-record>` now has regression coverage proving DBF-deleted root settings rows still classify as report settings selections and expose selected-settings provenance while live/deleted settings counts remain distinct.
- Studio deleted report section selection notes — Studio host `--json --record <section-record>` now has regression coverage proving DBF-deleted section rows still classify as report section selections and expose selected-section metadata while live/deleted section counts remain distinct.
- Studio deleted report object selection notes — Studio host `--json --record <layout-object-record>` now has regression coverage proving DBF-deleted report layout objects still classify as report object selections, expose deleted selected-object metadata, and keep containing-section metadata explicitly unavailable.
- Studio unplaced report object selection notes — Studio host `--json --record <layout-object-record>` now has regression coverage proving live unplaced report layout objects classify as report object selections, expose selected-object metadata, and keep containing-section metadata explicitly unavailable.
- Studio label layout parity notes — Studio host `.lbx` label assets now have regression coverage proving `reportLayout.isLabel`, selected label object metadata, selected label section metadata, live settings, live sections, and containing-section metadata use the same JSON contract as `.frx` report assets.
- Studio label layout nudge mutation notes — Studio host `.lbx` label assets now have regression coverage proving `--nudge-object` mutates stable-selector label layout object `HPOS`/`VPOS` fields and refreshed label report-layout JSON recomputes object geometry while preserving `isLabel`.
- Studio label layout alignment mutation notes — Studio host `.lbx` label assets now have regression coverage proving `--align-object --alignment-mode left` mutates stable-selector label layout object `HPOS` fields and refreshed label report-layout JSON recomputes horizontal geometry while preserving `isLabel`.
- Studio label layout resize mutation notes — Studio host `.lbx` label assets now have regression coverage proving `--resize-object --resize-mode size` mutates stable-selector label layout object `WIDTH`/`HEIGHT` fields and refreshed label report-layout JSON recomputes span and edge geometry while preserving `isLabel`.
- Studio label layout snap-to-grid mutation notes — Studio host `.lbx` label assets now have regression coverage proving `--snap-object --snap-mode both` mutates stable-selector label layout object `HPOS`/`VPOS` fields to grid-aligned values and refreshed label report-layout JSON recomputes geometry while preserving `isLabel`.
- Studio label layout delete-state mutation notes — Studio host `.lbx` label assets now have regression coverage proving `--delete-object` marks stable-selector label layout objects deleted, moves them into deleted-object metadata, keeps selected deleted-object JSON available, and preserves `isLabel`.
- Studio label layout restore mutation notes — Studio host `.lbx` label assets now have regression coverage proving `--restore-object` clears stable-selector label layout object delete flags, restores live section membership and selected containing-section metadata, and preserves `isLabel`.
- Studio label layout distribution mutation notes — Studio host `.lbx` label assets now have regression coverage proving `--distribute-object --distribution-mode horizontal` redistributes stable-selector label layout object `HPOS` values, preserves vertical geometry and size, refreshes section order/count metadata, and preserves `isLabel`.
- Studio label layout reorder mutation notes — Studio host `.lbx` label assets now have regression coverage proving `--reorder-object --placement before` persists stable-selector physical object order changes, refreshes section object index/count metadata, and preserves `isLabel`.
- Studio label layout duplicate mutation notes — Studio host `.lbx` label assets now have regression coverage proving `--duplicate-object --new-unique-id` appends a copied label layout object with the requested replacement `UNIQUEID`, refreshes live section membership/index/count metadata, and preserves `isLabel`.
- Studio label layout rename identity mutation notes — Studio host `.lbx` label assets now have regression coverage proving `--rename-object --new-unique-id` replaces stable-selector label layout object `UNIQUEID` values while preserving object count/order, refreshing live section membership metadata, and preserving `isLabel`.
- Studio label section delete-state mutation notes — Studio host `.lbx` label assets now have regression coverage proving `--delete-object --record <section-record>` persists section delete flags, moves label sections into deleted-section metadata, preserves selected deleted-section JSON, leaves former section objects unplaced without fabricated containing-section metadata, and preserves `isLabel`.
- Studio label section restore mutation notes — Studio host `.lbx` label assets now have regression coverage proving `--restore-object --record <section-record>` clears section delete flags, restores live section counts, clears deleted-section counts, returns former unplaced objects to section membership, restores containing-section metadata, and preserves `isLabel`.
- Studio label settings delete-state mutation notes — Studio host `.lbx` label assets now have regression coverage proving `--delete-object --record <settings-record>` persists root/settings delete flags, moves root settings into deleted-setting metadata, preserves selected deleted-settings JSON, preserves section/object metadata, and preserves `isLabel`.
- Studio label settings restore mutation notes — Studio host `.lbx` label assets now have regression coverage proving `--restore-object --record <settings-record>` clears root/settings delete flags, restores live settings counts, clears deleted-setting counts, preserves selected settings JSON, preserves section/object metadata, and preserves `isLabel`.
- Studio selected label settings JSON notes — Studio host `.lbx` label assets now have regression coverage proving `--json --record <settings-record>` exposes shared `selectedReportSettings` JSON, selected settings kind/availability, memo-line and direct setting provenance, section metadata, layout-object metadata, and `isLabel`.
- Studio selected deleted label settings JSON notes — Studio host `.lbx` label assets now have regression coverage proving `--json --record <deleted-settings-record>` exposes shared `selectedReportSettings` JSON, selected settings kind/availability, deleted-setting counts/provenance, section metadata, deleted-object metadata, and `isLabel`.
- Studio selected deleted label section JSON notes — Studio host `.lbx` label assets now have regression coverage proving `--json --record <deleted-section-record>` exposes shared selected-section JSON, selected section kind/availability, deleted-section counts/provenance, unplaced former section objects without fabricated containing-section metadata, and `isLabel`.
- Studio selected deleted label object JSON notes — Studio host `.lbx` label assets now have regression coverage proving `--json --record <deleted-object-record>` exposes shared selected-object JSON, selected object kind/availability, deleted-object counts, explicit null selected containing-section metadata, and `isLabel`.
- Studio selected unplaced label object JSON notes — Studio host `.lbx` label assets now have regression coverage proving `--json --record <unplaced-object-record>` exposes shared selected-object JSON, selected object kind/availability, unplaced-object counts, explicit null selected containing-section metadata, and `isLabel`.
- Studio unselected label layout summary JSON notes — Studio host `.lbx` label assets now have regression coverage proving `--json` without `--record` exposes shared report-layout summary JSON, label identity, live setting/section counts, deleted/unplaced object counts, setting provenance, and explicit `selectedReportSelectionKind: none` no-selection metadata.
- Studio selected label section no-object JSON notes — Studio host `.lbx` label assets now have regression coverage proving `--json --record <section-record>` exposes shared selected-section JSON while keeping selected-object and containing-object-section metadata explicitly unavailable/null.
- Studio selected deleted label section no-object JSON notes — Studio host `.lbx` label assets now have regression coverage proving `--json --record <deleted-section-record>` exposes shared deleted selected-section JSON while keeping selected-object and containing-object-section metadata explicitly unavailable/null.
- Studio selected label settings no-section/object JSON notes — Studio host `.lbx` label assets now have regression coverage proving `--json --record <settings-record>` exposes shared selected-settings JSON while keeping selected-section, selected-object, and containing-object-section metadata explicitly unavailable/null.
- Studio selected deleted label settings no-section/object JSON notes — Studio host `.lbx` label assets now have regression coverage proving `--json --record <deleted-settings-record>` exposes shared deleted selected-settings JSON while keeping selected-section, selected-object, and containing-object-section metadata explicitly unavailable/null.
- Studio selected label object no-section/settings JSON notes — Studio host `.lbx` label assets now have regression coverage proving `--json --record <object-record>` exposes shared selected-object JSON and containing-object-section metadata while keeping selected-section and selected-settings metadata explicitly unavailable/null.
- Studio selected deleted label object no-section/settings JSON notes — Studio host `.lbx` label assets now have regression coverage proving `--json --record <deleted-object-record>` exposes shared selected deleted-object JSON and null containing-object-section metadata while keeping selected-section and selected-settings metadata explicitly unavailable/null.
- Studio selected unplaced label object no-section/settings JSON notes — Studio host `.lbx` label assets now have regression coverage proving `--json --record <unplaced-object-record>` exposes shared selected unplaced-object JSON and null containing-object-section metadata while keeping selected-section and selected-settings metadata explicitly unavailable/null.
- Studio selected report object no-section/settings JSON notes — Studio host `.frx` report assets now have regression coverage proving `--json --record <object-record>` exposes shared selected-object JSON and containing-object-section metadata while keeping selected-section and selected-settings metadata explicitly unavailable/null.
- Studio selected deleted report object no-section/settings JSON notes — Studio host `.frx` report assets now have regression coverage proving `--json --record <deleted-object-record>` exposes shared selected deleted-object JSON and null containing-object-section metadata while keeping selected-section and selected-settings metadata explicitly unavailable/null.
- Studio selected unplaced report object no-section/settings JSON notes — Studio host `.frx` report assets now have regression coverage proving `--json --record <unplaced-object-record>` exposes shared selected unplaced-object JSON and null containing-object-section metadata while keeping selected-section and selected-settings metadata explicitly unavailable/null.
- Studio selected report section no-object/settings JSON notes — Studio host `.frx` report assets now have regression coverage proving `--json --record <section-record>` exposes shared selected-section JSON while keeping selected-object, containing-object-section, and selected-settings metadata explicitly unavailable/null.
- Studio selected deleted report section no-object/settings JSON notes — Studio host `.frx` report assets now have regression coverage proving `--json --record <deleted-section-record>` exposes shared deleted selected-section JSON while keeping selected-object, containing-object-section, and selected-settings metadata explicitly unavailable/null.
- Studio selected report settings no-section/object JSON notes — Studio host `.frx` report assets now have regression coverage proving `--json --record <settings-record>` exposes shared selected-settings JSON while keeping selected-section, selected-object, and containing-object-section metadata explicitly unavailable/null.
- Studio selected deleted report settings no-section/object JSON notes — Studio host `.frx` report assets now have regression coverage proving `--json --record <deleted-settings-record>` exposes shared deleted selected-settings JSON while keeping selected-section, selected-object, and containing-object-section metadata explicitly unavailable/null.
- Studio host selection-context override notes — Studio launch requests now accept repeatable `--selection-context` tokens so external hosts can request active visual-object, visual-method, report-expression, project-item, or data-environment context surfaces explicitly instead of relying only on asset-kind defaults.
- Studio host method-symbol inference notes — form/class launches with method-like symbols such as `cmdSave.Click` now infer the visual-method designer context automatically when no explicit selection-context override is present, aligning default context-aware editor output with Visual Studio method navigation.
- Studio launch-selection metadata notes — opened Studio documents and Studio host JSON now preserve the requested selection symbol, line, column, and record index so designer hosts can correlate active context output with the Visual Studio navigation target.
- Studio/Visual Studio launch-contract error notes — `test_studio_host` now covers malformed and missing numeric selection values for VS launch-contract `--record`, `--line`, and `--column` arguments, proving those parser paths reject invalid navigation metadata with explicit errors.
- Studio DataEnvironment symbol inference notes — form/class launches targeting DataEnvironment symbols such as `Dataenvironment.OpenTables` now infer the data-environment designer context before generic visual-method fallback, keeping data-environment actions and builders visible for those navigation targets.
- Studio designer context count notes — designer-context results and Studio host JSON now expose editor-action, builder, and toolbox-item counts derived from the filtered context descriptor vectors.
- Studio visual context builder notes — visual-object designer contexts now expose the VFP-compatible form builder alongside existing control/grid builders, while visual-method contexts keep the narrower control-builder set.
- Studio label context notes — LBX/LBT documents now use an explicit `label_expression` designer context with shared expression editing, report-safe toolbox items, and label-wizard builder metadata instead of inheriting report-builder metadata.
- Studio class context notes — VCX/VCT documents now use an explicit `class_designer` designer context with property-grid, method-editor, class-safe toolbox items, and class-builder metadata instead of inheriting form/control builder metadata from the generic visual-object context.
- Studio menu context notes — MNX/MNT documents now use an explicit `menu_item` designer context with property-grid actions, a dedicated menu command/detail editor action (`edit-menu-command` / `studio.menu_command_editor.open`), and menu-designer builder metadata, while reporting zero toolbox items and excluding unrelated form/report builder metadata.
- Studio container context notes — Studio launch requests can now target an explicit `container_object` designer context that exposes property-grid, method-editor, control/grid builder metadata, and container-safe toolbox items without inheriting top-level form/class/report/menu/project/data-environment builders.
- Studio selected-container inference notes — form/class launches with a selected Container, PageFrame, Page, Grid, or Column record now infer the `container_object` designer context when no explicit selection-context override is present, keeping nested container editing on container-safe builders and toolbox entries.
- Studio report/label DataEnvironment inference notes — DataEnvironment symbols and selected DataEnvironment records now infer the `data_environment` designer context for report and label assets as well as form/class assets, while expression-context defaults remain unchanged for ordinary FRX/LBX launches.
- Studio toolbox descriptor creation notes — Studio now resolves toolbox palette descriptors into rollback-safe VFP visual-object create requests through `create_visual_object_from_toolbox_item`, including default object-name generation, descriptor class/baseclass mapping, optional identity/parent metadata, caller-provided field values, and no-mutation failure for unknown toolbox item ids.
- Studio selection-context toolbox creation execution notes — Studio now resolves selected-context single and ordered batch toolbox creates through `create_visual_object_from_toolbox_selection` and `create_visual_objects_from_toolbox_selection`, preserving launch metadata, generated-name reservation, explicit per-item identity/parent/field values, record indexes, created-object metadata, and no-mutation failure behavior for unsupported selections or context-incompatible toolbox items.
- Studio toolbox dispatch-sourced creation execution notes — Studio now executes admitted toolbox palette dispatch single-item and ordered batch creates through `create_visual_object_from_toolbox_dispatch` and `create_visual_objects_from_toolbox_dispatch`, preserving dispatch context, selected-parent defaults, generated or explicit identity metadata, lower-level create-result metadata, and no-mutation failure behavior for non-admitted, unavailable, stale, duplicate, or lower-layer invalid requests.
- Studio host dispatch-sourced creation execution JSON notes — `copperfin_studio_host` now exposes `--toolbox-create-from-dispatch` and `--toolbox-create-batch-from-dispatch`, routing admitted toolbox palette dispatches into single-object or ordered batch toolbox creation while emitting dispatch-sourced create-plan or batch-plan metadata, lower-level create-result metadata, created-object metadata, dry-run state, mutation state, parser errors, and clean no-stale-metadata failure output.
- Studio host toolbox-create JSON notes — `copperfin_studio_host` now exposes toolbox descriptor creation through `--toolbox-create`, `--selection-toolbox-create`, `--toolbox-create-batch`, and `--selection-toolbox-create-batch` plus optional identity, parent, and repeatable field-value arguments, returning deterministic JSON result metadata for external designer shells.
- Studio toolbox creation context-filter notes — toolbox descriptor creation now accepts an optional toolbox context and rejects context-incompatible controls, such as form-only TextBox creation in report contexts, without mutating the asset; the Studio host exposes this through `--toolbox-context`.
- Studio toolbox creation planning notes — Studio now exposes non-mutating single and batch toolbox creation planners that validate descriptor metadata, toolbox context compatibility, generated or explicit object names, identity collisions, parent metadata, and caller field values before any asset write.
- Studio toolbox create-from-dispatch planning notes — Studio now composes admitted toolbox palette dispatches with non-mutating single and ordered batch creation planners, preserving dispatch context, selected-parent defaults, generated-name reservation, per-item overrides, and no-mutation failure behavior before any asset write.
- Studio host toolbox creation planning JSON notes — `copperfin_studio_host` now exposes `--toolbox-create-plan`, `--selection-toolbox-create-plan`, `--toolbox-create-batch-plan`, `--selection-toolbox-create-batch-plan`, `--toolbox-create-from-dispatch-plan`, `--toolbox-create-batch-from-dispatch-plan`, `--toolbox-create-plan-catalog`, `--selection-toolbox-create-plan-catalog`, `--toolbox-create-batch-plan-catalog`, and `--selection-toolbox-create-batch-plan-catalog` so external designer shells can preview single-item, selected-context single-item, ordered batch, selected-context ordered batch, dispatch-sourced single-item, dispatch-sourced batch, per-context single-item catalog, selected-context single-item catalog, per-context batch catalog, and selected-context batch catalog creates without mutating visual assets; execution host JSON now includes `--toolbox-create-from-dispatch` and `--toolbox-create-batch-from-dispatch` for admitted dispatch-sourced creation.
- Studio toolbox creation dispatch planning notes — Studio now exposes non-executing dispatch planners for single, batch, dispatch-sourced single-item, dispatch-sourced ordered batch, single-item catalog, selected-context single-item catalog, context-wide batch catalog, and selected-context batch catalog toolbox creates, with explicit create-operation admission required before dispatch arguments claim mutation intent.
- Studio host toolbox creation dispatch JSON notes — `copperfin_studio_host` now exposes `--toolbox-create-dispatch-plan`, `--selection-toolbox-create-dispatch-plan`, `--toolbox-create-dispatch-from-dispatch-plan`, `--toolbox-create-batch-dispatch-plan`, `--toolbox-create-batch-dispatch-from-dispatch-plan`, `--toolbox-create-dispatch-catalog`, `--selection-toolbox-create-dispatch-catalog`, `--toolbox-create-batch-dispatch-catalog`, and `--selection-toolbox-create-batch-dispatch-catalog`, emitting deterministic create-command argument contracts while keeping `executed` false and leaving visual assets unchanged.
- Studio host stable-selector property edit notes — `copperfin_studio_host --set-property` now accepts `--object-name` and `--unique-id` selectors, so external designer hosts can edit selected controls by stable VFP object identity instead of depending only on DBF record indexes.
- Studio host clear-property command notes — `copperfin_studio_host --clear-property` now exposes rollback-safe visual property clearing by record index, object name, or unique id, with ambiguous set/clear requests rejected before mutation.
- Studio host rename-property command notes — `copperfin_studio_host --rename-property` now exposes rollback-safe memo-backed visual property renaming by record index, object name, or unique id, with `--new-property-name` validation and ambiguous property command rejection before mutation.
- Studio host delete-object command notes — `copperfin_studio_host --delete-object` now exposes rollback-safe selected-object deletion by record index, object name, or unique id, with delete/property command ambiguity rejected before mutation.
- Studio host restore-object command notes — `copperfin_studio_host --restore-object` now exposes rollback-safe selected-object restoration by record index, object name, or unique id, with delete/restore/property command ambiguity rejected before mutation.
- Studio host duplicate-object command notes — `copperfin_studio_host --duplicate-object` now exposes rollback-safe selected-object duplication by record index, object name, or unique id, accepts replacement object/name/unique-id fields, and rejects duplicate/delete/restore/property command ambiguity before mutation.
- Studio host rename-object command notes — `copperfin_studio_host --rename-object` now exposes rollback-safe selected-object identity renaming by record index, object name, or unique id, accepts replacement object/name/unique-id fields, and rejects empty identity plus rename-object/delete/restore/duplicate/property command ambiguity before mutation.
- Studio host reparent-object command notes — `copperfin_studio_host --reparent-object` now exposes rollback-safe selected-object reparenting by record index, object name, or unique id, accepts parent object-name/unique-id selectors plus `--clear-parent`, and rejects missing parent selectors plus reparent-object/delete/restore/duplicate/rename-object/property command ambiguity before mutation.
- Studio host reorder-object command notes — `copperfin_studio_host --reorder-object` now exposes rollback-safe selected-object reordering by record index, object name, or unique id, accepts front/back/before/after placement with relative target object-name/unique-id selectors, and rejects missing placement plus reorder-object/delete/restore/duplicate/rename-object/reparent-object/property command ambiguity before mutation.
- Studio host group-object command notes — `copperfin_studio_host --group-object` now exposes rollback-safe selected-child grouping through repeated `--group-child-object-name` / `--group-child-unique-id` selectors and repeated `--field-value name=value` group-container assignments, and rejects group-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/ungroup-object/property command ambiguity before mutation.
- Studio host align-object command notes — `copperfin_studio_host --align-object` now exposes rollback-safe selected-object alignment through stable `--anchor-object-name` / `--anchor-unique-id` selectors, repeated `--align-target-object-name` / `--align-target-unique-id` selectors, and `--alignment-mode left|right|top|bottom|horizontal-center|vertical-center`, and rejects align-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/ungroup-object/property command ambiguity before mutation.
- Studio host resize-object command notes — `copperfin_studio_host --resize-object` now exposes rollback-safe selected-object resize-to-anchor behavior through stable `--anchor-object-name` / `--anchor-unique-id` selectors, repeated `--resize-target-object-name` / `--resize-target-unique-id` selectors, and `--resize-mode width|height|size`, and rejects resize-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/ungroup-object/property command ambiguity before mutation.
- Studio host distribute-object command notes — `copperfin_studio_host --distribute-object` now exposes rollback-safe selected-object distribution through repeated `--distribute-target-object-name` / `--distribute-target-unique-id` selectors and `--distribution-mode horizontal|vertical`, and rejects distribute-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/ungroup-object/property command ambiguity before mutation.
- Studio host snap-object command notes — `copperfin_studio_host --snap-object` now exposes rollback-safe selected-object snap-to-grid behavior through repeated `--snap-target-object-name` / `--snap-target-unique-id` selectors, `--snap-mode horizontal|vertical|both`, `--grid-width`, and `--grid-height`, and rejects snap-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/ungroup-object/property command ambiguity before mutation.
- Studio host nudge-object command notes — `copperfin_studio_host --nudge-object` now exposes rollback-safe selected-object nudging through repeated `--nudge-target-object-name` / `--nudge-target-unique-id` selectors, `--nudge-mode horizontal|vertical|both`, `--delta-hpos`, and `--delta-vpos`, and rejects nudge-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/ungroup-object/property command ambiguity before mutation.
- Studio host tab-order-object command notes — `copperfin_studio_host --tab-order-object` now exposes rollback-safe selected-object TABINDEX sequencing through repeated `--tab-order-target-object-name` / `--tab-order-target-unique-id` selectors and optional `--starting-tab-index`, and rejects tab-order-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/ungroup-object/property command ambiguity before mutation.
- Studio host tab-stop-object command notes — `copperfin_studio_host --tab-stop-object` now exposes rollback-safe selected-object TABSTOP assignment through repeated `--tab-stop-target-object-name` / `--tab-stop-target-unique-id` selectors and `--tab-stop true|false`, and rejects tab-stop-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/ungroup-object/property command ambiguity before mutation.
- Studio host visibility-object command notes — `copperfin_studio_host --visibility-object` now exposes rollback-safe selected-object VISIBLE assignment through repeated `--visibility-target-object-name` / `--visibility-target-unique-id` selectors and `--visible true|false`, and rejects visibility-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/ungroup-object/property command ambiguity before mutation.
- Studio host enabled-object command notes — `copperfin_studio_host --enabled-object` now exposes rollback-safe selected-object ENABLED assignment through repeated `--enabled-target-object-name` / `--enabled-target-unique-id` selectors and `--enabled true|false`, and rejects enabled-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/visibility-object/ungroup-object/property command ambiguity before mutation.
- Studio host read-only-object command notes — `copperfin_studio_host --read-only-object` now exposes rollback-safe selected-object READONLY assignment through repeated `--read-only-target-object-name` / `--read-only-target-unique-id` selectors and `--object-read-only true|false`, and rejects read-only-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/visibility-object/enabled-object/ungroup-object/property command ambiguity before mutation.
- Studio host locked-object command notes — `copperfin_studio_host --locked-object` now exposes rollback-safe selected-object LOCKED assignment through repeated `--locked-target-object-name` / `--locked-target-unique-id` selectors and `--locked true|false`, and rejects locked-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/visibility-object/enabled-object/read-only-object/ungroup-object/property command ambiguity before mutation.
- Studio host caption-object command notes — `copperfin_studio_host --caption-object` now exposes rollback-safe selected-object CAPTION assignment through repeated `--caption-target-object-name` / `--caption-target-unique-id` selectors and `--caption <value>`, including space-containing argv values, and rejects caption-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/visibility-object/enabled-object/read-only-object/locked-object/ungroup-object/property command ambiguity before mutation.
- Studio host tooltip-text-object command notes — `copperfin_studio_host --tooltip-text-object` now exposes rollback-safe selected-object TOOLTIPTEXT assignment through repeated `--tooltip-text-target-object-name` / `--tooltip-text-target-unique-id` selectors and `--tooltip-text <value>`, including space-containing argv values, and rejects tooltip-text-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/visibility-object/enabled-object/read-only-object/locked-object/caption-object/ungroup-object/property command ambiguity before mutation.
- Studio host status-bar-text-object command notes — `copperfin_studio_host --status-bar-text-object` now exposes rollback-safe selected-object STATUSBARTEXT assignment through repeated `--status-bar-text-target-object-name` / `--status-bar-text-target-unique-id` selectors and `--status-bar-text <value>`, including space-containing argv values, and rejects status-bar-text-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/visibility-object/enabled-object/read-only-object/locked-object/caption-object/tooltip-text-object/ungroup-object/property command ambiguity before mutation.
- Studio host control-source-object command notes — `copperfin_studio_host --control-source-object` now exposes rollback-safe selected-object CONTROLSOURCE assignment through repeated `--control-source-target-object-name` / `--control-source-target-unique-id` selectors and `--control-source <value>`, including space-containing argv values, and rejects control-source-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/visibility-object/enabled-object/read-only-object/locked-object/caption-object/tooltip-text-object/status-bar-text-object/ungroup-object/property command ambiguity before mutation.
- Studio host current-control-object command notes — `copperfin_studio_host --current-control-object` now exposes rollback-safe selected-object CURRENTCONTROL assignment through repeated `--current-control-target-object-name` / `--current-control-target-unique-id` selectors and `--current-control <value>`, including space-containing argv values, and rejects current-control-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/visibility-object/enabled-object/read-only-object/locked-object/caption-object/tooltip-text-object/status-bar-text-object/control-source-object/ungroup-object/property command ambiguity before mutation.
- Studio host closable-object command notes — `copperfin_studio_host --closable-object` now exposes rollback-safe selected-object CLOSABLE assignment through repeated `--closable-target-object-name` / `--closable-target-unique-id` selectors and `--closable true|false`, and rejects closable-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/visibility-object/enabled-object/read-only-object/locked-object/caption-object/tooltip-text-object/status-bar-text-object/control-source-object/current-control-object/ungroup-object/property command ambiguity before mutation.
- Studio host control-box-object command notes — `copperfin_studio_host --control-box-object` now exposes rollback-safe selected-object CONTROLBOX assignment through repeated `--control-box-target-object-name` / `--control-box-target-unique-id` selectors and `--control-box true|false`, and rejects control-box-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/visibility-object/enabled-object/read-only-object/locked-object/caption-object/tooltip-text-object/status-bar-text-object/control-source-object/current-control-object/closable-object/ungroup-object/property command ambiguity before mutation.
- Studio host allow-output-object command notes — `copperfin_studio_host --allow-output-object` now exposes rollback-safe selected-object ALLOWOUTPUT assignment through repeated `--allow-output-target-object-name` / `--allow-output-target-unique-id` selectors and `--allow-output true|false`, and rejects allow-output-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/visibility-object/enabled-object/read-only-object/locked-object/caption-object/tooltip-text-object/status-bar-text-object/control-source-object/current-control-object/closable-object/control-box-object/ungroup-object/property command ambiguity before mutation.
- Studio host input-mask-object command notes — `copperfin_studio_host --input-mask-object` now exposes rollback-safe selected-object INPUTMASK assignment through repeated `--input-mask-target-object-name` / `--input-mask-target-unique-id` selectors and `--input-mask <value>`, including space-containing argv values, and rejects input-mask-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/visibility-object/enabled-object/read-only-object/locked-object/caption-object/tooltip-text-object/status-bar-text-object/control-source-object/ungroup-object/property command ambiguity before mutation.
- Studio host format-object command notes — `copperfin_studio_host --format-object` now exposes rollback-safe selected-object FORMAT assignment through repeated `--format-target-object-name` / `--format-target-unique-id` selectors and `--format <value>`, including space-containing argv values, and rejects format-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/visibility-object/enabled-object/read-only-object/locked-object/caption-object/tooltip-text-object/status-bar-text-object/control-source-object/input-mask-object/ungroup-object/property command ambiguity before mutation.
- Studio host row-source-object command notes — `copperfin_studio_host --row-source-object` now exposes rollback-safe selected-object ROWSOURCE assignment through repeated `--row-source-target-object-name` / `--row-source-target-unique-id` selectors and `--row-source <value>`, including space-containing argv values, and rejects row-source-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/visibility-object/enabled-object/read-only-object/locked-object/caption-object/tooltip-text-object/status-bar-text-object/control-source-object/input-mask-object/format-object/ungroup-object/property command ambiguity before mutation.
- Studio host row-source-type-object command notes — `copperfin_studio_host --row-source-type-object` now exposes rollback-safe selected-object ROWSOURCETYPE assignment through repeated `--row-source-type-target-object-name` / `--row-source-type-target-unique-id` selectors and `--row-source-type <n>`, rejects negative values, and rejects row-source-type-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/visibility-object/enabled-object/read-only-object/locked-object/caption-object/tooltip-text-object/status-bar-text-object/control-source-object/input-mask-object/format-object/row-source-object/ungroup-object/property command ambiguity before mutation.
- Studio host bound-column-object command notes — `copperfin_studio_host --bound-column-object` now exposes rollback-safe selected-object BOUNDCOLUMN assignment through repeated `--bound-column-target-object-name` / `--bound-column-target-unique-id` selectors and `--bound-column <n>`, rejects negative values, and rejects bound-column-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/visibility-object/enabled-object/read-only-object/locked-object/caption-object/tooltip-text-object/status-bar-text-object/control-source-object/input-mask-object/format-object/row-source-object/row-source-type-object/ungroup-object/property command ambiguity before mutation.
- Studio host column-count-object command notes — `copperfin_studio_host --column-count-object` now exposes rollback-safe selected-object COLUMNCOUNT assignment through repeated `--column-count-target-object-name` / `--column-count-target-unique-id` selectors and `--column-count <n>`, rejects negative values, and rejects column-count-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/visibility-object/enabled-object/read-only-object/locked-object/caption-object/tooltip-text-object/status-bar-text-object/control-source-object/input-mask-object/format-object/row-source-object/row-source-type-object/bound-column-object/ungroup-object/property command ambiguity before mutation.
- Studio host style-object command notes — `copperfin_studio_host --style-object` now exposes rollback-safe selected-object STYLE assignment through repeated `--style-target-object-name` / `--style-target-unique-id` selectors and `--style <n>`, rejects negative values, and rejects style-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/visibility-object/enabled-object/read-only-object/locked-object/caption-object/tooltip-text-object/status-bar-text-object/control-source-object/input-mask-object/format-object/row-source-object/row-source-type-object/bound-column-object/column-count-object/ungroup-object/property command ambiguity before mutation.
- Studio host list-index-object command notes — `copperfin_studio_host --list-index-object` now exposes rollback-safe selected-object LISTINDEX assignment through repeated `--list-index-target-object-name` / `--list-index-target-unique-id` selectors and `--list-index <n>`, rejects negative values, and rejects list-index-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/visibility-object/enabled-object/read-only-object/locked-object/caption-object/tooltip-text-object/status-bar-text-object/control-source-object/input-mask-object/format-object/row-source-object/row-source-type-object/bound-column-object/column-count-object/style-object/ungroup-object/property command ambiguity before mutation.
- Studio host left-column-object command notes — `copperfin_studio_host --left-column-object` now exposes rollback-safe selected-object LEFTCOLUMN assignment through repeated `--left-column-target-object-name` / `--left-column-target-unique-id` selectors and `--left-column <n>`, rejects negative values, and rejects left-column-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/visibility-object/enabled-object/read-only-object/locked-object/caption-object/tooltip-text-object/status-bar-text-object/control-source-object/input-mask-object/format-object/row-source-object/row-source-type-object/bound-column-object/column-count-object/style-object/list-index-object/ungroup-object/property command ambiguity before mutation.
- Studio host display-value-object command notes — `copperfin_studio_host --display-value-object` now exposes rollback-safe selected-object DISPLAYVALUE assignment through repeated `--display-value-target-object-name` / `--display-value-target-unique-id` selectors and `--display-value <value>`, including quoted text passed as one argv value, and rejects display-value-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/visibility-object/enabled-object/read-only-object/locked-object/caption-object/tooltip-text-object/status-bar-text-object/control-source-object/input-mask-object/format-object/row-source-object/row-source-type-object/bound-column-object/column-count-object/style-object/list-index-object/left-column-object/ungroup-object/property command ambiguity before mutation.
- Studio host selected-back-color-object command notes — `copperfin_studio_host --selected-back-color-object` now exposes rollback-safe selected-object SELECTEDBACKCOLOR assignment through repeated `--selected-back-color-target-object-name` / `--selected-back-color-target-unique-id` selectors and `--selected-back-color <n>`, rejects negative values, and rejects selected-back-color-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/visibility-object/enabled-object/read-only-object/locked-object/caption-object/tooltip-text-object/status-bar-text-object/control-source-object/input-mask-object/format-object/row-source-object/row-source-type-object/bound-column-object/column-count-object/style-object/list-index-object/left-column-object/display-value-object/ungroup-object/property command ambiguity before mutation.
- Studio host selected-fore-color-object command notes — `copperfin_studio_host --selected-fore-color-object` now exposes rollback-safe selected-object SELECTEDFORECOLOR assignment through repeated `--selected-fore-color-target-object-name` / `--selected-fore-color-target-unique-id` selectors and `--selected-fore-color <n>`, rejects negative values, and rejects selected-fore-color-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/visibility-object/enabled-object/read-only-object/locked-object/caption-object/tooltip-text-object/status-bar-text-object/control-source-object/input-mask-object/format-object/row-source-object/row-source-type-object/bound-column-object/column-count-object/style-object/list-index-object/left-column-object/display-value-object/selected-back-color-object/ungroup-object/property command ambiguity before mutation.
- Studio host selected-item-back-color-object command notes — `copperfin_studio_host --selected-item-back-color-object` now exposes rollback-safe selected-object SELECTEDITEMBACKCOLOR assignment through repeated `--selected-item-back-color-target-object-name` / `--selected-item-back-color-target-unique-id` selectors and `--selected-item-back-color <n>`, rejects negative values, and rejects selected-item-back-color-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/visibility-object/enabled-object/read-only-object/locked-object/caption-object/tooltip-text-object/status-bar-text-object/control-source-object/input-mask-object/format-object/row-source-object/row-source-type-object/bound-column-object/column-count-object/style-object/list-index-object/left-column-object/display-value-object/selected-back-color-object/selected-fore-color-object/ungroup-object/property command ambiguity before mutation.
- Studio host selected-item-fore-color-object command notes — `copperfin_studio_host --selected-item-fore-color-object` now exposes rollback-safe selected-object SELECTEDITEMFORECOLOR assignment through repeated `--selected-item-fore-color-target-object-name` / `--selected-item-fore-color-target-unique-id` selectors and `--selected-item-fore-color <n>`, rejects negative values, and rejects selected-item-fore-color-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/visibility-object/enabled-object/read-only-object/locked-object/caption-object/tooltip-text-object/status-bar-text-object/control-source-object/input-mask-object/format-object/row-source-object/row-source-type-object/bound-column-object/column-count-object/style-object/list-index-object/left-column-object/display-value-object/selected-back-color-object/selected-fore-color-object/selected-item-back-color-object/ungroup-object/property command ambiguity before mutation.
- Studio host disabled-item-back-color-object command notes — `copperfin_studio_host --disabled-item-back-color-object` now exposes rollback-safe selected-object DISABLEDITEMBACKCOLOR assignment through repeated `--disabled-item-back-color-target-object-name` / `--disabled-item-back-color-target-unique-id` selectors and `--disabled-item-back-color <n>`, rejects negative values, and rejects disabled-item-back-color-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/visibility-object/enabled-object/read-only-object/locked-object/caption-object/tooltip-text-object/status-bar-text-object/control-source-object/input-mask-object/format-object/row-source-object/row-source-type-object/bound-column-object/column-count-object/style-object/list-index-object/left-column-object/display-value-object/selected-back-color-object/selected-fore-color-object/selected-item-back-color-object/selected-item-fore-color-object/ungroup-object/property command ambiguity before mutation.
- Studio host disabled-item-fore-color-object command notes — `copperfin_studio_host --disabled-item-fore-color-object` now exposes rollback-safe selected-object DISABLEDITEMFORECOLOR assignment through repeated `--disabled-item-fore-color-target-object-name` / `--disabled-item-fore-color-target-unique-id` selectors and `--disabled-item-fore-color <n>`, rejects negative values, and rejects disabled-item-fore-color-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/visibility-object/enabled-object/read-only-object/locked-object/caption-object/tooltip-text-object/status-bar-text-object/control-source-object/input-mask-object/format-object/row-source-object/row-source-type-object/bound-column-object/column-count-object/style-object/list-index-object/left-column-object/display-value-object/selected-back-color-object/selected-fore-color-object/selected-item-back-color-object/selected-item-fore-color-object/disabled-item-back-color-object/ungroup-object/property command ambiguity before mutation.
- Studio host item-back-color-object command notes — `copperfin_studio_host --item-back-color-object` now exposes rollback-safe selected-object ITEMBACKCOLOR assignment through repeated `--item-back-color-target-object-name` / `--item-back-color-target-unique-id` selectors and `--item-back-color <n>`, rejects negative values, and rejects item-back-color-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/visibility-object/enabled-object/read-only-object/locked-object/caption-object/tooltip-text-object/status-bar-text-object/control-source-object/input-mask-object/format-object/row-source-object/row-source-type-object/bound-column-object/column-count-object/style-object/list-index-object/left-column-object/display-value-object/selected-back-color-object/selected-fore-color-object/selected-item-back-color-object/selected-item-fore-color-object/disabled-item-back-color-object/disabled-item-fore-color-object/ungroup-object/property command ambiguity before mutation.
- Studio host item-fore-color-object command notes — `copperfin_studio_host --item-fore-color-object` now exposes rollback-safe selected-object ITEMFORECOLOR assignment through repeated `--item-fore-color-target-object-name` / `--item-fore-color-target-unique-id` selectors and `--item-fore-color <n>`, rejects negative values, and rejects item-fore-color-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/visibility-object/enabled-object/read-only-object/locked-object/caption-object/tooltip-text-object/status-bar-text-object/control-source-object/input-mask-object/format-object/row-source-object/row-source-type-object/bound-column-object/column-count-object/style-object/list-index-object/left-column-object/display-value-object/selected-back-color-object/selected-fore-color-object/selected-item-back-color-object/selected-item-fore-color-object/disabled-item-back-color-object/disabled-item-fore-color-object/item-back-color-object/ungroup-object/property command ambiguity before mutation.
- Studio host highlight-back-color-object command notes — `copperfin_studio_host --highlight-back-color-object` now exposes rollback-safe selected-object HIGHLIGHTBACKCOLOR assignment through repeated `--highlight-back-color-target-object-name` / `--highlight-back-color-target-unique-id` selectors and `--highlight-back-color <n>`, rejects negative values, and rejects highlight-back-color-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/visibility-object/enabled-object/read-only-object/locked-object/caption-object/tooltip-text-object/status-bar-text-object/control-source-object/input-mask-object/format-object/row-source-object/row-source-type-object/bound-column-object/column-count-object/style-object/list-index-object/left-column-object/display-value-object/selected-back-color-object/selected-fore-color-object/selected-item-back-color-object/selected-item-fore-color-object/disabled-item-back-color-object/disabled-item-fore-color-object/item-back-color-object/item-fore-color-object/ungroup-object/property command ambiguity before mutation.
- Studio host highlight-fore-color-object command notes — `copperfin_studio_host --highlight-fore-color-object` now exposes rollback-safe selected-object HIGHLIGHTFORECOLOR assignment through repeated `--highlight-fore-color-target-object-name` / `--highlight-fore-color-target-unique-id` selectors and `--highlight-fore-color <n>`, rejects negative values, and rejects highlight-fore-color-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/visibility-object/enabled-object/read-only-object/locked-object/caption-object/tooltip-text-object/status-bar-text-object/control-source-object/input-mask-object/format-object/row-source-object/row-source-type-object/bound-column-object/column-count-object/style-object/list-index-object/left-column-object/display-value-object/selected-back-color-object/selected-fore-color-object/selected-item-back-color-object/selected-item-fore-color-object/disabled-item-back-color-object/disabled-item-fore-color-object/item-back-color-object/item-fore-color-object/highlight-back-color-object/ungroup-object/property command ambiguity before mutation.
- Studio host back-color-object command notes — `copperfin_studio_host --back-color-object` now exposes rollback-safe selected-object BACKCOLOR assignment through repeated `--back-color-target-object-name` / `--back-color-target-unique-id` selectors and `--back-color <n>`, rejects negative values, and rejects back-color-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/visibility-object/enabled-object/read-only-object/locked-object/caption-object/tooltip-text-object/status-bar-text-object/control-source-object/input-mask-object/format-object/row-source-object/row-source-type-object/bound-column-object/column-count-object/style-object/list-index-object/left-column-object/display-value-object/selected-back-color-object/selected-fore-color-object/selected-item-back-color-object/selected-item-fore-color-object/disabled-item-back-color-object/disabled-item-fore-color-object/item-back-color-object/item-fore-color-object/highlight-back-color-object/highlight-fore-color-object/ungroup-object/property command ambiguity before mutation.
- Studio host fore-color-object command notes — `copperfin_studio_host --fore-color-object` now exposes rollback-safe selected-object FORECOLOR assignment through repeated `--fore-color-target-object-name` / `--fore-color-target-unique-id` selectors and `--fore-color <n>`, rejects negative values, and rejects fore-color-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/visibility-object/enabled-object/read-only-object/locked-object/caption-object/tooltip-text-object/status-bar-text-object/control-source-object/input-mask-object/format-object/row-source-object/row-source-type-object/bound-column-object/column-count-object/style-object/list-index-object/left-column-object/display-value-object/selected-back-color-object/selected-fore-color-object/selected-item-back-color-object/selected-item-fore-color-object/disabled-item-back-color-object/disabled-item-fore-color-object/item-back-color-object/item-fore-color-object/highlight-back-color-object/highlight-fore-color-object/back-color-object/ungroup-object/property command ambiguity before mutation.
- Studio host disabled-back-color-object command notes — `copperfin_studio_host --disabled-back-color-object` now exposes rollback-safe selected-object DISABLEDBACKCOLOR assignment through repeated `--disabled-back-color-target-object-name` / `--disabled-back-color-target-unique-id` selectors and `--disabled-back-color <n>`, rejects negative values, and rejects disabled-back-color-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/visibility-object/enabled-object/read-only-object/locked-object/caption-object/tooltip-text-object/status-bar-text-object/control-source-object/input-mask-object/format-object/row-source-object/row-source-type-object/bound-column-object/column-count-object/style-object/list-index-object/left-column-object/display-value-object/selected-back-color-object/selected-fore-color-object/selected-item-back-color-object/selected-item-fore-color-object/disabled-item-back-color-object/disabled-item-fore-color-object/item-back-color-object/item-fore-color-object/highlight-back-color-object/highlight-fore-color-object/back-color-object/fore-color-object/ungroup-object/property command ambiguity before mutation.
- Studio host disabled-fore-color-object command notes — `copperfin_studio_host --disabled-fore-color-object` now exposes rollback-safe selected-object DISABLEDFORECOLOR assignment through repeated `--disabled-fore-color-target-object-name` / `--disabled-fore-color-target-unique-id` selectors and `--disabled-fore-color <n>`, rejects negative values, and rejects disabled-fore-color-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/visibility-object/enabled-object/read-only-object/locked-object/caption-object/tooltip-text-object/status-bar-text-object/control-source-object/input-mask-object/format-object/row-source-object/row-source-type-object/bound-column-object/column-count-object/style-object/list-index-object/left-column-object/display-value-object/selected-back-color-object/selected-fore-color-object/selected-item-back-color-object/selected-item-fore-color-object/disabled-item-back-color-object/disabled-item-fore-color-object/item-back-color-object/item-fore-color-object/highlight-back-color-object/highlight-fore-color-object/back-color-object/fore-color-object/disabled-back-color-object/ungroup-object/property command ambiguity before mutation.
- Studio host dynamic-back-color-object command notes — `copperfin_studio_host --dynamic-back-color-object` now exposes rollback-safe selected-object DYNAMICBACKCOLOR assignment through repeated `--dynamic-back-color-target-object-name` / `--dynamic-back-color-target-unique-id` selectors and `--dynamic-back-color <expr>`, preserves raw expression text without integer parsing or quoted-string serialization, and rejects dynamic-back-color-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/visibility-object/enabled-object/read-only-object/locked-object/caption-object/tooltip-text-object/status-bar-text-object/control-source-object/input-mask-object/format-object/row-source-object/row-source-type-object/bound-column-object/column-count-object/style-object/list-index-object/left-column-object/display-value-object/selected-back-color-object/selected-fore-color-object/selected-item-back-color-object/selected-item-fore-color-object/disabled-item-back-color-object/disabled-item-fore-color-object/item-back-color-object/item-fore-color-object/highlight-back-color-object/highlight-fore-color-object/back-color-object/fore-color-object/disabled-back-color-object/disabled-fore-color-object/ungroup-object/property command ambiguity before mutation.
- Studio host dynamic-fore-color-object command notes — `copperfin_studio_host --dynamic-fore-color-object` now exposes rollback-safe selected-object DYNAMICFORECOLOR assignment through repeated `--dynamic-fore-color-target-object-name` / `--dynamic-fore-color-target-unique-id` selectors and `--dynamic-fore-color <expr>`, preserves raw expression text without integer parsing or quoted-string serialization, and rejects dynamic-fore-color-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/group-object/align-object/resize-object/distribute-object/snap-object/nudge-object/tab-order-object/tab-stop-object/visibility-object/enabled-object/read-only-object/locked-object/caption-object/tooltip-text-object/status-bar-text-object/control-source-object/input-mask-object/format-object/row-source-object/row-source-type-object/bound-column-object/column-count-object/style-object/list-index-object/left-column-object/display-value-object/selected-back-color-object/selected-fore-color-object/selected-item-back-color-object/selected-item-fore-color-object/disabled-item-back-color-object/disabled-item-fore-color-object/item-back-color-object/item-fore-color-object/highlight-back-color-object/highlight-fore-color-object/back-color-object/fore-color-object/disabled-back-color-object/disabled-fore-color-object/dynamic-back-color-object/ungroup-object/property command ambiguity before mutation.
- Studio host ungroup-object command notes — `copperfin_studio_host --ungroup-object` now exposes rollback-safe selected-container ungrouping by record index, object name, or unique id, and rejects ungroup-object/delete/restore/duplicate/rename-object/reparent-object/reorder-object/property command ambiguity before mutation.
- Visual object undo affected-count notes — visual property undo now surfaces an affected-object count through generic edit results, with missing-history failures reporting zero affected objects.
- Visual object base property-edit affected-count notes — base single and multi-property visual object edit APIs now surface affected-object counts through generic edit results, with failed requests reporting zero affected objects.
- Visual object structural-command affected-count notes — visual object reparent, rename, reorder, deleted-state, and subtree deleted-state commands now surface affected-object counts through generic edit results for designer tree operations, with failed requests reporting zero affected objects.
- Visual object property-command affected-count notes — visual property clear, copy, move, rename, and reorder commands now surface affected-object counts through generic edit results for single and batch property-grid operations, with failed requests reporting zero affected objects.
- Visual object property-grid search notes — `filter_visual_object_properties` now provides non-mutating selected-object property-grid filtering over existing property-list results, with case-insensitive matching across direct and memo-backed property names, values, backing metadata, and source-line metadata while preserving selector resolution and no-undo behavior.
- Visual object method-command affected-count notes — visual method update, delete, rename, copy, move, and reorder commands now surface affected-object counts through generic edit results for single and batch code-pane operations, with failed requests reporting zero affected objects.
- Visual object helper-backed property affected-count notes — shared logical and non-negative numeric designer property command coverage now proves generic edit-result affected-object counts, with failed empty-selection requests reporting zero affected objects.
- Visual object text-property affected-count notes — additional text designer property commands now surface affected-object counts through generic edit results, with failed text property requests reporting zero affected objects.
- Visual object scalar-property affected-count notes — representative logical and text scalar designer property commands now surface affected-object counts through generic edit results, with failed scalar property requests reporting zero affected objects.
- Visual object tab-command affected-count notes — tab-order and tab-stop designer commands now surface affected-object counts through generic edit results, with failed tab command requests reporting zero affected objects.
- Visual object geometry-command affected-count notes — alignment, resize, distribution, snap-to-grid, and nudge operations now surface affected-object counts through generic edit results, with failed geometry commands reporting zero affected objects.
- Visual object batch-edit affected-count notes — rollback-safe batch visual object edits now report the number of edited objects through generic edit results, while failed or empty batch edit requests report zero affected objects.
- Visual object ungroup-result container identity notes — ungrouping now reports the selected container's resolved object name, unique id, and parent name alongside target-parent and child-count metadata, while failed ungroup requests return empty container identity metadata.
- Visual object group-result container identity notes — grouping now reports the created container's resolved object name, unique id, and parent name while preserving grouped-child-count reporting, and failed grouping requests return empty container identity metadata.
- Visual object subtree-duplicate-result root identity notes — selected-object subtree duplication now reports the appended copied root's resolved object name, unique id, and parent name while preserving copied-count reporting, and failed subtree-duplicate requests return empty root identity metadata.
- Visual object batch-duplicate-result identity notes — batch selected-object duplication now reports each appended duplicate's record index, resolved object name, unique id, and parent name in append order, while failed batch-duplicate requests return empty identity metadata.
- Visual object duplicate-result identity notes — selected-object duplication now reports the appended duplicate's resolved object name, unique id, and parent name directly from the duplicated visual asset record, while failed duplicate requests return empty identity metadata.
- Visual object batch-create-result identity notes — batch toolbox create operations now report each appended object's record index, resolved object name, unique id, and parent name in append order, while failed batch-create requests return empty identity metadata.
- Visual object create-result identity notes — toolbox create operations now report the appended object's resolved object name, unique id, and parent name directly from the created visual asset record, while failed create requests return empty identity metadata.
- Studio selected-record DataEnvironment inference notes — form/class launches with `--record` targeting parsed DataEnvironment object metadata now infer the data-environment designer context when no explicit override is present, while non-DataEnvironment selected records keep visual-object defaults.
- Studio selected-object JSON notes — Studio host JSON now emits a compact `selectedObject` summary for explicit record selections that match parsed designer objects, including direct selected-object property snapshots with stable `name`, `type`, `isNull`, and `value` fields, giving external hosts direct access to selected record/object identity and property-grid data without scanning the full object array.
- Studio selected-object raw-code fallback notes — Studio host JSON now has regression coverage proving malformed, oversized, and dot-leading visual object `OBJTYPE`/`OBJCODE` source values keep document inspection non-failing, default parsed `objectTypeCode`/`objectCode` to zero, and remain available as raw selected-object and object-list property metadata for designer diagnostics.
- Studio object-list JSON notes — Studio host JSON now emits parsed designer-object identity fields directly on each `document.objects[]` entry, so object browsers can consume `objectName`, `uniqueId`, `parentName`, `className`, and `baseclassName` without reparsing the property list.
- Studio object hierarchy JSON notes — Studio object snapshots now derive direct child counts from parsed object-name/parent-name relationships, and Studio host JSON emits `childCount` for selected-object summaries and full object-list entries so designer tree panes can show hierarchy affordances without rescanning all objects.
- Studio object parent-link JSON notes — Studio object snapshots now resolve nullable parent record links from parsed object-name/parent-name relationships, and Studio host JSON emits `parentRecordIndex` for selected-object summaries and full object-list entries so designer tree panes can attach child nodes without resolving parent names themselves.
- Studio object-path JSON notes — Studio object snapshots now derive dot-separated object paths from parsed object names and resolved parent record links, and Studio host JSON emits `objectPath` for selected-object summaries and full object-list entries so designer tree/search panes can identify nested objects without rebuilding parent chains.
- Studio object-code metadata JSON notes — Studio host JSON now emits raw parsed object code metadata (`objectTypeCode`, `objectCode`, and `platform`) for selected-object summaries and full object-list entries so designer panes can distinguish object families without scanning DBF property rows.
- Studio selected-object deletion-state JSON notes — Studio host JSON now emits the parsed `deleted` boolean directly on non-null selected-object summaries, matching the full object-list contract so hosts can render selected deleted records without consulting `document.objects[]`.
- Studio property provenance JSON notes — Studio host JSON now emits property provenance (`fieldIndex`, `memoBlockNumber`, `derivedFromPropertyBlob`, and nullable `sourceLineIndex`) for selected-object and full object-list properties so property grids can locate the backing DBF field or serialized property source without reparsing asset records.
- Studio object property-count JSON notes — Studio host JSON now emits direct `propertyCount` values for selected-object summaries and full object-list entries so designer/property-grid panes can size or lazy-load rows without scanning the emitted property arrays first.
- Studio document object-count JSON notes — Studio host JSON now emits document-level `objectCount` and `deletedObjectCount` values derived from the emitted object snapshot vector so designer panes can size object browsers without scanning `document.objects[]` first.
- Studio document root-object-count JSON notes — Studio host JSON now emits document-level `rootObjectCount` from parsed object snapshots with no resolved parent record link so designer tree panes can size top-level nodes without scanning `document.objects[]` first.
- Studio selected-object availability JSON notes — Studio host JSON now emits document-level `selectedObjectAvailable`, set only when an explicit selected record resolves to a parsed object snapshot, so hosts can distinguish unmatched selected records from real selected objects without relying only on `selectedObject: null`.
- Studio object child-record-link JSON notes — Studio object snapshots now carry direct child record-index arrays, and Studio host JSON emits `childRecordIndexes` for selected-object summaries and full object-list entries so designer tree panes can expand nodes without scanning all objects for matching parent links.
- Studio document root-record-link JSON notes — Studio host JSON now emits document-level `rootRecordIndexes` from parsed object snapshots with no resolved parent record link so designer tree panes can seed top-level nodes without scanning `document.objects[]` first.
- Studio document leaf-record-link JSON notes — Studio host JSON now emits document-level `leafObjectCount` and `leafRecordIndexes` from parsed object snapshots with no child record links so designer tree panes can identify terminal nodes without scanning `document.objects[]` first.
- Studio object tree-depth JSON notes — Studio object snapshots now derive hierarchy depth from resolved parent record links, and Studio host JSON emits per-object `objectDepth` plus document-level `maxObjectDepth` so designer tree panes can indent and virtualize hierarchy rows without rebuilding parent chains.
- Studio object sibling-order JSON notes — Studio object snapshots now derive sibling index/count metadata from resolved parent record links, and Studio host JSON emits per-object `siblingIndex` and `siblingCount` so designer tree panes can navigate stable object ordering without regrouping client-side.
- Studio object ancestor-link JSON notes — Studio object snapshots now derive root-to-parent ancestor record links from resolved parent chains, and Studio host JSON emits per-object `ancestorRecordIndexes` so designer tree panes and context-aware editors can expand parent chains without reparsing paths or walking links client-side.
- Visual editor outline hierarchy notes — `VisualObjectSnapshot` now exposes resolved parent-record availability/index plus direct child counts across object, child, descendant, and ancestor listing APIs so designer object browsers can render hierarchy affordances without issuing extra per-row hierarchy calls.
- Visual editor outline path/order notes — `VisualObjectSnapshot` now exposes object path, hierarchy depth, ancestor record links, sibling index, and sibling count across object, child, descendant, and ancestor listing APIs so designer object browsers can render stable tree rows from one listing call.
- Visual editor outline count notes — `VisualObjectSnapshot` now exposes property and method counts, derived through the existing property and method parsers, so property grids and method browsers can size affordances from outline rows before loading per-object detail panes.
- Visual object grouping result notes — `VisualObjectGroupResult` now reports the number of selected objects reparented into the new container, while failed grouping paths continue to return zero and preserve rollback behavior.
- Visual object ungrouping result notes — `VisualObjectUngroupResult` now reports the target parent name and resolved parent-record metadata after successful ungroup operations, while root-level and failed ungroup paths report empty/unavailable parent metadata.
- Native-wrapper bridge-request descriptor metadata notes — generated DLL/FLL native-wrapper request JSON now serializes routine kind, source provenance, parameter declaration style, parameter-name list, and schema version beside the existing export name, arity, request media type, and parameter value payloads, so runtime-host bridge requests carry the same descriptor metadata already present in wrapper argv/env scaffolding
- Native-wrapper exported-argument consumption notes — generated DLL/FLL native-wrapper stubs now consume DLL integer parameters and FLL `ParamBlk* parm` through `copperfin_build_runtime_bridge_call(...)` parameter payloads without emitting false `(void)` unused markers for those exported arguments
- Native-wrapper request-write execution call-site notes — generated DLL/FLL native-wrapper stubs now execute `copperfin_runtime_bridge_execute_write_request(request_write_plan)` immediately after constructing the request-write plan and pass the execution result into response-read planning, so request documents are materialized through the shared helper while failed request writes force deterministic empty-response fallback behavior
- Native-wrapper request-write execution consumption notes — generated DLL/FLL native-wrapper stubs now consume `request_write_execution` through `copperfin_build_runtime_bridge_response_read_plan(...)`; the response-read plan now carries `request_write_succeeded` and returns the shared empty response document when request writing fails
- Native-wrapper response-read execution call-site notes — generated DLL/FLL native-wrapper stubs now execute `copperfin_runtime_bridge_execute_read_response(response_read_plan)` immediately after constructing the response-read plan and pass the resulting response document into `CopperfinRuntimeBridgeResponseArtifact` instead of seeding response artifacts from the empty-response fallback
- Native-wrapper dispatch-execution consumption notes — generated DLL/FLL native-wrapper stubs now consume `dispatch_execution` through `copperfin_runtime_bridge_launch_process(...)` without emitting a false `(void)dispatch_execution` unused marker
- Native-wrapper process-launch consumption notes — generated DLL/FLL native-wrapper stubs now consume `process_launch` through `copperfin_runtime_bridge_evaluate_host_failure(...)` without emitting a false `(void)process_launch` unused marker
- Native-wrapper host-failure evaluation-consumption notes — generated DLL/FLL native-wrapper stubs now consume `host_failure` through `copperfin_runtime_bridge_evaluate_missing_response(...)` without emitting a false `(void)host_failure` unused marker
- Native-wrapper missing-response evaluation-consumption notes — generated DLL/FLL native-wrapper stubs now consume `missing_response` through `copperfin_runtime_bridge_evaluate_response_validation(...)` without emitting a false `(void)missing_response` unused marker
- Native-wrapper response-validation evaluation-consumption notes — generated DLL/FLL native-wrapper stubs now consume `response_validation_evaluation` through `copperfin_runtime_bridge_admit_response_parse(...)` without emitting a false `(void)response_validation_evaluation` unused marker
- Native-wrapper response-parse execution call-site notes — generated DLL/FLL native-wrapper stubs now execute `copperfin_runtime_bridge_execute_parse_response(response_parse_plan)` after response-parse admission and pass the parsed response into `CopperfinRuntimeBridgeInterpretedResultPlan` so parsed status, return-value, and diagnostics values flow forward through interpretation instead of parse execution staying hidden inside the interpreted-result helper
- Native-wrapper response-parse admission-consumption notes — generated DLL/FLL native-wrapper stubs now consume `response_parse_admission` through `copperfin_runtime_bridge_admit_interpreted_result(...)` without emitting a false `(void)response_parse_admission` unused marker
- Native-wrapper interpreted-result execution call-site notes — generated DLL/FLL native-wrapper stubs now execute `copperfin_runtime_bridge_execute_interpreted_result(interpreted_result_plan)` after interpreted-result admission and pass the interpreted success/fallback result into `CopperfinRuntimeBridgeNativeReturnPlan` so native-return planning consumes explicit interpretation output instead of invoking interpretation internally
- Native-wrapper interpreted-result admission-consumption notes — generated DLL/FLL native-wrapper stubs now consume `interpreted_result_admission` through `copperfin_runtime_bridge_admit_native_return(...)` without emitting a false `(void)interpreted_result_admission` unused marker
- Native-wrapper native-return execution call-site notes — generated DLL/FLL native-wrapper stubs now execute `copperfin_runtime_bridge_execute_native_return(native_return_plan)` after native-return admission and pass the selected native return metadata into `CopperfinRuntimeBridgeOutcomeSelectionPlan` so outcome selection consumes explicit native-return output instead of invoking native-return execution internally
- Native-wrapper native-return admission-consumption notes — generated DLL/FLL native-wrapper stubs now consume `native_return_admission` through `copperfin_runtime_bridge_admit_outcome_selection(...)` without emitting a false `(void)native_return_admission` unused marker
- Native-wrapper outcome-selection execution call-site notes — generated DLL/FLL native-wrapper stubs now execute `copperfin_runtime_bridge_execute_outcome_selection(outcome_selection_plan)` after outcome-selection admission and pass the selected condition/diagnostics/native return metadata into `CopperfinRuntimeBridgeReturnMaterializationPlan` so return materialization consumes explicit outcome-selection output instead of invoking outcome-selection execution internally
- Native-wrapper outcome-selection admission-consumption notes — generated DLL/FLL native-wrapper stubs now consume `outcome_selection_admission` through `copperfin_runtime_bridge_admit_return_materialization(...)` without emitting a false `(void)outcome_selection_admission` unused marker
- Native-wrapper return-materialization execution call-site notes — generated DLL/FLL native-wrapper stubs now execute `copperfin_runtime_bridge_execute_return_materialization(return_materialization_plan)` after return-materialization admission and pass the materialized return branch metadata into `CopperfinRuntimeBridgeReturnEmissionPlan` so return emission consumes explicit materialized-return output instead of invoking return-materialization execution internally
- Native-wrapper return-materialization admission-consumption notes — generated DLL/FLL native-wrapper stubs now consume `return_materialization_admission` through `copperfin_runtime_bridge_admit_return_emission(...)` without emitting a false `(void)return_materialization_admission` unused marker
- Native-wrapper return-emission execution call-site notes — generated DLL/FLL native-wrapper stubs now execute `copperfin_runtime_bridge_execute_return_emission(return_emission_plan)` after return-emission admission and pass the emitted return block metadata into `CopperfinRuntimeBridgeFinalReturnAdoptionPlan` so final-return adoption consumes explicit return-emission output instead of invoking return-emission execution internally
- Native-wrapper return-emission admission-consumption notes — generated DLL/FLL native-wrapper stubs now consume `return_emission_admission` through `copperfin_runtime_bridge_admit_final_return_adoption(...)` without emitting a false `(void)return_emission_admission` unused marker
- Native-wrapper final-return-adoption execution call-site notes — generated DLL/FLL native-wrapper stubs now execute `copperfin_runtime_bridge_execute_final_return_adoption(final_return_adoption_plan)` after final-return-adoption admission and pass the adopted return metadata into `CopperfinRuntimeBridgeReturnActivationPlan` so return activation consumes explicit final-return-adoption output instead of invoking final-return-adoption execution internally
- Native-wrapper final-return-adoption admission-consumption notes — generated DLL/FLL native-wrapper stubs now consume `final_return_adoption_admission` through `copperfin_runtime_bridge_admit_return_activation(...)` without emitting a false `(void)final_return_adoption_admission` unused marker
- Native-wrapper return-activation execution call-site notes — generated DLL/FLL native-wrapper stubs now execute `copperfin_runtime_bridge_execute_return_activation(return_activation_plan)` after return-activation admission and pass the activated return metadata into `CopperfinRuntimeBridgeStubReturnPlan` so stub-return handling consumes explicit return-activation output instead of invoking return-activation execution internally
- Native-wrapper return-activation admission-consumption notes — generated DLL/FLL native-wrapper stubs now consume `return_activation_admission` through `copperfin_runtime_bridge_admit_stub_return(...)` without emitting a false `(void)return_activation_admission` unused marker
- Native-wrapper stub-return execution call-site notes — generated DLL/FLL native-wrapper stubs now execute `copperfin_runtime_bridge_execute_stub_return(stub_return_plan)` after stub-return admission and pass the routed stub-return metadata into `CopperfinRuntimeBridgePlaceholderReturnValuePlan` so placeholder-return-value planning consumes explicit stub-return output instead of invoking stub-return execution internally
- Native-wrapper stub-return admission-consumption notes — generated DLL/FLL native-wrapper stubs now consume `stub_return_admission` through `copperfin_runtime_bridge_admit_placeholder_return_value(...)` without emitting a false `(void)stub_return_admission` unused marker
- Native-wrapper placeholder-return-value execution call-site notes — generated DLL/FLL native-wrapper stubs now execute `copperfin_runtime_bridge_execute_placeholder_return_value(placeholder_return_value_plan)` after placeholder-return-value admission and pass the placeholder return metadata into shared stub-emission execution so stub emission consumes explicit placeholder-return-value output instead of invoking placeholder-return-value execution internally
- Native-wrapper placeholder-return-value admission-consumption notes — generated DLL/FLL native-wrapper stubs now consume `placeholder_return_value_admission` through `copperfin_runtime_bridge_admit_placeholder_return_int(...)` without emitting a false `(void)placeholder_return_value_admission` unused marker
- Native-wrapper placeholder-return-int admission-driven execution notes — generated DLL/FLL native-wrapper stubs now execute `copperfin_runtime_bridge_execute_placeholder_return_int(placeholder_return_int_admission)` after placeholder-return-int admission and pass the explicit integer into stub emission, so placeholder-return-int output consumes the admitted int surface instead of re-reading placeholder-return-value metadata
- Native-wrapper stub-emission admission-to-execution notes — generated DLL/FLL native-wrapper stubs now pass the explicit placeholder-return integer into `copperfin_runtime_bridge_admit_stub_emission(placeholder_return_int_admission, placeholder_return_int)` and execute `copperfin_runtime_bridge_execute_stub_emission(stub_emission_admission)` from that admitted surface, so stub-emission execution consumes admission output instead of discarding it
- Native-wrapper stub-emission execution call-site notes — generated DLL/FLL native-wrapper stubs now execute `copperfin_runtime_bridge_execute_stub_emission(stub_emission_admission)` after stub-emission admission and pass the emitted stub metadata into return-surface construction so stub-emission return handling consumes explicit stub-emission output instead of invoking stub-emission execution internally
- Native-wrapper stub-emission return-surface call-site notes — generated DLL/FLL native-wrapper stubs now build `copperfin_runtime_bridge_build_stub_emission_return_surface(...)` after stub-emission execution and pass the explicit return-surface metadata into direct output application so final output handling consumes explicit return-surface output instead of constructing it internally
- Native-wrapper stub-emission output-application call-site notes — generated DLL/FLL native-wrapper stubs now call `copperfin_runtime_bridge_apply_stub_emission_output(stub_emission_return_surface, ...)` after return-surface construction with the planned return adapter, so final DLL/FLL return application is visible at the generated wrapper call-site instead of hidden inside a shared stub-return emitter
- Native-wrapper descriptor wrapper-plan notes — generated DLL/FLL native-wrapper scaffolds now also carry the stub-emission wrapper contract through `CopperfinRuntimeBridgeDescriptor`, so exported DLL/FLL stubs now build that wrapper once before constructing the descriptor and then build invocations straight from the enriched descriptor instead of passing the wrapper separately at the invocation seam
- Native-wrapper invocation wrapper-plan notes — generated DLL/FLL native-wrapper scaffolds now also carry the stub-emission wrapper contract through `CopperfinRuntimeBridgeInvocation`, so exported DLL/FLL stubs now build that wrapper once before constructing the invocation and then build calls straight from the enriched invocation instead of passing the wrapper separately at the call seam
- Native-wrapper call wrapper-plan notes — generated DLL/FLL native-wrapper scaffolds now also carry the stub-emission wrapper contract through `CopperfinRuntimeBridgeCall`, so exported DLL/FLL stubs now build that wrapper once before constructing the call and then build results straight from the enriched call instead of passing the wrapper separately at the result seam
- Native-wrapper result wrapper-plan notes — generated DLL/FLL native-wrapper scaffolds now also carry the stub-emission wrapper contract through `CopperfinRuntimeBridgeResult`, so exported DLL/FLL stubs now build that wrapper once before constructing the result and then build launch plans straight from the enriched result instead of passing the wrapper separately at the launch seam
- Native-wrapper launch wrapper-plan notes — generated DLL/FLL native-wrapper scaffolds now also carry the stub-emission wrapper contract through `CopperfinRuntimeBridgeLaunchPlan`, so exported DLL/FLL stubs now build that wrapper once before constructing the launch plan and then build observation plans straight from the enriched launch plan instead of passing the wrapper separately at the observation seam
- Native-wrapper observation wrapper-plan notes — generated DLL/FLL native-wrapper scaffolds now also carry the stub-emission wrapper contract through `CopperfinRuntimeBridgeObservationPlan`, so exported DLL/FLL stubs now build that wrapper once before constructing the observation plan and then build execution plans straight from the enriched observation plan instead of passing the wrapper separately at the execution seam
- Native-wrapper execution wrapper-plan notes — generated DLL/FLL native-wrapper scaffolds now also carry the stub-emission wrapper contract through `CopperfinRuntimeBridgeExecutionPlan`, so exported DLL/FLL stubs now build that wrapper once before constructing the execution plan and then build transport plans straight from the enriched execution plan instead of passing the wrapper separately at the transport seam
- Native-wrapper transport wrapper-plan notes — generated DLL/FLL native-wrapper scaffolds now also carry the stub-emission wrapper contract through `CopperfinRuntimeBridgeTransportPlan`, so exported DLL/FLL stubs now build that wrapper once before constructing the transport plan and then build serialization plans straight from the enriched transport plan instead of passing the wrapper separately at the serialization seam
- Native-wrapper serialization wrapper-plan notes — generated DLL/FLL native-wrapper scaffolds now also carry the stub-emission wrapper contract through `CopperfinRuntimeBridgeSerializationPlan`, so exported DLL/FLL stubs now build that wrapper once before constructing the serialization plan and then build dispatch plans straight from the enriched serialization plan instead of passing the wrapper separately at the dispatch seam
- Native-wrapper dispatch wrapper-plan notes — generated DLL/FLL native-wrapper scaffolds now also carry the stub-emission wrapper contract through `CopperfinRuntimeBridgeDispatchPlan`, so exported DLL/FLL stubs now build that wrapper once before constructing the dispatch plan and then build payload plans straight from the enriched dispatch plan instead of passing the wrapper separately at the payload seam
- Native-wrapper payload wrapper-plan notes — generated DLL/FLL native-wrapper scaffolds now also carry the stub-emission wrapper contract through `CopperfinRuntimeBridgePayloadPlan`, so exported DLL/FLL stubs now build that wrapper once before constructing the payload plan and then build interpretation plans straight from the enriched payload plan instead of passing the wrapper separately at the interpretation seam
- Native-wrapper interpretation wrapper-plan notes — generated DLL/FLL native-wrapper scaffolds now also carry the stub-emission wrapper contract through `CopperfinRuntimeBridgeInterpretationPlan`, so exported DLL/FLL stubs now build that wrapper once before constructing the interpretation plan and then build failure-policy plans straight from the enriched interpretation plan instead of passing the wrapper separately at the failure-policy seam
- Native-wrapper failure-policy wrapper-plan notes — generated DLL/FLL native-wrapper scaffolds now also carry the stub-emission wrapper contract through `CopperfinRuntimeBridgeFailurePolicyPlan`, so exported DLL/FLL stubs now build that wrapper once before constructing the failure-policy plan and then build response-validation plans straight from the enriched failure-policy plan instead of passing the wrapper separately at the response-validation seam
- Native-wrapper response-validation wrapper-plan notes — generated DLL/FLL native-wrapper scaffolds now also carry the stub-emission wrapper contract through `CopperfinRuntimeBridgeResponseValidationPlan`, so exported DLL/FLL stubs now build that wrapper once before constructing the response-validation plan and then build request artifacts straight from the enriched response-validation plan instead of passing the wrapper separately at the request-artifact seam
- Runtime-host AI/MCP policy notes — AI-assisted federation planning now requires the native `ai.mcp` role permission through `COPPERFIN_SECURITY_ROLE` (defaulting to `developer`), so optional AI planner requests do not bypass the existing security profile
- FLL registration notes — generated `FoxInfo` metadata now also carries pipe-separated parameter-name metadata (`tcMode`, `tnLeft|tnRight`, and so on) beside routine kind, source provenance, and arity in the honest wrapper scaffold
- Exported routine metadata notes — DLL/FLL callable contracts now also preserve whether each exported routine used `PARAMETERS` or `LPARAMETERS`, and the FLL `FoxInfo` scaffold carries that declaration-style metadata too
- FLL broad-manifest notes — the runtime/debug manifests now mirror the existing FLL per-function callable metadata, and the debug manifest now also records the generated `.def` / `.fll.api` artifact paths, compiler-contract digests, library-output feature flags, extension-payload digests, staged `asset=` inventory lines, `warning=` diagnostics, the `configuration=` contract, the `project_title=` contract, the `project_path=` contract, the `package_root=` contract, the `content_root=` contract, the `ast_manifest_path=` contract, the `ir_manifest_path=` contract, the `transpiled_csharp_path=` contract, the `security_enabled=` / `security_role=` / `security_mode=` / `audit_log_path=` contract, the `runtime_host_sha256=` / `security_roles=` contract, the `.NET` policy summary contract (`dotnet_enabled=`, `dotnet_story=`, allowlist/denylist summaries and items, parity-matrix summaries and items, and gateway decisions), the language/AI/extensibility summary contract (`language_integration_count=`, repeated `language_integration=` lines, `ai_feature_count=`, repeated `ai_feature=` lines, `extensibility_guardrail_count=`, repeated `extensibility_guardrail=` lines, and aggregate `language_integrations=` / `ai_features=` lines), the remaining runtime `feature_flag=` contract lines (launcher, host-compatibility, build-output, debug, and security flags), discovered routine export symbols, plus the requested/materialized primary-output state, so downstream tooling does not need to parse only the dedicated `.fll.api` contract to recover routine-level contract detail, artifact locations, integrity digests, capability flags, packaged-output digests, staged file inventory, warning diagnostics, build configuration, project identity, project location, package location, package content location, compiler-artifact locations, transpilation-artifact location, security metadata, integrity/security summary, extensibility-policy summary, language/AI summary, feature-rollout summary, export surface, or output-state transitions
- `DO`, `DO FORM`, `REPORT FORM`, `LABEL FORM` — command-target coverage now also includes true second-hop macro-expanded routine dispatch such as `DO &cProcDeepHolder`, focused call-binding coverage now also includes true second-hop macro-expanded `WITH` arguments such as `DO testparam WITH &cParamExprDeepHolder`, shared assignment-target coverage now includes true second-hop `&target = value` forms such as `&cTargetDeepHolder = 'MACROASSIGN'`, and focused expression coverage now also includes true second-hop macro-expanded array subscripts and function arguments such as `aData[&cRowExprDeepHolder]` and `LEN(&cFieldExprDeepHolder)`
- `CALL` — first-pass command-path parity now includes `CALL <target> WITH ...` argument binding and external `.prg` target resolution when local routines are not found, including BYREF `@var` write-back through existing call-reference plumbing
- `ACTIVATE POPUP`, `ACTIVATE MENU`, `RELEASE POPUP`, `RELEASE MENU`
- `RETURN`
- `IF/ELSE/ENDIF`
- `DO CASE/CASE/OTHERWISE/ENDCASE`
- `FOR/ENDFOR`
- `DO WHILE/ENDDO`
- `WITH/ENDWITH`
- `TRY/CATCH/FINALLY/ENDTRY`
- `LOOP`, `CONTINUE`, `EXIT`
- `SPAWN`, `AWAIT`, `YIELD`, `ENTER CRITICAL`, `EXIT CRITICAL` — first-pass task/coordination surface with spawned worker completion, cooperative yield, and named in-memory critical sections; Copperfin extension functions `CFTASKSTATUS()`, `CFTASKCANCEL()`, `CFTASKRESULT()`, and `CFTASKOUTPUT()` now let PRG code observe or cancel a task without blocking or consuming it, while `AWAIT` remains the consuming join; the current critical-section policy is centralized in `docs/25-engine-concurrency-policy.md`, explicitly requires ascending normalized section-name order for nested acquisitions, and rejects blocking wait surfaces while a critical section is held (`AWAIT`, positive-duration `SLEEP`, and lock-retry/backoff under contention, including explicit contested `RLOCK()`), emitting deterministic runtime diagnostics instead of deadlock-prone hangs
- Copperfin JSON control-plane extensions — `CFJSONVALID()` validates one bounded UTF-8 JSON document, `CFJSONTYPE()` reports invariant root or JSON Pointer selection kinds with distinct `missing`/`invalid` states, and `CFJSONGET()` returns decoded strings or exact JSON bytes for other kinds with an optional typed caller fallback. These are native orchestration helpers, not VFP9 functions and not an external-language execution route; see `docs/39-prg-json-control-plane.md`.
- Copperfin safe-regex control-plane extensions — `CFREGEXVALID()`, `CFREGEXTEST()`, `CFREGEXFIND()`, and `CFREGEXGET()` expose a bounded byte-oriented, locale-invariant, non-backtracking subset with one-based positions and typed fallbacks. Unsupported grouping/alternation/capture/backreference/lookaround/counting features fail closed; these are native orchestration helpers, not VFP9 functions or an external execution route. See `docs/40-prg-safe-regex-control-plane.md`.
- Copperfin payload-integrity and transport extensions — `CFSHA256()` returns invariant lowercase SHA-256 for exact bounded byte strings, `CFBASE64ENCODE()` emits canonical padded RFC 4648 text, and strict `CFBASE64DECODE()` preserves binary bytes or returns an optional typed fallback. These are not VFP9 functions; SHA-256 does not authenticate a sender and Base64 is not encryption. See `docs/41-prg-payload-integrity-and-base64.md`.
- Copperfin polyglot dispatch extension — `CFPOLYGLOTDISPATCH()` validates one canonical capability, bounded JSON-object request, and deterministic `0..99` sample before invoking an explicitly host-injected callback on the current PRG task. It returns one bounded invariant JSON evidence document and can be supervised through `SPAWN`/`CFTASK*`; the callback receives no mutable runtime reference. The portable trusted runtime-host composition supplies this callback from an explicit validated registry and admitted-artifact bindings. The Native AOT C# leaf is the first real external target, while inline foreign source and general runtime discovery remain absent. This is not a VFP9 function. See `docs/42-prg-polyglot-dispatch.md` and `docs/43-dotnet-polyglot-candidate.md`.
- `TEXT/ENDTEXT` with first-pass literal `TEXT TO ... [ADDITIVE] [NOSHOW]` capture, including `TEXT TO ... TEXTMERGE` interpolation coverage for nested `EVAL()` and `&macro` expressions inside merged `<<...>>` segments, including true second-hop command-path forms such as `<<EVAL(&cNameExprDeepHolder)>>` and `<<&cFieldExprDeepHolder>>`, plus custom-delimiter `TEXTMERGE()` recursion over stored expression text, macro-expanded delimiter arguments, and macro-expanded source-template text, including true second-hop source-template forms such as `TEXTMERGE(&cTemplateDeepHolder)` and true second-hop delimiter forms such as `TEXTMERGE(..., &cLeftDelimDeepHolder, &cRightDelimDeepHolder)`; first-pass `EXECSCRIPT()` return-expression coverage now includes direct `RETURN &macro` expansion and macro-expanded script-source text over current runtime state, including true second-hop source-text forms such as `EXECSCRIPT(&cExecScriptDeepHolder)` and true second-hop return-expression forms such as `EXECSCRIPT('RETURN &cExecReturnDeepHolder')`; the combined nested-surface harness now also includes second-hop holder flows across `EVAL()` and `EXECSCRIPT()` inputs; shared `EVAL()` / `EVALUATE()` runtime-state coverage now includes macro-expanded expression text such as `ALIAS()` and `SET('PATH')` plus nested macro-indirection through holder variables, including second-hop forms such as `EVAL(&cEvalExprDeepHolder)`, `EVALUATE(&cEvalExprDeepHolder)`, `EVALUATE(&cEvalPathExprDeepHolder)`, runtime-state `&macro` field-name resolution such as `&cFieldExprDeepHolder`, and direct true second-hop `&macro` expression indirection such as `&cMacroNameDeepHolder`; `LOOKUP()` helper coverage now includes nested macro-indirection for return/search expression text plus alias/tag designators on local and SQL cursors, including second-hop expression forms such as `LOOKUP(&cReturnExprDeepHolder, &cSearchExprDeepHolder, ...)`, second-hop numeric return-expression forms such as `LOOKUP(&cAgeExprDeepHolder, &cSearchExpr, ...)`, second-hop local designator forms such as `LOOKUP(..., &cAliasDeepHolder, &cTagDeepHolder)`, second-hop miss-path default typing for numeric `0` and logical `.F.` return expressions, second-hop SQL expression forms such as `LOOKUP(&cReturnExprDeepHolder, &cSearchExprDeepHolder, ...)`, full all-argument second-hop SQL forms such as `LOOKUP(&cReturnExprDeepHolder, &cSearchExprDeepHolder, &cAliasDeepHolder, &cTagDeepHolder)`, and second-hop SQL designator forms such as `LOOKUP(..., &cAliasDeepHolder, &cTagDeepHolder)`; parameter-default coverage now also includes true second-hop macro defaults such as `LPARAMETERS nValue = &cDefaultExprDeepHolder`; macro dot-suffix coverage now includes nested-holder forms before suffix concatenation through second-hop cases such as `&cTypeDeepHolder.Name`, `&cFieldDeepHolder.`, and the literal fallback branch `&cStemDeepHolder.World`; direct `&macro` expression indirection coverage now also includes a true second-hop fallback-text branch via `&cFallbackExprDeepHolder`; embedded macro identifier coverage now includes nested-holder forms such as `m&cType2Holder.ID` and `m&cType2DeepHolder.ID`; and alias-qualified macro field access coverage now includes direct true second-hop alias reads such as `&cAliasDeepHolder..NAME` / `&cAliasDeepHolder..AGE`, the dynamic `AGE` second-hop form `&cAliasDeepHolder..&cAgeFieldHolder`, plus nested-holder alias and field-name variables through forms such as `&cAliasDeepHolder..&cNestedFieldHolder`
- `LOCATE`
- `SCAN/ENDSCAN`
- `CALCULATE`
- `COUNT`
- `SUM`
- `AVERAGE`
- `TOTAL`
- `READ EVENTS`, `CLEAR EVENTS`
- `REPLACE`
- `APPEND BLANK`
- `DELETE`, `RECALL` — current-record commands plus `ALL`, `NEXT <n>`, `RECORD <n>`, and `REST` physical record scopes composed with `FOR`, `WHILE`, `IN`, active filters, and the existing `SET DELETED` behavior for local and synthetic SQL/result cursors
- `DELETE FROM`
- `INSERT INTO`
- `PACK`, `ZAP`
- `SET FILTER TO/OFF` — cursor-scoped filter state for local and synthetic SQL/result cursors, including macro-expanded expression text through the shared `SET` helper and true second-hop holder forms such as `SET FILTER TO &cFilterExprDeepHolder IN sqlcust`; installing or clearing a filter preserves the current physical pointer, immediate field access, `RECNO()`, `BOF()`, `EOF()`, `FOUND()`, selected work area, and targeted non-selected work area until navigation/search evaluates the filter
- `SET FIELDS TO/ON/OFF` — first-pass session-scoped field visibility for runtime field lookup, including list readback through `SET('FIELDS')`; the shipped visibility lane now also honors `LIKE` / `EXCEPT` filters for both direct field resolution and consumers such as `BROWSE`, including true second-hop holder forms such as `SET FIELDS TO &cFieldsSpecDeepHolder`
- `SET ORDER TO TAG`
- `SEEK`
- `GO` / `GOTO`
- `SKIP`
- `USE IN <alias>` alias-target closure now also has focused true second-hop macro proof, including forms such as `USE IN &cAliasExprDeepHolder`
- `BROWSE` — first-pass headless/runtime browse event lane over local/runtime cursors; honors selected or `IN`-targeted cursor context, reuses session `SET FILTER` / `SET FIELDS` state by default, now including `LIKE` / `EXCEPT` field-visibility filters, accepts inline `FIELDS` and `FOR` clause capture, and emits `runtime.browse` metadata for later host/UI wiring
- `EDIT`, `CHANGE`, `INPUT`, `ACCEPT` — first-pass headless interactive command lane that emits runtime events (`runtime.edit`, `runtime.change`, `runtime.input`, `runtime.accept`) with captured prompt/target/field metadata for host-driven UI integration; `EDIT` / `CHANGE` now also surface effective selected-cursor/view metadata when a local cursor is active, including visible fields and active filter state, while `INPUT` / `ACCEPT` now reuse that same selected-cursor/view metadata and assign deterministic empty-string headless results for `TO <target>` variables
- `WAIT`, `KEYBOARD`, `DISPLAY`, `LIST`, `INPUT`, `ACCEPT`, `CALCULATE`, `COUNT`, `SUM`, `AVERAGE`, `TOTAL` — first-pass headless interaction/event lane that emits `runtime.wait`, `runtime.keyboard`, `runtime.display`, `runtime.list`, `runtime.input`, `runtime.accept`, and aggregate runtime events with captured mode/clause payloads for host integration; `WAIT` now captures resolved prompt/timeout/target state plus source expressions for common `WAIT [WINDOW] ... [TIMEOUT ...] [TO <target>] [NOWAIT] [NOCLEAR]` forms and assigns deterministic empty-string headless `TO` results, including true second-hop holder target forms such as `TO &cWaitTargetDeepHolder`; `INPUT` / `ACCEPT` now mirror that resolved prompt/target payload fidelity and deterministic empty-string `TO` behavior, including true second-hop holder target forms such as `TO &cInputTargetDeepHolder`; `KEYBOARD` now captures resolved key payloads plus source expressions and common `PLAIN` / `CLEAR` flags, `DISPLAY` / `LIST` now surface adjacent `STRUCTURE` / `STATUS` / `MEMORY` metadata in addition to the richer `RECORDS` lane, `DISPLAY` / `LIST RECORDS` now also retain `WHILE` clause payload detail and true second-hop `IN` target detail such as `IN &cAliasDeepHolder`, `DISPLAY` / `LIST STRUCTURE` now also has true second-hop `IN` target proof via forms such as `IN &cAliasDeepHolder`, and aggregate command events now also expose targeted cursor/work-area, visible fields, active filter, scope, `FOR` / `WHILE`, output-variable, and raw/resolved `IN` target detail for host/runtime readback, including true second-hop aggregate `TO` target forms such as `TO &cCountDeepHolder`, `TO &cSumDeepHolder`, and `TO &cCalcDeepHolder`
- Runtime `ON KEY [LABEL]` note: installed VFP9 help topic `html/3b90dacf-2ab1-4457-b73a-70fbad80948c.htm` specifies session-wide key-label command assignments, per-key restoration with an empty command, whole-set restoration with `ON KEY`, and execution at a wait state; companion topics `html/b02789ec-3263-4e16-b00c-f02b5ca4031d.htm` and `html/85aa73a0-541d-4351-8d78-1e2eca1fed3f.htm` specify LIFO `PUSH KEY [CLEAR]`, `POP KEY`, and `POP KEY ALL` state behavior. Copperfin now supports these static command assignments in the iterative headless runtime and exposes `dispatch_key_label()` only while `READ EVENTS` is active. Assignments are case-insensitive, survive the defining program, restore through snapshot stacks, and run through the existing frame/return path with invariant `runtime.on_key_label` and `runtime.key_label` telemetry. Macro-backed action text, live host keyboard capture, key buffering, form-local `KeyPress`, mouse/system-menu exceptions, and native/hosted UI behavior remain separate compatibility work.
- Runtime `ON()` note: installed VFP9 help topic `html/421c6247-80e9-478a-a7a3-2f2bd4d816c0.htm` defines `ON(cONCommand [, cKeyLabelName])` for `ERROR`, `ESCAPE`, `KEY`, and `PAGE`, returning the assigned command or an empty string. Copperfin recovers read-only query state for `ON ERROR`, static session-scoped `ON KEY [LABEL]`, static `ON ESCAPE`, and retained `ON PAGE AT LINE <nLineNumber> <command>` configuration: `ON('ERROR')`, `ON('ESCAPE')`, and `ON('PAGE')` return their current clauses, while `ON('KEY', cKeyLabel)` returns the exact static command case-insensitively in the current data session. Bare `ON PAGE` clears the retained page assignment. The installed VFP9 `ON PAGE` command is triggered when `_PLINENO` exceeds its configured line or after `EJECT PAGE`; Copperfin now recovers the latter headless trigger for one retained static non-macro command through the iterative frame machine. It deliberately does not emulate printer or alternate-file output, `_PADVANCE`, `_PLENGTH`, `_PLINENO`, `_PAGENO`, line-threshold dispatch, report/label pagination, or headers/footers. `ON ESCAPE` follows the installed `SET ESCAPE` default of ON, takes priority over `ON KEY LABEL ESC` when enabled, and can be requested only at a safe headless runtime boundary. Missing key labels and unassigned or unsupported topics return empty. Native key capture/buffering, form `KeyPress`, mid-statement interruption, and `RETRY` replay remain separate work. The existing `ON('SHUTDOWN')` result remains a Copperfin extension rather than VFP9 `ON()` compatibility evidence.
- `GETFILE`, `PUTFILE`, `GETDIR`, `INPUTBOX` — first-pass headless dialog-helper command lane; parser now captures both common clause-keyword forms and parenthesized/positional argument forms for prompt/title/default/filter/target metadata, and dispatcher emits `runtime.getfile`, `runtime.putfile`, `runtime.getdir`, and `runtime.inputbox` events while assigning deterministic empty-string first-pass results to `TO <target>` variables in headless mode
- `PUSH KEY` / `POP KEY`, `PUSH MENU` / `POP MENU`, `PUSH POPUP` / `POP POPUP` — first-pass session-scoped key/menu/popup stack semantics with deterministic push/pop depth behavior and runtime events (`runtime.push_*` / `runtime.pop_*`) including empty-pop signaling
- `SAVE TO`, `RESTORE FROM` — first-pass memvar persistence lane with `.mem` auto-extension behavior, `LIKE`/`EXCEPT` filtering, `ADDITIVE` merge support, robust escaped text serialization, and explicit empty-value markers for stable round-trip restore behavior; saved `.mem` payloads now also avoid persisting `PUBLIC` scope markers when the visible binding is actually a shadowing `LOCAL` or `PRIVATE` over an outer public name
- `RELEASE` — first-pass public/global release semantics now preserve public-pinned scalar variables and arrays across `RELEASE ALL`, `RELEASE ALL LIKE`, and `RELEASE ALL EXCEPT`, while named and non-public release paths continue to remove ordinary bindings; releasing current-frame `LOCAL` names now also reveals shadowed outer bindings instead of erasing them
- `SELECT`
- `USE`, `USE IN`, `USE AGAIN`
- `SET DATASESSION TO`
- `OPEN DATABASE`, `SET DATABASE TO`, `CLOSE DATABASE(S) [ALL]` — first-pass immutable DBC lifecycle parity now tracks open/current database identity per data session, preserves first-open `EXCLUSIVE` / `SHARED` plus `NOUPDATE` state, resolves omitted `.dbc` extensions through the default directory and `SET PATH`, and resolves DBC/DCT/DCX casing deterministically on case-sensitive hosts; `CLOSE DATABASE(S)` closes the current database, `CLOSE DATABASES ALL` closes databases in the current data session, and `CLOSE ALL` releases database state across data sessions
- `DBC()` / `DBUSED(cDatabaseName)` — first-pass current-database path and current-data-session open-database lookup; no undocumented `DATABASE()` alias is exposed
- `SET DEFAULT TO`
- `SET` — first-pass runtime-state surface now includes second-hop holder macro value coverage across ordinary string/numeric/logical options in addition to the earlier direct-variable paths; focused regressions now lock down representative forms such as `SET PATH TO &cPathTargetDeepHolder`, `SET MARK TO &cMarkTargetDeepHolder`, `SET DECIMALS TO &cDecimalsTargetDeepHolder`, `SET COLLATE TO &cCollateTargetDeepHolder`, `SET NULL TO &cNullTargetDeepHolder`, and `SET ANSI TO &cAnsiTargetDeepHolder`
- `CLOSE ALL` / `CLOSE TABLES` / `CLOSE DATABASES` — first-pass close semantics cover open work-area cursors (not yet DBC-membership-scoped for `TABLES`/`DATABASES`, see #6197) and session-scoped SQL connection state for `ALL`/`DATABASES` scopes. `CLOSE ALL`, `CLOSE DATABASE(S)`, and `CLOSE TABLES` do **not** release live native/Automation object handles or revoke Foxtools `RegFn()`/`RegFn32()` registrations (#6195, #6198 — real VFP9 preserves both across every CLOSE variant); only true `CLOSE ALL` closes outstanding low-level `FOPEN`/`FCREATE` handles (#6196 — `CLOSE DATABASE(S)` preserves them)
- `ON ERROR`
- `CLEAR ERROR` — resets `ERROR()`, `MESSAGE()`, `AERROR()`'s row count, and `SYS(2018)` to their no-error defaults in one operation, without altering an already-materialized caught `Exception` object's own properties; covers direct use and use inside an ordinary `TRY...CATCH` not itself nested inside an active `ON ERROR` handler dispatch (see `RQ-CF-PRG-037`)
- `ON SHUTDOWN` — first-pass shutdown-handler semantics for `ON SHUTDOWN DO <routine> [WITH ...]` plus common inline compatibility forms including `ON SHUTDOWN CLEAR EVENTS` and close-style cleanup commands such as `ON SHUTDOWN CLOSE DATABASES ALL`; shutdown routines run before final `QUIT` completion and nested `QUIT` inside the shutdown routine is treated as the terminal quit rather than recursing indefinitely
- `PUBLIC` — first-pass public identity declaration for memory variables and arrays
- `LOCAL`
- `PRIVATE`
- `PARAMETERS` / `LPARAMETERS` — first-pass argument binding for `DO ... WITH ...`, including `@` by-reference write-back and default-value expressions when callers omit trailing arguments; default expressions now evaluate through the ordinary expression engine, so macro-expanded defaults such as `LPARAMETERS x = &cExpr` resolve consistently; routine declarations that carry inline signatures such as `PROCEDURE Foo(x)` and `FUNCTION Bar(x, y)` now also normalize the routine name and materialize an implicit `LPARAMETERS` declaration so inline parameter forms bind through the same stack-frugal call path as explicit `LPARAMETERS`
- `DIMENSION` / array-form `DECLARE` — first-pass runtime arrays with one- and two-dimensional sizing
- `DECLARE ... IN <dll>` — first-pass Windows native / managed declaration surface, including bare `@var` call arguments and native by-ref write-back for declared `STRING @` and numeric parameters when the callsite also uses `@`; mounted VFP9 documentation says omitting either marker passes by value, but Copperfin deliberately rejects a declared numeric `@` without a call-site `@` variable as localized Error 11 before native entry rather than reproducing the arbitrary-pointer crash hazard. INTEGER/LONG argument conversion now reproduces VFP9's useful low-32-bit contract with defined arithmetic for native/managed values and native by-reference initial values. Default `NUMERICBEHAVIOR COPPERFIN` rejects a finite Numeric outside signed 64-bit range, while explicit `VFP9` mode reproduces the probed integer-indefinite low bits (`0`); nonfinite values fail with catchable error 11 in both modes instead of invoking undefined C++ conversion. Copperfin's INTEGER64 extension preserves exact signed values and rejects exact unsigned values above `INT64_MAX`. Managed declarations currently target public static .NET Framework v4 methods named as `Namespace.Type.Method`, load the exact resolved assembly through `Assembly.LoadFrom`, retain CLR binder scalar coercion, resolve sibling dependencies, and preserve native-export precedence for mixed-mode images; managed objects/events/callbacks/by-reference write-back and non-Windows managed hosting remain outside this first-pass surface.
- `STORE` — evaluates the expression once and assigns through the same target semantics as ordinary assignment, including scalar variables, direct array elements, macro-expanded targets, `m.` memory variables, and OLE property targets
- `CREATE TABLE` — first-pass local DBF creation for field declarations (`C`/`N`/`F`/`B`/`L`/`D`/`I`/`Y`/`T`/`M`/`V`/`Q` plus common long-form names); nullable/default annotations are accepted by the parser, created/open cursors apply field defaults for omitted `INSERT INTO` fields, and `NOT NULL` fields are validated with append rollback on failure. Free-table physical field names are limited to 10 encoded bytes and are rejected through localized diagnostics before DBF/FPT publication.
- `CREATE CURSOR` — local temp-backed DBF cursor creation using the shared structural field-declaration parser and field-rule mapping; optional `NAME <alias>` declarations open under the explicit alias rather than combining the base cursor name and clause text. Resulting cursors participate in normal local-table mutation/schema flows (`APPEND BLANK`, `REPLACE`, `INSERT INTO`, `AFIELDS`, `FCOUNT`, `FSIZE`, `RECCOUNT`) instead of the old synthetic stub, and `DEFAULT` / `NOT NULL` metadata are enforced through the same open-cursor field-rule path used by `CREATE TABLE`
- `ALTER TABLE ... ADD/DROP/ALTER COLUMN` — first-pass local DBF schema rewrite that appends, removes, or rewrites one supported field while preserving row values and deleted flags where the resulting schema can store them; `ADD COLUMN ... DEFAULT ...` now also backfills existing rows with the declared default instead of leaving the new field blank
- structural rollback coverage now explicitly proves that `ALTER TABLE` rewrites and `PACK MEMO` compaction remain readable after `ROLLBACK`, so the structural lane is defended against transaction-unwind regressions as well as forward-mutation success
- `COPY TO` — full local DBF export via `create_dbf_table_file`; optional `FIELDS` clause filters columns, including single-field keyword-named selections such as `FIELDS TYPE` plus deeper `LIKE` / `EXCEPT` forms across the same copy-to/copy-to-array lane; optional `FOR` clause filters rows by visibility; first-pass `TYPE SDF` fixed-width text export preserves Character-family leading spaces and tabs before adding field-width padding (#6600), and uses VFP printable widths of 11 for Integer and 21 for Currency/Double fields (#6606/#6608); an overwide Double fails before file creation with field-specific conversion guidance instead of silently truncating lossless numeric text, plus VFP-style `TYPE CSV`, `TYPE TAB`, and `DELIMITED` text export, including CSV field-name headers, quoted character fields whose leading spaces and tabs are preserved verbatim (#6594), tab-delimited rows, `WITH <enclosure>`, and `WITH CHARACTER <separator>` handling; first-pass `TYPE JSON` export emits a modern object-array JSON payload with typed numeric/logical values and string keys from field names; first-pass `TYPE XLS` export emits SpreadsheetML-style workbook XML with header-row and typed cell data; first-pass `TYPE DIF` export emits a conservative DIF-style text table with header-row emission, typed numeric/string cells, invariant ASCII `VECTORS`/`TUPLES` dimensions, and VFP-compatible nullable numeric/Character/Logical cell shapes (#6636); first-pass `TYPE SYLK` export emits a conservative SYLK-style text table with header-row emission, typed numeric/string cells, and blank `K` cells for nullable values (#6636); first-pass `COPY TO ARRAY <name>` populates a two-dimensional runtime array (rows=qualifying records, cols=fields) with optional `FIELDS` and `FOR` clauses, including macro-expanded array-name targets and true second-hop holder forms such as `&cMacroArrayDeepHolder`, `&cArrayNameDeepHolder`, and `&cTempArrayDeepHolder`
- selected synthetic SQL/result cursors now also materialize DBF output for plain `COPY TO` even when no backing local source path exists, deriving schema from remote field metadata (or remote rows) and preserving selected alias/record pointer state during export
- CSV and DELIMITED quoted character fields preserve CR/LF as enclosed field data during import and export (#6579); the record splitter recognizes row terminators only outside the configured enclosure.
- wildcard `FIELDS LIKE` / `FIELDS EXCEPT` coverage now explicitly reaches DBF `COPY TO` / `APPEND FROM` flows in addition to the earlier array-transfer and browse/name-object slices
- DBC metadata export now also has a first-pass whole-database JSON lane through the native asset-inspector API (`export_database_as_json`), including decoded binary `PROPERTIES` memo bags from `.dct` sidecars, case-insensitive same-base `DCT/DCX/DBF` resolution on case-sensitive filesystems, preference for the catalog `DATABASE` object name over the raw `.dbc` stem, and table-schema/table-row snapshots for resolvable local `TABLE` catalog entries
- `COPY STRUCTURE TO` — schema-only export (zero records); first-pass
- selected SQL/result cursors now also export schema-only DBF output through `COPY STRUCTURE TO`, including metadata-only remote cursors with zero rows. Logical metadata names longer than the free-table 10-byte physical limit are mapped deterministically and collision-safely for DBF output without changing the selected cursor's logical schema; already-valid physical names remain unchanged.
- `APPEND FROM` — full local DBF import via `parse_dbf_table_from_file`; inserts each non-deleted source record using `append_blank_record_to_file` + `replace_record_field_value`; when the source DBF is already open, its active `SET FILTER` expression selects import rows without changing the source cursor position; optional `FIELDS` clause, including single-field keyword-named selections such as `FIELDS TYPE` plus deeper `LIKE` / `EXCEPT` forms across the same append/import array lane; native DBF name matching continues to skip source-only fields but now aborts and atomically restores DBF plus cursor state when a matched destination-field write fails; first-pass `TYPE SDF` fixed-width text import, including VFP printable source widths of 11 for Integer and 21 for Currency/Double fields (#6608), plus first-pass `TYPE CSV`, `TYPE TAB`, and `DELIMITED` import with quoted-field parsing that retains leading spaces and tabs (#6592), tab-delimited rows, and unconditional discard of the first CSV line as installed VFP9 does (#6511, #6591: a mismatched, reordered, BOM-prefixed or blank first line is discarded, and a header-less file loses its first data row), with `_TALLY` set to the number of records appended for CSV/DELIMITED/TAB; session option `RuntimeSessionOptions::text_memo_import_compatibility` defaults to the established Copperfin extension, where a single selected SDF Memo receives one complete physical line and a selected CSV Memo accepts strict quoted records with doubled quotes and embedded CR/LF, while the explicit `vfp` mode rejects either text-to-Memo path before DBF/FPT mutation (#6609); malformed quoted CSV Memo input also rejects atomically; first-pass `TYPE JSON` import reads the shipped object-array JSON lane and maps object keys to destination field names through the shared blank-row plus field-replacement path; first-pass `TYPE XLS` import reads the shipped SpreadsheetML-style workbook lane, skips a matching header row, and appends rows through the shared blank-row plus field-replacement path; first-pass `TYPE DIF` import reads the shipped DIF-style text lane, skips a matching header row, and appends rows through the same shared DBF mutation path; first-pass `TYPE SYLK` import reads the shipped SYLK-style text lane, skips a matching header row, and appends rows through that same shared DBF mutation path; failed file-based format imports now share DBF/cursor rollback through the common command-undo guard; first-pass `APPEND FROM ARRAY <name>` appends rows of a runtime array as new records (columns map positionally to destination fields with optional `FIELDS` filtering), including macro-expanded array-name sources, true second-hop holder forms such as `&cTempArrayDeepHolder` and `&cArrayNameDeepHolder`, typed date/datetime serialization instead of string-only writes, and command-atomic rollback with restored cursor state when any matched destination-field write fails
- selected synthetic SQL/result cursors now also support first-pass DBF `APPEND FROM` mutation in-memory (field-name mapping plus `FIELDS` filtering) instead of event-only stubbing, while unsupported non-DBF source types return deterministic runtime diagnostics
- Fixed-width DBF Character writes remove only terminal ASCII-space padding; embedded NUL bytes remain stored field data.
- selected synthetic SQL/result cursors now also apply `FOR` filtering during DBF `APPEND FROM` mutation, so only rows matching the clause are materialized into the target cursor; focused SQL cursor macro-filter coverage now also includes true second-hop `FOR &expr` forms across `LOCATE`, `DELETE`, and `RECALL`, such as `&cLocateExprDeepHolder` and `&cDeleteExprDeepHolder`
- selected synthetic SQL/result cursors now also support `APPEND FROM TYPE JSON` and `APPEND FROM TYPE CSV` / `TYPE DELIMITED` in-memory mutation: JSON sources map object keys to remote cursor field names, CSV/DELIMITED sources map positional values with optional CSV header-row skip; both branches honor `FIELDS` filtering and the `FOR` clause; previously both paths returned a "DBF source only" stub error
- `SCATTER MEMVAR` / `SCATTER TO <array>` / `SCATTER NAME <object>` — snapshot current record fields to `m.<fieldname>` variables, runtime arrays, or object properties; `FIELDS`, `BLANK`, and `MEMO` are honored with typed values, including runtime-facing `MM/DD/YYYY` and `MM/DD/YYYY HH:MM:SS` strings for `D`/`T` fields; the parser now also disambiguates single-field filters such as `FIELDS NAME` from the command's own `NAME` clause for both memvar and object-target forms, and deeper regression coverage now exercises `LIKE` / `EXCEPT` filters on object-target flows; macro-expanded array-name targets are supported, including direct true second-hop holder forms such as `SCATTER TO &cMacroRowNameDeepHolder`; `SCATTER NAME &cObjectName`-style macro-expanded object variable targets are also supported, including direct true second-hop holder forms such as `SCATTER NAME &cObjectNameDeepHolder`; nested object-property targets such as `SCATTER NAME oHolder.Row` / `GATHER NAME oHolder.Row` are supported, including macro-expanded nested path segments such as `SCATTER NAME &cHolder.&cChild` and direct true second-hop holder forms such as `SCATTER NAME &cHolderDeepHolder.&cChildDeepHolder`; scatter now creates missing nested child-object targets on demand instead of requiring them to already exist; non-`ADDITIVE` scatter on an existing object target now replaces that target object instead of mutating it in place, while `SCATTER NAME <object> ADDITIVE` reuses an existing object when present and merges field properties onto it; first-pass
- `GATHER MEMVAR` / `GATHER FROM <array>` — write `m.<fieldname>` variables or array elements back to current record via direct `replace_record_field_value` calls (type-faithful, no string-quote round-trip); `FIELDS` and `FOR` are honored, including single-field `FIELDS NAME` filters on both memvar and `GATHER NAME <object>` forms plus deeper `EXCEPT` coverage on object-target flows, date/datetime/blank runtime strings now restore consistently into DBF storage, and macro-expanded array-name sources are supported, including direct true second-hop holder forms such as `&cMacroRowNameDeepHolder`, while `GATHER NAME <object>` macro object targets now also have direct true second-hop proof via forms such as `&cObjectNameDeepHolder`; first-pass
- wildcard `FIELDS LIKE` / `FIELDS EXCEPT` coverage now also explicitly defends the MEMVAR scatter/gather path instead of only the NAME-object and array-transfer paths
- `SCATTER MEMVAR BLANK` (and other BLANK forms) now succeeds on zero-record tables by deriving typed blank values from the cursor schema instead of requiring a current record; `blank_value_for_field` now correctly returns an empty string for character ('C') and varchar ('V') fields, matching VFP behavior where `SCATTER BLANK` creates `''` for character-type memvars
- `UPDATE` — first-pass local/remote cursor command forms, including `UPDATE <alias> SET ...`, `UPDATE SET ...` against the selected cursor, and `UPDATE IN <alias> SET ...`; `WHERE`/`FOR` scope clauses reuse scoped record replacement semantics, including macro-expanded `FOR &cExpr` filters. Omitting `WHERE` retains the all-row form, while writing `WHERE` without a predicate raises catchable syntax error 10 before any row changes.
- `DELETE FROM` / `INSERT INTO` — first-pass SQL-style local/remote cursor mutation forms; `DELETE FROM <target> WHERE/FOR <expr>` tombstones matching target rows and defaults to all rows when no condition is supplied, including macro-expanded `FOR &cExpr` filters and true second-hop local forms such as `FOR &cDeleteExprDeepHolder`. An explicitly written empty `WHERE` raises catchable syntax error 10 before any row is tombstoned; it is distinct from omitting the clause. `INSERT INTO <target> [(fields)] VALUES (...)` appends through the shared blank-row plus field-replacement path, including expression-driven cursor targets, schema-order mapping when the field list is omitted, selected-cursor preservation, local DBF persistence, and synthetic SQL result cursor parity; `INSERT INTO <target> [(fields)] SELECT ...` now materializes through the same first-pass single/joined-cursor query planner used by native list-control `Requery()`, preserves selected/source cursor state, and rolls the complete append batch back if any target row fails
- `INSERT INTO` failure rollback — local and synthetic remote inserts now restore the previous record count when a field write fails after the blank-row append step, preventing a failed insert from leaving an extra blank row behind
- `PACK`, `PACK MEMO`, and `ZAP` — first-pass local DBF table-maintenance commands; `PACK` physically removes deleted records while preserving schema and kept-row order, `PACK MEMO` rewrites the memo sidecar from current memo values to compact stale memo blocks, and `ZAP` truncates the table to zero records while keeping it appendable; local cursors now honor first-pass exclusive-use guards from `SET EXCLUSIVE` / `USE ... SHARED|EXCLUSIVE`; synthetic remote/result cursors get matching in-memory behavior where applicable
- `SET REPROCESS`, `SET MULTILOCKS`, `RLOCK()`, `FLOCK()` / `LOCK()`, `ISRLOCKED()`, `ISFLOCKED()`, and `UNLOCK` — first-pass in-process lock-state tracking for open local/runtime cursors, including `SET()` readback, `UNLOCK ALL`, record-specific `UNLOCK RECORD <n>` release, `AUTOMATIC` default `REPROCESS` semantics, and bounded retry/timeout behavior across explicit lock attempts plus shipped local mutation paths; this establishes runtime-visible lock semantics but does not yet claim cross-process OS locking or transaction journaling
- `SET` runtime-state commands — first-pass normalized/evaluated handling for common state options including boolean options, `REPROCESS`, date/time formatting controls, `PATH`, `DECIMALS`, `COLLATE`, `MARK`, `POINT`, `SEPARATOR`, and `CURRENCY`; string/numeric RHS values can come from literals, variables, or macro-expanded expressions where supported, with `SET()` readback defaults for the shipped options
- `BEGIN TRANSACTION`, `END TRANSACTION`, `ROLLBACK`, and `TXNLEVEL()` — first-pass transaction nesting counters with per-data-session isolation, runtime event emission (`runtime.transaction.begin` / `runtime.transaction.end` / `runtime.transaction.rollback`), durable local DBF preimage journaling for shipped mutation paths, rollback cursor refresh/closure when replay removes a table, and startup replay of pending journals after interrupted transactions. Persisted recovery scalars are now fail-closed under #4862: the writer uses invariant ungrouped nesting levels, and replay requires supported version `1`, complete nonnegative `LEVEL` text, and exact `0`/`1` file-existence flags before mutating a tracked original.

Local DBF `APPEND BLANK` now also has a conservative opaque-field lane for otherwise readable unsupported record layouts: unknown/binary field bytes are zero-initialized instead of rejecting the whole append, which lets runtime mutation continue over mixed-layout tables while still avoiding overclaimed write-surface semantics for direct typed replacement on those field families.

Shared local DBF direct writes now also have a matching conservative opaque-field replacement lane for those same otherwise readable unsupported families: callers can write `NULL`, width-fitting raw text, or `0x`-prefixed hex payloads without inventing higher-level typed semantics for the underlying field family.

Command-level aggregate assignment now also includes first-pass `TO ARRAY` forms for `COUNT`, `SUM`, and `AVERAGE`, using one-dimensional runtime array assignment through the shared array helper path. Focused regression coverage validates scope-clause behavior (`ALL`/`REST`/`NEXT`/`RECORD`), `FOR`/`WHILE` filtering, `IN` alias targeting, `TO &macro` target resolution on the command aggregate lane including second-hop holder forms such as `&cCountHolder`, and malformed `TO ARRAY` diagnostics. `CALCULATE` now also preserves `WHILE` clause semantics on the same aggregate path. Aggregate expression parity also now includes omitted-expression forms: `COUNT()` returns visible-row counts, and no-expression `SUM()` / `AVG()` / `MIN()` / `MAX()` use the first numeric-compatible field (`N/F/B/I/Y`) with deterministic no-numeric-field fallbacks.

The `m.` variable namespace prefix is also now correctly handled as a memory-variable alias across assignment, lookup, expression evaluation, and declarations: `m.<name>`, `M.<name>`, and bare `<name>` share the same local/global runtime binding, and `m.<name>` no longer falls through to OLE property resolution.

The memory-variable lane now also restores saved outer bindings immediately when `RELEASE <name>` targets a currently shadowing `PRIVATE` variable, instead of waiting until the current frame unwinds.

`PRIVATE ALL [LIKE <skeleton> | EXCEPT <skeleton>]` now hides matching existing caller variables and arrays using VFP `?`/`*` wildcard matching, restores their scalar and array state on explicit release or frame unwind, and leaves nonmatching `LIKE` / matching `EXCEPT` bindings visible to the called routine.

Wildcard `RELEASE ALL LIKE ...` / `RELEASE ALL EXCEPT ...` handling now also covers array-only names rather than only scalar/global bindings, while continuing to preserve `PUBLIC` variables and arrays.

`CLEAR MEMORY` now also drops deferred `PRIVATE` saved bindings so cleared names do not reappear later when nested frames unwind.

`RELEASE ALL` now also clears current-frame `LOCAL` bindings instead of only global/array candidates, and later reassignment of those locals stays in local scope rather than leaking new globals.

`CLEAR MEMORY` now also clears current-frame `LOCAL` bindings while preserving local declaration routing for later in-scope reassignment.

The same memory-file lane now also has first-pass array/scope fidelity for `SAVE TO` / `RESTORE FROM`: saved `.mem` payloads now preserve runtime arrays with dimensions plus real visible-`PUBLIC` scope markers, additive restore now writes through visible `LOCAL` bindings instead of leaving restored values hidden behind stale locals, and non-additive restore now clears stale arrays and deferred `PRIVATE` shadow state before recreating the saved bindings.

That same memory-lifetime lane now also handles shadowed locals more faithfully: `RELEASE <name>` and `RELEASE ALL` remove current-frame `LOCAL` bindings without destroying the outer global/public value they were masking.

The indexed-search lane now also has a first-pass runtime collation step for plain string orders: when an active order does not already carry an explicit case-folding expression hint, non-`MACHINE` session collations such as `SET COLLATE TO GENERAL` now case-fold plain string seek comparisons instead of leaving `SET COLLATE` as metadata-only state.

That plain-string collation step is now explicitly defended on synthetic SQL/result cursors too: focused SQL seek coverage proves the same non-`MACHINE` session collation behavior on temporary `NAME`-style orders instead of leaving remote parity implied by the shared implementation.

The adjacent date/time runtime-state lane now also has stronger `SET()` readback fidelity: `SET('DATE')` defaults to `MDY` instead of falling through to `OFF`, and focused coverage now locks down data-session isolation/restoration for `DATE`, `CENTURY`, `MARK`, `HOURS`, and `SECONDS`.

The broader runtime-state lane now also has focused session-isolation/readback coverage for `COLLATE`, `NULL`, `ANSI`, `REPROCESS`, `MULTILOCKS`, and `EXCLUSIVE`, locking down their default values plus `SET DATASESSION` restoration behavior alongside the earlier shipped command semantics. The adjacent lock-contention slice now also proves that `REPROCESS` defaults to `AUTOMATIC`, that explicit numeric overrides bound retry counts deterministically, and that conflicting local lock/mutation attempts fail with timeout diagnostics instead of busy-spinning.

That same session-state lane now also explicitly defends formatting-state isolation/readback for `MEMOWIDTH`, `POINT`, `SEPARATOR`, and `CURRENCY`, plus adjacent calendar/week-state isolation/readback for `FDOW` and `FWEEK`. The shared `SET()` readback path also now preserves numeric/string values for these non-boolean settings instead of collapsing values like `1` to `ON` after session restoration.

Runtime arrays now have first-pass direct element reads and writes through both bracket and parenthesis syntax (`array[1]`, `array[1,2]`, `array(1)`, `array(1,2)`), including declared arrays and arrays resized through `ASIZE()`. Macro-expanded array identifiers now also work across adjacent helper and element-access paths such as `ALEN(&cArrayName)`, `ALINES(&cTargetName, ...)`, `ACOPY(&cSourceName, &cTargetName, ...)`, `&cArrayName[2,1]`, and `&cArrayName(1,2)`, and focused coverage now includes true second-hop forms such as `ALINES(&cLinesNameDeepHolder, ...)`, `ALEN(&cArrayNameDeepHolder)`, `AELEMENT(&cArrayNameDeepHolder, ...)`, `ACOPY(&cArrayNameDeepHolder, &cCopyNameDeepHolder, ...)`, `&cArrayNameDeepHolder[2,1]`, and `&cArrayNameDeepHolder(1,2)`. Shared assignment-target coverage now also includes true second-hop macro-expanded array-element targets such as `STORE 6 TO &cMacroTargetDeepHolder`. `parse_primary()` now also prefers shipped array-helper function calls over same-named runtime arrays when `(` follows an identifier, avoiding collisions such as an existing `aLines` array shadowing `ALINES(...)`. The array helper surface now also covers `ACOPY()` row-major copies over one- and two-dimensional arrays, `AELEMENT()` / `ASUBSCRIPT()` index conversion, `ASCAN()` start/count scans with column, case-insensitive, exactness, row-return, and first-pass predicate-expression search support, `ASORT()` start/count windows plus descending/case-insensitive/numeric-aware ordering and two-dimensional row sorting by the start element's column, and two-dimensional `ADEL()` / `AINS()` row/column shifting. Focused proof now also covers true second-hop target-array holder chains for `ALINES()` and `ACOPY()` via forms such as `&cLinesNameDeepHolder` and `&cCopyNameDeepHolder`. `ASCAN()` macro-expanded predicate fidelity and scan-metadata isolation are also now fully proven: variable-reference predicates, first-hop macro-expanded predicates, and second-hop holder-chain predicates all resolve correctly, and all four `_ASCAN*` metadata variables are restored on every exit path. Predicate scans also detect source-array resizing, release, rebinding, element replacement, copying, insertion, deletion, and `SCATTER TO` writes after every reentrant expression or routine callback; they restore scan metadata and raise catchable VFP error 11 instead of retaining invalid elements or stale bounds.

Array dimensions now pass through one checked conversion and allocation path. Declarations, `ASIZE()`, direct element growth, RESTORE, and native-class array properties reject negative, fractional, non-finite, out-of-range, product-overflowing, and over-limit dimensions with localized catchable error 230 before changing array metadata or contents. Element access also validates the computed row-major offset against the backing vector. Copperfin currently applies a conservative 65,000-element safety ceiling to prevent a PRG from requesting an unbounded host allocation; VFP9 ordinary arrays can exceed that limit (up to its documented 2GB array limit), so larger-array compatibility remains an explicit gap until the runtime has a configurable aggregate memory budget.

The current xAsset runtime surface behind those commands is now green at the first-pass runtime level: `DO FORM` is backed by generated `SCX/VCX` bootstrap sources that sequence `DataEnvironment` open/close hooks plus root-object lifecycle methods where present, `REPORT FORM` and `LABEL FORM` now both support preview/event-loop and `TO FILE` execution lanes, and menu assets now have executable startup/action/cleanup bootstrap modeling through the shared `MNX` xAsset path. The expression evaluator also accepts VFP square-bracket string literals, including doubled closing-bracket escapes, and routes dotted `m.`-qualified object paths through native property resolution. Dynamic `CREATE TABLE`/`INSERT INTO` table targets and DateTime storage are covered by the FOXREF startup slice under #3217/#4691; the packaged sample now completes, while broader FoxRef parity remains separate work.

The current indexed-search slice covers `SET ORDER TO TAG`, first-pass `ASCENDING` / `DESCENDING` direction control on the local `SET ORDER` / `SEEK` path, grounded `UPPER(...)` seek-key normalization on that same search path, first-pass composite tag-expression evaluation for concatenated keys such as `UPPER(LAST+FIRST)`, first-pass substring-style tag evaluation for `LEFT(...)`, `RIGHT(...)`, and `SUBSTR(...)` expressions such as `UPPER(LEFT(NAME, 3))`, `UPPER(RIGHT(NAME, 3))`, and `UPPER(SUBSTR(NAME, 2, 3))`, first-pass grounded `FOR`-filtered order behavior for extracted `DELETED() = .F./.T.` hints, command/function `SEEK`, `INDEXSEEK()`, `ORDER()`, `TAG()`, `SET EXACT`, `SET NEAR`, function-order designator suffix parsing for `SEEK()` / `INDEXSEEK()` one-off `ASCENDING` / `DESCENDING` overrides, command-level one-off `SEEK ... TAG/ORDER` probes for local DBF-backed cursors, and descriptive stored CDX tag names such as `FULLNAME` now bind to their hinted tag-page-local expressions even when the tag name itself does not resemble the key expression. Copperfin's non-VFP temporary-order expression extension is now explicitly written as `SET ORDER TO EXPRESSION <expr>`; existing Copperfin scripts that used an implicit ad hoc expression must add this marker. Unresolved standard VFP order designators no longer activate a fabricated temporary order, and a real tag named `EXPRESSION` remains selectable with standard clauses (#6334). The runtime also preserves the actual inspected index-file identity for `ORDER(alias, 1)` plus `TAG(indexFile, ...)` across supported xBase index extensions instead of assuming `.cdx`.

Runtime/index-introspection note: `KEY()` and `TAGCOUNT()` now recover the mounted VFP9 `KEY([ CDXFileName ,] nIndexNumber [, nWorkArea | cTableAlias ])` and `TAGCOUNT([ CDXFileName [, nWorkArea | cTableAlias ]])` contracts alongside the existing `TAG()`/`ORDER()` ordinal index surface, reusing the same `CursorState::OrderState` list `TAG()` already walks. `KEY()` returns the stored raw key expression (not name-uppercased, matching real VFP behavior for arbitrary-case expression text) for the requested 1-based ordinal, optionally scoped to a named compound index file, and returns the empty string for an out-of-range or omitted index number. `TAGCOUNT()` returns the open order count, optionally scoped the same way, and zero for an unopened `CDXFileName`. Focused coverage in `test_key_and_tagcount_functions` exercises the whole-alias count, per-file-scoped count and lookup, and the missing-file/out-of-range empty/zero contracts. The related `DESCENDING()` function remains an intentional gap: `CursorState::OrderState.descending` is only ever populated from an explicit runtime `SET ORDER TO ... DESCENDING` override, never from the tag's own creation-time `DESCENDING` flag in the CDX/IDX file itself, because the current binary index-format parser (`src/vfp/cdx_header.cpp`) does not read that bit. The controlled real-VFP9 collection harness at `tests/fixtures/vfp9_descending_observation.prg` records no-order, persisted-tag, and runtime-override observations into a new caller-designated directory; its generated fixture bytes and TSV output remain required evidence before an encoding or function implementation can be admitted.

Indexed candidate visibility now composes cursor-scoped `SET FILTER` and session-scoped `SET DELETED` on that same local and synthetic SQL `SEEK`/`SEEK()`/`INDEXSEEK()` path. Hidden or deleted duplicates are skipped without changing exact/prefix, ascending/descending, `SET NEAR`, status-function, or `INDEXSEEK()` pointer contracts; `SET DELETED OFF` remains independent from each order's own `FOR` expression.

Deferred filter evaluation now also matches the mounted VFP9 empty-result boundary behavior for nonempty local and synthetic SQL cursors. After `SET FILTER TO .F.`, `GO TOP` moves to physical EOF with `RECNO() = RECCOUNT() + 1`, `BOF() = .F.`, and `EOF() = .T.`; `GO BOTTOM` retains that record number and reports both `BOF()` and `EOF()` true. `FOUND()` is preserved, and character/numeric field reads at either boundary return their schema-typed blank values. Local schema descriptors are cached and refreshed on cursor open, transaction replay, and schema mutation so these boundary reads do not reread DBF contents.

That local indexed-search slice now also evaluates a broader grounded tag-expression family on the shipped `SEEK` path, including `LEFT(...)`, `RIGHT(...)`, `SUBSTR(...)`, `PADL(...)`, `PADR(...)`, and a constrained first-pass `STR(<numeric>[, <width>[, <decimals>]])` path captured from loaded tag metadata, including first-pass default-space `PADL/PADR` behavior. The seek path now also preserves significant search-key whitespace so padded tag expressions can match without trimming away meaningful leading/trailing spaces.

Grounded order `FOR` metadata is now consumed a little deeper on the same seek path instead of staying mostly descriptive. In addition to the earlier `DELETED()` filter support, local indexed seeks now honor first-pass top-level string and numeric comparison filters such as `NAME = 'BRAVO'` and `AGE >= 20`, including correct `SET NEAR` miss positioning against the surviving candidate set.

That same local temporary-order path now also has focused command-path `IN <alias|work area>` parity coverage for explicitly opted-in expressions such as `SET ORDER TO EXPRESSION UPPER(NAME)`, including selected-alias preservation and descending `SET NEAR` behavior on non-selected targeted cursors. Coverage now also explicitly defends plain expression orders (`SET ORDER TO EXPRESSION NAME IN People`) under session collation changes, proving that `SET COLLATE TO GENERAL` case-folds `SEEK(..., 'People', 'NAME')` while preserving selected non-target alias/pointer state. Synthetic SQL/result cursors also honor first-pass ad hoc `FOR` filters on that temporary-order lane, so probes such as `SEEK(..., 'sqlcust', "UPPER(NAME) FOR NAME = 'BRAVO'")` and command-path `SET ORDER TO EXPRESSION UPPER(NAME) FOR ...` constrain the candidate set and `SET NEAR` miss positioning instead of treating the `FOR` tail as inert text.

That same explicitly opted-in ad hoc-order lane also consumes grounded field-type metadata for plain numeric field expressions such as `SET ORDER TO EXPRESSION AGE` and `SET ORDER TO EXPRESSION AMOUNT`, so local and synthetic SQL `SET NEAR` probes choose the next numeric key instead of falling back to lexicographic string ordering for one-off numeric temporary orders.

That same local ad hoc-order lane now also has focused helper-path parity for `INDEXSEEK(.F./.T.)` over temporary expressions such as `UPPER(NAME)`, including descending `SET NEAR` miss positioning while preserving the controlling `ORDER()` state.

The expression/function layer currently has first-pass support for these VFP-facing built-ins:

- `COUNT()`, `SUM()`, `AVG()/AVERAGE()`, `MIN()`, `MAX()`
- first-pass `ALEN()` for runtime arrays created by `SCATTER TO <array>`, `AERROR(<array>)`, `DIMENSION` / array-form `DECLARE`, and `ASIZE()`, including total element count and dimension queries
- deeper first-pass `AERROR(<array>)` with VFP-aligned seven-column rows for normal runtime errors: code, message, mixed-case error parameter, faulting work area, fault line, fault procedure, and failing statement text; SQL/ODBC-like `1526` rows now preserve captured handle/detail plus provider-or-operation context and command/target payload when the runtime has them, and OLE/automation-like `1429` rows now preserve captured member-path detail, source object identifiers, and failing action text instead of leaving trailing columns as placeholders when Copperfin already knows that payload
- first-pass runtime array helpers over Copperfin runtime arrays: `ACOPY()`, `ADIR()`, `AELEMENT()`, `AFIELDS()` over local and synthetic SQL cursor schemas, `ALINES()`, `ASIZE()`, `ASCAN()`, `ADEL()`, `AINS()`, `ASORT()`, `ASUBSCRIPT()`, and `AUSED()`; the focused array regression target now exercises predicate-style `ASCAN()` searches, including unquoted block-style predicate arguments, common two-dimensional `ACOPY()` row/column workflows, and declared-array/metadata helper coverage separately from the legacy catch-all PRG-engine test
- `EVAL()` and deeper first-pass bounded-indirection `&macro` substitution in expression paths (identifier-chain expansion with deterministic recursion/cycle safety), now including alias-qualified field continuations such as `&cAlias..NAME`, macro-driven suffix forms such as `&cAlias..&cField`, and focused nested evaluation coverage where stored expression text feeds another `EVAL()` layer
- `SQLCONNECT()`, `SQLSTRINGCONNECT()`, `SQLEXEC()`, `SQLDISCONNECT()`, `SQLROWCOUNT()`, `SQLPREPARE()`, first-pass `SQLGETPROP()`, `SQLSETPROP()`, `SQLCANCEL()`, `SQLCOMMIT()`, `SQLROLLBACK()`, `SQLDATABASES()`, `SQLPRIMARYKEYS()`, `SQLFOREIGNKEYS()`, `SQLTABLES()`, and `SQLCOLUMNS()`
- `CREATEOBJECT()`, `GETOBJECT()` — first-pass runtime activation parity now includes caller-PRG-first native class lookup followed by the ordered PRGs opened through `SET PROCEDURE TO ... [ADDITIVE]` before Automation fallback, loaded-procedure base-class inheritance with per-object resolved-lineage retention across later procedure replacement/clear, explicit-PRG `NEWOBJECT()` isolation, object-property round-trip storage, seeded `Scripting.Dictionary` collection behavior (`Add` / `Exists` / `Item` / `Remove` / `RemoveAll` / `Count`), `NEWOBJECT()` library/server activation metadata capture, `GETOBJECT()` class/source targeting plus matching-attachment reuse instead of unconditional duplicate-handle registration, and trapped seeded-automation missing-member faults so `ON ERROR` / `AERROR()` and `TRY/CATCH/FINALLY` can contain `1429`-style property/method failures without poisoning later object use
- `DEFINE CLASS` array properties — class-body `DIMENSION` / array-form `DECLARE` statements now create arrays scoped to each native object instance, with member indexing, `ALEN()` / supported array mutation helpers, and `TYPE('oObject.aArray')` using the per-instance storage rather than the global array registry
- first-pass same-session native PRG event helpers: `BINDEVENT()`, `RAISEEVENT()`, and `UNBINDEVENTS()` now bind representative native-object events to native methods or top-level routines in the current runtime session, dispatch handlers through the existing stack-frugal iterative frame machine, support before/after and simple-call suppression flags on the current native-object lane, and deterministically prune bindings during explicit unbinds or released-object cleanup; `AEVENTS(array, oObject)` now also enumerate that same native binding table in a deterministic five-column runtime-array shape for representative source/handler inspection without clobbering existing or missing target arrays when the matching row count is zero, and `AEVENTS(array, 0)` now exposes delegate-scoped current-event metadata as a deterministic three-element array containing the active source object, normalized event name, and representative trigger type (`1` for `RAISEEVENT()`, `2` for direct method-call dispatch) while leaving existing or missing target arrays untouched outside an active native handler; representative same-session native property reads/writes now also participate in that same event lane for dotted property access, dotted assignment, `GETPEM()`, and `SETPEM()` across same-PRG accessors, external PRG-base accessors, top-level routine delegates, same-PRG handler-object delegates, and inherited external-base handler-object delegates; first-pass Windows-message bindings now preserve representative `BINDEVENT(hWnd | 0, nMessage, oHandler, cDelegate)` registrations with `AEVENTS(array, 1)` inspection, `UNBINDEVENTS(hWnd[, nMessage])` teardown, `AEVENTS(array, 0)` current-message metadata with system trigger type `0`, and focused host-dispatch delivery through the same stack-frugal frame machine while paused in `READ EVENTS`; and representative handle acquisition/translation on that lane now includes ordinary `_SCREEN.hWnd` / `_VFP.hWnd` reads, read-only native `Form` / `Toolbar` `hWnd` metadata through ordinary property access plus `GETPEM()` / `PEMSTATUS()`, deterministic `SYS(2326)` / `SYS(2327)` round-trips for those runtime windows and objects, declarative built-in visual/control child objects that now materialize as native runtime objects, representative `OleControl` / ActiveX host objects that now expose deterministic read-only `hWnd` metadata plus creation-time `OLEClass`, `DocumentFile`, and `OLETypeAllowed` inspection surfaces with coherent ordinary reads plus `GETPEM()` / `PEMSTATUS()` behavior, a stable read-only nested `Object` Automation surface derived from `OLEClass` for dotted contained-object property/method access, representative built-in `DoVerb()` activation success for default/edit/open flows plus canonicalized named-verb `DoVerb('edit'|'open')` activation on the same host lane, deterministic read-only `ObjectVerbsCount` plus zero-based `ObjectVerbs(index)` inspection for the representative supported named activation verbs `edit` and `open`, ordinary direct contained-object property/method routing on native OleControl hosts when the container itself does not own the referenced member, direct contained-object property reflection on that same host lane through `GETPEM()` / `PEMSTATUS()` that matches the explicit `.Object` path, direct contained-object property updates on that same host lane through `SETPEM()` that now match both ordinary dotted assignment and the explicit `.Object` path, representative direct contained-object `AMEMBERS()` enumeration on both the explicit `.Object` surface and the host fallback path for common properties/methods such as `Left`, `Visible`, and `Compose`, host-side `ADDPROPERTY()` / `REMOVEPROPERTY()` protection for those same representative direct contained-object member names so the synthesized contained Automation surface cannot be shadowed or erased accidentally, conflict-sensitive host-owned `Application` handling that stays distinct from `Object.Application` on the same OleControl lane, representative `AutoActivate` / `AutoVerbMenu` activation-policy defaults and programmatic updates plus writable `OLERequestPendingTimeout` / `OLEServerBusyTimeout` / `OLEServerBusyRaiseError` timeout-policy surfaces on the same host lane, representative explicit `.Object` reference assignment flows that preserve the transferred runtime object reference through both direct host reads and nested `.Object` reads on that same host lane, and Win Msg `BINDEVENT()` participation on the native fallback path, same-PRG native `DEFINE CLASS ... AS OleControl` objects that preserve class-defined `DocumentFile` / `OLETypeAllowed` values plus nested `Object` / `DoVerb()` / activation-policy / timeout-policy behavior on that same runtime lane, and intentional direct `.hWnd` missing-member faults on representative native controls that do not own a window handle while `GETPEM()` / `PEMSTATUS()` / `SETPEM()` stay coherent for the unsupported member
- Windows-message `BINDEVENT()` string handler results require a complete
  invariant signed pointer-sized integer; valid signed integer strings remain
  compatible, while partial, decimal/grouped, and overflowing text fails
  closed to zero without changing numeric results, bindings, `AEVENTS()`, or
  `READ EVENTS` restoration
- representative application-window collection helpers: `_SCREEN.FormCount` / `_VFP.FormCount` now report the live same-session form-plus-toolbar collection size, and `_SCREEN.Forms` / `_VFP.Forms` now expose that same representative window stack through the shared hidden native `Collection` surface with coherent `.Count`, parenthesized and bracketed item selection, direct item-property reads such as `_SCREEN.Forms(1).Caption`, direct item-method invocation such as `_SCREEN.Forms(1).Show()` / `_VFP.Forms(1).SetRefTable(...)`, and `FOR EACH ... IN _SCREEN.Forms FOXOBJECT` traversal while preserving the shipped `_SCREEN.ActiveForm` / `_VFP.ActiveForm` alias lane
- reflection/runtime-surface object helpers: first-pass `COMPOBJ()`, `AMEMBERS()`, `ACLASS()`, `PEMSTATUS()`, `ADDPROPERTY()`, and `REMOVEPROPERTY()` with seeded `Scripting.Dictionary` member metadata for deterministic reflection behavior
- opaque runtime object identity: internally generated `object:<prog-id>#<handle>` references require a complete invariant positive handle before `TYPE()` / `VARTYPE()` classification or object lookup; malformed suffixes remain character data and cannot compare, expose members, or mutate a live object through the reflection surface
- first-pass runtime-surface XML cursor bridge helpers: `CURSORTOXML()` and `XMLTOCURSOR()` over a deterministic Copperfin XML shape, including file-or-string transfer paths, row-count returns for imports, invariant field width/decimal serialization, complete nonnegative numeric-metadata admission before materialization, and `runtime.cursortoxml` / `runtime.xmltocursor` event emission with warning events on invalid inputs; malformed metadata preserves existing destination bytes/session selection and cannot create a new alias or emit false success
- utility coverage also includes the character-safe C-suffixed string family `LENC()` / `LEFTC()` / `RIGHTC()` / `AT_C()` / `ATCC()` / `RATC()` / `SUBSTRC()` / `STUFFC()` from #4744/#4825 plus `LIKEC()` from #4826; these count validated UTF-8 scalar sequences for positions, lengths, and wildcard matches while preserving the existing byte-oriented functions.

That SQL slice now includes session-scoped synthetic cursor materialization that follows the current selected work-area flow for each data session when `SQLEXEC()` auto-opens a result cursor, plus first-pass connection-state helpers around that same per-session handle model: `SQLROWCOUNT()`, `SQLPREPARE()`, `SQLGETPROP()` / `SQLSETPROP()`, `SQLCANCEL()` / `SQLCOMMIT()` / `SQLROLLBACK()`, and first-pass catalog-style metadata helpers `SQLDATABASES()` / `SQLPRIMARYKEYS()` / `SQLFOREIGNKEYS()` / `SQLTABLES()` / `SQLCOLUMNS()`. The current connection-property pass now exposes deterministic `Connected`, `ConnectHandle`, `ConnectString`, `ConnectName`, `CurrentCatalog`, `LastCursorAlias`, `LastResultCount`, `Asynchronous`, `BatchMode`, `DispWarnings`, `DispLogin`, `Transactions`, `WaitTime`, and `PacketSize` behavior over the existing session-local handle state, while the metadata-cursor pass exposes deterministic synthetic database, table, primary-key, foreign-key, and column catalogs for top-level catalog enumeration plus `TABLE` / `VIEW` / `SYSTEM TABLE` probing, FoxPro-style and native-style `SQLCOLUMNS()` layouts, empty metadata cursors that still preserve schema, and strict cross-session handle rejection for the connection-state helpers. The shipped remote-cursor layer lets synthetic SQL rows participate in field lookup, targeted command-path filtering (`SET FILTER ... IN`) composed with targeted command-path navigation (`GO ... IN`, `SKIP ... IN`, `LOCATE ... IN`), command-path `SCAN ... IN` targeted iteration, aggregate built-ins, command-level `TOTAL` output aggregation, `CALCULATE`, in-memory `REPLACE` / `APPEND BLANK` / `DELETE` / `RECALL` mutation, non-selected-target `REPLACE ... IN` / `DELETE FOR ... IN` / `RECALL FOR ... IN` command-path behavior, `APPEND BLANK IN <alias|work area>` targeted append behavior with selected-alias/pointer isolation coverage, one-off `SEEK()` / `INDEXSEEK()` probes that use temporary order expressions over the in-memory result rows, first-pass normalization-aware temporary SQL order expressions such as `UPPER(NAME)` including combined `DESCENDING` suffix probes, and command-path `SET ORDER TO EXPRESSION <expr>` / `SEEK` behavior over those same synthetic rows including non-selected-target `SET ORDER ... IN ... [ASCENDING|DESCENDING]` / `SEEK ... IN` parity, targeted backward/boundary navigation coverage (`GO BOTTOM IN`, `SKIP -1 IN`, targeted `BOF()` / `EOF()`), and post-mutation seeks against appended in-memory rows.

The current session/runtime-state slice also now keeps `SET DEFAULT TO` data-session-local, so `SET('DEFAULT')` and relative path resolution restore correctly after `SET DATASESSION` switches instead of leaking one session's default directory into another, and focused regression coverage now locks down the local-table counterpart to the shipped SQL selection-flow behavior so `SELECT 0`, `USE IN <selected-alias>`, and plain `USE` keep reusing each session's selected empty work area after session switches. `SET('FIELDS')` field-visibility readback and lookup restoration are now explicitly defended on that same data-session boundary too, so per-session `SET FIELDS TO ...` state does not leak across `SET DATASESSION` switches. Boolean runtime `SET` options used by search/filter semantics (`NEAR`, `EXACT`, `DELETED`) and runtime flags (`STRICTDATE`, `ENGINEBEHAVIOR`, `OPTIMIZE`, `TALK`, `SAFETY`, `ESCAPE`, `SECONDS`) now also normalize `SET ... TO` forms and logical token variants (`.T./.F.`, `1/0`, `true/false`, `yes/no`) to stable runtime state and `SET()` readback values across data-session switches, while `SET DATE TO`, `SET MARK TO`, first-pass `SET HOURS TO`, and first-pass `SET FDOW`/`SET FWEEK` state now feed the date/time helper parse/format path for common MDY/DMY/YMD orders, separators, time display, and week-number defaults.

`ON ERROR` now also has a richer first-pass compatibility lane: `ON ERROR DO <routine> WITH ...` can pass evaluated handler arguments, and handlers can inspect first-pass runtime fault metadata through `MESSAGE()`, `PROGRAM()`, `LINENO()`, `ERROR()`, `AERROR()`, `SYS(2018)`, and `ON('ERROR')` while execution resumes after the handler returns. Normal `AERROR()` rows now preserve the original faulting work area even if the handler changes selection before inspecting the array, handler execution now keeps those fault metadata helpers bound to the original fault even if the handler triggers and catches a secondary runtime error, and thrown-expression faults such as `LOG(-1)` / `ACOS(2)` now have explicit pause-state and repeated-fault coverage so line/statement/message metadata refresh correctly across multiple continues. Static PRG diagnostics are also now wired through the Studio document-open path so analyzer findings surface to editor-facing consumers instead of staying runtime-only.

`ON SHUTDOWN` now has a first-pass compatibility lane as well. `QUIT` checks for an active shutdown handler and, if configured, executes `ON SHUTDOWN DO <routine> [WITH ...]` before the final quit cleanup/unwind. Common inline compatibility forms are also recognized, including `ON SHUTDOWN CLEAR EVENTS` and close-style cleanup commands such as `CLOSE ALL`, `CLOSE TABLES`, and `CLOSE DATABASE(S) [ALL]`. `ON('SHUTDOWN')` now reports the active shutdown clause for runtime introspection. Shutdown handlers can still perform explicit cleanup such as `CLEAR EVENTS`, `CLOSE DATABASES ALL`, and even a nested `QUIT`; Copperfin treats that nested quit as the final terminal quit instead of recursively dispatching shutdown again.

The current PRG-engine slice now also supports first-pass `WITH/ENDWITH` member binding for leading-dot object access and first-pass `TRY/CATCH/FINALLY/ENDTRY` control flow, plus first-pass `DO ... WITH @var` reference semantics so `LPARAMETERS` assignments can write back into caller variables where needed for FoxPro-style procedure behavior. Error-pause stack metadata now also uses the actual faulting line for the top frame when nested routines fault instead of the post-incremented next statement. Inline `&&` comments now stay out of nested double-quoted and braced text during logical-line parsing, so macro-heavy expression text is less likely to be truncated before execution.

## Immediate Runtime Backlog Derived From The Official Reference

The official command inventory is much larger than the current runtime. The deepest next command groups should stay focused on data/runtime compatibility first:

### Active Issue Mapping For This Runtime Backlog

As of 2026-08-31, #7, #8, #10, #11, #13, #14, #22, and #24 are all closed;
only the document/vector and AI planning policy lane remains open:

- document/vector and AI planning policy: #30, #31

The closed issues are retained here as historical record of what this
mapping used to track, not as current backlog anchors:

- command-surface and expression/runtime-state depth: #7, #8 (closed)
- OLE/COM and automation compatibility: #10, #11 (closed)
- runtime fault containment and diagnostics beyond the now-closed automation lane: #13, #14 (closed)
- shared design-model and memo-heavy designer asset preservation: #22 (closed)
- report/label designer fidelity and page/layout metadata editing: #24 (closed)

### Runtime Arrays And Expressions

- keep array compatibility work focused on official helper semantics and real FoxPro migration idioms; the current surface covers declared arrays, table/array transfer commands, metadata helpers, mutation helpers, sorting, scanning, and common row/column copy workflows, but it is still a first-pass runtime model rather than a complete VFP array engine
- `ASCAN()` macro-expanded predicate fidelity and metadata isolation are now closed: variable-reference predicates (`ASCAN(arr, cVarPred, ...)`, first-hop macro-expanded predicates (`ASCAN(arr, &cMacroPred, ...)`), and second-hop holder-chain predicates (`ASCAN(arr, &cPredDeepHolder, ...)`) all resolve to the correct block expression, and all four `_ASCAN*` metadata variables (`_ASCANVALUE`, `_ASCANINDEX`, `_ASCANROW`, `_ASCANCOLUMN`) are fully restored to their pre-scan state on every exit path including match, no-match, and early-return; focused regression coverage proves each of these paths in `test_ascan_macro_expanded_predicate_and_metadata_cleanup` (issue #391)
- continue moving new array regressions into `tests/test_prg_engine_arrays.cpp` / `test_prg_engine_arrays` instead of expanding the legacy `test_prg_engine.cpp` catch-all
- continue moving standalone expression/function regressions into `tests/test_prg_engine_functions.cpp` / `test_prg_engine_functions` instead of expanding the legacy `test_prg_engine.cpp` catch-all
- `CHRTRANC()` now matches `CHRTRAN()` byte-for-byte for the supported single-byte lane: ASCII case is significant, duplicate search bytes use the first occurrence, replacement strings may be shorter than search strings, and embedded NUL bytes are preserved or translated normally (#6546); DBCS/code-page-aware behavior remains tracked separately by #5705
- keep expression-function additions in reference-derived batches rather than one helper at a time; after shipping `FORCEEXT()`, `FORCEPATH()`, `CHRTRANC()`, adjacent date/time batches (`DOW()`, `CDOW()`, `CMONTH()`, `GOMONTH()`, `SECONDS()`, `MDY()`, `CTOT()`, `DTOT()`, `TTOD()`, `HOUR()`, `MINUTE()`, `SEC()`), the numeric trig/log helper batch (`SIN()`, `COS()`, `TAN()`, `ASIN()`, `ACOS()`, `ATAN()`, `ATN2()`, `DTOR()`, `RTOD()`, `LOG10()`), the first-pass phonetic string helpers (`SOUNDEX()`, `DIFFERENCE()`), the mixed utility batch (`MIN()` / `MAX()` expression lists, `STRCONV(..., 7/8)`, `ISLEADBYTE()`), and the path/color/random batch (`DEFAULTEXT()`, `CURDIR()`, `RGB()`, `RAND()`), continue with adjacent expression helpers from the reference inventory in similarly sized groups
- keep expression-function additions in reference-derived batches rather than one helper at a time; after shipping `FORCEEXT()`, `FORCEPATH()`, `CHRTRANC()`, adjacent date/time batches (`DOW()`, `CDOW()`, `CMONTH()`, `GOMONTH()`, `SECONDS()`, `MDY()`, `CTOT()`, `DTOT()`, `TTOD()`, `HOUR()`, `MINUTE()`, `SEC()`), the numeric trig/log helper batch (`SIN()`, `COS()`, `TAN()`, `ASIN()`, `ACOS()`, `ATAN()`, `ATN2()`, `DTOR()`, `RTOD()`, `LOG10()`), the first-pass phonetic string helpers (`SOUNDEX()`, `DIFFERENCE()`), the mixed utility batch (`MIN()` / `MAX()` expression lists, `STRCONV(..., 7/8)`, `ISLEADBYTE()`), the path/color/random batch (`DEFAULTEXT()`, `CURDIR()`, `RGB()`, `RAND()`), and the financial/misc batch (`FV()`, `PV()`, `PAYMENT()`, first-pass `TEXTMERGE()` with configurable delimiters, first-pass `EXECSCRIPT()` RETURN-pattern detection, first-pass `LOOKUP()` seek-and-evaluate, first-pass `NEWID()` UUID v4, `CPCURRENT()` / `CPCONVERT()` / `CPDBF()` code-page stubs, and headless stubs `GETPICT()` / `GETCOLOR()` / `GETFONT()` / `VARREAD()`), continue with adjacent expression helpers from the reference inventory in similarly sized groups. `HEX()` was also added in that historical batch but is a Copperfin extension, not a reference-derived VFP9 builtin (#5880).
- deepen `ISBLANK()` later when DBF field values preserve pristine blank-state metadata distinct from stored numeric zero or logical false; the current implementation covers expression-level empty/blank character values
- deepen `MLINE()` / `MEMLINES()` later with full compatibility flags and offset semantics beyond the current baseline; the current implementation now supports session-scoped `SET MEMOWIDTH` + `_MLINE`, explicit width overrides, optional tab-width expansion, CR hard breaks by default, optional LF hard-break mode via flag bit `1`, and optional start offsets

### Work Areas, Sessions, And Indexed Data

- finish the remaining alias/work-area edge cases across `SELECT`, `USE`, and nested data sessions after the first strict `USE ... IN <alias>` targeting pass, first-pass non-selected target preservation, plain `USE` current-work-area reuse, freed-work-area reuse plus side-effect-free `SELECT(0)` probing, stronger synthetic SQL cursor/session isolation, per-session SQL handle lifecycle cleanup, and the now-shipped session-local restoration coverage for `SET NEAR` and `SET DEFAULT TO`
- keep closing the remaining expression-driven work-area targeting edges after the shared designator-expression path now covers `SET FILTER ... IN`, `SELECT <expr>`, `USE ... IN <expr>`, and the shipped local `IN`-targeted data/search family (`SET ORDER`, `SEEK`, `LOCATE`, `SCAN`, `GO`, `SKIP`, `REPLACE`, `DELETE`, `RECALL`) for core local-cursor flows
- deepen order/search behavior beyond the current first-pass `SET ORDER TO TAG` / `SEEK` / `FOUND()` plus direction-control slice
- add adjacent data-navigation and data-search commands where VFP developers expect them to work together
- use the command inventory to pull the next search/index/data-session commands in families instead of one at a time

### Local Table Mutation And Query Flow

- continue beyond the new first-pass headless `BROWSE` lane toward the remaining interactive table-editing commands needed for real legacy business applications
- the shared DBF/FPT mutation path now covers shipped local-table write families used by current runtime flows: memo-backed pointer fields (`M`/`G`/`P`), fixed-width numeric/date families (`B`/`I`/`Y`/`T`), first-pass var-length families (`V`/`Q`), constrained `NULL` token mutation semantics, staged write safety for DBF/memo updates (including staged-artifact cleanup), physical `PACK` compaction, first-pass `PACK MEMO` sidecar rewrite/compaction, `ZAP` truncation, SQL-style insert rollback, first-pass `CREATE TABLE`, first-pass structural `ALTER TABLE`, and indexed-table plus unsupported-layout fail-fast guards until real structural/indexed storage fidelity exists
- extend the shipped filtering, browsing, locating, scanning, replacing, appending, SQL-style inserting/deleting, recalling, packing, zapping, first-pass structural `CREATE TABLE` / `ALTER TABLE`, aggregate-built-in, command-level `COUNT`/`SUM`/`AVERAGE` with first-pass scope/`WHILE`/`IN` plus first-pass `TO ARRAY`, first-pass `TOTAL` with `IN` targeting and local `N/F/I/Y` support, and `CALCULATE` families toward broader xBase parity
- deepen table-maintenance parity beyond the first-pass `PACK`/`ZAP`/`PACK MEMO` slice with real cross-process locking behavior, index rebuild/invalidated-order handling, and stronger diagnostics for unsafe structural layouts
- keep runtime semantics ahead of shell/designer work so the same engine can power both Visual Studio and the standalone IDE

### Native Control Flow

- Statement-form `TEXT ... ENDTEXT ... TEXTMERGE` applies one default interpolation pass, preserving delimiter-shaped merged values as literal data. Explicit recursion remains available through `TEXTMERGE(cExpression, .T.)`.
- extend the shipped `DO CASE/CASE/OTHERWISE/ENDCASE`, `DO WHILE/ENDDO`, `WITH/ENDWITH`, `TRY/CATCH/FINALLY`, `LOOP`/`CONTINUE`/`EXIT`, first-pass richer `ON ERROR`, and first-pass literal `TEXT/ENDTEXT` slice into the rest of the FoxPro control-flow surface
- keep tightening expression semantics around stored-expression evaluation, macro substitution, and runtime-state inspection beyond the first-pass `EVAL()` / `SET()` / `&macro` slice
- add the next adjacent control families beyond the shipped engine core as coherent batches instead of one syntax form at a time

### SQL Pass-Through And Remote Cursor Behavior

- add the broader SQL pass-through surface around the existing `SQLCONNECT` / `SQLEXEC` / `SQLDISCONNECT` slice
- bring remote cursor semantics closer to local cursor expectations where VFP does so
- use the general reference and local help corpus when Learn pages list a command but do not capture enough behavioral detail

### Automation And Compatibility Utilities

- Native PRG constructor and application-surface note: a no-return native `Init()` no longer inherits a nested routine's stale return value when deciding whether construction failed. The headless runtime also exposes `Application.Projects` as an empty read-only collection through the standard `Application` alias, allowing no-project startup paths such as VFPSource FoxRef to reach their own project-selection logic under #3217/#4691. The packaged FOXREF sample now completes through its startup/search flow; full FoxRef parity is not claimed.
- host stability and debugger fault containment are implemented for the current MVP runtime boundary: the process-boundary contract and PRG/form/class/menu/report/label debugger recovery regressions are covered by closed #4623/#4625/#4626/#4627; hosted Windows, mounted-VFP9, and Visual Studio validation remains release evidence under #4621

## How To Use The References

- Use the Learn language-reference index to decide what command/function families exist and to avoid missing major areas.
- Use the Learn general reference for file structures, table/index storage, and other low-level behavior.
- Use the generated local CHM command-topic index and topic manifest to jump from a command or `foxtools` function name to the installed VFP help page that describes its behavior.
- Use installed VFP 9 help and local source trees for product-era behavior and sample patterns.
- Use `FOXHELP.DBF` and its memo file as a fallback source for older semantics when Learn pages are missing, gated, or too shallow.
- Native visual `Caption` contract note — caption-bearing native PRG visual classes now expose a protected string `Caption` property with declarative initialization and direct/reflection coverage under #3217/#4457. TextBox remains outside this contract because VFP does not define `Caption` there; rendering and UI layout remain separate evidence lanes.
- Report/label `COMMENT` note: the VFP9 FRX/LBX schema uses memo-backed `COMMENT` fields for developer notes on report records. Copperfin now preserves non-empty root, band, and layout-object values with field/memo provenance and exposes localized editable values through the shared report/label model under #24/#4544; comments have no rendering, event, or runtime execution semantics. Reference: VFP9 FRX/LBX schema fixture in `/tmp/90frx.txt`.
- Report/label `USER` note: the VFP9 FRX/LBX schema reserves a memo-backed `USER` field for user comments and exposes it through the Report Builder interface; the Report Designer and Report Engine do not use its contents. Copperfin now preserves non-empty root, band, and layout-object values with field/memo provenance and exposes localized editable `User Comments` through the shared report/label model under #24/#4545; no rendering or executable semantics are implied. Reference: VFP9 FRX/LBX schema fixture in `/tmp/90frx.txt`.
- Report/label band `NOREPEAT` note: the VFP9 FRX/LBX schema uses band-level `NOREPEAT` for detail-band reprinting on each page, while report controls use the same field for remove-line-if-blank behavior. Copperfin now preserves band values with field/memo provenance and exposes localized editable values through the shared report/label section model under #24/#4546; rendering and report execution semantics remain separate. Reference: VFP9 FRX/LBX schema fixture in `/tmp/90frx.txt`.
- Native list-control `ProgrammaticChange` note: VFP9 documents this event for `ComboBox` and `ListBox` when code changes a control value, including `Selected` and `SelectedID` paths. Copperfin now dispatches it under #3217/#4547 after direct or reflective selection/value writes, list mutations, and `Requery()` only when the effective item/value signature changes; `InteractiveChange`, keyboard/mouse input, popup behavior, and pixel-level scrolling remain separate. Reference: installed VFP9 help topic `c229d522-dd27-4954-91bc-98ad00c19aea.htm`.
- Native list-control `InteractiveChange` note: Copperfin now captures a stable ComboBox/ListBox selection signature around the existing modeled `WM_KEYDOWN` -> `KeyPress` boundary and dispatches `InteractiveChange` under #3217/#4758 only when the effective selection or value changes. Unchanged input is silent, `KeyPress`/`NODEFAULT` results and the event loop remain intact, and list controls expose stable synthetic handles for headless message dispatch. Native keyboard navigation, focus/popup/text input, rendering, and hosted Windows validation remain separate; machine event identifiers are invariant.
- Native list-control disabled-item colors note: VFP9 documents `DisabledItemBackColor` and `DisabledItemForeColor` for `ComboBox` and `ListBox` as integer color properties. Copperfin now exposes deterministic headless defaults and integer-normalized direct/reflection writes under #3217/#4548; per-row disabled state, rendering, theme translation, and UI color behavior remain separate. Reference: installed VFP9 help topic `0c022175-b166-4c55-9513-ac0aaa3bcf78.htm`.
- Native list-control item colors note: VFP9 documents `ItemBackColor` and `ItemForeColor` as read/write integer color properties on `ComboBox` and `ListBox`. Copperfin now exposes deterministic control-level defaults and integer-normalized direct/reflection writes under #3217/#4549; per-row color storage, rendering, theme translation, and UI color behavior remain separate. Reference: installed VFP9 help topic `4d140747-be2a-43bf-a897-b6a8b01ec119.htm`.
- Native list-control selected-item colors note: VFP9 documents `SelectedItemBackColor` and `SelectedItemForeColor` as read/write integer color properties on `ComboBox` and `ListBox`, with defaults derived from the Windows selected-item colors. Copperfin now exposes deterministic headless defaults matching the native TextBox selected-color fallback and integer-normalized direct/reflection writes under #3217/#4550; selected-row rendering, focus/highlight behavior, theme translation, and UI color behavior remain separate. References: installed VFP9 help topics `52f1bd74-b81d-4006-8bb0-f3fd6f108acf.htm` and `b931d352-1ba2-41b5-abd1-6b2c804c3c46.htm`.
- Report/label variable `TAG` note: the VFP9 FRX/LBX schema uses memo-backed `TAG` on `OBJTYPE = 18` variable records for the variable's initial value. Copperfin now preserves that value and field/memo provenance through the shared native/managed report model under #24/#4556 and exposes localized editable `Initial Value` while keeping invariant `TAG` in host JSON and update commands. Runtime expression evaluation, rendering, and Report Builder behavior remain separate. Reference: VFP9 FRX/LBX schema fixture in `/tmp/90frx.txt`.
- Native visual `HelpContextID` note: visual PRG classes use this numeric property as a help-context identifier. Copperfin now exposes it as a built-in property on native TextBox, EditBox, CommandButton, Form, and derived visual objects under #3217/#4558, with zero defaulting and nonnegative integer normalization across direct and reflective writes. OS help lookup, F1 routing, and UI rendering are not implied by this headless contract.
- Native visual `WhatsThisHelpID` note: visual PRG classes use this numeric property as a context identifier for WhatsThis help. Copperfin now exposes it as a built-in property on native TextBox, EditBox, CommandButton, Form, and derived visual objects under #3217/#4559, with zero defaulting and nonnegative integer normalization across direct and reflective writes. WhatsThis help lookup, F1 routing, and UI rendering are not implied by this headless contract.
- Native Form `KeyPreview` note: the mounted VFP9 `dv_foxhelp.chm` topic `html/9cb9ed7a-a8ab-445d-b534-8afc9b97fcd5.htm` documents this writable logical property for Form, Page, `_SCREEN`, and ToolBar, with `.F.` as the default and keyboard-event interception semantics. Copperfin now exposes the property on native PRG `Form` objects under #3217/#4637 with direct and reflective state coverage, derived-class preservation, and built-in reflection protection. Keyboard-event interception, Page/_SCREEN/ToolBar applicability, focus routing, and UI behavior remain separate evidence-backed work.
- Native Form `KeyPreview` event note: the existing modeled `WM_KEYDOWN` boundary now resolves a child control's owning Form and dispatches the Form `KeyPress` first when `KeyPreview` is true under #3217/#4759. Form `NODEFAULT` suppresses child processing; otherwise the child dispatch and its existing `NODEFAULT` result remain intact. The headless slice preserves key arguments, event-loop restoration, and invariant telemetry, while native focus traversal, keyboard buffering, expanded modifier state, Page/_SCREEN/ToolBar applicability, rendering, and hosted Windows UI remain separate.
- Native `Click` event note: the modeled `WM_LBUTTONUP` boundary now resolves a native visual object by its existing window handle and invokes its `Click` method under #3217/#4760 through the iterative frame machine. Handled clicks return the modeled default result, emit invariant `prg.event.click` telemetry, and restore `READ EVENTS`; targets without a `Click` handler remain unhandled. Native hit testing/focus traversal, `MouseDown`/`MouseUp` sequencing, double-click detection, button/modifier state, rendering, and hosted Windows UI remain separate.
- Native `MouseDown`/`MouseUp` event note: the modeled left-button boundary now dispatches `MouseDown` on `WM_LBUTTONDOWN` and `MouseUp` before `Click` on `WM_LBUTTONUP` under #3217/#4761. Handlers receive VFP's left-button value, Shift/Alt/Ctrl bit value, and signed 16-bit client coordinates through the iterative frame machine; stable `prg.event.mousedown`/`prg.event.mouseup` telemetry and `READ EVENTS` restoration are covered. Hit testing, capture/focus, double-clicks, other buttons, rendering, and hosted Windows UI remain separate.
- Native `MouseMove` event note: the modeled `WM_MOUSEMOVE` boundary now resolves a native visual object by its existing window handle and invokes `MouseMove` under #3217/#4762 through the iterative frame machine. Win32 left/right/middle button flags map to VFP button bits `1`/`2`/`4`; Shift/Ctrl state and signed 16-bit client coordinates are preserved, with stable `prg.event.mousemove` telemetry and `READ EVENTS` restoration. Hit testing, capture/hover, drag-and-drop, rendering, and hosted Windows UI remain separate.
- Native `DblClick` event note: the modeled `WM_LBUTTONDBLCLK` boundary now resolves a native visual object by its existing window handle and invokes the ordinary-control `DblClick` contract under #3217/#4763 through the iterative frame machine without synthetic mouse parameters. The #4767 correction aligns the native path with VFP's no-argument event method; stable `prg.event.dblclick` telemetry and `READ EVENTS` restoration are covered. Double-click timing policy, hit testing, capture, rendering, and hosted Windows UI remain separate.
- Native `RightClick` event note: the modeled `WM_RBUTTONUP` boundary now resolves a native visual object by its existing window handle and invokes the VFP no-argument `RightClick` handler under #3217/#4764 through the iterative frame machine. Unknown targets and objects without the handler remain unhandled; stable `prg.event.rightclick` telemetry and `READ EVENTS` restoration are covered. Context-menu rendering, hit testing, capture, and hosted Windows UI remain separate.
- Native `MiddleClick` event note: the modeled `WM_MBUTTONUP` boundary now resolves a native visual object by its existing window handle and invokes the VFP no-argument `MiddleClick` handler under #3217/#4765 through the iterative frame machine. Unknown targets and objects without the handler remain unhandled; stable `prg.event.middleclick` telemetry and `READ EVENTS` restoration are covered. Middle-button `MouseDown`/`MouseUp`, hit testing, capture, rendering, and hosted Windows UI remain separate.
- Native middle-button event note: the modeled `WM_MBUTTONDOWN`/`WM_MBUTTONUP` boundary now dispatches VFP `MouseDown` and `MouseUp` with button value `4`, modifier bits, and signed 16-bit client coordinates under #3217/#4766; `MouseUp` runs before `MiddleClick`. Independent handler behavior, stable mouse telemetry, and `READ EVENTS` restoration are covered. Middle-button hit testing, capture, drag-and-drop, rendering, and hosted Windows UI remain separate.
- Native right-button event note: the modeled `WM_RBUTTONDOWN`/`WM_RBUTTONUP` boundary now dispatches VFP `MouseDown` and `MouseUp` with button value `2`, modifier bits, and signed 16-bit client coordinates under #3217/#4768; `MouseUp` runs before the existing no-argument `RightClick`. Independent handler behavior, stable mouse telemetry, and `READ EVENTS` restoration are covered. Right-button hit testing, capture, context-menu rendering, drag-and-drop, and hosted Windows UI remain separate.
- Native Form `MDIForm` note: the mounted VFP9 `dv_foxhelp.chm` topic `html/aaa2b0c3-8dca-4b9e-8570-bbcbfa9b8bec.htm` documents this writable logical Form property with `.F.` as the default. Copperfin now exposes the property under #3217/#4674 with direct and reflective state coverage, derived-class preservation, and built-in reflection protection. MDI window arrangement, maximized-child behavior, and hosted UI behavior remain separate evidence-backed work.
- Native `NODEFAULT`/`KeyPress` boundary note: the mounted VFP9 `NODEFAULT Command` topic `html/906d0b2c-3c60-4c70-87b2-9e2cfc28d322.htm` specifies that `NODEFAULT` in `KeyPress` prevents the key press from entering the VFP keyboard buffer. Copperfin now dispatches modeled `WM_KEYDOWN` messages to the native object identified by the message `hWnd` under #3217/#4692, passes the key code and the encoded Alt-context bit (`nShiftAltCtrl = 4`), and returns a nonzero handled result when the method requests `NODEFAULT`; an ordinary key returns the modeled default result `0`. Shift/Ctrl state is not encoded in `WM_KEYDOWN` and remains a platform-adapter concern. This is a headless event/default boundary, not full keyboard-buffer, focus, `KeyPreview`, text-input, or UI parity.
- Native `Movable` note: the mounted VFP9 `dv_foxhelp.chm` topic `html/b58d37bb-48eb-47c1-805a-4e91d5e8996c.htm` documents this logical property for Column, Form, `_SCREEN`, and ToolBar, with `.T.` as the default and runtime writes disallowed. Copperfin now exposes the property on native PRG `Form` and `Column` objects under #3217/#4639 with direct/reflection read coverage, `PEMSTATUS()` read-only metadata, derived-class preservation, and built-in mutation protection. `_SCREEN`/ToolBar applicability, user dragging, Control-menu integration, column hit testing, and UI geometry remain separate evidence-backed work.
- Native `Anchor` note: the mounted VFP9 `dv_foxhelp.chm` topic `html/525f5ff6-eb50-4608-b63b-87b9b601f68d.htm` documents a writable bit-valued control property with default `0`, including conflicting absolute/relative and fixed-size combinations that must not be used. Copperfin now exposes the headless property on supported native visual controls under #3217/#4640, preserves valid combinations through direct and reflective writes, normalizes invalid values to `0`, and protects the built-in member from shadowing/removal. Form/ToolBar/Column applicability exclusions, host resize/reflow, designer layout, and platform pixel behavior remain separate evidence-backed work.
- Native `RightToLeft` note: the mounted VFP9 `dv_foxhelp.chm` topic `html/245df3b7-2dac-475a-9d7e-ccdd2eab01b5.htm` documents a read/write logical property with default `.T.` for CheckBox, ComboBox, CommandButton, EditBox, Form, Grid, Label, ListBox, OptionButton, PageFrame, Spinner, and TextBox. Copperfin now exposes that exact native PRG class boundary under #3217/#4641 with direct and reflective logical normalization, derived-class preservation, and built-in reflection protection. `_SCREEN` remains separate because its application-object dispatch path differs; host text layout, streaming output order, and platform rendering remain separate evidence-backed work.
- Native application `RightToLeft` note: the same mounted VFP9 topic applies the read/write logical property to `_SCREEN`, with `.T.` as the default. Copperfin now exposes shared direct dotted `_SCREEN.RightToLeft` / `_VFP.RightToLeft` state under #3217/#4643; `GETPEM()` / `SETPEM()` object-reference reflection, host text layout, streaming output order, and platform rendering remain separate evidence-backed work.
- Native `WordWrap` note: the mounted VFP9 `dv_foxhelp.chm` topic `html/5e0bd610-bd96-4fa6-ab73-9e4d5f13baae.htm` documents a read/write logical property with default `.F.` for CheckBox, CommandButton, Header, Label, and OptionButton, plus the `Grid.Column.Header` access path. Copperfin exposes the four control classes under #3217/#4642, explicit native `Header` objects under #3217/#4645, and lazily materialized `Grid.Column.Header` children under #3217/#4644. All three surfaces use direct and reflective logical normalization, preserve supported derived declarations, and retain built-in reflection protection. Focused Linux runtime-surface coverage and exact-head Windows validation for #4644 pass. Text measurement, wrapping, AutoSize interaction, caption layout, and rendering remain separate evidence-backed work.
- Native `Header.Caption` note: the mounted VFP9 help topic `html/066f6a98-132a-448b-9fae-c4f67cd9b75e.htm` documents `Caption` on the Header Object. Copperfin exposes an empty protected string default on explicit, derived, and lazily materialized `Grid.Column.Header` objects under #3217/#4646, with direct/reflective writes and declarative initialization covered by focused native regression tests; focused Linux and exact-head Windows validation at `78909f74` pass. Caption measurement, layout, and rendering remain separate evidence-backed work.
- Native `Header`/`Column` `Alignment` note: the mounted VFP9 help topic `html/8c351247-e41f-4bd2-8f0a-425ff25bdf29.htm` applies `Alignment` to Header and Column objects, documents Automatic default `3`, and defines the `0..9` state values; for Header objects, only `0..2` are effective when `WordWrap=.T.`. Copperfin exposes the headless property on explicit, derived, and lazily materialized `Grid.Column.Header` objects under #3217/#4647, with direct/reflective integer normalization and built-in reflection protection. Alignment rendering, text measurement, WordWrap interaction, and layout remain separate evidence-backed work.
- Native `Header`/`Column` color note: the mounted VFP9 help topic `html/124bcd5c-2771-419c-9518-64009bbb7e00.htm` applies `BackColor` and `ForeColor` to Header and Column objects. Copperfin exposes the properties on explicit, derived, and lazily materialized `Grid.Column.Header` objects under #3217/#4648 using the existing deterministic headless fallback (`BackColor=16777215`, `ForeColor=0`) with direct/reflective mutation and built-in protection. OS theme translation, color picking, painting, and layout remain separate evidence-backed work.
- Native visual `ForeColor` scope note: the same mounted VFP9 topic applies `ForeColor` to Form and other visual classes. Copperfin's existing generic visual surface already exposes the deterministic headless default (`0`), direct and reflective writes, derived declarations, and built-in reflection protection for Form and visual child controls. The attempted Form-only child #4788 was closed as evidence correction; OS theme translation, color picking, painting, and layout remain separate evidence-backed work.
- Native list-control `BoundTo` transition note: Copperfin now preserves the documented bound-column `Value` while `ComboBox`/`ListBox.BoundTo` is true and restores one-based selected-index `Value` semantics after a true-to-false transition under #3217/#4561. Direct assignment and `SETPEM()` / `PUTPEM()` reflection are covered; this state contract does not claim popup, keyboard, or pixel-level UI behavior.
- Runtime Grid `LinkMaster` note: VFP9 documents a writable string property that identifies the parent alias used by a relational Grid. Copperfin now exposes a deterministic empty-string default for an unlinked headless native PRG Grid, preserves assigned alias text through direct access and `GETPEM()` / `SETPEM()` / `PUTPEM()`, and keeps built-in reflection and derived declarations coherent under #3217/#4675. Relation execution, child filtering, record-source navigation, visual refresh, hosted UI behavior, and designer serialization remain separate.

- Runtime Grid `ChildOrder` note: [VFP9 documents `ChildOrder`](https://vfphelp.com/vfp9/html/9fa79958-cbe1-458b-9720-f60162022bf5.htm) as the index tag used by a Grid or Relation object and read-only at run time. Copperfin now exposes a deterministic empty-string default for an unconfigured headless native PRG Grid, preserves declared tag text for reads/reflection and derived classes, and rejects runtime or dynamic-property mutation under #3217/#4676. Index selection, relation execution, child filtering, record-source navigation, visual refresh, hosted UI behavior, and designer serialization remain separate.

- Runtime Grid/Relation `RelationalExpr` note: the mounted VFP9 topic `html/06020180-caaa-486e-a586-9ebedf3723ed.htm` documents a writable expression property for Grid and Relation. Copperfin now preserves a raw empty-string default and direct/reflective writes for native PRG Grid and Relation objects, with built-in reflection, shadow protection, and derived declarations under #3217/#4677. Expression evaluation, index selection, relation execution, child filtering, table refresh, hosted UI behavior, and designer serialization remain separate.

- Runtime Relation `OneToMany` note: the mounted VFP9 topic `html/ee0cd52a-1e92-4de0-8a49-8d9106900590.htm` documents a logical property with a `.F.` default that is read-only at run time. Copperfin now exposes the protected native PRG Relation property, preserves derived logical declarations, and rejects direct/PEM/dynamic mutation under #3217/#4678. SET SKIP, parent/child pointer movement, relation execution, table refresh, hosted UI behavior, and designer serialization remain separate.

- Runtime Grid `ScrollBars` note: the mounted VFP9 `ScrollBars Property` topic `html/27ab2417-d2e6-47e5-a577-cec12dbcad9d.htm` documents Grid values `0..3`, a `3` default, and read-only-at-runtime behavior. `VFPSource/builders/wbgrid.prg` also initializes a real builder Grid with `ScrollBars = 3`. Copperfin now exposes the protected native PRG Grid property with the documented numeric default, coherent reads/reflection, derived declarations, and rejected direct/PEM/dynamic mutation under #3217/#4679. Values accepted by the headless declaration path normalize to `0..3`; scrollbar painting, viewport measurement, keyboard/mouse behavior, hosted UI, and designer serialization remain separate.
- Runtime package `NEWOBJECT()` dependency note: literal second-argument library paths in staged PRG sources are discovered as project-contained package assets under #110/#4693, and supported VCX `METHODS` memo content is scanned recursively under #4695. Recursive scanning copies each worklist path before enqueueing further dependencies under #4697, preserving dependency discovery order without changing package contracts. VCX/VCT and other supported xAsset companions continue through the existing sidecar path. Native PRG and VCX activation uses ambiguity-aware case-insensitive local-path resolution on all platforms under #4696, preserving actual on-disk spelling for explicit PRG library provenance without changing manifest/debug keys or source-path fields. Compile-time `#INCLUDE` dependencies under #4698 now promote contained excluded headers when required, while both the package scanner and runtime parser accept common unquoted VFP syntax and resolve unique mixed-case paths; generated VCX bridges include resolved same-stem headers, preserving macro context without allowing arbitrary external loading. In strict verified sessions, admitted `.PRG`/`.H` bytes are exposed through parser source overrides and generated bridges resolve headers through the admitted original-path map, so physical tampering cannot replace the verified macro source; focused Linux and exact-head Windows coverage prove this boundary. The VFPSource ReportBuilder package stages the complete header chain and reaches the ReportBuilder event path without stack overflow in normal and debug launches; #4791 provides current `PROGRAM()`/`PROGRAM(-1)` introspection, #4793 adds indexed `PROGRAM(nLevel)`/`SYS(16,nProgramLevel)` stack walking, and #4792 accepts singular `LPARAMETER`, so the clean `frxsetup.prg:250` setup probe completes with 210 statements. The local Linux `WIN32API`/`frxbuilder.prg:268` boundary, dynamic library expressions, external COM/registered targets, and missing project assets remain separate boundaries; real VFPSource ReportBuilder stages and activates `_frxCursor.vcx`.
- Runtime `SET("DATASESSION")` note: VFPSource ReportBuilder saves the active session with `SET("DATASESSION")` before creating shared report-builder state and restores it through `SET DATASESSION TO (...)`. Copperfin now returns the active numeric session id for that query under #3217/#4694, so the generated VCX path no longer fails numeric conversion on `OFF`. The real sample advances to nested `_frxCursor.vcx` staging, tracked separately under #110/#4695; broader SET option parity remains separate.
- Native Form `ShowInTaskbar` note: the mounted VFP9 topic `html/5500d926-d51c-4d8d-869c-40549bbc4b10.htm` documents a top-level-form logical property with `.T.` as the default and read-only-at-runtime semantics. Copperfin now exposes the headless native PRG property under #3217/#4780, preserves design-time/class declarations, reports read-only reflection metadata, and rejects runtime or dynamic-property mutation. The property is ignored unless `ShowWindow = 2`; taskbar registration, window rendering, and hosted UI behavior remain separate.
- Native Form `WhatsThisButton` note: the mounted VFP9 topic `html/f967c2ea-7297-4d59-be5a-73ec467130b2.htm` documents a logical Form property with `.F.` as the default and read-only-at-runtime semantics. Copperfin now exposes the headless native PRG property under #3217/#4784, preserves design-time/class declarations, reports read-only reflection metadata, and rejects runtime or dynamic-property mutation. The What's This button dependency on `WhatsThisHelp`, window chrome, help routing, rendering, and hosted UI behavior remain separate evidence-backed work.
- Native Form `SizeBox` note: the mounted VFP9 topic `html/7a39aca3-2325-43c5-8a68-2c54f2902c7e.htm` documents a logical Form property that defaults to `.F.` and is read/write at run time. Copperfin now exposes the headless native PRG property under #3217/#4785, preserves design-time/class declarations, supports direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` round trips, and protects the built-in member from shadowing/removal. Size-box rendering, resize hit testing, form geometry, and hosted UI behavior remain separate evidence-backed work.
- Native Form `ZoomBox` note: the mounted VFP9 topic `html/d7158414-9dca-419f-b1a7-4e8b57a498d2.htm` documents a logical Form property that defaults to `.F.` and is read/write at run time. Copperfin now exposes the headless native PRG property under #3217/#4786, preserves design-time/class declarations, supports direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` round trips, and protects the built-in member from shadowing/removal. Zoom-box rendering, maximize interaction, form geometry, and hosted UI behavior remain separate evidence-backed work.
- Native Form `ShowTips` note: the mounted VFP9 topic `html/7607750c-5cb0-4b9b-96b8-ffbf8887a253.htm` documents a writable logical property shared by Form, `_SCREEN`, and ToolBar, with `.F.` as the Form default. Copperfin now exposes the shared headless native PRG property for Form, ToolBar, and `_SCREEN`/`_VFP` under #3217/#4796, preserves design-time/class declarations, supports direct and `GETPEM()` / `SETPEM()` / `PUTPEM()` round trips, and protects the built-in member from shadowing/removal. Tooltip rendering/timing, memo tips, and hosted UI behavior remain separate evidence-backed work.
- Native Form `WhatsThisHelp` note: the mounted VFPSource `samples/solution/forms/whatthis.rtf` sample enables the documented logical Form property before using `WhatsThisHelpID` for context help. Copperfin now exposes the Form-only headless native PRG property under #3217/#4790 with a `.F.` default, direct and reflective logical normalization, derived-class preservation, and built-in reflection protection. Help lookup, F1 routing, What's This cursor/window chrome, rendering, and hosted UI behavior remain separate evidence-backed work.
- Runtime package source-provenance note: generated DLL/FLL/FXP/APP debug and library manifests carry source coordinates as machine-readable `file|line` values. Under #109/#4846, the serializer explicitly uses the classic locale so a grouped host culture cannot emit `1.234` for line `1234`; path quoting/escaping and manifest field shapes are unchanged. The focused regression runs under grouped punctuation and available `C`, `pt_BR.UTF-8`, and `de_DE.UTF-8` environments. This invariant serialization rule does not alter user-facing VFP number formatting or parser display settings.
- Runtime package debug-metadata note: generated `app.cfdebug` inspection fields that carry numeric license or security summaries use a `std::locale::classic()` stream under #109/#4848. Grouped host cultures therefore cannot change `license_seats`, `license_perpetual_max_major_version`, `security_roles`, or related machine-readable values; the execution manifest continues to omit inspection-only license fields, while quoted license text, source-path redaction, and debug field names remain unchanged. The grouped-locale materialization regression is accepted on Linux, macOS/AppleClang, and Windows/MSVC. This invariant serialization rule does not alter user-facing VFP number formatting or parser display settings.
- Compiler metadata coordinate note: generated AST JSON, IR JSON, and FXP token/primary contracts serialize parsed statement line numbers through classic-locale streams under #109/#4849. A grouped host culture cannot turn line `1234` into `1.234`; the accepted regression preserves exact statement text, routine scope, excluded-source filtering, embedded-contract content, and runtime/debug separation across Linux, macOS/AppleClang, and Windows/MSVC. This invariant serialization rule does not alter user-facing VFP number formatting or parser display settings.
- Runtime package asset-index note: portable `app.cfmanifest` asset records serialize `record_index` through a classic-locale stream under #109/#4850, matching the invariant `app.cfdebug` asset lines. Grouped host cultures cannot turn record `1234` into `1.234`; the focused regression preserves paths, hashes, booleans, startup selection, and runtime/debug separation. This invariant serialization rule does not alter user-facing VFP number formatting or parser display settings.
- Canonical date-text note: DBF `last_update_iso8601()` and shared PRG runtime date/datetime strings remain canonical under grouped host cultures. Their numeric years are serialized through classic-locale streams under #109/#4851, while user-selected `SET DATE` display formatting remains unchanged.
- APP archive note: external `copperfin_content_archive_v1` content records serialize staged byte counts through a classic-locale stream under #109/#4852. A grouped host culture cannot turn a 1,234-byte payload length into `1.234`; payload bytes, SHA-256, filtering, and runtime/debug separation remain unchanged.
