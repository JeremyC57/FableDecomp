# 00ee3140 header opt-ins -- touches T1B1-area header (engine/CV_TravellingHeroesScript.h; engine/CIsThingAlive.h, an NScript header)

Each file is the CURRENT repo header in full plus one add-only `#ifdef` section (default branch token-identical; pin_asserts: pinned 0, no asserts added or moved).

1. `engine/CIsThingAlive.h` -- `FABLE_RETAIL_CISTHINGALIVE_CALLED_THING_COPY`: `FABLE_FORCEINLINE CIsThingAlive(const CScriptThing&)` defined under
   `#pragma inline_depth(0)`. Evidence: retail 0x00EE314E..0x00EE315F stores the CIsThingAlive vtable 0x012C32F0 inline and CALLS the
   CScriptThing copy 0x004ABE90, while 0x00EE320B..0x00EE3223 expands the by-value CScriptThing copy for SetIsPushableByHero (vtables
   0x01231710 / 0x01238C8C). Use with FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY and FABLE_RETAIL_CPREDICATEBASE_NOVTABLE (both existing;
   the latter's header comment names exactly this predicate-ctor case). Same device as the landed opt-ins in stlport/fable_containers.h
   (PASS31 resize) and this header's FABLE_RETAIL_BATTLE_MINION_MEMBERS.
2. `engine/CV_TravellingHeroesScript.h` (T1B1 area: CV_* header) -- `FABLE_RETAIL_CV_TRAVELLINGHEROESSCRIPT_WHISPER_GETMASTERDATA`:
   public inline `CQ_SunnyvaleMasterData* GetMasterData() { return PMasterData; }` in CTH_Whisper. Evidence: FableWin.pdb
   ?GetMasterData@CTH_Whisper@CV_TravellingHeroesScript@NScript@@QAEPAVCQ_SunnyvaleMasterData@3@XZ (0x03AC7050), called by FableWin Main
   0x03AC644A for the PostSavePosition > 2100 test; inline in retail. One PDB name (not in the Ego_r / Ego_d sets). Same form as CTH_Thunder's
   existing FABLE_RETAIL_CV_TRAVELLINGHEROESSCRIPT_THUNDER_GETMASTERDATA.

MERGE NOTE: engine/CIsThingAlive.h is also overlaid by 00d21040 (same section, byte-identical file) and by 00cfbdf0 (a different section,
FABLE_RETAIL_NECROPOLIS_GHOST_ALIVE_PREDICATE): merge the sections, do not overwrite.
