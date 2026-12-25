# Full-decompilation coverage dashboard

Generated: `2026-12-25T23:17:35+00:00`

## Landed reconstruction (live)

From `rebuild/oracles/auto-re-candidates.tsv` and `rebuild/build_candidates.ps1`, which the landing tool writes for every row that grades MATCH or RELOCATION_MATCH against retail and passes its behaviour test (`tools/landed_metrics.py`). The catalog does not split the two grades.

| Measure | Landed | Denominator | Coverage | Meaning |
|---|---:|---:|---:|---|
| **All known functions landed, genuine C++** (headline) | 58,995 | 58,995 | 100.000% | The headline figure (owner 2026-12-09): every known function start, i.e. the original catalog plus the gap-scan, boundary and partition functions found later; interior rows count through their parent |
| Original catalog functions landed, genuine C++ | 49,572 | 49,572 | 100.000% | Byte-matching C++ (no hand-written asm bake; `retail_asm` and `toolchain_library` rows included) for the original analysis catalog (a historical snapshot that misses functions found later; kept for comparison) |
| Retail function bytes reproduced, genuine C++ | 10,229,876 | 10,229,876 | 100.000% | Landed row lengths over landed + unlanded (unlanded sized to the next function start, capped at 64 KB) |
| Retail `.text` bytes reproduced, genuine C++ | 10,229,876 | 14,858,408 | 68.849% | Against the whole `.text` section (includes padding and inline data) |
| Landed rows using retail inline asm (grade `retail_asm`) | 356 | 58,960 | — | Counted as genuine: the original used asm (docs/pipeline/ASM_RULES.md); retail itself ran the asm (owner rule 2026-10-24) |
| Landed rows that are toolchain/vendor library bytes (grade `toolchain_library`) | 498 | 58,960 | — | Counted as genuine: the bytes are a VC7.1 library member's (msvcrt.lib CRT object or linker import thunk) and the build links that library (owner rule 2026-10-30; `docs/pipeline/LIBRARY_SIGNATURES.md`) |
| Landed rows that are VC7.1 compiles of vendor CRT source (`// Library:` line) | 8 | 58,960 | — | Genuine compiles whose bytes equal the library object retail linked (crtexew, atonexit, initsect, fp8, ehvecdtr); vendor code, not Fable logic |
| — of which third-party vendor code compiled from unmodified source (`// Vendor-library:` stub) | 55 | 498 | — | zlib 1.2.1 / LZO 1.08 / libogg 1.1.1 / libvorbis 1.0.1 TUs rebuilt from the fetched vendor tree with the recorded flags (`tools/decomp_pipeline/libsig/vendor_libs.tsv`; owner direction 2026-11-08) |
| Landed hand-written rows the vendor build also proves (`// Vendor-proof:` line) | 594 | 58,960 | — | Genuine C++ kept as written and labelled as library: the unmodified vendor TU compiles to the same bytes (owner 2026-11-08: keep, label as library) |
| Landed rows that bake a retail string address (grade `baked_string`) | 0 | 58,960 | — | Byte-matching C++ that casts a retail address to a string pointer instead of spelling the literal (no relocation, text not reconstructed); excluded from the genuine figures above until the literal is spelled (owner 2026-11-25; `rebuild/candidates/manual/audits/2026-11-25_baked_string_addresses/`) |
| Landed rows that bake a retail vftable / data address (grade `baked_address`) | 0 | 58,960 | — | Byte-matching C++ that types in a retail vftable, global or IAT address instead of the class / symbol (no relocation); excluded from the genuine figures above until ported (advisor decision, owner delegated, 2026-11-25; `rebuild/candidates/manual/audits/2026-11-25_baked_address/`) |
| Manifest rows inside a landed parent, not function starts (grade `interior_of_parent`) | 35 | 58,995 | — | Jump targets, fallthrough points and catch / SEH blocks that lie inside a landed parent whose source matches the parent's full retail length: counted once, through the parent, with no bytes of their own; genuine while the parent is (owner ruling 2026-12-09; `rebuild/manifest/interior_rows.tsv`) |
| Landed rows that are hand-written asm bakes | 0 | 58,960 | — | Byte-exact oracles, **not** reconstruction; excluded above (`toolchain_library` rows are not asm bakes) |

### Game code vs library code

