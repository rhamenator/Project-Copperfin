# Solo-Maintainer Safety Review Gate Traceability

> **Policy update (2026-12-02):** The original distinct-human high/catastrophic
> lane remains valid. The repository-owner bot-generated-work self-review lane
> was added by [`traceability-report-2026-12-02-owner-bot-review-signoff.md`](traceability-report-2026-12-02-owner-bot-review-signoff.md).
> That lane is not independent review and is available only with authenticated
> owner sign-off and an exact bot-only provenance attestation.

## Scope and policy source

This slice reconciles active safety-documentation intake and validation with the
repository owner's adopted solo-maintainer assurance policy. The owner explicitly
directed that unavailable routine independent review must not impose avoidable
development delay. The existing policy continues to prohibit calling self-review
or automation independent. The distinct qualified human lane for
`high`/`catastrophic` safety-documentation changes and the completed-project or
first-stable-release readiness gate remain, with the narrowly defined owner
bot-work self-review exception documented in the 2026-12-02 addendum linked
above.

This is DO-178C-inspired development assurance for a general-purpose platform.
It is not a claim of DO-178C compliance, certification, an assigned software
level, or safety for a particular deployment.

## Documentation Requirement IDs

- `DQ-assurance-review-001`: `none`, `low`, and `medium` safety-documentation
  changes accept explicit maintainer self-review plus applicable automated
  verification during development, without an independence claim, only when
  the repository owner is both the issue author and named reviewer. An external
  reporter cannot self-approve.
- `DQ-assurance-review-002`: `high` and `catastrophic` safety-documentation
  changes normally require a second qualified human reviewer before closure.
  If the repository owner is also the issue author and truthfully attests that
  all implementation code was bot-generated and the owner wrote or edited none
  of it, the owner may instead personally review the exact change and evidence
  and post an authenticated structured sign-off from the owner account. This
  is owner self-review, not independent review. If the owner authored or edited
  implementation code, or bot-only provenance cannot be truthfully attested,
  the second qualified human remains required. Both modes bind meaningful
  qualification and verification evidence to the exact issue-body SHA-256; a
  later body edit requires renewed sign-off, and the latest applicable
  sign-off for that reviewer and digest supersedes earlier approval.
- `DQ-assurance-review-003`: machine-evaluated review closure must use unique,
  explicit structured outcome fields and exactly one rendered independent
  sign-off section per sign-off comment. Headings and fields inside fenced or
  indented code or HTML comments are not evidence, and a sign-off comment that
  contains a top-level raw-HTML construct fails closed. HTML comments outside
  fenced, indented, and inline code are masked while retaining source-line and
  column boundaries. ATX headings require whitespace after their marker
  and may use a whitespace-separated closing hash sequence. Free-form
  verification scope identifies what was checked but cannot substitute for a
  `qualified` qualification result or a `passed` verification or automation
  result.
- `DQ-assurance-review-004`: severity must come from exactly one rendered
  severity section, or from exactly one legacy severity field when no rendered
  section exists. Hidden, duplicated, or mixed severity declarations fail
  closed and cannot select a weaker review lane.
- `DQ-assurance-review-005`: structured issue-body evidence sections and
  traceability mappings must be parsed from rendered Markdown and occur exactly
  once when present. Historical rendered marker text remains valid only when
  the corresponding structured heading is absent. Current Review Evidence and
  legacy Independent Review Evidence schemas are mutually exclusive. Raw HTML
  blocks are excluded without blanking unrelated rendered evidence; Markdown
  autolinks remain ordinary rendered evidence. Schema presence is counted
  independently from successful section extraction, so duplicate current
  headings cannot fall through to a legacy approval. The raw body is retained
  only for the reviewer-bound digest.
- `DQ-assurance-baseline-001`: requirements recovery and bidirectional
  traceability are an ongoing project-wide baseline; existing implementation
  is never its own requirement source.

## Documentation Verification IDs

- `DV-assurance-review-001`: validate a closed low-severity fixture containing
  Review Evidence for maintainer self-review and focused automation.
- `DV-assurance-review-002`: reject a closed high-severity fixture that contains
  only maintainer self-review, and require approved Independent Human Review
  evidence.
- `DV-assurance-review-003`: retain acceptance of historical Independent Review
  evidence and all existing mapping, hazard, classifier, and intake-boundary
  regressions.
- `DV-assurance-review-004`: accept a closed high-severity fixture only when its
  current Review Evidence explicitly records independent-human mode and an
  approved result.
- `DV-assurance-review-005`: reject fenced/commented severity declarations in
  either risk direction, duplicate rendered severity sections, multiple values
  within one section (including multiple values on one line), hidden values
  inside a rendered section, raw/rendered value disagreements across hidden
  heading boundaries in either ordering, and mixed section/legacy declarations.
