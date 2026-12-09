# run eaxb (agent NFB31, 2026-12-09): EAXGetGlobal / EAXSetGlobal / EAX3SetGlobal onto ?...@CSalOpenAL (3 rows, self-only)

**Needs at landing:** HEADERS/engine/CSalOpenAL.h (B's header; +17 v run eaxa's header, +88 v main af5aa756af; 0 lines removed or changed; three new default-off macros `FABLE_RETAIL_CSALOPENAL_EAXGETGLOBAL_OUTOFLINE`, `FABLE_RETAIL_CSALOPENAL_EAXSETGLOBAL_OUTOFLINE`, `FABLE_RETAIL_CSALOPENAL_EAX3SETGLOBAL_OUTOFLINE`),
relabel 3, DESCRIPTIVE_NAMES 3 (each replaces the row's `style` line), self_symbols by the lander, HAND_TABLE_CHANGES empty. TABLE_CHANGES,
CATALOG_CHANGES, T3_PULL and EXPECTED_MOVES are empty.
**Base:** wt_BEH69 = main af5aa756af, stacked on runs ool3, src3, lst3, eaxa (header only: this run's header is eaxa's + 17 lines). Land after them, or rebuild HEADERS from the new base (the add is
evidence/HEADER_DIFF_v_base.txt).

| row | self (old -> new) | body |
|---|---|---|
| 0x00C55940 | `?EAXGetGlobal@CAudioContext@@QAEJPBXKPAXK@Z` -> `?EAXGetGlobal@CSalOpenAL@@QAEHPBU_GUID@@IPAXI@Z` | header inline EAXGet expanded (m_pEAXGet +0xF4, "EAXGet" 0x012B8B88), source 0 |
| 0x00C56250 | `?EAXSetGlobal@CAudioContext@@QAEJPBXKPAXK@Z` -> `?EAXSetGlobal@CSalOpenAL@@QAEHPBU_GUID@@IPAXI@Z` | header inline EAXSet expanded (m_pEAXSet +0xF0, "EAXSet" 0x012B8B80), source 0 |
| 0x00C56590 | `?EAXSetListener@CAudioContext@@QAEJKPAXK@Z` -> `?EAX3SetGlobal@CSalOpenAL@@QAEHIPAXI@Z` | header inlines EAXSetGlobal + EAXSet expanded; property set ?SAL_EAX30_ListenerProperties@@3U_GUID@@B 0x012BEE90 |

## Why the run is closed with three self rows
None of the three has a retail call site or an absolute reference (evidence/CALLERS.txt): the callers expand the SDK header inlines
(B's rows already do, under these names) and these are retail's out-of-line copies. After the run each address and its header inline
carry one name.

## Names (one source: inferred, not proven)
Basis `one-source:gamecoda-sdk` for all three (evidence/SDKCMP.txt, bounded to the row length):
- 0x00C55940 `?EAXGetGlobal@CSalOpenAL@@QAEHPBU_GUID@@IPAXI@Z`: SDK 2.10 SalOpenAL.obj, 64 / 64 bytes, 21 / 21 instructions, 0 structural, 3 layout-only (slot offsets +4 in retail). Same-shape SDK sibling: EAXSetGlobal; discriminator: header inline EAXGet expanded (m_pEAXGet +0xF4, "EAXGet" 0x012B8B88), source 0.
- 0x00C56250 `?EAXSetGlobal@CSalOpenAL@@QAEHPBU_GUID@@IPAXI@Z`: SDK 2.10 SalOpenAL.obj, 64 / 64, 21 / 21 instructions, 0 structural, 3 layout-only (slot offsets +4 in retail). Same-shape SDK sibling: EAXGetGlobal; discriminator: header inline EAXSet expanded (m_pEAXSet +0xF0, "EAXSet" 0x012B8B80), source 0.
- 0x00C56590 `?EAX3SetGlobal@CSalOpenAL@@QAEHIPAXI@Z`: SDK 2.10 SalOpenAL.obj, 64 / 64, 20 / 20 instructions, 0 structural, 3 layout-only (slot offsets +4 in retail). Same-shape SDK sibling: none; discriminator: header inlines EAXSetGlobal + EAXSet expanded; property set ?SAL_EAX30_ListenerProperties@@3U_GUID@@B 0x012BEE90.
No PDB set names them.

## Header (B's engine/CSalOpenAL.h; add-only, default off; tell account B: this run wraps lines B wrote)
- `FABLE_RETAIL_CSALOPENAL_EAXGETGLOBAL_OUTOFLINE` (needs B's `FABLE_RETAIL_CSALOPENAL_EAXGET`): declares EAXGetGlobal (new member, not on
  the header before).
- `FABLE_RETAIL_CSALOPENAL_EAXSETGLOBAL_OUTOFLINE`: **wraps B's own unconditional inline EAXSetGlobal** (1 line) in `#ifdef ... #else ... #endif`;
  with the macro the member is a declaration and row 0x00C56250 defines it.
- `FABLE_RETAIL_CSALOPENAL_EAX3SETGLOBAL_OUTOFLINE`: the same wrap of B's unconditional inline EAX3SetGlobal (1 line).
B's lines are byte-unchanged inside the `#else` branches.
No macro is retired. Proof: logs/ppid.txt (24 includers `same`, control: the run rows DIFF), evidence/B_ROWS_REGRADE.txt (21 of 21 landed
row includers PASS ns and strict in a sandbox root, no overlay; B's 0x00C4DE00 / 0x00C71870 / 0x00C71E10 / 0x00C71E90 / 0x00C724F0 read-only).
Six per-member switches for six rows is a lot of macros: see RULINGS_NEEDED RN-NFB31-1 for the alternative.

## Tables
No table change: 0x00C56590 is and stays the witness of `?SAL_EAX30_ListenerProperties@@3U_GUID@@B -> 012bee90` (the new object emits the
same spelling through the header's extern; witness control reproduced the line, leaf included).

## Landing caution
The rows reach engine/CSalOpenAL.h through engine/CSalOpenALVoice.h (RN-NFB30-1).

## Not clean / inferred
- One-source names (the SDK); SDK parameter types (unsigned int, const GUID*) replace the old unsigned long / const void*: the bytes do not tell.
- Tests are the HEAD standalone tests, unchanged, PASS; they still spell their local model `CAudioContext`.
- HEAD's strict grade shows LEAF_MISMATCH on 0x00C55940 / 0x00C56250 (bare payload leaves); the new rows give full symbols.

## Gates
evidence/GATES.txt.
