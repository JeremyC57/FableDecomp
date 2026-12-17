# PLAN5 kit P4A_CST1: ten CThingSearchTools template instantiations move off the row-local stand-in onto the class's own const member templates (10 tracker moves)

PLAN5 agent A, round 23, work order item 1 (CThingSearchTools member templates). Each row defined its template instantiation on a row-local
stand-in `CThingSearchToolsMethods : CThingSearchTools` (`QAE`). The self now defines the Ego_r.pdb + FableWin.pdb spelling: CThingSearchTools's
own const member template (`QBE`), through the flattened-branch DECL opt-ins of engine/CThingSearchTools.h (FIRSTTHING_DECL, BESTTHING_DECL,
ALLLEAFTHINGS_DECL, PEEKTYPELIST, PEEKCLASSLIST; landed) plus one new add-only opt-in, ALLTHINGS_DECL.

## Rows (10 respelt selves; every leaf BYTES EQ to HEAD)
| self | template | witness (landed caller binding the PDB spelling) |
|---|---|---|
| 0x005198B0 | GetAllThings<CThing, vector<CThing*>, CThingFilter_HasTCOfLeafType<CTCActionUseScriptedHook>> | 0x00501450 |
| 0x0065F6DA | GetPBestThing<binary_compose<logical_or<bool>,HasTC,HasTC>, CThingCompare_Nearest, CThing> | 0x00659800 |
| 0x00782670 | GetPBestThing<CThingFilter_HasTC, CThingCompare_Nearest, CThingCreatureBase> | 0x007820E0 |
| 0x006D4600 | GetAllLeafThings<CThingVillage, vector<CThingVillage*>, CThingFilter_None> | 0x006D0830 |
| 0x00512ED0 | GetPFirstThing<CFilter_Bind2<InMap,IsInQuest>, const CThingObject> | 0x004FDCB0 |
| 0x00512F60 | GetPFirstThing<CFilter_Bind2<InMap,IsInQuest>, const CThingBuilding> | 0x004FDCB0 |
| 0x006D3FB0 | GetPFirstThing<CThingFilter_HasTC, CThing> | 0x006CFAA0 |
| 0x00777000 | GetPFirstThing<CFilter_Bind2<IsNot,In3DRange>, CThing> | 0x00774B40 |
| 0x00799C40 | GetPFirstThing<CThingFilter_HasTC, CThingAICreature> | 0x007993F0 |
| 0x007EE660 | GetPFirstThing<CThingFilter_HasTC, const CThingVillage> | 0x007EE5A0 |

Full new spellings: SELF_SYMBOLS.tsv / logs/land_check.log (step 8 MOVE lines). Each row carries a
`// Name fix (P4A round 23, CThingSearchTools template unit): ...` note and its full new `// Leaf:` line.
0x006D4600 (leaf variant) also moves its callee PeekTypeList from the stand-in `?PeekTypeList@CThingSearchToolsMethods@@QAEPAUCThingList@@J@Z`
to the PDB `?PeekTypeList@CThingSearchTools@@IBEABV?$list@PAVCClass@@...@std@@J@Z` (the S2_CST-7 route; LEAFEQ map pair).

## Header (engine/CThingSearchTools.h, add-only, off by default)
One block in the flattened branch: `#ifdef FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGS_DECL` declares
`template<class T,class Container,class Filter> void GetAllThings(const Filter&,Container&)const;` (declaration only, no layout change;
only 0x005198B0 defines it). HDR_AS_HEAD.txt lists the kit's rows.

## Tables
- self_symbols: 10 respelt in place. reloc_bindings: no change (each witness already binds the PDB spelling). No TABLE_CHANGES.
- DECISIONS.tsv: 10 lines (basis empty: both PDB name sets), `decisions_check.py --pending` passes them all.
- T3_ADD.tsv: 17 lines (rows held off this kit; see Left out). T3_PORT_QUEUE.tsv gains them at step 8.