- `DV-assurance-review-006`: reject duplicate rendered Review Evidence and
  DQ/DV/HZ Mapping sections and mixed current/legacy review schemas; accept
  unrelated raw-HTML detail blocks and Markdown autolinks while preserving the
  exact raw-body digest binding. Reject duplicate current review headings even
  when a structurally valid legacy approval is also present.
- `DV-assurance-review-018`: parse a high-severity issue-form value with a
  same-line rationale and reject its legacy review section when that section
  says independent approval remains open.
- `DV-assurance-review-019`: accept the level-three Markdown headings emitted by
  a GitHub issue form as well as historical level-two headings.
- `DV-assurance-review-007`: reject a high-severity Review Evidence section whose
  reviewer is blank or an unfilled placeholder even when its mode and result
  claim independent approval.
- `DV-assurance-review-008`: reject an independent-review claim whose reviewer
  login equals the issue author's login.
- `DV-assurance-review-009`: reject low-severity self-review that lacks an
  affirmative result, verification scope, or automated-evidence field.
- `DV-assurance-review-010`: parse legacy approval from an affirmative
  `result`/`status` field so `not approved` and `not verified` cannot pass by
  substring.
- `DV-assurance-review-011`: reject an otherwise valid independent-review claim
  unless the named distinct reviewer personally posts a structured sign-off
  from a GitHub `User` account containing their login, qualification basis,
  verification, and affirmative result.
- `DV-assurance-review-012`: reject missing, non-passing, duplicated, or
  result/status-aliased qualification, verification, and automation outcomes;
  accept only the required unique structured `qualified`/`passed` fields.
- `DV-assurance-review-013`: reject failed, cancelled, timed-out, or negated
  evidence without relying on a producer-name whitelist or a bounded number of
  intervening words, while retaining affirmative failure-boundary guarantees.
- `DV-assurance-review-014`: order applicable reviewer sign-offs by their latest
  GitHub `updated_at` value, so editing an older comment to withdraw approval
  supersedes a later-created but earlier-updated approval.
- `DV-assurance-review-015`: reject a latest applicable sign-off that contains
  disallowed top-level angle syntax instead of falling back to an older
  approval; validate email autolinks against the CommonMark domain grammar and
  preserve severity boundaries across fenced and indented code examples.
- `DV-assurance-review-016`: fail closed on ambiguous equal-timestamp sign-offs,
  inline comments that join evidence-token fragments, and entity-encoded
  placeholder or negation prose after decoding its rendered text.
- `DV-assurance-review-017`: reset inline-span state at block-tag HTML
  interruptions and reject URI-like angle constructs containing ASCII control
  characters.
- `DV-assurance-review-020`: reject entity-encoded severity ambiguity,
  consecutive inline-comment token joins, and a rejected latest sign-off whose
  applicable heading is itself joined across a comment. Limit equal-timestamp
  ambiguity to parsed sign-offs for the current reviewer and issue-body digest.
- `DV-assurance-review-021`: reset unmatched inline-span state for the exact
  opening and closing CommonMark block-tag set while retaining span state across
  inline URI autolinks.
- `DV-assurance-review-022`: normalize rendered inline entities, links,
  emphasis, strikethrough, and escapes before semantic heading, severity, and
  review-prose evaluation; directly exercise terminal closing block tags.
- `DV-assurance-review-023`: process Markdown inline syntax before decoding
  character references, and normalize full, collapsed, and shortcut reference
  links in semantic evidence prose so rendered placeholders remain rejected.
- `DV-assurance-review-024`: resolve reference-style sign-off headings only
  against definitions present in the document, parse escaped brackets in link
  text, and directly exercise full, collapsed, and shortcut reference evidence.
- `DV-assurance-review-025`: keep undefined heading references literal and parse
  balanced nested brackets in reference-link evidence before semantic checks.
- `DV-assurance-review-026`: require valid shared destination grammar before
  resolving inline links or reference definitions, including balanced escaped
  link text and balanced bare or complete angle destinations.
- `DV-assurance-review-027`: retain valid single-, double-, or parenthesis-
  quoted Markdown link titles without admitting unescaped destination spaces.
- `DV-assurance-review-028`: reject a review-evidence value whose rendered text
  begins with a placeholder state even when a delimiter and additional prose
  follow it; exercise self-review automation and verification plus high-risk
  qualification and verification fields.
- `DV-assurance-review-029`: remove rendered inline HTML tag syntax before
  semantic evidence checks so tag wrappers cannot conceal placeholder prefixes;
  retain URI and email autolinks outside that tag grammar.
