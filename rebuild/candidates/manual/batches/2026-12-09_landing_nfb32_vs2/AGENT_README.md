# run vs2 (agent NFB32, 2026-12-09): the virtual EAXSet / EAXGet of the OpenAL platform (slots 8 / 9) onto ?...@CSalOpenAL (2 rows, self-only)

**Needs at landing:** HEADERS/engine/CSalOpenAL.h (B's header; +20 lines v run vs1's header, +62 v main 314484b834; 0 removed or
changed; one new default-off macro `FABLE_RETAIL_CSALOPENAL_EAX_VIRTUALS`), relabel 2, DESCRIPTIVE_NAMES 2 (each replaces the row's
`style` line), self_symbols by the lander. TABLE_CHANGES, HAND_TABLE_CHANGES, CATALOG_CHANGES, T3_PULL, EXPECTED_MOVES are empty.
**Base:** wt_BEH69 = main 314484b834, stacked on runs stop and vs1 (header only; vs1's macro declares the two virtuals). Land after
them, or rebuild HEADERS from the new base (the add is evidence/HEADER_DIFF_v_vs1.txt).

| row | slot | self (old -> new) | body |
|---|---|---|---|
| 0x00C564F0 | 8 | `?SetEAXGlobalProperty@CAudioContext@@UAEJPBXKPAXK@Z` -> `?EAXSet@CSalOpenAL@@UAEHPBU_GUID@@HPAXH@Z` | `return EAXErrorToCRESULT(EAXSetGlobal(guid, property, value, size));` |
| 0x00C55F60 | 9 | `?GetEAXGlobalProperty@CAudioContext@@QAEJPBXKPAXK@Z` -> `?EAXGet@CSalOpenAL@@UAEHPBU_GUID@@HPAXH@Z` | the same with EAXGetGlobal |

These are the virtual four-argument overloads; the five-argument non-virtual EAXSet / EAXGet are 0x00C558A0 / 0x00C558F0 (landed by
NFB31). The old self of 0x00C55F60 was non-virtual (`QAE`); the slot is virtual.

## Names (one source: inferred, not proven)
`one-source:gamecoda-sdk`: SDK COMDATs 127 / 127 bytes, 41 / 41 instructions, 0 structural, 3 layout-only each; slots 8 / 9 of the
SDK `??_7CSalOpenAL@@6B@`. The twins are told apart by the pushed string ("EAXSet" 0x012B8B80 / "EAXGet" 0x012B8B88) and the slot
(+0xF0 / +0xF4).

## Header (B's engine/CSalOpenAL.h; add-only, default off; one macro)
`FABLE_RETAIL_CSALOPENAL_EAX_VIRTUALS` (needs EAX_ERRORS + PASS26): the SDK header inline `EAXErrorToCRESULT(int)` (SDK public
?EAXErrorToCRESULT@CSalOpenAL@@QAEHH@Z; its COMDAT as emitted by these rows is byte-equal to retail's out-of-line copy 0x00C55850)
and, only with FABLE_RETAIL_CSALOPENAL_EAXGET and without EAXGETGLOBAL_OUTOFLINE, the inline body of EAXGetGlobal. No existing line
is wrapped or changed. Proof: logs/ppid.txt (41 includers `same`; control: run rows DIFF), evidence/B_ROWS_REGRADE.txt (38 of 38).
Tell B: rows 0x00C71E10 / 0x00C71E90 write this switch out by hand; they could call EAXErrorToCRESULT (not changed here).

## Finding (F-NFB32-1)
Retail 0x00C55850 is an out-of-line `?EAXErrorToCRESULT@CSalOpenAL@@QAEHH@Z`, byte-identical to the SDK COMDAT (70 bytes), with no
call site, and it is not in rebuild/manifest/functions.tsv (the manifest goes from 0x00C55820 to 0x00C558A0). No row here.

## Ownership note
0x00C564F0 reports ACCTB(b12b18) in ownchk: a mention in B's notes, not a landing (evidence/OWNERSHIP.txt).

## Not clean / inferred
- Tests are the HEAD standalone tests, unchanged, PASS; they still spell their local model `CAudioContext`.

## Gates
evidence/GATES.txt.
