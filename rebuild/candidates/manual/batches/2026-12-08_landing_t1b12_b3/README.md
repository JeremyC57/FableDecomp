# Landing t1b12_b3 (2026-12-08): 0x00D45DD0 NScript::CQ_GuildTrainingScript::RunTutorials

Agent T1B12 (brief `pending/2026-12-06_alloc_factories/BRIEF_T1B12.md`), coordinator account A. Agent README: AGENT_README.md.

## The row
- New row, 14610 bytes. It grades RELOCATION_MATCH + test PASS under strict headers and strict leaf.
- Generated-script C++ over the shared headers (CLevelScriptBase<CQ_SunnyvaleMasterData>, CQ_GuildTrainingScript, handle / movie / cast map,
  CWideScreenMagicPauseEntities, CTimer).
- Inline devices (owner's inline-budget decision of 2026-11-08), each with an `// Inline-budget:` marker in the row:
  - the existing per-TU opt-in FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR (without it: NEQ at +0x2af7);
  - FABLE_FORCEINLINE CTimer::operator= / GetTime, as in the landed 0x00E83D50 / 0x00F1CCE0 (plain inline: 14530 B, logged).

## Header (one add-only opt-in)
- engine/CQ_GuildTrainingScript.h: FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_RUNTUTORIALS declares RunSaveXPCutscene 0x00D496F0, RunSaveXPCutscene2
  0x00D49A20 and RunCeremonyCutscene 0x00D49D50 (Ego_r.pdb + FableWin.pdb `?<Name>@CQ_GuildTrainingScript@NScript@@QAEXXZ`). Those three are
  landed rows (agree_pdb).
- The 7 added lines moved 10 FABLE_STATIC_ASSERTs. The coordinator pinned them with `lane_merge/pin_asserts.py` (GOTCHAS landing fz).
- ppid against the old header: the 17 landed includers are identical; the only difference is the new row (logs/PPID.txt). HEADERS_TOUCHED.txt.

## Landing (batch_template)
- vland: 1 win; objcheck9 0 bad.
- reloc_bindings: 3 adds by vland (the three cutscene callees, witness 0x00D45DD0, each the callee's own self spelling); 0 deleted, 0 respelt.
- Tracker: exactly one move, 0x00D45DD0 agree_pdb unlanded -> landed.
- Multi-target lines: 21 -> 21.

## Pick-any
- pk_all 12 EQ / 1 NEQ / 22 NOADDR.
- The NEQ is `?ReleaseData@?$CCountedPointer@VCScriptGameResourceObjectScriptedThingBase@@@@QAEXXZ` 0x007E70E0. It is not leaf-referenced, is
  bound at HEAD, and is symeq 0cdfd1dc51da to the landed 0x00D6D670 / 0x00D8BCD0 copies: the 2026-11-21 case. It is booked in
  `naming/T3_PORT_QUEUE.tsv` (tag t1b12_b3; T3_PROPOSED.tsv here).
- `??_GCScriptThing` is EQ and symeq c147841e7212 to the landed 0x00D20A40 (logs/SYMEQ.txt).
- vtgate2 BAD on `??_7CScriptThing` only: the same 15 slots the landed 0x00D20A40 object shows. It predates this row.
