# MC2_HH_1: CV_HauntedHouseScript::Main 0x00E93EB0

Gate (origin/FullDecomp 6b77883a9f, 2026-12-19): KIT_MC2_HH_1_GATES_PASS. regrade 1/1 RELOCATION_MATCH with PASS (strict headers +
strict leaf); pk_all EQ 12 NOADDR 22 NEQ 0 (no PK_DEBT); vtgate2 1 object OK (no VT_ACCEPT); link 0 LNK2005/LNK1169; moves 1/1.

## The row
- 0x00E93EB0 ?Main@CV_HauntedHouseScript@NScript@@UAEXXZ, 5321 B, RELOCATION_MATCH at `/O2 /Oy /W3 /d2inlT73`, test PASS (linked with the row object).
  Ego_r.pdb register_scripts.obj 0x00EFA350 + FableWin.pdb 0x03A1DB10; slot 2 of the script vtable 0x012ECB94. Third of the 11 huge script Mains.
- Source: the Codex pass 33 owner-check `owner-checks/haunt63/selected/00e93eb0.cpp` and its test, as main ruled; only the comment header
  changed (line 2 is now the Inline-budget line; identity lines added). The body is the class-inline Main of engine/CV_HauntedHouseScript.h
  (opt-in FABLE_RETAIL_HAUNTED_MAIN_PASS33, FableWin fInlSpec), already on origin with the pass 33 header patch (76806299f3); the row source
  emits it through the anonymous-namespace qualified call (the landed "Fidelity: scaffolding" idiom, 1,197 rows).
- The callers' respells the candidate asks to apply with it (00CB7E50 AddSpawnedFunction, 00CB8D10 DeleteData, 00CD1FB1 vector subscript,
  00E95390 binding ctor, 00CB7940 IsActiveThreadTerminating) are all already landed on origin under those leaves, so the kit adds the row only.
- Compiles: 1 (the candidate matched as delivered). Its own control set: default threshold 5,221 B; /d2inlT72 5,157 B; plain subscript
  everywhere 5,305 B; inline_depth(0) subscript 5,333 B.

## Names
- PDB spellings throughout; the locals are the pass 33 names (DoneThisBefore, FXBarrier, Forcefield1/2, Candles, CellarDoor, LockableDoor).
  No NAME_FIXES.

## Landing
- Queue subject: `land: MC2_HH_1, the Haunted House level script gets its main loop, 1 row (missing-code kit MC2_HH_1)`
- Body: `Adds CV_HauntedHouseScript::Main 0x00E93EB0 (Ego_r + FableWin), the Codex pass 33 haunt63 selection: the cellar barrier effects, the unlit candles and locked doors while the Haunted House is loaded, and the four entity bindings once the trader escort completes, RELOCATION_MATCH at /d2inlT73 with a passing test. The body is the class-inline Main the pass 33 header patch already landed.`
