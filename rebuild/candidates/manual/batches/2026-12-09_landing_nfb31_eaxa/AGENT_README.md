# run eaxa (agent NFB31, 2026-12-09): EAXSet / EAXGet / EAX3SetSource onto ?...@CSalOpenAL (3 rows, self-only)

**Needs at landing:** HEADERS/engine/CSalOpenAL.h (B's header; +23 v run lst3's header, +71 v main af5aa756af; 0 lines removed or changed; three new default-off macros `FABLE_RETAIL_CSALOPENAL_EAXSET_OUTOFLINE`, `FABLE_RETAIL_CSALOPENAL_EAXGET_OUTOFLINE`, `FABLE_RETAIL_CSALOPENAL_EAX3SETSOURCE_OUTOFLINE`),
relabel 3, DESCRIPTIVE_NAMES 3 (each replaces the row's `style` line), self_symbols by the lander, HAND_TABLE_CHANGES 2 rewitness lines (below). TABLE_CHANGES,
CATALOG_CHANGES, T3_PULL and EXPECTED_MOVES are empty.
**Base:** wt_BEH69 = main af5aa756af, stacked on runs ool3, src3, lst3 (header only: this run's header is lst3's + 23 lines). Land after them, or rebuild HEADERS from the new base (the add is
evidence/HEADER_DIFF_v_base.txt).

| row | self (old -> new) | body |
|---|---|---|
| 0x00C558A0 | `?EAXSet@CAudioContext@@QAEJPBXKKPAXK@Z` -> `?EAXSet@CSalOpenAL@@QAEHPBU_GUID@@IIPAXI@Z` | m_pEAXSet +0xF0, "EAXSet" 0x012B8B80 |
| 0x00C558F0 | `?EAXGet@CAudioContext@@QAEJPBXKKPAXK@Z` -> `?EAXGet@CSalOpenAL@@QAEHPBU_GUID@@IIPAXI@Z` | m_pEAXGet +0xF4, "EAXGet" 0x012B8B88 |
| 0x00C73380 | `?EAXSetSource@CAudioContext@@QAEJKKPAXK@Z` -> `?EAX3SetSource@CSalOpenAL@@QAEHIIPAXI@Z` | header inline EAXSet expanded; property set ?SAL_EAX30_BufferProperties@@3U_GUID@@B 0x012BEEA0 |

## Why the run is closed with three self rows
None of the three has a retail call site or an absolute reference (evidence/CALLERS.txt): the callers expand the SDK header inlines
(B's rows already do, under these names) and these are retail's out-of-line copies. After the run each address and its header inline
carry one name.

## Names (one source: inferred, not proven)
Basis `one-source:gamecoda-sdk` for all three (evidence/SDKCMP.txt, bounded to the row length):
- 0x00C558A0 `?EAXSet@CSalOpenAL@@QAEHPBU_GUID@@IIPAXI@Z`: SDK 2.10 SalOpenAL.obj, 67 / 67 bytes, 22 / 22 instructions, 0 structural, 3 layout-only (slot offsets +4 in retail). Same-shape SDK sibling: EAXGet; discriminator: m_pEAXSet +0xF0, "EAXSet" 0x012B8B80.
- 0x00C558F0 `?EAXGet@CSalOpenAL@@QAEHPBU_GUID@@IIPAXI@Z`: SDK 2.10 SalOpenAL.obj, 67 / 67, 22 / 22 instructions, 0 structural, 3 layout-only (slot offsets +4 in retail). Same-shape SDK sibling: EAXSet; discriminator: m_pEAXGet +0xF4, "EAXGet" 0x012B8B88.
- 0x00C73380 `?EAX3SetSource@CSalOpenAL@@QAEHIIPAXI@Z`: SDK 2.10 SalOpenAL2DVoice.obj, 67 / 67, 21 / 21 instructions, 0 structural, 3 layout-only (slot offsets +4 in retail). Same-shape SDK sibling: none (single candidate); discriminator: header inline EAXSet expanded; property set ?SAL_EAX30_BufferProperties@@3U_GUID@@B 0x012BEEA0.
No PDB set names them.

## Header (B's engine/CSalOpenAL.h; add-only, default off; tell account B: this run wraps lines B wrote)
- `FABLE_RETAIL_CSALOPENAL_EAXSET_OUTOFLINE`: **wraps B's own unconditional inline EAXSet** (4 lines) in `#ifdef ... #else ... #endif`; with
  the macro the member is a declaration and row 0x00C558A0 defines it. B's lines are byte-unchanged inside the `#else`.
- `FABLE_RETAIL_CSALOPENAL_EAXGET_OUTOFLINE` (needs B's `FABLE_RETAIL_CSALOPENAL_EAXGET` for the slot): the same wrap of B's inline EAXGet.
- `FABLE_RETAIL_CSALOPENAL_EAX3SETSOURCE_OUTOFLINE`: declares `int EAX3SetSource(unsigned int source, unsigned int property, void*, unsigned int)`
  and, after the class, `extern const GUID SAL_EAX30_BufferProperties;` when B's DIMENSION_PARAMS_PASS31 is off. **Do not define it with
  DIMENSION_PARAMS_PASS31** (B defines the member inline there: a redefinition).
No macro is retired. Proof: logs/ppid.txt (24 includers `same`, control: the run rows DIFF), evidence/B_ROWS_REGRADE.txt (21 of 21 landed
row includers PASS ns and strict in a sandbox root, no overlay; B's 0x00C4DE00 / 0x00C71870 / 0x00C71E10 / 0x00C71E90 / 0x00C724F0 read-only).
Six per-member switches for six rows is a lot of macros: see RULINGS_NEEDED RN-NFB31-1 for the alternative.

## Tables
- `rewitness ?GetProcAddress@CAudioContext@@QAEPAXPBD@Z -> 00c4d740`, witness 00c558a0 -> 00c4d960: the ported EAXSet calls 0x00C4D740 as
  ?ALGetProcAddress@CSalOpenAL (already tabled); the stand-in line stays for the unported CAudioContext rows. New witness checked by
  compiling the landed 0x00C4D960 source: it relocates to the stand-in spelling (evidence/REWITNESS_CHECK.txt). 0x00C4D960 is A's, unported.
- `rewitness ?g_eaxSourcePropertySetGuid_012beea0@@3QBEB -> 012beea0`, witness 00c73380 -> 00c56d70: the ported row names the datum
  ?SAL_EAX30_BufferProperties@@3U_GUID@@B (already tabled, witness 0x00C880A0); census (evidence/CENSUS.txt): 0x00C56D70 is the only other
  landed source with the stand-in, and its object relocates to it (REWITNESS_CHECK.txt). **0x012BEEA0 keeps two spellings until
  0x00C56D70 is ported** (debt D-NFB31-1; that row belongs to the 0x012B8D98 class, scope item 3). rebuild/oracles/data_vas.tsv names
  witness 00c73380 for that datum: regenerate it at landing.

## Landing caution
The rows reach engine/CSalOpenAL.h through engine/CSalOpenALVoice.h (RN-NFB30-1).

## Not clean / inferred
- One-source names (the SDK); SDK parameter types (unsigned int, const GUID*) replace the old unsigned long / const void*: the bytes do not tell.
- Tests are the HEAD standalone tests, unchanged, PASS; they still spell their local model `CAudioContext`.
- B's header inline (under DIMENSION_PARAMS_PASS31) names EAX3SetSource's parameters `(property, source)`; retail 0x00C73380 and the SDK
  body pass the FIRST argument to EAXSet's source position and the SECOND to its property position, so the declaration here reads
  `(source, property)`. Same mangled name, so nothing breaks; B's parameter names look swapped (flag F-NFB31-1, B's to fix).
- HEAD's strict grade shows LEAF_MISMATCH on all three (bare payload leaves); the new rows give full symbols.

## Gates
evidence/GATES.txt.
