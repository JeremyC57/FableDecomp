# MC3_NAMEFIX_1: three rows whose callers bind stand-in spellings (missing-code kit)

Landed callers reference these three functions, but no manifest line held them. Each now has a row and a byte-matching source under its
PDB spelling. The callers still bind stand-in spellings that nothing defines; NAME_FIXES.tsv lists one respell per caller for the
link-first agents. This is the same handling as MC2_WP_1's InitWindow.

| Address | Row | Grade | Caller (stand-in binder) |
|---|---|---|---|
| 0x009A5260 | CSystemManager::DefaultErrorFunc (3 B, private static `__fastcall`) | MATCH | Initialise 0x009A6610 |
| 0x00D16AF0 | NScript::CQ_BountyHuntScript::WatchForDeputy2Killed (184 B) | RELOCATION_MATCH | CBH_GangDeputy2::Init 0x00D169E0 |
| 0x00E1F520 | NScript::CQR_EscortTraderScript::WatchForBanditDead (183 B) | RELOCATION_MATCH | CAttackingBandit::Init 0x00E1F3E0 |

## Names
- Ego_r.pdb and FableWin.pdb both name all three, with these exact spellings:
  - `?DefaultErrorFunc@CSystemManager@@CI_NW4ESystemCode@@@Z`
  - `?WatchForDeputy2Killed@CQ_BountyHuntScript@NScript@@QAEXVCScriptThing@@@Z`
  - `?WatchForBanditDead@CQR_EscortTraderScript@NScript@@QAEXVCScriptThing@@@Z`

## Headers
- engine/CSystemManager.h gets a guarded add-only opt-in, `FABLE_RETAIL_CSYSTEMMANAGER_DEFAULTERRORFUNC`. It declares the private static
  member only, with no layout change.
- engine/CQ_BountyHuntScript.h already declares WatchForDeputy2Killed under FABLE_RETAIL_ENTITY_INIT_WATCHERS_PASS33.
- engine/NScript_CQR_EscortTraderScript.h declares WatchForBanditDead unconditionally.

## Shape
- Both watch threads have the shape of the landed WatchForDecapitation 0x00D16FD0:
  - loop on `!thing.MsgIsKilledBy("")`, yielding a frame each time, and return if the thread is terminating;
  - after the loop, unless terminating, set Deputy2Killed (+0x51) or increment BanditKillCount (+0x58).
- No inline lever is needed. Retail's inline ~CScriptThing on the early return and the out-of-line 0x004AA840 at the normal exit both
  come out by default.

## NAME_FIXES.tsv
- One line per stand-in binder: 0x009A6610, 0x00D169E0 and 0x00E1F3E0.
- Each caller models its class or the CScriptThing parameter locally, so respelling it is a retype. It is left to the link-first agents.

## Gate notes
- Tracker: 3 expected moves, agree_unverified -> split_fixable (EXPECTED_MOVES.tsv). Each is the stand-in binder's second spelling, and it
  clears when the caller is respelled.

## Landing
- Queue subject: `land: MC3_NAMEFIX_1, CSystemManager::DefaultErrorFunc and the WatchForDeputy2Killed / WatchForBanditDead watch threads get manifest rows and byte-matching sources, 3 rows (missing-code kit MC3_NAMEFIX_1)`
- Body: `Initialise, CBH_GangDeputy2::Init and CAttackingBandit::Init reference these three functions under stand-in spellings that nothing defines. The new rows use the Ego_r / FableWin spellings (DefaultErrorFunc MATCH; both watch threads RELOCATION_MATCH in the WatchForDecapitation shape; tests PASS). One guarded add-only opt-in in engine/CSystemManager.h. NAME_FIXES.tsv carries the three caller respells for link-first; 3 tracker moves to split_fixable until then.`
