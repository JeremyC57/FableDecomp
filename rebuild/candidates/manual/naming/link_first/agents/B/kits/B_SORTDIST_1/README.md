# B_SORTDIST_1: CEngineSubPrimitiveRenderer::SetMaxSortDistance (0x00B84290) takes its PDB spelling as the home of the header inline, so the renderer constructor's caller binds it

Account B link-first kit (B2, group 2: wrong binding, split_fixable). Built with `respell_batch.py prep / build --headers` (hand row
edits; `logs/B_SORTDIST_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at e78f21ef10. Gated at c272fe5245: `KIT_B_SORTDIST_1_GATES_PASS` (`logs/land_check.log`).

**Problem.** Row 0x00B84290 defined a stand-in self,
`?CEngineSubPrimitiveRenderer_SetMaxSortDistance@@YIXPAVCEngineSubPrimitiveRenderer@@M@Z`: a __fastcall free function that took the
renderer as its first argument. Its caller CEnginePrimitiveRenderer::CEnginePrimitiveRenderer 0x00B33B50 spells the PDB member
`?SetMaxSortDistance@CEngineSubPrimitiveRenderer@@QAEXM@Z` (Ego_r.pdb + FableWin.pdb). The constructor row 0x00B84470 emits that
member as a pick-any copy of the header inline, so the caller resolved there.

**Row (1, on B_LIST).**
- 0x00B84290 (self respell): `?SetMaxSortDistance@CEngineSubPrimitiveRenderer@@QAEXM@Z` on engine/CEngineSubPrimitiveRenderer.h.
- The body is the header's inline (FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_CTOR): `MaxSortDistance = distance;
  SortDistanceMultiplier = 2^30 / distance`.
- Home form (b): an address-of scaffolding helper emits the inline as this row's pick-any COMDAT.
- comdat_cmp is IDENTICAL to 0x00B84470's copy. The row grades RELOCATION_MATCH at the default flags, with pk_all NEQ 0.
- Catalog: the landed stand-in row carried CompilerFlags `/O2 /Oy /W3 /Oa`. The home matches without /Oa, as does the constructor TU
  0x00B84470, which compiles without it. CATALOG_EDITS.tsv resets the row to `/O2 /Oy /W3`, and the source has no Flags line, as at HEAD.
- The 2^30 numerator was the invented extern `?g_sortDistanceNumerator@@3MA` (bound to 0x012A3A20). It is now the compiler's float
  constant `__real@4e800000`, the same value retail keeps in its float pool at 0x012A3A20. That is the leaf's only relocation spelling
  change (HAND.tsv map line).
- The behaviour test now calls the header member and checks 2^30 / 4. It previously called its own copy of the stand-in with a
  stand-in numerator.

**Headers.** None changed (the _CTOR branch already has the inline body).

**Table.** No change. The stand-in self has no table line. The `?g_sortDistanceNumerator@@3MA` line (0x012A3A20) loses its only binder;
respell_batch leaves data lines alone, so it stays for the table owner to retire.

**Link items cleared (1, group 2 wrong binding).** 0x00B84290.

**Moves (1).** 00b84290 split_fixable -> agree_pdb.

**Home changes.** 0x00B84290 becomes the pick-any home of the header inline (form (b)). REVIEW: address-of helper.

**Ownership.** Account B link-first (B_LIST group 2), producer B2 (successor B2b).

## Landing
- Queue subject: `land: CEngineSubPrimitiveRenderer::SetMaxSortDistance takes its PDB spelling as the home of the header inline, 1 row, 1 tracker move (B2 kit B_SORTDIST_1)`
- Body: `Link-first group 2 (account B, B2): the row was a __fastcall stand-in while its caller spelt the PDB member and resolved to the constructor row's pick-any copy. The row now emits the header inline through an address-of helper, a pick-any COMDAT identical to that copy. Built at e78f21ef10.`