Every known function is placed by `docs/pipeline/LIBRARY_MAP.tsv` (its `category` column): Fable game code (the map's "Lionhead game code" rows and everything outside the mapped library blocks), Lionhead in-house libraries (libpk + CODA audio, LHNetworkLib: reconstructed like game code), third-party vendor code (zlib, LZO, Xiph, DirectShow base classes, DXUT ImeUi) and the VC7.1 toolchain (CRT objects, import thunks). 28 `toolchain_library` rows outside every mapped block are placed by their proof line.

| Code origin | Landed genuine | Known functions | Coverage | Genuine bytes | Bytes coverage |
|---|---:|---:|---:|---:|---:|
| Fable game code | 53,400 | 53,400 | 100.000% | 9,561,162 | 100.000% |
| Lionhead in-house libraries | 4,287 | 4,287 | 100.000% | 476,023 | 100.000% |
| Third-party vendor code | 864 | 864 | 100.000% | 186,314 | 100.000% |
| VC7.1 toolchain (CRT, import thunks) | 444 | 444 | 100.000% | 6,377 | 100.000% |

## Analysis and pipeline snapshot (`rebuild/manifest/status.json`, 2026-12-22)

Written by `tools/bootstrap_rebuild_tree.py` (the Windows pipeline). The Linux lane does not refresh it, so the compile, parity and match rows below stop at that date; use the live table above for landing progress.

| Stage | Complete | Denominator | Coverage | Meaning |
|---|---:|---:|---:|---|
| Clean Ghidra pseudo-C (measured sweep) | 49,081 | 49,082 | 99.998% | Decompiler completed; not necessarily compilable C++ |
| Mechanically named | 49,568 | 49,568 | 100.000% | No default `FUN_*` labels |
| Accepted naming quality | 49,177 | 49,568 | 99.211% | Excludes current low-confidence/address-suffixed review tail |
| Usable reconstruction/navigation names | 49,525 | 49,568 | 99.913% | Includes explicitly classified compiler/template family labels; does not claim original symbols |
| Calling convention known | 38,537 | 49,568 | 77.746% | Required for ABI-correct declarations |
| Complete non-undefined prototype | 34,288 | 49,568 | 69.174% | Known CC, return, and parameter types |
| Auto-RE candidate source | 1,066 | 49,568 | 2.151% | Generated/reviewed candidate; not compile-verified |
| Auto-RE checker PASS | 1,053 | 49,568 | 2.124% | Structural checker grade only |
| Auto-RE source integrity | 1,066 | 1,066 | 100.000% | Balanced, non-empty source snapshots |
| Host C++20 syntax pass | 575 | 1,066 | 53.940% | Strict 32-bit translation unit with real declarations |
| Candidate signature audit clean | 542 | 1,066 | 50.844% | Definition agrees with manifest owner/name/shape and has unique linkage |
| VC7.1 compiled candidate | 18,604 | 49,568 | 37.532% | Compiles to an object; behavioral parity not yet claimed |
| Behavior-tested candidate | 18,604 | 49,568 | 37.532% | Local branch/layout oracle passes; retail parity not yet claimed |
| Candidate retail `.text` match | 8,066 | 49,568 | 16.273% | Generated-candidate track exact matches awaiting promotion |
| Candidate relocation-masked `.text` match | 10,495 | 49,568 | 21.173% | Exact instruction bytes/layout after masking expected COFF linker fields |
| Verified functional or matching C++ | 18,579 | 49,568 | 37.482% | Compiled under VC7.1 and checked against retail |
| Byte-identical C++ | 8,082 | 49,568 | 16.305% | Exact `.text` match (includes asm bakes below) |
| Byte-identical **genuine** C++ | 7,790 | 49,568 | 15.716% | Exact match from real compiler input; no `__asm`, `naked`, `_emit` |
| Hand-written asm bakes (grade `asm_bake`) | 292 | 600 | — | Byte-exact oracles, **not** reconstruction; de-bake worklist |
| Landed sources typed onto shared engine headers | 651 | 14,431 | 4.511% | `#include "engine/<Class>.h"` with PDB member names (957 headers) |
| Generic local struct declarations remaining | 4,417 | — | — | `struct T/Sub/Owner...` throwaways in 3,278 files; retype worklist |
| Matched retail bytes (genuine C++) | 385,690 | — | — | Bytes of retail `.text` reproduced by genuine landings |
| Lifted modules | 3 | 3,433 | 0.087% | Module-level reconstruction proof |

## Interpretation

The reverse-engineering database is near complete. Landed byte-matching C++ covers 100.000% of all known functions by count (0 left) but 100.000% by function bytes: the functions left are the large ones. Auto-RE output is deliberately not counted as reconstructed source until it compiles.

The clean-decompile sweep predates later function discovery, so its denominator is 49,082 while the current catalog contains 49,568 functions. The dashboard does not silently extrapolate the missing 486 measurements.

## Current gates

- 15,280 functions still lack a complete non-undefined prototype.
- 11,031 functions still have an unknown calling convention.
- 40 names remain in the semantic/accessor review tail; donor proposals and the invalid boundary are tracked separately.
- 71 of 1,066 generated auto-RE intake rows currently pass the standalone VC7.1 compatibility gate; the independently authored compiled catalog is not subtracted from this intake ledger.
- 524 original generated candidate definitions still disagree with corrected manifest identities or parameter shapes; curated replacements are tracked separately.
- 43 behavior-tested candidates still differ structurally from the retail parity oracle.
- VC7.1 + Win32 + Direct3D 9 compile/link/runtime SDK probe: **resolved and passing**.
