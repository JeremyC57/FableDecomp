# run ora2 (agent DEF70, 2026-12-09): the PeekWorldMap unit -- 0x008FCFF0 self + its two made-up binders 0x0093D720 / 0x0091D930, and 0x0093D580 (DEF68 debt; T3 nf290 0x008FCFF0, nf308 0x0074A5D0)

HAND_TABLE_CHANGES is empty. No header, relabel, catalog, test or descriptive change. Base wt_T1B2 at 1778ef2e76.
Rows (rowchk 2026-12-09: UNMATCHED 0, B pools 0, acctB rows.txt 0, no open claim; T3 nf290 names 0093d720 / 0091d930 / 008fcff0, nf308 names 0091d930's binder
line: both resolved here, T3_PULL.tsv): 0093d720 0091d930 008fcff0 0093d580.

| row | self old -> new | what |
|---|---|---|
| 0x008FCFF0 | `?CAIStateGroupBase_PeekWorldMap@@YIPAVCWorldMap@@PAVCAIStateGroupBase@@@Z` -> `?PeekWorldMap@CAIStateGroupBase@@IBEABVCWorldMap@@XZ` | free stand-in over row-local CInner / CMid -> the out-of-line member on engine/CAIStateGroupBase.h, CAIBrain.h, CThingManager.h, CWorld.h: `PBrain->ThingManager->PeekWorld().PeekWorldMap()` (the form of the landed neighbour 0x008FD000) |
| 0x0093D720 | `?OnReadyToAttack@CAIStateGroup_MeleeCombatNearbyBase@@MAEXXZ` (unchanged) | full header port: every row-local model gone (engine/CAIStateGroup_MeleeCombatNearbyBase.h `_MOVE` branch, CAIStateGroupBase.h, CWorldMap.h, CRegion.h GetPRegionDef, CRegionDef.h UseCrimes, CDefPointer.h, CThing original vtable) |
| 0x0091D930 | `?IsInRangeOfHiddenPosition@CAIStateGroup_EnemyCreatureBase@@QAE_NPAVC3DVector@@_N@Z` -> `...@@IBE_NAAVC3DVector@@_N@Z` | self respell (protected const, C3DVector&) + parameter port: PeekWorldMap in the PDB form, `NCreatureHiding::GetValidPositions(std::vector<C3DVector>&, ...)` (stlport/fable_containers.h) for the CPositionVector stand-in, slot 18 named GetCombatProximity() const. The class models stay row-local (debt) |
| 0x0093D580 | `?RequestMoney@CAIStateGroup_MeleeCombatNearbyBase@@QAEXXZ` -> `...@@IAEXXZ` | access respell in the row-local model, following its only binder 0x0093D720 (which now binds the header's protected spelling) |

Table (TABLE_CHANGES.tsv): 3 deletes of made-up binder lines (`?PeekWorldMap@CAIStateGroupBase@@QAEPAVCWorldMap@@XZ`, the free `?GetValidPositions@@YIXAAUCPositionVector@@...`,
`?RequestMoney@...@@QAEXXZ`) and 1 add (`?RequestMoney@CAIStateGroup_MeleeCombatNearbyBase@@IAEXXZ` 0093d580, witness 0093d720). The PDB PeekWorldMap and
NCreatureHiding::GetValidPositions lines already exist (witnesses 00929650, 008bc1a0). SELF_SYMBOLS.tsv: 3 lines (0091d930 and 0093d580 had no self_symbols line at HEAD:
their old spelling is the source Leaf line).

## Evidence / inference
- Names, two sources each: PeekWorldMap Ego_r.pdb 0x00847E40 + FableWin.pdb 0x0288D910; IsInRangeOfHiddenPosition Ego_r 0x00940DE0 + FableWin 0x02B87940; RequestMoney
  Ego_r 0x009616D0 + FableWin 0x02B8F360; OnReadyToAttack as DEF68 (Ego_r 0x009618B0 + FableWin 0x02B8F700).
- nf290's doubt ("the const PeekWorldMap would select GetRegion's const overload: possibly another retail address") is settled by the tables: both PDBs carry both
  overloads; the non-const `?GetRegion@CWorldMap@@QAEAAVCRegion@@J@Z` is bound at 0x004FB490 (witness 00747110), the const `QBEABVCRegion@@J@Z` at 0x004FC180 (witness
  00729c50), and 0x0093D720's call targets 0x004FC180. The old row already bound the const spelling.
- 0x0093D720's creature slot 48 (+0xC0) is `GetProperties() const` (engine/CThing original vtable; CThingAICreature 0x00830140) compared with 3; the old comment called it
  a "combat mode" query. The group's slot 5 is `IsStillValid() const`; the def byte +0x9D is `CRegionDef::UseCrimes` (Ego_r layout). Header names, byte-equal.
- Inferred, not proven: 0x008FCFF0's source expression. `PBrain->ThingManager->PeekWorld().PeekWorldMap()` gives the retail bytes (load +4, +0x1C, +0x24, tail-jump
  slot 13 = CWorld::PeekWorldMap() const 0x004AE8C0); CThingManager::PeekWorld() is an inline header body.
- 0x0091D930: `const` on the member changes no byte. The vector's inline destructor still frees through `free` 0x00BFEA14 as before.

## Gates (evidence/)
- Non-strict: 0093d720 / 0091d930 / 0093d580 RELOCATION_MATCH PASS, 008fcff0 MATCH PASS, at head, new and after. Strict: 0093d720 and 008fcff0 HEADER_POLICY -> PASS;
  0091d930 and 0093d580 stay HEADER_POLICY (row-local class models, as at head).
- relsym 0 problems; pk (main tables + run) 0 NEQ; postsim 0 holds (gained copies are NOADDR header / STLport inlines); purity genuine x4; passchk 0 bad; ppcheck 4 same;
  vtgate2 / vtmi OK; witness 4 table lines reproduced, 4 leaves reproduced.
- land_check: pre stops on the T3 holds nf290 (the three rows this run resolves), as expected: evidence/land_check_pre.txt is that log; rest (REL=nf290,nf308) PASS.
- Tracker (main, fresh before): 4 moves, all to agree_pdb (EXPECTED_MOVES.tsv): 0074a5d0, 008fcff0 split_fixable -> agree_pdb; 0091d930, 0093d580 agree_unverified -> agree_pdb.
- Tests unchanged (self-contained models of the old bodies).

## Not clean / flags
- Witness lists two other-spelling pairs that are other rows' stand-in selves: 0x004FB150 (`?DrawGetEnvironment@@YIHPBE@Z`, bound everywhere as
  `?GetLoadedRegion@CWorldMap@@QBEJXZ`, both PDBs: a cheap self respell, not in this run) and 0x008FCF90 (`?M@C008fcf90@@QAEKXZ`, T3 nf315).
- 0091d930 / 0093d580 are not on the shared class headers (engine/CAIStateGroup_EnemyCreatureBase.h has no IsInRangeOfHiddenPosition declaration: an add-only opt-in is needed).
