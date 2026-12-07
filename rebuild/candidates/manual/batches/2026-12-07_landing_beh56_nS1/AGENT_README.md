# BEH56 run nS1: 4 new tier-1 rows, level-script Alloc with an out-of-line constructor (batch form + run files)
| address | self (= the bound spelling, witness 00cd52d0 RegisterScripts) | ctor called | header |
|---|---|---|---|
| 0x00DD1EF0 | ?Alloc@CQ_OrchardFarmRaidScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (Ego_r + FableWin) | 0x00DCC040 | CQ_OrchardFarmRaidScript.h add-only `_CTOR_DECL` (ctor, Ego_r + FableWin) |
| 0x00E24C30 | ?Alloc@CQR_EscortTraderScript@NScript@@... (Ego_r + FableWin) | 0x00E1DB00 | unchanged (declares Alloc + ctor) |
| 0x00ED0E00 | ?Alloc@CV_SickChildScript@NScript@@... (Ego_r + FableWin) | 0x00EC53C0 (ctor FableWin, one PDB) | unchanged |
| 0x00EE8BE0 | ?Alloc@CCS_OakValeRevisitedScript@NScript@@... (Ego_r + FableWin) | 0x00EE8100 | unchanged |
- Form: these headers already declare `static CScriptBase* FABLE_FASTCALL Alloc(...)` out of line at class level, so the row defines Alloc out of
  line (`return new X(data, game);`), not the in-class nf88 COMDAT (an in-class body would redeclare it). Census: no landed source / test defines
  or names these Allocs (grep), so no LNK2005 (R52-1). Preamble = a landed includer's opt-ins. Tests: self-contained (mkscript form).
- Gates: strict headers + strict leaf RELOCATION_MATCH + PASS 4 / 4 (logs/vland_strict.log); vtgate2 GATE2 OK; pk_all 0 NEQ (no gained copy);
  relocation symbols (logs/relocs.txt): operator new 0x00BFEA1A (landed) and each PDB ctor, which equals the landed ctor row's own `// Leaf:`
  and has no binding line yet -> 4 TABLE_CHANGES add lines (no second spelling, no multi-target: trksim multi-target 22 -> 22).
  hdrcheck2 CHANGED CQ_OrchardFarmRaidScript.h default =same (no other macro DIFF); includer proof 13 / 13 SAME.
  Witness stage (witsim with the 4 build_candidates entries + catalog lines simulated): 4 / 4 table lines reproduced, 0 of 4 rows miss a pair,
  control 0 NOT_REPRODUCED. Tracker: no move (new rows; the selves are already bound).
- land_check pre: the stock run stops at the claim line; the no-claim copy stops at "stale: no orig/" (new rows, the pP3 precedent: batch form).