- `DV-assurance-review-030`: reject unambiguous placeholder tokens anywhere in
  evidence, every placeholder state despite intermediate nouns or an omitted
  copula, and placeholder-prefixed later clauses while retaining only the
  admitted hyphenated failure-boundary scope names.
- `DV-assurance-review-031`: reject modal, planned, scheduled, intended, or
  expected future promises tied to terminal evidence states, including weak or
  conditional auxiliaries, while retaining an affirmative future-tense
  negative safety guarantee.
- `DV-assurance-review-032`: treat any reviewer-authored sign-off containing the
  current issue-body digest as applicable for supersession; duplicated or
  otherwise ambiguous reviewer or digest fields make that latest sign-off
  authoritative but invalid instead of allowing fallback to an older approval.
- `DV-assurance-review-033`: bind maintainer self-review to the authenticated
  repository owner, reject an external reporter who names their own login, and
  fail closed when configured and repository-path owner identities conflict.
- `DV-assurance-review-034`: accept a high/catastrophic issue with authenticated
  repository-owner sign-off only when the owner is the issue author, the exact
  bot-only implementation provenance statement appears in both the issue and
  owner-authored comment, all structured qualification/verification outcomes
  pass, and the comment binds to the exact issue-body SHA-256.
- `DV-assurance-review-035`: reject the bot-work lane if the owner claims to
  have authored or edited implementation code, if the sign-off comment is
  posted by a Bot account, or if the authenticated owner sign-off is missing.
- `DV-assurance-baseline-001`: inspect the charter, agent rules, README,
  assurance policy, ontology, and recovered-requirements matrix for one
  consistent permitted-source and ongoing-traceability boundary.

## Hazard Linkage IDs

- `HZ-system-failure-01`
- `HZ-doc-command-01`

## DQ/DV/HZ Mapping

| Documentation requirement | Verification evidence | Controlled hazards |
| --- | --- | --- |
| `DQ-assurance-review-001` | `DV-assurance-review-001`; `DV-assurance-review-003`; `DV-assurance-review-009`; `DV-assurance-review-019`; `DV-assurance-review-033` | `HZ-system-failure-01`; `HZ-doc-command-01` |
| `DQ-assurance-review-002` | `DV-assurance-review-002`; `DV-assurance-review-003`; `DV-assurance-review-004`; `DV-assurance-review-005`; `DV-assurance-review-007`; `DV-assurance-review-008`; `DV-assurance-review-010`; `DV-assurance-review-011`; `DV-assurance-review-014`; `DV-assurance-review-015`; `DV-assurance-review-016`; `DV-assurance-review-017`; `DV-assurance-review-020`; `DV-assurance-review-021`; `DV-assurance-review-022`; `DV-assurance-review-023`; `DV-assurance-review-024`; `DV-assurance-review-025`; `DV-assurance-review-026`; `DV-assurance-review-027`; `DV-assurance-review-034`; `DV-assurance-review-035` | `HZ-system-failure-01`; `HZ-doc-command-01` |
| `DQ-assurance-review-003` | `DV-assurance-review-012`; `DV-assurance-review-013`; `DV-assurance-review-020`; `DV-assurance-review-021`; `DV-assurance-review-022`; `DV-assurance-review-023`; `DV-assurance-review-024`; `DV-assurance-review-025`; `DV-assurance-review-026`; `DV-assurance-review-027` | `HZ-system-failure-01`; `HZ-doc-command-01` |
| `DQ-assurance-review-004` | `DV-assurance-review-005`; `DV-assurance-review-018`; `DV-assurance-review-020`; `DV-assurance-review-022` | `HZ-system-failure-01`; `HZ-doc-command-01` |
| `DQ-assurance-review-005` | `DV-assurance-review-006`; `DV-assurance-review-015`; `DV-assurance-review-019` | `HZ-system-failure-01`; `HZ-doc-command-01` |
| `DQ-assurance-baseline-001` | `DV-assurance-baseline-001` | `HZ-system-failure-01`; `HZ-doc-command-01` |

## Procedural Delta Map

- Before: `agents.md`, the issue form, the validator, and the triage rubric
  required Independent Review for every safety-documentation change, even
  though the controlling solo-maintainer policy permitted documented self-review
  for ordinary development.
- After: the form requests Review Evidence and records its mode. The validator
  admits repository-owner self-review for `none`/`low`/`medium`, rejects an
  external reporter's self-approval, rejects owner-identity conflicts, and
  retains the distinct-human `high`/`catastrophic` path. The 2026-12-02 update
  adds a separate authenticated owner-self-review mode only for bot-generated
  implementation with exact owner provenance attestation and no owner-authored
  code. It is never called independent. Both high-risk modes require a
  structured authenticated comment, reject placeholder or negated
  qualification/verification, require unique structured passing outcomes, and
  bind sign-off to the exact current issue-body SHA-256. Stable-release review
  requirements are unchanged.
