# 00cfbdf0 header opt-ins -- touches T1B1-area header

Both are add-only `#ifdef` sections on copies of today's repo headers; with the define unset each header is byte-identical in effect to the repo one.

1. `engine/CQ_AwakeningTheOracleScript.h` -- `FABLE_RETAIL_CQ_AWAKENINGTHEORACLESCRIPT_CNECROPOLISGHOST`
   (T1B1 area: CQ_* header). Declares the nested `NScript::CQ_AwakeningTheOracleScript::CNecropolisGhost : CEntityScriptBase`
   (absent from today's header). Evidence: Ego_r.pdb / struct_layouts_egor.tsv layout (size 0x20: ParentClass +0x14,
   PMasterData +0x18, MyGraveNumber +0x1c); retail vtable/functions Alloc 0x00CFBCE0, GetParentScript 0x00CFBD80,
   Init 0x00CFBD90, Main 0x00CFBDF0, OnPersist 0x00CFE000; private SetGraveNumber() from FableWin.pdb 0x0367C770
   (one PDB; inline in retail Main, FableWin calls it at 0x0367B5CF and 0x0367C22A). `FABLE_STATIC_ASSERT(sizeof == 0x20)`;
   pin_asserts run: new assert reported (not yet pinned by the repo tracker).
2. `engine/CIsThingAlive.h` -- `FABLE_RETAIL_NECROPOLIS_GHOST_ALIVE_PREDICATE`. Inline ctor `CIsThingAlive(const CScriptThing&)`
   and a FABLE_FORCEINLINE dtor wrapped in `#pragma inline_depth(0)` so the outer predicate dtor expands (vtable store)
   while the nested ~CScriptThing stays a call to 0x004AA840, the retail shape in Main. Moved the row from 2278v2317 /
   303 masked difflines to 2306v2317.

Run 5 (2026-12-08): engine/CIsThingAlive.h rebuilt on the CURRENT repo header, which now carries FABLE_RETAIL_CISTHINGALIVE_CALLED_THING_COPY
(landed with 0x00EE3140); this row keeps its own NECROPOLIS section (plain inline ctor + depth-0 forceinline dtor) appended after it. t6
(repo CALLED_THING_COPY + a depth-0 forceinline dtor instead) measured DIFFER(2322v2317), worse than 2306v2317, so the section stays.
CQ_AwakeningTheOracleScript.h: the rest of the overlay is identical to today's repo header. pin_asserts: pinned 0 for CIsThingAlive.h.
The SetGraveNumber() declaration is unused by the best source (t7): drop it at landing unless a later source uses it.
