# Agent T1B7 notes (2026-12-08)

## Count
2 rows graded: 2 matched (strict headers + strict leaf, RELOCATION_MATCH + test PASS), 0 held.
- b1: 0x00ED2BB0 NScript::CV_SingingStonesScript::WatchForCompleteTune (new, 1984 B). Independent. Header opt-in (below); three
  inline_depth(0) regions (DEBT); ~MovieBase pick-any copy identical to landed (T3_PROPOSED).
- b3: 0x00DC0FF0 NScript::CQ_OakValeBanditRaidScript::WatchForLevelChanges (T1B6's held row): pick-any proof done, all four 2026-11-24
  conditions hold (batches/b3/README.md). Independent.

## Recipes
- Pick-any proof kit: $A/t2/pkproof.sh (pk_all + pickany_vs_retail + symeq against $A/b3p/emit/*.obj, the six landed cut-scene emitters
  compiled from HEAD with an empty overlay, + comdatsel).
- Tools: $A/t2 (T1B6's t2 + tools retargeted: cmp.sh, grade.sh, build_batch.py, pk1.sh, survey.sh, ann.py, sym.py, relsym.py, ppcheck.sh).

## New header macros (add-only; hdrcheck2 default=same, =same for every existing macro)
- engine/CV_SingingStonesScript.h: FABLE_RETAIL_CV_SINGINGSTONESSCRIPT_WATCHFORCOMPLETETUNE (b1; declaration of WatchForCompleteTune;
  ppid 4 includers, 0 differ).

## Recipes (b1)
- Cut-scene blocks of these scripts: movie local + StartMovieSequence + `CGameScriptInterfaceBase* game = Game;` round
  PauseAllNonScriptedEntities(true/false) with the movie body in an inner scope. CWideScreenMagicPauseEntities (even force-inlined) keeps the
  pointer on the stack (retail: ebp).
- ~CScriptThing per-site split (budget inliner): `#pragma inline_depth(0)` just before the closing brace of a scope whose locals retail
  destroys out of line (and restored after), or round a wait loop whose exits retail merges into one out-of-line pad. It also fixed the
  stack packing. t2/cseq.py <obj> <leaf> <annotated retail> diffs the call sequences (direct symbol / vtable slot) and shows the split fast.
- A landing (`$S/LANDING_IN_PROGRESS`) blocks cmp.sh / grade.sh (env.sh waits); background long compiles.

## Not attempted (context), smallest next
- 0x00CFF110 CQ_AwakeningTheOracleScript::WatchForAliveTablets (2180; surveyed, scratch/a00cff110.txt): wait for NorthernWastes2
  (`neg/sbb/inc` WAIT form), EffectList-style member vector +0x74 cleared (erase 0x008AC9D0) and filled by GetAllThingsWithScriptName
  ("OracleTablet"), a second local list; +0x58 flag / +0x54 counter; a 3-pass loop (counter [esp+0x28]=3) picking `rand() % size()`
  tablets: a switch on the pass (Y / M / C expression-tablet objects through slot 585), "GOOD_ONE" through the thing's slot 4,
  GetNearestWithScriptName("NecropolisGrave") assigned into a CScriptThing's PImp (CCountedPointer<CScriptThing>::operator= 0x00704580),
  "TEXT_QST_B03_NECROPOLIS_GRAVE_" + GFIntToCharString(n) (operator+(const char*, const CCharString&) 0x0099F690), slot 477, then a
  find-and-erase over the local list (slot 78 compare, vector::erase(pos) 0x00CD3152); later a loop over the global at 0x0143E90C
  (+0xAF4 / +0xAF8 vector of pointers). Then 0x00DD03D0 (2777) and up.
- Rows left in T1B7_ROWS.tsv besides the held seven and 0x0062A180: 0x00CFF110, 0x00DD03D0, 0x00D767F0, 0x00DD0F60, 0x00D0FE80,
  0x00E83D50, 0x00E8D2D0, 0x00E4E800, 0x00D109F0, 0x00E06440, 0x00D27D20, 0x00F1CCE0, 0x00CE1C90, 0x00D45DD0.

## Batch names
There is no b2: b3 keeps the name the brief gave it (T1B6's b3); b1 is the first new row.

## Landing order
b1 and b3 independent of each other and of every run (any order). Neither changes reloc_bindings (0 lines added / deleted / respelt).
