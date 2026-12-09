# run lst3 (agent NFB31, 2026-12-09): Listener3f / DistanceModel / GetString onto ?...@CSalOpenAL (3 rows, self-only)

**Needs at landing:** HEADERS/engine/CSalOpenAL.h (B's header; +18 v run src3's header, +48 v main af5aa756af; 0 lines removed or changed; one new default-off macro
`FABLE_RETAIL_CSALOPENAL_LISTENER_API`), relabel 3, DESCRIPTIVE_NAMES 3 (each replaces the row's `style` line), self_symbols by the lander. TABLE_CHANGES,
HAND_TABLE_CHANGES, CATALOG_CHANGES, T3_PULL and EXPECTED_MOVES are empty.
**Base:** wt_BEH69 = main af5aa756af, stacked on runs ool3 and src3 (header only: this run's header is src3's + 18 lines; the rows do not depend on their rows). Land after them, or rebuild HEADERS from the new base (the add is the
block of evidence/HEADER_DIFF_v_base.txt).

| row | self (old -> new) | change |
|---|---|---|
| 0x00C560F0 | `?Listener3f@CAudioContext@@QAEXJMMM@Z` -> `?Listener3f@CSalOpenAL@@QAEXHMMM@Z` | self onto engine/CSalOpenAL.h (m_pListener3f +0x98, "alListener3f" 0x012B8C5C) |
| 0x00C56150 | `?DistanceModel@CAudioContext@@QAEXJ@Z` -> `?DistanceModel@CSalOpenAL@@QAEXH@Z` | self onto engine/CSalOpenAL.h (m_pDistanceModel +0xD4, "alDistanceModel" 0x012B8C6C) |
| 0x00C561A0 | `?GetString@CAudioContext@@QAEPBDJ@Z` -> `?GetString@CSalOpenAL@@QAEPAEH@Z` | self onto engine/CSalOpenAL.h (m_pGetString +0xD0, "alGetString" 0x012B8C7C) |

## Why the run is closed with three self rows
None of the three has a retail call site or an absolute reference (evidence/CALLERS.txt): the callers expand the SDK header inline and
these are the out-of-line copies. No reloc_bindings / alias / datum line targets them or names the old spellings, and none of the rows
is a witness of any table line (evidence/CENSUS.txt): no table delete, no witness move. Each row relocates only to its string,
?ALGetProcAddress@CSalOpenAL 0x00C4D740 (B's spelling, already bound) and the GetProcAddress import.

## Names (one source: inferred, not proven)
Basis `one-source:gamecoda-sdk` for all three (evidence/SDKCMP.txt, bounded to the row length):
- 0x00C560F0 `?Listener3f@CSalOpenAL@@QAEXHMMM@Z`: SDK 2.10 SalOpenAL.obj, 84 / 84 bytes, 27 / 27 instructions, 0 structural, 1 layout-only (m_bRouter +0x100 v +0x104). Same-shape SDK siblings: none (the only SDK member of its shape); discriminator: m_pListener3f +0x98, "alListener3f" 0x012B8C5C.
- 0x00C56150 `?DistanceModel@CSalOpenAL@@QAEXH@Z`: SDK 2.10 SalOpenAL.obj, 69 / 69, 21 / 21 instructions, 0 structural, 1 layout-only (m_bRouter +0x100 v +0x104). Same-shape SDK siblings: GetString / SourceRewind; discriminator: m_pDistanceModel +0xD4, "alDistanceModel" 0x012B8C6C.
- 0x00C561A0 `?GetString@CSalOpenAL@@QAEPAEH@Z`: SDK 2.10 SalOpenAL.obj, 69 / 69, 21 / 21 instructions, 0 structural, 1 layout-only (m_bRouter +0x100 v +0x104). Same-shape SDK siblings: DistanceModel / SourceRewind; discriminator: m_pGetString +0xD0, "alGetString" 0x012B8C7C.
No PDB set names them. HEAD's strict grade shows LEAF_MISMATCH on 0x00C560F0 (its payload leaf was the bare name `Listener3f`); the new row gives the full symbol.

## Header (B's engine/CSalOpenAL.h; add-only, default off; tell account B)
`FABLE_RETAIL_CSALOPENAL_LISTENER_API` (needs FABLE_RETAIL_CSALOPENAL_SOURCE_INLINES, in whose layout branch the slots are named;
so, like that macro, it is laid out only where B's QUEUE_API_PASS31 is off): declares Listener3f / DistanceModel / GetString and names
`m_pListener3f` +0x98, `m_pGetString` +0xD0, `m_pDistanceModel` +0xD4 in place of part of `Opaque094[0x4c]` (NFB30's own line, wrapped in
`#ifdef ... #else ... #endif`, not changed).
No macro is retired. Proof: logs/ppid.txt (24 includers `same`, 0 landed files define the macro, control: the run rows DIFF),
evidence/B_ROWS_REGRADE.txt (21 of 21 landed row includers PASS ns and strict in a sandbox root, no overlay).

## Landing caution
The rows reach engine/CSalOpenAL.h through engine/CSalOpenALVoice.h (RN-NFB30-1).

## Not clean / inferred
- One-source names (the SDK); the SDK parameter types (unsigned int / int) replace the old unsigned long / long: the bytes do not tell.
- Tests are the HEAD standalone tests, unchanged, PASS; they still spell their local model `CAudioContext`.

## Gates
evidence/GATES.txt.
