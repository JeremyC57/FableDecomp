# MC2_RH_1: CQ_ArenaScript::CRoth::Main 0x00F21880

Gate (origin/FullDecomp ec89ba8590, 2026-12-19): KIT_MC2_RH_1_GATES_PASS. regrade 1/1 RELOCATION_MATCH with PASS (strict headers +
strict leaf); pk_all EQ 29 NOADDR 42 NEQ 0 (5 PK_DEBT copies object-identical to the landed emitters); vtgate2 1 object, 1 as recorded in
VT_ACCEPT; link 0 LNK2005/LNK1169; moves 1/1.

## The row
- 0x00F21880 ?Main@CRoth@CQ_ArenaScript@NScript@@EAEXXZ, 5364 B (incl. the two jump tables), RELOCATION_MATCH at the base flags
  (`/O2 /Oy /W3`), no lever, test PASS. Ego_r.pdb register_scripts.obj 0x00CF5970 + FableWin.pdb 0x03655C30; slot 1 of the entity vtable
  0x012F8F98 that the landed Alloc 0x00F14560 stores. Fourth of the 11 huge script Mains. Written fresh from the retail bytes on the
  shared headers (CQ_ArenaScript.h already carries CRoth and every parent member it reads), in the shape of the landed sibling
  CArenaCellDoorGuard::Main 0x00F17C70 (same TU, same SPEAK / hit-heal patterns).
- The one structural find: the FableWin donor opens the main loop with `xor ecx,ecx; je` round a `for (;;)` whose exit runs a trailing T
  check (0x03655FE8 / 0x03658457), i.e. the generated `if (false) {} else for (;; NewScriptFrame()) { ... } T;` (the same generator
  idiom as the pass 33 Haunted House candle loops). The folded constant arm is what makes c2 rate the loop colder, so the seh_hero
  ctor (0x007E72A0) and the later CTimer exits (0x00CD4470) stay calls as in retail. The donor shows no other constant test.
- Compiles to the match, 8: (a) first draft 5452 B; (b) the talk block's movie scope closed before the release, 5428 B, 64 lines off
  (seh_hero ctor expanded, CTimer exit pads warmer); (c) plain-inline CTimer operator= / GetTime, 5356 B (dropped); (d) `timer <= 0`
  through CTimer::operator<=, 5396 B (called, dropped); (e) declaration-only ~CScriptThing, no change; /d2inlT50..100 and /d2inlS6..12
  sweeps on b (no threshold fixes it; dropped); (f) `if (true)` round the cut scene, 5364 B, 68 off; (g) plus `else if (state != 2)`,
  41 off (both rejected: the donor has neither test); (h) the donor's `if (false) {} else` loop head on b: RELOCATION_MATCH.
- PK_DEBT (EXTRA_RULES 2026-11-24): ReleaseData, the pair dtor, _M_erase and clear of map<CCharString,STB> are object-identical to landed
  0x00D4A270's; the 30-byte ??_GCScriptGameResourceObjectMovieBase (the OUTOFLINE_DTOR spelling) to landed 0x00F17C70's. All checked with
  comdat_cmp against freshly compiled HEAD objects.
- VT_ACCEPT (logs/vt_00f21880.expected): slot 0 of ??_7CScriptGameResourceObjectMovieBase reads BAD only because its ??_G is the 30-byte
  debt copy above (main's 2026-12-19 ruling; the same copy the landed 0x00F17C70 TU emits).
- No header change.

## Names
- PDB spellings throughout (CRoth EarlyTalk / ChamTalk / HintNumber; CQ_ArenaScript ArenaState / GoldMultiplier / InHitCutsceneAlready /
  PlayerLeaving; MAS_* states; ESSG_WANDER_NEAR; HERO_ABILITY_HEAL_LIFE_SPELL). Locals WanderTimer, WanderState, seh_hero, mymap, say,
  movie, speech_movie, conversation are descriptive (FableWin BPREL records not read: llvm-pdbutil rejects the PDB). No NAME_FIXES.

## Landing
- Queue subject: `land: MC2_RH_1, Roth's arena-cell script gets its main loop, 1 row (missing-code kit MC2_RH_1)`
- Body: `Adds CQ_ArenaScript::CRoth::Main 0x00F21880 (Ego_r + FableWin): the Roth wimp cut scene with the round's gold line, the come-on wander once the arena opens, the pre/post-Cham chats and six hints, and the hit heal, RELOCATION_MATCH at the base flags with a passing test. The loop head is the generator's if (false) {} else for (;;) form the FableWin donor shows.`
