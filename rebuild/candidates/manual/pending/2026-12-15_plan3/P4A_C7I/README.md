# PLAN5 kit P4A_C7I: six C7 PDB-hint rows take their two-source PDB spellings, and one callee follows (7 tracker moves)

PLAN5 agent A, round 22, work order item 1 (F1 and C7 by unit size, bundled). F1 has one open record left (0x0066A1E0,
catalog_standin, tier C!), so this kit is C7 only: the six C7 rows whose placement passes ruling R11 tier B plus an independent
FableWin caller match (CALLMATCH), with every binder found from retail's call sites (not only the assign list's `rows_touched`).

## Rows (6 respelt selves, 7 binders, 1 callee that follows)
Every hint is in both PDB name sets (Ego_r.pdb, FableWin.pdb). Placement: Ego_r object order between the nearest agree_pdb anchors,
name-blind (`table2b.py`, PLACED), plus CALLMATCH (an agree_pdb caller whose FableWin proc calls the hint at the same call position).

| self | new self (PDB) | was | caller match | binders |
|---|---|---|---|---|
| 0x007BABE0 | `?GetFreeSeat@CTCTavern@@QAEPAVCThingObject@@PAVCThingAICreature@@@Z` | `...@@QAEPAVCThing@@J@Z` | 0x0090FB60 GetSeat, pos 0/1 | 0x0090FB60 |
| 0x008DB620 | `?StartBeamEffect@CModeDragonFireBeam@NCreatureMode@@AAEXXZ` | `?StartBeamEffect@CModeDragonFireBeam@@QAEXXZ` | 0x008E0780 FrameUpdate, pos 1/4 | 0x008E0780 (private decl, same class) |
| 0x00A754E0 | `?LoadBinary@CContainmentVolume@@QAE_NAAVCMemoryDataInputStream@@PAVCMovableResourceMemoryPool@@@Z` | `?LoadBinary@CContainmentVolume_Methods@@QAE_NAAVCDataInputStream@@...` | 0x00A2E860 C3DMeshVolume::LoadBinary, pos 2/3 | 0x00A2E860 (stream by reference) |
| 0x00BE3910 | `?TesselatePatch@CLandscapeTesselatorBase@@QAE_NPAVCTesselationData@@PAVCMovableResource@@@Z` | `...@@QAE_NPAUSLandscapePatch_00be3910@@PAX@Z` | 0x00BE61B0 UpdateTesselation, pos 0/1 | 0x00BE61B0, 0x00BFD290 |
| 0x00A5EC40 | `??0CPixelShaderData@@AAE@PAUIDirect3DPixelShader9@@ABV?$CArray@J@@ABVCCharString@@@Z` | `??0CPixelShaderData@@QAE@PAUIDirect3DPixelShader9@@ABUCLongVector@@J@Z` | 0x00A5ECB0 CPixelShader ctor, pos 0/1 | 0x00A5ECB0 (friend line) |
| 0x009BADA0 | `?TransferSubComponentSaveText@CPersistContext@@IAEXPBDAAVCPersistContext_TransferableSubComponentGenericType@@@Z` | `...@@QAEXPBDPAUTransferableSubComponentGenericType@1@@Z` | 0x00455F3C TransferSubComponent<CTCNoiseDef>, pos 0/2 | 0x00455F3C |

Callee that follows: 0x00BE37E0 `?TesselateEdgeGeneric@CLandscapeTesselatorBase@@IAE_NW4LANDSCAPE_EDGE_STRIP_SIDE@@PAVCPatchTesselationEdgeStrip@@PAVCMovableResource@@@Z`
(Ego_r + FableWin; its self already spells it, split_fixable). Its only binder is 0x00BE3910, which now binds it through
engine/CLandscapeTesselatorBase.h instead of the stand-in `...@@QAE_NJPAUSLandscapeEdge_00be3910@@PAX@Z`.

Notes per row:
- 0x007BABE0 / 0x0090FB60: the seat is found as a CThing and handed out as `CThingObject*`; the binder casts the creature
  (`CThingAICreature*`) and the result at the call (single inheritance, offset 0; incomplete classes, no code).
- 0x008DB620: the self's model moves into `namespace NCreatureMode` (as 0x008E0780's FableWin name has it), member private.
- 0x00A754E0: the stand-in `CContainmentVolume_Methods` goes. The member is declared by a guarded add-only opt-in in
  engine/CContainmentVolume.h (below). The `CMemoryDataInputStream&` is read through the row's existing CDataInputStream base
  model by reference cast (offset 0); no new local class.
- 0x00BE3910: the row-local `SLandscapePatch_00be3910` / `SLandscapeEdge_00be3910` stand-ins go for the engine headers
  CLandscapeTesselatorBase.h (Data +0x10), CTesselationData.h (EdgeStrips +0x1c through FableWin.pdb's
  `?GetEdgeStrip@CTesselationData@@QAEPAVCPatchTesselationEdgeStrip@@K@Z`, one PDB: used as proven, no descriptive line) and
  CPatchTesselationEdgeStrip.h (Tesselated +0x28). 0x00BE61B0 passes the patch as `(CMovableResource*)this`; 0x00BFD290 calls the
  water tessellators through `reinterpret_cast<CLandscapeTesselatorBase&>` (engine/CLandscapeTesselatorBase.h) instead of the
  stand-in class CWaterTessellator's member.
