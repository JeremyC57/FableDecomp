# run src3 (agent NFB31, 2026-12-09): three source-property / source-delete members onto ?...@CSalOpenAL (3 rows, self-only)

**Needs at landing:** HEADERS/engine/CSalOpenAL.h (B's header; +20 v run ool3's header, +30 v main af5aa756af; 0 lines removed or changed; one new default-off macro
`FABLE_RETAIL_CSALOPENAL_SOURCE_PARAMS`), relabel 3, DESCRIPTIVE_NAMES 3 (each replaces the row's `style` line), self_symbols by the lander. TABLE_CHANGES,
HAND_TABLE_CHANGES, CATALOG_CHANGES, T3_PULL and EXPECTED_MOVES are empty.
**Base:** wt_BEH69 = main af5aa756af, stacked on run ool3 (header only: this run's header is ool3's + 20 lines; the rows do not depend on ool3's rows). Land after them, or rebuild HEADERS from the new base (the add is the
block of evidence/HEADER_DIFF_v_base.txt).

| row | self (old -> new) | change |
|---|---|---|
| 0x00C57500 | `?DeleteSources@CAudioContext@@QAEXJPBK@Z` -> `?DeleteSources@CSalOpenAL@@QAEXIPAI@Z` | self onto engine/CSalOpenAL.h (m_pDeleteSources +0x48, "alDeleteSources" 0x012B8E48) |
| 0x00C72510 | `?Sourcef@CAudioContext@@QAEXKJM@Z` -> `?SourceF@CSalOpenAL@@QAEXIHM@Z` | self onto engine/CSalOpenAL.h (m_pSourceF +0x50, "alSourcef" 0x012BEE14) |
| 0x00C88050 | `?Sourcefv@CAudioContext@@QAEXKJPBM@Z` -> `?SourceFv@CSalOpenAL@@QAEXIHPAM@Z` | self onto engine/CSalOpenAL.h (m_pSourceFv +0x54, "alSourcefv" 0x012BF1B8) |

## Why the run is closed with three self rows
None of the three has a retail call site or an absolute reference (evidence/CALLERS.txt): the callers expand the SDK header inline and
these are the out-of-line copies. No reloc_bindings / alias / datum line targets them or names the old spellings, and none of the rows
is a witness of any table line (evidence/CENSUS.txt): no table delete, no witness move. Each row relocates only to its string,
?ALGetProcAddress@CSalOpenAL 0x00C4D740 (B's spelling, already bound) and the GetProcAddress import.

## Names (one source: inferred, not proven)
Basis `one-source:gamecoda-sdk` for all three (evidence/SDKCMP.txt, bounded to the row length):
- 0x00C57500 `?DeleteSources@CSalOpenAL@@QAEXIPAI@Z`: SDK 2.10 SalOpenALVoice.obj, 65 / 65 bytes, 23 / 23 instructions, 0 structural, 1 layout-only (m_bRouter +0x100 v +0x104). Same-shape SDK siblings: GenBuffers / DeleteBuffers / GenSources; discriminator: m_pDeleteSources +0x48, "alDeleteSources" 0x012B8E48.
- 0x00C72510 `?SourceF@CSalOpenAL@@QAEXIHM@Z`: SDK 2.10 SalOpenAL2DVoice.obj, 70 / 70, 25 / 25 instructions, 0 structural, 1 layout-only (m_bRouter +0x100 v +0x104). Same-shape SDK siblings: SourceI / GetSourceI / SourceFv; discriminator: m_pSourceF +0x50, "alSourcef" 0x012BEE14.
- 0x00C88050 `?SourceFv@CSalOpenAL@@QAEXIHPAM@Z`: SDK 2.10 SalOpenAL3DVoice.obj, 70 / 70, 25 / 25 instructions, 0 structural, 1 layout-only (m_bRouter +0x100 v +0x104). Same-shape SDK siblings: SourceI / GetSourceI / SourceF; discriminator: m_pSourceFv +0x54, "alSourcefv" 0x012BF1B8.
No PDB set names them. B's header already has SourceF / SourceFv as inlines under its own opt-ins (used by B's rows, which expand them); this run gives retail's out-of-line copies the same names on the macro path where those opt-ins are off. After the run the inline and the address carry one name each.

## Header (B's engine/CSalOpenAL.h; add-only, default off; tell account B)
`FABLE_RETAIL_CSALOPENAL_SOURCE_PARAMS` (needs CODA_OPENAL_BUFFER_PASS26 + CSALOPENALVOICE_CALCPARAMS_PASS31; laid out only where B's
`FABLE_RETAIL_CSALOPENALVOICE_PLAYQUEUE_PASS31` is off): declares DeleteSources / SourceF / SourceFv and names the slots
`m_pDeleteSources` +0x48, `m_pSourceF` +0x50, `m_pSourceFv` +0x54 (B's own slot names for the last two) in place of the opaque bytes
`Opaque03c[0x20]`, whose line is wrapped in `#ifdef ... #else ... #endif`, not changed. **Do not define it together with
PLAYQUEUE_PASS31 or DIMENSION_PARAMS_PASS31**: B's header defines SourceF / SourceFv inline there (a redefinition). Say so to B.
No macro is retired. Proof: logs/ppid.txt (24 includers `same`, 0 landed files define the macro, control: the run rows DIFF),
evidence/B_ROWS_REGRADE.txt (21 of 21 landed row includers PASS ns and strict in a sandbox root, no overlay).

## Landing caution
The rows reach engine/CSalOpenAL.h through engine/CSalOpenALVoice.h (RN-NFB30-1).

## Not clean / inferred
- One-source names (the SDK); the SDK parameter types (unsigned int / int) replace the old unsigned long / long: the bytes do not tell.
- Tests are the HEAD standalone tests, unchanged, PASS; they still spell their local model `CAudioContext`.

## Gates
evidence/GATES.txt.
