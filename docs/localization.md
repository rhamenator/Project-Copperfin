# Localization

Copperfin localization covers natural-language user-facing text. It does not translate FoxPro/VFP syntax, parser tokens, runtime identifiers, diagnostic identities, JSON contracts, CLI option names, enum values, schema keys, file formats, or protocol fields.

## Catalog Layout

Portable C++ catalogs live under:

```text
resources/locales/<locale>/strings.json
```

Installed packages copy the same tree to:

```text
share/copperfin/locales/
```

Each `strings.json` file is a UTF-8 JSON object with stable semantic keys and localized string values. Use keys such as `Command.Build`, `Diagnostic.ExpectedTokenBeforeToken`, or `Inspect.Usage`; do not use English prose as lookup keys.

`resources/locales/inventory.txt` is the versioned list of every packaged
catalog. Its first line is `version 1`; each remaining line is `<locale> <role>`
or `<locale> overlay <parent>`.
The roles are `source` (only `en-US`), `unreviewed` (a production-targeted
catalog awaiting the separate per-entry release gate), and `pseudo`
(only test-only qps-ploc). Adding a locale requires a complete catalog and
an inventory entry in the same change. An overlay contains only keys that
differ from its previously declared full parent, which must be the nearest
packaged catalog in the shared native/managed fallback chain (for example,
de-DE overlay de or es-MX overlay es-419; de-Latn-AT must use a packaged
de-Latn catalog when one exists). Neutral pt cannot overlay pt-BR because
native hosts forward it as pt-BR. Neutral es tries the full es-419 catalog
before English; non-Latin-American Spanish tags such as es-ES do not inherit
it. The catalog generator, native parity test, and installer contract reject
undeclared directories or unexpected per-locale artifacts. The generator
additionally rejects invalid UTF-8; the generator and native parity test
reject missing keys, blank values, and changed placeholders; the installer
contract rejects missing or changed installed artifacts. The generator admits
the inventory, managed catalog source, and each strings.json only as regular
files: links, FIFOs, directories, and other nonregular inputs fail in both
check and synchronization modes. Catalog updates use a same-directory
temporary file and replace the admitted catalog entry without following a
linked final target. These checks fail closed for links already present in
the selected checkout; callers must retain exclusive control of the checkout
during generation because concurrent catalog edits or parent-directory
rebinding are outside this host tool's contract. Unreviewed reports review
status, not content completeness; equal key counts do not establish
translation quality. An overlay requires exact parent/overlay hashes and
independent regional review evidence before the strict release gate can pass,
including when the overlay has no changed strings.`. Populated but not yet release-ready
catalogs exist for `en-GB`, `es-419`, and `pt-BR`; `qps-ploc` is test-only.
A complete catalog and inventory entry do not by themselves make a language pack ready.
The planned global left-to-right regional scope and deferred UI work are
recorded in `docs/localization-target-scope.md` and its pinned CLDR manifest.

## Locale Selection

C++ surfaces should select locale in this order where practical:

1. Explicit CLI or configuration value, such as `--locale`.
2. `COPPERFIN_LOCALE`.
3. OS/user locale when a surface has a safe portable reader.
4. `en-US`.

Catalog roots resolve in this order where practical:

1. Explicit CLI/config override.
2. `COPPERFIN_LOCALE_DIR`.
3. Installed `share/copperfin/locales`.
4. A path relative to the executable.
5. Developer-tree `resources/locales`.

`COPPERFIN_LOCALE_DIR` is a filesystem-valued environment variable. Native code must read, write, and clear it through `copperfin::platform::read_environment_path(...)`, `write_environment_path(...)`, and `clear_environment_path(...)`. Those helpers preserve the native wide path on Windows and the existing byte path on POSIX. Do not route catalog roots through the generic string environment helpers or through `std::filesystem::path::string()` on Windows. Test scopes must preserve the same path-typed present, missing, and exact-restoration contract.

## Fallback

Fallback is deterministic:

```text
es-MX -> es-MX -> es-419 -> es -> en-US
es-AR -> es-AR -> es-419 -> es -> en-US
es-US -> es-US -> es-419 -> es -> en-US
es-Latn-419 -> es-Latn-419 -> es-Latn -> es-419 -> es -> en-US
es-ES -> es-ES -> es -> en-US
es-Latn-ES -> es-Latn-ES -> es-Latn -> es -> en-US
pt-BR -> pt-BR -> pt -> en-US
pt-PT -> pt-PT -> pt -> en-US
fr-CA -> fr-CA -> fr -> en-US
unknown -> unknown -> en-US
```

An explicit Spanish region uses `es-419` when it is in the
[CLDR `es_419` parent-locale set](https://github.com/unicode-org/cldr/blob/main/common/supplemental/supplementalData.xml):
AR, BO, BR, BZ, CL, CO, CR, CU, DO, EC, GT, HN, JP, MX, NI, PA, PE, PR,
PY, SV, US, UY, and VE. The numeric region `419` also uses that catalog.
A script subtag before the region does not change that decision.
`es-ES`, regionless Spanish, and Spanish with other regional subtags use their
exact/script/language catalogs and then `en-US`; they do not inherit the Latin
American pack. This is a fallback policy, not an assertion that `es-419` is
linguistically unsuitable for every speaker outside the listed regions.

For each candidate in that chain, the installed catalog for the candidate is checked before its compiled fallback. The embedded en-GB VSIX catalog is checked at the en-GB candidate, before lookup advances to broader English candidates; an installed exact en-GB catalog overrides the embedded resource. Missing keys continue through the locale chain. If no catalog provides a key, the lookup returns the stable key rather than blank text.

## Placeholders

Use named placeholders:

```text
Diagnostic.ExpectedTokenBeforeToken = Expected {expectedToken} before {actualToken}.
```

Do not build user-facing sentences by concatenating translated fragments. Preserve placeholder names exactly across catalogs.

FoxPro/VFP tokens passed as placeholder values remain unchanged in every locale:

```text
Expected ENDSCAN before ENDIF.
```

Only the human-facing prose is localizable. `ENDSCAN` and `ENDIF` are language tokens and remain locale-invariant.

## Pseudo-Localization

The pseudo-locale is `qps-ploc`. It decorates prose and doubles vowels within
words while preserving placeholders, so tests can catch hard-coded strings,
ASCII assumptions, and long-label layout problems. German compound labels
still need real rendered UI checks.

Pseudo-localization is a test tool, not a production language pack.

## Catalog QA Gate

The `test_localization` CTest entry is the technical catalog gate. It compares every production locale with its managed catalog values and fails for missing or extra keys, blank values, or a changed placeholder name/multiplicity. The managed catalog generator treats `qps-ploc` as intentionally decorated: it enforces key presence and nonblank values without requiring byte-for-byte English text. The gate also translates every `qps-ploc` key with marker values and verifies the result remains decorated while each marker survives. This protects runtime substitution and pseudo-locale coverage without changing JSON fields, command switches, diagnostic identities, or other machine contracts.

The review-status gate also requires exact preservation of CLI long options,
`<metavariable>` names, and `COPPERFIN_` environment variable names. These
syntactic fragments are validated for every populated reviewed-locale value,
including sparse regional overrides.

Passing the technical gate does not approve a regional language pack. For v1.0,
the owner accepted independent AI linguistic review with disclosed limits on
2026-11-03. Before any target locale is marked production-ready, record
per-entry source and translation identity, independent review provenance,
regional references where useful, terminology decisions, regional suitability,
tone/formality, euphemism/directness, offensive-wording concerns, and residual
uncertainty with release evidence. Repository review evidence is self-attested;
it identifies the reviewer or model/session but does not authenticate that the
review occurred. AI review is not native-speaker or human cultural
certification. Every source-identical value outside the narrow exact-invariant
list must be translated or have independent, exact-text review explaining why
the source wording is intentional in that locale. The ledger records this as
`intentional-source-text`. Any unresolved source-identical prose, stale review,
or known runtime leak blocks promotion. Rendered-surface validation and known
runtime leaks are separate release-readiness evidence rather than checks
performed by the ledger script. A qualified human review remains
valuable but is not the v1.0 release gate under this owner decision.

## Invariant Contracts

Do not localize:

- FoxPro/VFP keywords, commands, functions, clauses, parser tokens, or system identifiers.
- Diagnostic codes.
- JSON property names.
- Schema names.
- CLI option names.
- Machine-readable enum values.
- Severity values.
- Stable IDs.
- File formats or protocol contracts.
- Parser behavior or runtime semantics.

Diagnostic messages may be localized, but diagnostic identity stays stable:

```json
{
  "code": "CFP1007",
  "severity": "error",
  "message": "Expected ENDSCAN before ENDIF.",
  "expectedToken": "ENDSCAN",
  "actualToken": "ENDIF"
}
```

Only `message` is human-facing prose.

## Adding Strings

When adding new user-facing text:

1. Reuse the localization helper/catalog when one exists.
2. Add a stable semantic key.
3. Keep machine-readable fields invariant.
4. Add or update tests for fallback, placeholder preservation, and default `en-US` output when the surface is user-visible.
5. If a surface cannot yet use the catalog, isolate the string in the smallest helper or constant and add `TODO(localization): move this user-facing string into catalog; see #1779`.

Add non-English translation candidates only within an owner-authorized
language-pack workstream. Populated keys and machine-generated translations
remain unreviewed until the per-entry ledger gate and separate rendered-surface
release validation pass.
