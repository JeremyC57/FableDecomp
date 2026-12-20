# B_SURFLOCK_1: CSurface::CopyToMemoryAutoUnswizzle (0x009F3520) moves onto engine/CSurface.h, so its Lock call binds CSurface::Lock 0x009F33E0 instead of a same-TU stand-in

Account B link-first kit (B2, group 2: wrong binding, split_fixable). Built with `respell_batch.py prep / build --headers` (hand row
edits; `logs/B_SURFLOCK_1.tsv`, `logs/edits.patch`). Built at 2e20e26804. Gated at 2e20e26804: `KIT_B_SURFLOCK_1_GATES_PASS` (`logs/land_check.log`).

**Problem.** Row 0x009F3520 modelled CSurface through a row-local `CSurface_Methods` carrier and defined a strong same-TU stand-in
`?Lock@CSurface_Methods@@QAE?AVCSurfaceLockedRect@@K@Z`, so its Lock call bound that stand-in instead of the PDB spelling
`?Lock@CSurface@@QAE?AVCSurfaceLockedRect@@K@Z` that row 0x009F33E0 defines (group 2, wrong binding for 0x009F33E0).

**Rows (2).**
- 0x009F3520 (self respell + binder respell): `?CopyToMemoryAutoUnswizzle@CSurface@@QAEXPAXJ@Z` (Ego_r.pdb + FableWin.pdb; was
  `?CopyToMemoryAutoUnswizzle@CSurface_Methods@@QAEXPAXJ@Z`). Rebuilt on the sibling 0x009F3470's (CopyFromMemoryAutoSwizzle, NF549)
  preamble: engine/CSurface.h with the header's Lock body (FABLE_RETAIL_CSURFACE_LOCK_BODY, the owner 0x009F33E0's body as a noinline
  inline, pick-any, comdat_cmp IDENTICAL to 0x009F33E0's), CPixelFormat's inline constructor from the surface description and its out-of-line
  GetByteColourDepth (no GetPixelFormat definition: its pick-any copy would meet the strong home 0x009F2F60). RELOCATION_MATCH. The Lock call now names `?Lock@CSurface@@QAE?AVCSurfaceLockedRect@@K@Z`.
- 0x009F2F90 (CSurface::GetDimensions; home change, in band, not on B_LIST): the header Lock body expands GetDimensions, so every TU
  that carries it (this kit's 0x009F3520, and 0x009F33E0, 0x009F3470) emits a pick-any GetDimensions copy, and the first gate stopped at
  step 6b on the strong home here. The row now emits the header's inline (FABLE_RETAIL_CSURFACE_DIMENSIONS_INLINE, C2DExtentsI Initialise
  spelling) through an address-of helper: rule-3 form (b); MATCH; comdat_cmp IDENTICAL to 0x009F3520's copy.

**Headers.** engine/CSurface.h: one guarded default-off add-only opt-in, `FABLE_RETAIL_CSURFACE_AUTOUNSWIZZLE`, the declaration of
`CSurface::CopyToMemoryAutoUnswizzle` (0x009F3520); no layout change. Only 0x009F3520 turns it on.

**Table.** One delete (the stand-in `?Lock@CSurface_Methods@@QAE?AVCSurfaceLockedRect@@K@Z` at 0x009F33E0, its only binder respelt) and one add (`?CopyToMemoryAutoUnswizzle@CSurface@@QAEXPAXJ@Z` at 0x009F3520, the new self).

**Link items cleared (1 address, group 2 wrong binding).** 0x009F33E0.

**Home changes.** 0x009F2F90 `CSurface::GetDimensions`: strong -> rule-3 form (b) (header inline + address-of helper), no copy retired.
0x009F33E0 is already the pick-any home of Lock; the stand-in strong copy leaves with 0x009F3520's rebuild.

**Rows touched that are in band, not on B_LIST.** 0x009F3520 (the binder of the on-list item) and 0x009F2F90 (the GetDimensions home its copy needs); no pause file lists them.

**Moves.** See EXPECTED_MOVES.tsv.

**Left.** 0 lines.

## Landing
- Queue subject: `land: CSurface::CopyToMemoryAutoUnswizzle 0x009F3520 moves onto the shared CSurface header with its PDB name, so its Lock call binds CSurface::Lock instead of a same-TU stand-in, and GetDimensions becomes a pick-any home, 2 rows (B kit B_SURFLOCK_1)`
- Body: `Link-first group 2 (account B, B2): 0x009F3520 modelled CSurface through a row-local _Methods carrier with a strong stand-in Lock, so its call never reached 0x009F33E0. The row is rebuilt on engine/CSurface.h like its sibling 0x009F3470 (header Lock body as a noinline pick-any inline, opt-in declaration FABLE_RETAIL_CSURFACE_AUTOUNSWIZZLE) under its Ego_r spelling. Built at 2e20e26804.`
