# Agent T1B8 notes (2026-12-08)

## Count
1 row graded: 1 matched (strict headers + strict leaf, RELOCATION_MATCH + test PASS), 0 held.
- b1: 0x00CFF110 NScript::CQ_AwakeningTheOracleScript::WatchForAliveTablets (new, 2180 B). Independent. No header change, no inline device.
  One pick-any debt copy (??4CScriptThing 0x008AB980, 2026-11-21 case, T3_PROPOSED).

## Recipes
- Tools: $A/t2 (T1B7's t2 retargeted) + v.sh (size / normalized-diff / inline-release count for one variant), mkv.py (textual variant),
  wrapk.py / wrapret.py / wrapsemi.py (inline_depth probes at the k-th statement / return / full-expression `;`).
- ~CScriptThing per-site split: c2 decides per call site from the static block frequency. Retail kept the dtor out of line at the
  GetNearestWithScriptName temporaries and the loop exits; plain `for` loops expanded two of them. The generated FOR form
  `if (false) {} else for (...)` (landed 0x00D20A40) fixed it with no pragma (an extra `if` before a site does the same).
- `#pragma inline_depth(0)` applies to every call of the statement it closes: before a full-expression `;` it also stops the inline
  CScriptThing::operator= (FABLE_FORCEINLINE does not override depth 0), so temporaries cannot be targeted alone. Depth 1-2 changes nothing.
- /d2inlT scan (diagnostic): T42 gave retail's frame and register roles but called ~CCountedPointer at the temporaries; /Og- kills all expansion.
- Wait loops: `while (!x)` -> neg/sbb/inc, `while (!(!x))` -> test/setne (landed form).
- Row-local inline bodies after the include (header convention): CScriptThing ctor / dtor / operator= / operator== / SetDataString.

## New header macros
None.

## Not attempted (context)
0x00DD03D0 and up (brief order): 0x00DD03D0, 0x00D767F0, 0x00DD0F60, 0x00D0FE80, 0x00E83D50, 0x00E8D2D0, 0x00E4E800, 0x00D109F0,
0x00E06440, 0x00D27D20, 0x00F1CCE0, 0x00CE1C90, 0x00D45DD0 (0x00DFCC10 is in T1B8_ROWS.tsv but not in the brief's order list).

## Survey of 0x00DD03D0 CQ_OrchardFarmRaidScript::ProcessGameRulesEvil (2777 B; scratch/a00dd03d0.txt, not started)
A cut-scene row of the T1B5..T1B7 family: quest-card slots 321/327/335/338/350, CreateCreature "CREATURE_RIVAL_HERO_WHISPER_ORCHARD_FARM"
at "GuardTeamSpawn", two cut-scene blocks (CBaseObject movie object, cs_chars map ("HERO", "WHISPER") through map::operator[] 0x00CD3D2E
and ScriptedThingBase::operator= 0x008ABD10, StartMovieSequence 370 / PauseAllNonScriptedEntities 379 / 371, GetDistanceBetweenThings
0x00CBE512 picks CS_ORCHARD_EVIL_WHISPER_FRONT or _BACK through RunCutsceneMacro 0x00CBFB7D), ReplaceQuestCards 0x00DD0EB0, the outro
CS_ORCHARD_EVIL_OUTRO, AddLogbookStoryEntry 0x00CBE87F, DeactivateQuestLater (281) for both quests. Expect the cut-scene pick-any copies
(~MovieBase 0x006E7B80, ~CCountedPointer<MovieBase> 0x006E7AB0, _Rb_tree erase 0x00CD344A / 0x00CDBFB0): use T1B7's pkproof kit.

## Landing order
b1 independent. reloc_bindings: 0 lines added / deleted / respelt.
