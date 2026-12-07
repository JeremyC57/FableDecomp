# runs/uSG4 (agent BEH48, 2026-12-07): 13 CCombatSequence `??_G` rows from made-up `?ScalarDeletingDestructor@<C>@@` selves to the PDB `??_G` members (nf293 family) -- READY (independent)

13 rows, ACCEPT 13/13 strict headers + strict leaf, first attempt (RELOCATION_MATCH + HEAD's registered tests PASS; the tests are standalone `PASS_<addr>` printers).

| address | class | `??_G` name source | vftable | grade |
|---|---|---|---|---|
| 0x008B4BE0 | CCombatSequenceWhisperStrikeStrafeBack | Ego_d carved (one PDB) | 0x01279E9C | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B4C60 | CCombatSequenceWhisperTooCloseLeapBack | Ego_d carved (one PDB) | 0x01279EEC | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B4CE0 | CCombatSequenceWhisperBoast | Ego_d carved (one PDB) | 0x01279F3C | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B4D50 | CCombatSequenceWhisperSortYourselfOut | Ego_d carved (one PDB) | 0x01279F8C | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B4DD0 | CCombatSequenceWhisperStrafeAround | FableWin (one PDB) | 0x01279FDC | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B4E50 | CCombatSequenceWhisperIdles | FableWin (one PDB) | 0x0127A02C | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B4ED0 | CCombatSequenceJacksCombo | Ego_d carved (one PDB) | 0x0127A07C | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B4FD0 | CCombatSequenceUnblockableFacing | FableWin (one PDB) | 0x0127A11C | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B5050 | CCombatSequenceNonInterruptable2StrikeCombo | Ego_d carved (one PDB) | 0x0127A16C | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B50E0 | CCombatSequence_BattleCharge | Ego_d carved (one PDB) | 0x0127A1BC | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B5190 | CCombatSequence_WillLightning | FableWin (one PDB) | 0x0127A20C | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B5250 | CCombatSequence_WillEnflame | FableWin (one PDB) | 0x0127A25C | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B5310 | CCombatSequence_WillForcePush | Ego_d carved (one PDB) | 0x0127A2B4 | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |

- The BEH46 uDG form (row 0x008B5480). Each sequence header gets a new `_INLINE_CTOR` opt-in in its generated VIRTUAL_MODEL class:
  FableWin ??0<C>@@QAE@AAVCThingCreatureBase@@0@Z (one PDB) defined `: CCombatSequenceBase(creature, target) { }`. Retail evidence (tools/vstores.py,
  .text scan): each class's vftable is stored exactly twice, in the COMDAT ctor copy 0x008B3xxx-0x008B53xx and in its CreateSeq allocator 0x008B55xx-0x008B63xx,
  both right after a call to the CCombatSequenceBase ctor 0x008B0AB0, with no member stores (this includes the three 0x2C classes). The row's unnamed-namespace
  helper `new`s the class, so the TU emits the vtable and the `??_G` the compiler generates (the implicit dtor expands to ??1CCombatSequenceBase@@UAE@XZ 0x008B0A60, bound).
- Triage (agentBEH48/triage/tri60.tsv): every slot of each emitted vftable is already PDB-spelled. vtgate2 GATE2 OK 13/13 (19 / 20 slots, slot 0 `??_E` bytes EQ).
- Headers: 13 CHANGED (one sequence header per row, add-only; unpinned asserts that moved are pinned at their old lines), hdrcheck2 every macro =same;
  includer proof see logs. None is in BRIEF_DEF39.md's set.
- TABLE_CHANGES: none. No table line names these selves; they are vftable slot 0 only. The made-up `?Dtor@<C>@@QAEXXZ` callee spellings were never table lines (reloc_bindings has none).
- pk_all NEQ=0; land_check pre (no-claim): PASS pre.
- EXPECTED_MOVES: 13 addresses rtti_identified -> agree_pdb.
- After landing, the derived `??_E` slot lines see PDB `??_G` selves (no slot-0 CONFLICT).
