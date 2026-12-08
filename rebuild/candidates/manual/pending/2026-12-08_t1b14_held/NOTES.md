# Agent T1B14 notes (2026-12-08)

## Count
10 rows classified. 1 matched and landed (b1 0x0052AD00). 9 held: compile_order 1 (0x00EEA240, per-site caveat), frame 2 (0x00E8D2D0, 0x00D767F0), source 5
(0x00D27D20, 0x00E200B0, 0x0062D190, 0x0062CBB0, 0x00985A60), undecided 1 (0x00986830 mod/ref). CLASSIFY.tsv has one line per row.

## Tools
- binl/binlf2.py = T1B13 binlf.py + per-site ordinals: cfg {"func":"","force":[prefix..],"idx":{prefix:[global ordinals]}} (ordinal = count of
  that prefix's decisions reaching c2 0x1078CFCA over the whole TU; an.py prints them as F<ord>). binl/trf.sh <src> <tag> <func> runs it (16 s).
- c2 facts (c2.dll 3077 disassembly): the running total [0x10882B5C] is reset per function to the caller's own IL size (0x107724FC) and the share
  limit is max(1000, 2*own size) (0x10772501): both are per function, not TU-cumulative. Budget accept: total <= 35000 and (size <= share or size <= 40).

## 0x00D27D20 DoTheCoolEffects -> source (frequency / shape)
- Plain (T1B13 plainT) 4107 v 4683: retail expands all 10 ~CScriptThing at the loop-head return site (rotated loop, block d288bf), ours calls.
- Force ~CScriptThing at the loop-head site only (ordinals 1-10): 4752, one site off: the CreateEffect("TELEPORTER1") temporary (heuristic
  accept in ours, called in retail). Forcing cannot turn an accept into a call, so no budget-path set reaches retail (all-sites = 6296, T1B13).
- held.cpp (loop-head do { TE } while (0)) on the heuristic path alone: 4683, call sequence EQ, 36 slot pairs: the split is site frequency.
- Also tried (plain): `while (!IsActiveThreadTerminating()) { ... }` as the main loop (w1.cpp): 4107, same as plain. Logged failed shape.

## 0x00E8D2D0 GhostGrannyHints -> frame
- T1B12 template (head.inc + vv_x_Greturn.inc = src/e8d2d0/g.cpp): 3275 EQ size, cs 0, 27 slot pairs. binl: 31 decisions, all H (4 `?` forceinline).
- Forced ~CWideScreenMagicPauseEntities (e8f1) or all other accepted callees (e8f2): identical bytes, 27 pairs. Forced rejected STB ctor + map dtor
  (e8f3): 3391, cs 44. The frame does not depend on the inline path.

## 0x00D767F0 DoConversations -> frame
- v7 (T1B12): 2884 EQ, 8 slot pairs, cs EQ apart from one unbound name. Forced GetDataString (d7g) and ~CScriptThing at its three accepted sites
  (ordinals 6, 7, 24: d7d): identical bytes, 8 pairs. With T1B13's all / accepted sets (4140) no force reaches retail.

## 0x0052AD00 CThingMarker::Alloc -> matched (b1)
- `return new (false) CThingMarker;` with the landed 0x0083D460 opt-in set + FABLE_RETAIL_CTHINGMARKER: EQ 69, strict RELOCATION_MATCH PASS.
  The "full CThing virtual model" hold is obsolete. 4 NEQ vtable-reached copies = the Create object's copies (symeq), 2026-11-21 case.

## 0x00E200B0 WatchForTraderDead -> source
- Retail layout: killed branch first (two TE exits + Remove/flag), then `!IsAlive()` branch (TE result discarded, ~CScriptThing called).
  q.cpp spells that (203 B). binl: 6 ~CScriptThing decisions, all H rejects. Budget path forced: share 953 -> 203, every site accepted
  (329); per-site sets 345 / 325 (and on T1B1's p.cpp 279 / 332 / 320). No force gives retail's 3 expanded + 1 called.
- Plain shapes (logged): v1 FOR guard on the while 264 (main exit expanded, killed TEs called); v2 else-if 203; v3 v1+v2 264; v4 extra TE
  214; v5 for(;;){TE return} 203; v6 break after TraderKilled 266.

## 0x00EEA240 FollowThread -> compile_order (held for object mode; per-site caveat)
- Today's headers: T1B3 v1 = 318 (T1B3 measured 270). binl: STB dtor 1 site H reject; ~CScriptThing 3 sites (ord 1, 2 rejected, 3 accepted).
- All dtors forced: 395. STB dtor forced alone: v1 371, cs 7 (STB expanded as retail; ~CScriptThing expanded at the else end, called at the
  follow exit = retail's opposite); v2 / v4 / g2 / g4 (explicit return, for(;;), FOR guards) 316 (every ~CScriptThing exit called); g1 371.
- So the STB split fits compile order, the ~CScriptThing split does not (budget expands all exits). Held as undecided.

## One-register / layout rows (all decisions heuristic accepts; the budget path leaves them or worsens them)
- 0x0062D190 (493 v 492): force all 45 / IsZTargetable+IsDead+GetPlayerNumber: unchanged (NGlobalConsole overlay from T1B3 held/). -> source.
- 0x0062CBB0 (671 v 673): GetPhysicsTC forced: unchanged; all accepts: 674 (raw-IL STL). -> source.
- 0x00985A60 (752 = 752, layout): all accepts forced: 269 differing lines v 206. -> source.
- 0x00986830 (730 v 733, the reload after LowerBound): GetCreature x14 / all accepts forced: unchanged. The hook cannot test c2's
  callee mod/ref summary; T1B3's body-less LowerBound probe gives the reload: possibly compile order through another c2 path. -> undecided.

## Follow-up oracles (advisor review)
- 0x00EEA240: STB dtor forced + ~CScriptThing forced at ordinal 2 only (the follow exit; decision right after the STB one): T1B3 v2 and v4
  plain drafts EQ 384, cs 0, 0 slot pairs (binl/eatv2, eatv4). ~CScriptThing at all sites = 395. HELD, R-T1B14-2.
- 0x00E200B0: q {1,2,3,6} 350, {1,2,3,5} 345 (retail-shaped sets): no match. Stays source.
