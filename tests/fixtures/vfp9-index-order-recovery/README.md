# VFP9 CDX order recovery fixture

This synthetic three-record DBF and its structural CDX were written on the
owner's Windows 11 Pro `copperfin-vfp9-win11` VM through the installed
`VisualFoxPro.Application` COM automation server on 2026-11-27. The capture
program is `capture.prg`; the recorded native results are `vfp9-result.txt`.
No customer data is present.

The table's physical insertion order is `ALPHA`, `CHARLIE`, `BRAVO`. VFP9
created ascending tag `ASCTAG` and descending tag `DESCTAG`. Native VFP9
reported `ORDER() = DESCTAG`, scanned `CHARLIE`, `BRAVO`, `ALPHA` in that
order, and successfully sought `CHARLIE`; selecting `ASCTAG` scanned from
`ALPHA`. This fixture supplies real-format evidence for CDX tag-name parsing
and ordered navigation. `test_prg_engine_seek_index` copies this exact DBF/CDX
pair into an isolated temporary directory, then checks the captured descending
scan, ascending first record, and successful `SEEK` result. The VFP9 capture is
the source of the expected values; the test does not derive them from Copperfin.
The test covers only the behavior demonstrated by the video and does not close
the broader #6334 issue.

SHA-256:

| File | SHA-256 |
| --- | --- |
| `indexed_demo.cdx` | `9ca9c39ab716aab76fbd2c5d1af7cd38d37a30fdd65d9df97872a38fb447e946` |
| `indexed_demo.dbf` | `d5b0b494ef81ba25d9e0a19283eab1d54419e574a567b1521599a7e7a0a25f65` |
| `vfp9-promo-order-result.txt` | `68cb265cbbf600d444e964fbf0ad886b92e006fb992c800d6f55dcc26ab3514a` |
| `vfp9-result.txt` | `cb63114b9d055d672245ab96fed973161dd148a184cde1ca352be1a35b5f5c67` |

The fixture supports the existing owner-approved index issues [#5618](https://github.com/rhamenator/Project-Copperfin/issues/5618), [#5619](https://github.com/rhamenator/Project-Copperfin/issues/5619), and [#6334](https://github.com/rhamenator/Project-Copperfin/issues/6334). It should be used to add focused regression tests after the observed Copperfin failures are reproduced against the selected source revision.

## `ALIAS()` result casing

The same installed VFP9 9.0.00.7423 environment returned `INDEXED_DEMO` for
`ALIAS()` after `USE indexed_demo`, and `MIXED` both after `USE indexed_demo
ALIAS MiXeD` and for `ALIAS('mixed')`. The captured output is retained in
`alias-case-observation.txt`; `alias-case-observation.ps1` reproduces it with
the installed VFP9 COM automation server. Copperfin should match this function
result casing without changing the case stored for internal work-area
selection. This capture covers ASCII aliases only; it does not establish
non-ASCII case mapping behavior.

The DBF and CDX were copied to a scratch working directory on the Windows VM;
the repository fixture was not opened in place. The focused regression copies
both fixture files to its own temporary directory before running the program.
To reproduce the supplemental result, place copies of `indexed_demo.dbf`,
`indexed_demo.cdx`, and `alias-case-observation.ps1` in one scratch directory on
the VFP9 VM and run `powershell -NoProfile -ExecutionPolicy Bypass -File
alias-case-observation.ps1` there. The script writes the four output lines to
`alias-case-observation.txt` in that scratch directory.

| Supplemental file | SHA-256 |
| --- | --- |
| `alias-case-observation.txt` | `4b564efa0b823fe812b6c852ee06a5ce2023e78424836dc153123b709857a1bc` |
| `alias-case-observation.ps1` | `fc052a102bfa311de15c0e17f3f74a03c7d26a6ed2716ac8b23cf13e5e138e55` |