- Requirements recovery: charter and operating guidance now state that the
  traceability baseline applies to every behavior-changing slice rather than a
  later optional pass.

## Misuse Analysis

If the relaxed path ignored severity, a high-impact procedural error could close
without qualified human review. The validator's explicit high/catastrophic
negative gate prevents that. If self-review were described as independent,
downstream users could overestimate assurance; all controlling prose explicitly
forbids that claim. If severity were detected by an unrelated word elsewhere in
an issue, the wrong gate could apply; severity is now parsed from the issue-form
section (including a same-line rationale after the selected value) or its legacy
`Severity: value` representation. A legacy Independent Review section that says
approval is pending, unavailable, incomplete, or still required cannot satisfy
the high/catastrophic gate. A distinct login typed by the issue author is not
independent evidence; the validator fetches issue comments and requires the
named reviewer to author the approved sign-off and state a qualification basis.
An external reporter cannot use either owner-self-review lane merely by
repeating their own login: both are bound to the repository owner as issue
author and reviewer, and conflicting owner sources fail closed. The high-risk
bot-work lane does not claim independent review; its residual risk is a false
owner provenance attestation, which the repository owner must personally verify.
Any owner-authored or owner-edited implementation remains on the distinct-human
review lane.

Potential Severity If Misused: medium

## Review Evidence

- mode: maintainer self-review
- reviewer: rhamenator
- verification: policy consistency, severity parsing, legacy compatibility,
  fail-closed high/catastrophic behavior, and ongoing requirements-recovery
  wording
- verification result: passed
- automated evidence: focused safety-traceability and community-health
  contracts, YAML/JSON parsing, and diff validation
- automated evidence result: passed
- scope: policy consistency, severity parsing, legacy compatibility, fail-closed
  high/catastrophic behavior, and ongoing requirements-recovery wording
- result: approved as maintainer self-review; no independence claim

## Simulation/Walkthrough Evidence

The focused contract executes a permitted low-severity self-review fixture, a
forbidden external-reporter self-review fixture, a conflicting-owner fixture, a
forbidden high-severity self-review fixture, and an approved high-severity
independent-human-review fixture. It also reruns legacy independent-review
fixtures; rejects incomplete low-risk evidence, author-as-independent-reviewer,
unattested login claims, placeholder reviewers, and negated legacy results;
rejects stale issue-body digests, placeholder or negated independent-review
qualification/verification, and placeholder lower-risk self-review verification
or automation, including compound `TBD: ...`, `TODO: ...`, and `deferred: ...`
prefixes and the same states wrapped in inline HTML. The shared evidence
predicate also rejects intermediate-noun forms such as `workflow results are
TBD`, noncopular forms such as `workflow results pending update`, and
placeholder-prefixed later clauses. It normalizes punctuation and rejects
future promises such as `workflow will be run after merge`. It applies the same
rejection to `can`, `could`, `may`, `might`, `must`, `shall`, `should`, and
`would` terminal-state promises while retaining
affirmative guarantees such as `rollback will not mutate user data`. It rejects
negative, incomplete, missing, deferred, unavailable, skipped, and failed-state
tokens; dedicated mutations cover `not-qualified`, `unavailable at this time`,
and failed automation. Failed workflow evidence and status/outcome `failure`
forms are rejected while legitimate `failure boundaries` scope prose remains
valid. A latest current-digest sign-off with duplicated reviewer identity also
fails without falling back to an older approval. Affirmative safety guarantees
such as `does not mutate user data` and
`never mutates user data` also remain valid. The live GitHub loader re-fetches the issue
after comment pagination and accepts only a stable body, comment-count, and
update snapshot;
accepts reviewer-authored current and historical sign-offs bound to their exact
fixture bodies; and reruns malformed mapping/hazard cases, classifier behavior,
and hostile issue-number probes through the production PowerShell validator.

## Rollback And Field Notification Plan

If the severity or review-mode gate misclassifies evidence, revert this bounded
slice, restore the prior validator and issue-form wording, mark affected evidence
as unverified, and notify maintainers through the repository changelog and the
affected safety issue or release-readiness record. No runtime, package, artifact,
or user data is mutated by this policy slice.

## Evidence

Focused results are recorded with the final signed commit and protected workflow
results after review. The durable requirement-to-code-to-test row is
`LLR-CF-ASSURANCE-001` in
`docs/32-recovered-requirements-traceability.md`.

A live API probe against issue `#4403` reached a stable post-comment snapshot
through the production loader and then failed closed at its expected legacy
review-evidence boundary. It did not fail in pagination, refresh, or snapshot
stabilization.