## Gates (`logs/land_check.log`, run 5, gated on 8b2929b104; last line `KIT_P4A_CST1_GATES_PASS`)
- Runs 1-2 stopped at 6b (binder pick-any copies DIFFERENT, see FINDINGS.md); run 3-4 stopped at 7d (callee rename missing from the LEAFEQ map); run 5 passes.
- **1:** include_gate 10 paths, 0 includer lines. placeholder_gate 0 new. **1e:** header policy 0 gained warnings, 0 notes.
- **4:** 10 / 10 MATCH or RELOCATION_MATCH PASS (strict headers + strict leaf). **5:** pk_all EQ 5, NOADDR 94, **NEQ 0**.
- **6:** vtgate2 0 objects with a vftable. **6b:** 0 clashes, 0 HEAD debt; new-self check: 5 landed copies outside the kit, all identical pick-any.
- **7b:** owner link LNK2005 / LNK1169 0 (HEAD 0). **7d:** LEAFEQ PASS 10 / 10. **8:** moves 10 == expected 10.

## Tracker moves (10)
| address | from | to |
|---|---|---|
| 0x005198B0, 0x0065F6DA, 0x00782670, 0x006D4600, 0x00512ED0, 0x00512F60, 0x006D3FB0, 0x00777000, 0x00799C40, 0x007EE660 | split_fixable | agree_pdb |

## Left out (T3_ADD lines unless noted)
- Ten more BYTES EQ ports stopped at 6b because a landed binder emits a DIFFERENT pick-any copy of the new self and references it:
  0x00518850 (0x0050A650), 0x0066E5A0 (0x0066CF00), 0x004A9DA0 / 0x004A9E50 (0x004A3740), 0x004AC2C0 (0x0049FFD0), 0x00783110 / 0x00783090
  (0x00783850), 0x00615750 (0x005FBEA0, 0x005FBFA0), 0x007461C0 (0x00744FB0), 0x006698D0 (0x00666EF0, 0x00785620).
- Eight container rows (row-local std containers replaced by stlport/fable_containers.h, all BYTES EQ) stopped at 6b: 0x00617CA0, 0x00617BB0,
  0x00516830, 0x0048CB50, 0x0048CBD0, 0x00617B20 (binder DIFFERENT pick-any copy; need the NF562 shared-body route), 0x00617970 (0x00606300
  defines it strongly); 0x004ACD70 already has a T3 line.
- 0x004ACF90: decisions_check COVERAGE (binder 0x006C5E90 binds a third spelling); already in T3_PORT_QUEUE.
- Not attempted this round: the B3/B4/B5 rows needing caller rebinds, the S2_CST-held rows, the std::vector rows 0x006186F0 / 0x00618790,
  shared rows (0x008266E0, 0x0052B270, 0x0085B0D0), 0x006156E0 (identity) and the C7 rows (need FIRSTLEAFTHING_DECL / BESTLEAFTHING_DECL; after this kit lands).

## Landing block
Queue subject: `land: P4A_CST1, ten CThingSearchTools template instantiations take the class's PDB const member-template spellings, 10 tracker moves (PLAN5 kit P4A_CST1)`

- Body: `Ten self rows move their template instantiation off the row-local CThingSearchToolsMethods stand-in onto CThingSearchTools's own const member templates (Ego_r + FableWin spellings their landed callers already bind): GetAllThings 0x005198B0, GetPBestThing 0x0065F6DA / 0x00782670, GetAllLeafThings 0x006D4600 (callee PeekTypeList to the PDB spelling), GetPFirstThing 0x00512ED0 / 0x00512F60 / 0x006D3FB0 / 0x00777000 / 0x00799C40 / 0x007EE660. Every leaf byte-equal to HEAD; engine/CThingSearchTools.h gains the add-only ALLTHINGS_DECL opt-in; 17 T3 lines for the rows whose binders emit different pick-any copies; 10 tracker moves.`
