# C32X run g1: in-place re-author of landed row 0x0062E840 CThingSearchTools::GetAllThings<CThingMarker, vector, CThingFilter_HasScriptName>

Row: 0x0062E840, repo file `rebuild/src/00/62/CThingSearchTools_GetAllThings_0062e840.cpp` (run form: in-place, `rows/0062e840.cpp` replaces it).
Identity: FableWin donor 0x023E0FD0, so the name comes from one PDB set (FableWin). The new leaf is
`??$GetAllThings@VCThingMarker@@V?$vector@PAVCThingMarker@@V?$allocator@PAVCThingMarker@@@std@@@std@@VCThingFilter_HasScriptName@@@CThingSearchTools@@QBEXABVCThingFilter_HasScriptName@@AAV?$vector@PAVCThingMarker@@V?$allocator@PAVCThingMarker@@@std@@@std@@@Z`.

## Why
HEAD's row defined the body over local stand-in classes (CThingSearchToolsMethods / CResultVector). That gave a non-PDB self symbol (tracker:
standin) and bound the callee 0x0062E190 by the stand-in spelling `?_M_insert_overflow@?$CResultVector@PAVCThingMarker@@@@...`. The re-author
explicitly instantiates the member template from the shared header `engine/CThingSearchTools.h`
(FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY + _EGOD), with the STLport vector and `engine/CThingMarker.h` / `engine/CThingFilter_HasScriptName.h`.
There is no local class. The header body matched on the first compile.

## Gates
| grade | head | new |
|---|---|---|
| plain | RELOCATION_MATCH | RELOCATION_MATCH |
| strict | HEADER_POLICY | RELOCATION_MATCH |

- The landed test is unchanged (a standalone model; it neither includes nor links the row). It passes against the new object.
- pk: 6 EQ, 22 NOADDR, no NEQ (evidence/PKLAND_new_0062e840.tsv).
- Purity is genuine. PDB set: fablewin. No banned text. own_split: none (evidence/GATES.tsv).
- The row diff is in evidence/RESPELL_0062e840.diff.

## Landing files
- TABLE_CHANGES.tsv: one `delete` of the CResultVector stand-in spelling of 0x0062E190 (witness 0x0062E840). The STLport spelling
  `?_M_insert_overflow@?$vector@PAVCThingMarker@@...` is already bound at HEAD (witness 0x0074D940), so no add is needed.
- SELF_SYMBOLS.tsv: 0x0062E840 -> the leaf above. relabel.tsv: the manifest name becomes the full template name.
- CATALOG: no change (auto-re-candidates already names it CThingSearchTools::GetAllThings, not a stand-in).
- DESCRIPTIVE_CHANGES: none (the name is a PDB name).

## Delete check
- No other row needs the deleted line. Only one other landed source names CResultVector with CThingMarker: 0x00799FB0. That TU
  defines its own CResultVector<T>::_M_insert_overflow (callee 0x00436AC0) and so never used the 0x0062E190 binding.
- I regraded 0x00799FB0 unchanged, once at HEAD and once with the line removed from the table. Both give plain RELOCATION_MATCH and strict
  HEADER_POLICY (the strict result is pre-existing). See evidence/DELETE_PROBE_00799fb0.txt.
- At HEAD, the deleted line is the only table line witnessed by 0x0062E840.

## Base
- orig/ matches the worktree (3c1bb11b98), and the sims were measured from there.
- No landed run of mine (r1, a868, a868c0, h12r, vtsf, d67890, b1, b1n, c1) touches 0x0062E840, 0x0062E190 or 0x013B83C4.

## Tracker
evidence/TRACKER_SIM.tsv (with this run's respell, self symbol and table delete applied): 0x0062E840 standin -> agree_pdb.
0x0062E190 stays split_unknown, with one spelling fewer. EXPECTED_MOVES.tsv holds the single move.

## Sibling 0x0052B270 (not in this run)
The same port does not clear it. Its split also comes from the landed caller 0x0051F980, a full local-model TU that defines its own
`namespace std` vector (QAE, no allocator) and binds that non-PDB spelling. To clear 0x0052B270, re-author 0x0051F980 onto the shared
headers first. That is the T3 line nf312, which this run does not settle.

## T3_PORT_QUEUE lines settled
None (the queue has no line for 0x0062E840).

## Landing order
Land g1 first, then g1n (0x0062CBB0), in one commit if convenient. g1n binds the new GetAllThings spelling to 0x0062E840.
