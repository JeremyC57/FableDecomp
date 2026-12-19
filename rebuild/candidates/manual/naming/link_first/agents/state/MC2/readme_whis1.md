# MC2_WHIS_1: NScript::CQ_HobbeToothContestScript::CheckToSeeIfWhisperHit 0x00D9D650

Gated KIT_MC2_WHIS_1_GATES_PASS on origin/FullDecomp 149050122d (logs/land_check.log): regrade 1/1, pk_all NEQ 0, 0 LNK2005, moves 1 expected 1.

- New row 0x00D9D650 CheckToSeeIfWhisperHit(CScriptThing): 667 B, RELOCATION_MATCH, test PASS.
  - Identity: both Ego_r.pdb and FableWin.pdb hold ?CheckToSeeIfWhisperHit@CQ_HobbeToothContestScript@NScript@@QAEXVCScriptThing@@@Z. CQ_HobbeToothWhisper::Init 0x00D9D4F0 spawns it.
- Shared headers: engine/CScriptThing.h, engine/CQ_HobbeToothContestScript.h and engine/CGameScriptInterfaceBase.h.
- Inline forwarders defined after the include:
  - IsAlive and the destructor.
  - MsgIsHitBy, MsgIsHitByAnySpecialAbilityFrom and MsgIsHitBySpecialAbilityFrom, each in the shape of its landed self row (0x004AAB30 / 0x004AAD40 / 0x004AAD20), so the pick-any COMDATs are EQ.
- Lever: the hit branch's terminate return sits under `#pragma inline_depth(0)`. That is the one site where retail calls ~CScriptThing 0x004AA840; the other exits expand it.
  - This is the lever WatchForContactDeath 0x00F09830 uses.
  - The loop is `for (;;) { if (IsActiveThreadTerminating()) return; ... }`. The `while (!terminating)` spelling only reorders the expanded destructor tails.
- Tracker: 00d9d650 agree_unverified -> split_fixable.
  - Cause: the landed CQ_HobbeToothWhisper::Init 0x00D9D4F0 still binds its CScriptThingRuntime stand-in spelling (NAME_FIXES.tsv).
  - Porting Init onto engine/CScriptThing.h clears it. That port is not in this kit; it is the same case as 0x00F09830 / Init 0x00F09640.

## Landing
- Queue subject: `land: MC2_WHIS_1, Hobbe tooth contest's Whisper hit watcher gets its body, 1 row (missing-code kit MC2_WHIS_1)`
- Body: `Adds NScript::CQ_HobbeToothContestScript::CheckToSeeIfWhisperHit 0x00D9D650 (both PDBs), RELOCATION_MATCH with a passing test, on the shared script headers. The hit-branch return uses the inline_depth lever of the landed WatchForContactDeath. Move agree_unverified -> split_fixable until the landed Init 0x00D9D4F0 drops its CScriptThingRuntime stand-in (NAME_FIXES.tsv).`