- 0x00A5EC40: the indices become engine/CArray.h `CArray<long>`, the third argument the unread `const CCharString&` name.
  Friend line (PDB access proof): the ctor is private in both PDBs (`AAE`) and its caller CPixelShader::CPixelShader 0x00A5ECB0
  is another class, so both models declare `friend class CPixelShader;`.
- 0x009BADA0: protected, the sub-component by reference as the global `CPersistContext_TransferableSubComponentGenericType`, the
  type the landed TransferSubComponentLoadText 0x009BBCC0 takes; 0x00455F3C passes the wrapper with the same cast as its LoadText call.
- Every leaf is BYTES EQ to HEAD (probe `cmpc`), only the renamed relocations differ. vtgate2 verdicts of every object equal HEAD's.

## Shared headers (guarded add-only opt-ins, off by default)
- `engine/CContainmentVolume.h` (21 includers): `FABLE_RETAIL_CCONTAINMENTVOLUME_LOADBINARY` declares
  `bool LoadBinary(class CMemoryDataInputStream&, CMovableResourceMemoryPool*);` in the MOVABLERESOURCE class. The row defines it.
- `engine/CTesselationData.h` (4 includers): `FABLE_RETAIL_CTESSELATIONDATA_GETEDGESTRIP` adds the inline
  `CPatchTesselationEdgeStrip* GetEdgeStrip(unsigned long index)`.

## Tables
- reloc_bindings: 6 replace, 1 delete (TABLE_CHANGES.tsv). The delete drops the stand-in `?TesselatePatch@CWaterTessellator@@...`
  line (witness 0x00BFD290), which now binds the replaced CLandscapeTesselatorBase spelling.
- self_symbols: 6 respelt in place.
- DECISIONS.tsv: 7 lines, `decisions_check.py --pending` all pass.

## Gates (`logs/land_check.log`, run 3, gated on bd153f518d; last line `KIT_P4A_C7I_GATES_PASS`)
- Runs 1 and 2 stopped on kit-file omissions, not on code: run 1 at step 3b (the old spellings' text in comments, another class's
  StartBeamEffect and standalone behaviour tests: RESIDUAL_OK.tsv, 7 lines), run 2 at step 4 (0x00BFD290 had no `// Leaf:` line and
  the strict leaf read the short name ambiguously; its full current leaf `?TesselatePatch@CWaterSubPatchMethods@@QAE_NAAVCTesselationData@@@Z` added).
- **1:** include_gate 13 paths, 0 includer lines. placeholder_gate 0 new. **1e:** header policy 0 gained warnings, 1 note (the new local class
  CPersistContext_TransferableSubComponentGenericType in 0x009BADA0, no shared header for it).
- **3:** 6 replace + 1 delete, multi-target 43 -> 43. **3c:** 6 respelt selves. **3d:** 14 symbols leave the tables, 0 still live, 0 landed
  objects define or reference them. **3b:** residual binders 0.
- **4:** 13 / 13 RELOCATION_MATCH PASS (strict leaf; HDR_AS_HEAD 13 rows). **4b:** 25 includers via the 2 headers, 2 differ, kit rows only.
- **5:** pk_all EQ 11, NOADDR 48, **NEQ 0**; no-home pick-any copies gained: 0 stopping, 4 listed (0x00BE3910's inline
  CTesselationData::GetEdgeStrip, 0x00A5EC40's three std::vector<long> begin / end / size; unbooked, unreached).
- **6:** vtgate2 6 objects with a vftable, 6 OK. **6b:** 0 clashes, 2 HEAD debt; new-self check 6 new selves, 0 outside definers.
- **7b:** owner link LNK2005 / LNK1169 0 (HEAD 0). **7d:** LEAFEQ PASS 13 / 13.
- **8:** moves 7 == expected 7; 0 addresses gain a spelling; T3 lines added 0.

## Tracker moves (7)
| address | from | to |
|---|---|---|
| 0x007BABE0, 0x008DB620, 0x00A754E0, 0x00BE3910, 0x00A5EC40, 0x009BADA0 | split_unknown | agree_pdb |
| 0x00BE37E0 | split_fixable | agree_pdb |

## Landing block
Queue subject: `land: P4A_C7I, six C7 PDB-hint rows take their two-source PDB spellings with their binders, and TesselateEdgeGeneric's binder follows, 7 tracker moves (PLAN5 kit P4A_C7I)`

- Body: `Six C7 selves placed by Ego_r object order plus a FableWin caller match take their Ego_r + FableWin spellings: 0x007BABE0 CTCTavern::GetFreeSeat, 0x008DB620 NCreatureMode::CModeDragonFireBeam::StartBeamEffect, 0x00A754E0 CContainmentVolume::LoadBinary, 0x00BE3910 CLandscapeTesselatorBase::TesselatePatch, 0x00A5EC40 CPixelShaderData::CPixelShaderData (private, friend CPixelShader), 0x009BADA0 CPersistContext::TransferSubComponentSaveText; their seven binders follow and 0x00BE3910 now binds 0x00BE37E0 TesselateEdgeGeneric by its PDB spelling. Two guarded add-only header opt-ins (CContainmentVolume LoadBinary, CTesselationData GetEdgeStrip). Every leaf byte- and relocation-equal under the map (LEAFEQ). 6 reloc_bindings replaces, 1 delete; 7 tracker moves.`
