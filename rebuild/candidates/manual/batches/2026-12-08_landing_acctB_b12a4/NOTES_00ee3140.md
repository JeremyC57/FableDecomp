# 00ee3140 NScript::CV_TravellingHeroesScript::CTH_Whisper::Main -- MATCHED (B12A run 4)

## What made it match (symptom -> source form)
1. Predicate ctor (old blocker, 115 difflines): retail expands CIsThingAlive(Me) but calls its CScriptThing copy 0x004ABE90, and expands the
   SetIsPushableByHero(Me, false) by-value copy. -> FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY + overlay FABLE_RETAIL_CISTHINGALIVE_CALLED_THING_COPY
   (forceinline ctor under inline_depth(0)). That alone called ??0CPredicateBase (1382v1366; inline_depth(1) identical) ->
   + FABLE_RETAIL_CPREDICATEBASE_NOVTABLE: 1366v1366, 9 hunks.
2. eax/edx vtable-temp swap at the four Game calls after the gameflow test (0x00EE31BE..0x00EE3205) -> `GetMasterData()->PostSavePosition`
   (FableWin calls GetMasterData there; overlay opt-in). 2 hunks.
3. conversation = -1 spill scheduled before the zero stores -> declare the locals in FableWin's init order: face_timer, talk_timer, line,
   conversation (FableWin 0x03AC668D..0x03AC66A2; slots identified by use: 15 -> face_timer, rand -> talk_timer, `> 3` -> line, `!= -1` -> conversation).
   RELOCATION_MATCH.
- Measured no change: TRetVoid _Fail_Val.Return() at the terminating exits (c2 = c1).
- Final also swaps the row-local EHeroAbility enum for engine/EHeroAbility.h (regraded RELOCATION_MATCH). Row-local EScriptAIPriority stays (landed-row convention).

## Checks
- vt.py 00ee3140_test.cpp (hand841 test, self-contained, can fail): PASS.
- strict vland self-check with the overlay: RELOCATION_MATCH PASS, no WARN / RELOC_ / NOT_GENUINE lines.
- pick-any: pickany_vs_retail.py 2 EQ, 0 NEQ; pk.py nothing (its table is another row's).
- Name: ?Main@CTH_Whisper@CV_TravellingHeroesScript@NScript@@EAEXXZ (Ego_r + FableWin), manifest already Main / CTH_Whisper.
- The overlay sections use new defines only, so no landed includer changes (no --recheck-landed run).
