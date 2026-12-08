# Agent T1B10 notes (2026-12-08)

## Count
2 rows graded: 1 matched (strict headers + strict leaf, RELOCATION_MATCH + test PASS), 1 held (0x00E8D2D0).
- b1: 0x00E83D50 NScript::CV_FisticuffsClubScript::ActivateFisticuffsAtNight (new, 2948 B). No header change, no pragma, no flags,
  pick-any 10 EQ / 0 NEQ. Needs the NAME_FIXES respell of 0x00E84980 (GetChampionName -> GetLeaderName; RULINGS_NEEDED).

## Recipes
- Tools: $A/t2 (T1B9's t2 retargeted) + tryr.sh <addr> <len> <leaf> <src> (size, normalized diff count, call-sequence diff).
- 0x00E83D50: both generated FOR guards are needed (endless loop AND the fighter loop); either one alone stays at 2964 v 2948 (VC7.1
  expands spawn.IsAlive() and the ring block's ~CTimer exits inline). Then the loop counter must be declared before `CScriptThing spawn`
  (retail zeroes edi before the out-of-line ctor call).
- A by-value local whose virtual retail calls through the vptr: `reinterpret_cast<const CScriptThing&>(x).IsAlive()` (landed 0x00D6A560
  form); `(&x)->` and `static_cast<const CScriptThing&>(x)` are devirtualized by VC7.1.
- Inline CScriptThing::IsAlive pick-any: the landed-majority forms `return PImp.Data && PImp.Data->IsAlive();` (61 rows) and
  `if (!PImp.Data) return false; return PImp.Data->IsAlive();` emit a NEQ copy of 0x004AB130 (eax v ecx; 30 / 21 v 28 B).
  `return !PImp.IsNull() && PImp->IsAlive();` (also `PImp.Get() &&`, or a `CScriptThing* implementation` local) is EQ. Check pvr on every
  leaf-EQ variant.

- 0x00E8D2D0 (held): size + call sequence EQ at once from the same-TU Main 0x00E8DFA0 head; 27 frame-slot pairs differ and did not
  move under 13 variants (HELD.tsv). Source kept in src/e8d2d0/ (head.inc + body.inc) for a later slot pass.
- 0x00E4E800 (in progress): retail has 2 inline ~CScriptThing/~vector sets (the pre-loop `if (T) return;` and the loop exit, separate
  copies) + the out-of-line chain for in-loop returns. Ours merges the pre-loop return into the loop-exit set; unguarded for-loops add
  inline sets after them. Tools: t2/sites.sh (which branches reach each inline set), t2/tl.sh.
  Draft src/e4e800/head.inc + t1.inc (vrun keys W / F1 / F2 = G for the FOR guards). Best so far W=G F1=G F2=G (3004 v 3404) but those
  were measured with a declared-only ~vector (copied from CTollBandit::Main): retail expands ~vector<CScriptThing> in both inline sets
  and calls 0x008AC970 only in the cold chain, so the line was dropped (default inline body; pick-any 0x008AC970 must pass pkproof).
  Hit test fixed to `MsgIsHitBy(H) || (MsgIsHitByAnySpecialAbilityFrom(H) && !MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, H))`
  (retail eecf / eee5 je -> result 1). Next: re-run a3/a4 on the fixed source; then pre-loop-return shapes for the unmerged copy.

- 0x00D109F0 (survey only, no draft): same TU as the held 0x00D0FE80. Retail expands the movie ctor (CBaseObject() + vptr 0x01260EF4)
  and dtor (0x006E7AB0 + vptr 0x0126008C + ~CBaseObject) at both cut-scene blocks, the map ctor (malloc 0x24 header node) and calls
  the tree erase 0xCDBFB0; ~vector<CScriptThing> 0x008AC970 called once at the shared exit 0x00D11905. Expect T1B9's movie-dtor split
  problem (their HELD line) before the frame.
- Blocked 15:19-16:25+ UTC by $S/LANDING_IN_PROGRESS (FLAGS.tsv); 0x00E4E800 fixed source is clang-clean and its test
  (src/00e4e800_test.cpp) prints 00e4e800_TEST PASS, not yet recompiled with cl.

## New header macros
None.

## Landing order
b1 lands with or after the respell of 0x00E84980's self to `?GetLeaderName@CV_FisticuffsClubScript@NScript@@QAE?AVCCharString@@XZ`
(and 0x00E848E0 / 0x00E84A20 to their NScript spellings). reloc_bindings: 3 callee lines added by vland (GetFighterName 00e848e0,
GetLeaderName 00e84980, IsKnotholeGladeNotAPunchClub 00e84a20, NScript spellings); 0 deleted / respelt.
