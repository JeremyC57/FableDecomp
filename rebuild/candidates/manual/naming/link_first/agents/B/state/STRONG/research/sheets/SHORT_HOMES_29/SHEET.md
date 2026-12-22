# SHORT_HOMES_29: eight short rows that get their own name (interface components, mini map, two partial_sort front ends, one empty slot)

Settles 0055a330 (6 blocks), 00543ac0, 00543ad0 (2 each), 004378b0, 004e77b6, 00594de2, 00a0b980 (1 each). 0055a360 is optional: a free neighbour of 0055a330 on the same header; it needs a claim.
8 sources, all in src/, NOT compiled; one header patch (one declaration, off by default) for 004378b0 only.

## Names
- 0055a330 CDraggable::IsDragged, 0055a360 CDraggable::SetSnapBackIfDroppedNowhere: slots 150 and 152 of 0124ba94 and 0124b7e4, their only references; Ego_r and FableWin.
- 00543ac0 CIconText::GetValue, 00543ad0 CIconText::GetFont: slots 142 and 146 of 012470cc; both PDBs; the shared header declares them at these slots.
- 004378b0 CPlayerGui::SetMiniMapRegion: both PDBs, both callers bind it; it jumps to the landed CDrawMiniMap::SetRegion.
- 004e77b6 and 00594de2: std::partial_sort of the element and comparator of their landed caller and callee.
- 00a0b980: no source names it (NR3 verdict: generate). Generated link-only name in the landed form.

## Rows to edit, in this order
1. 0055a330 0055a360 00543ac0 00543ad0 00a0b980 00594de2 004e77b6: no header edit.
2. header.patch, then 004378b0. The sheet THINGSEARCH_LISTS names 004378b0 as a callee only: no conflict.
- 00594de2 / 004e77b6: the shared front end is a plain inline template; "// Flags: /Gr" gives it the __fastcall form, as in 004e6e9e. An explicit instantiation makes it a pick-any copy; nobody else defines these names.
- Tests stay as they are (none includes its row).

## Read or inferred
- Read: retail references and bytes, PDB name lists, headers, callers, callees, the object index.
- Inferred: that the opt-in set of 004378b0 is enough (set of the landed 004378c0 plus the declaration of the callers), and that pushing the empty comparator gives `push [esp+8]` as in retail.

STATUS: READY TO TRY (compile 00594de2, 004e77b6 and 004378b0; the rest is one line each). MAPCTOR_3 (9), CODA_DTORS (7) and this sheet (8) share no row or header and can be one kit of 24 rows.
