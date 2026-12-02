# wfr3 landing (2026-12-02): closure pool C26, 5 binder rows, 5 naming moves

Hand-back: `pending/2026-12-01_wfr3_handback/C26/` (34 GetSubDef / GetPFirst units: 5 ported, 9 header_lane, 20 held; VERDICTS one reason each). Rulings C26-R1 / C26-R2 are in COORDINATOR_RULING.md there.

## Rows

Each binder drops its row-local CDefClassBase / CDefPointer stand-ins for the declaration-only `CDefClassBase::GetSubDef<T>` template on engine/CDefPointer.h (or engine/CDefClassBase.h) and the def class's own engine header, and binds the PDB `??$GetSubDef@V<Def>@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBV<Def>@@@@@Z`:
- 0x006DDA20 (u8): CTrophyDef -> target 0x005DA300.
- 0x006CEFE0 (u11): CHeroMarriageDef (FABLE_RETAIL_CTCWIFE_MARRY) -> target 0x006D3D00.
- 0x00749EA0 (u16): CCreatureGeneratorDef -> target 0x0074D160.
- 0x00787D4F (u20): CTrapDef -> target 0x00788E53.
- 0x007DF610 (u26): CWallMountEffectsDef, parent thing from engine/CThing.h (PeekBaseDef) -> target 0x007DF9E0.

Gates: lander 5 landed; tracker exactly the 5 expected moves; pk 0 leaf-referenced NEQ (one reach-only NEQ `??_G CIntelligentPointer<CThingCreatureBase>` copy in 0x007DF610, also NEQ at HEAD: debt C26-D3); witness 5 of 5, control 5 of 5. Purity genuine.

## Moves

split_fixable -> agree_pdb: 0x005DA300, 0x006D3D00, 0x0074D160, 0x00788E53, 0x007DF9E0. agree_pdb is now 33,011. T3 nf303 lines 785 786 792 796 801 closed.

## Rulings

- C26-R1: u18 (0x00780D20) waits for F10: engine/CFlammableDef.h's default branch is 56 bytes, not the retail 80, so it is not the NF531-2 full-class case yet.
- C26-R2: the link duplicate `??0CTCWallMountEffects@@QAE@AAVCThing@@@Z` (0x007DFAF0 harness vs 0x007DF610) is HEAD 1 / new 1: debt (C06-R5).

## Follow-ups (checker notes)

Ready header ports, not header gaps: 0x006CEFE0's row-local CTCBase (engine/CTCBase.h) and its self respell to the virtual `?OnCreate@CTCWife@@UAEXXZ`; the row-local CThing views of 0x00749EA0 and 0x00787D4F (engine/CThing.h retail branch). 0x006DDA20 keeps the stand-in `CWitnessList::clear` (NAME_FIXES_QUEUE c669).
