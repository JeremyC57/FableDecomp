# runs/uSG1 (agent BEH48, 2026-12-07): 14 CCombatSequence `??_G` rows from made-up `?ScalarDeletingDestructor@<C>@@` selves to the PDB `??_G` members (nf293 family) -- READY (independent)

14 rows, ACCEPT 14/14 strict headers + strict leaf, first attempt (RELOCATION_MATCH + HEAD's registered tests PASS; the tests are standalone `PASS_<addr>` printers).

| address | class | `??_G` name source | vftable | grade |
|---|---|---|---|---|
| 0x008B3500 | CCombatSequence_GenericRangedAttack | Ego_d carved (one PDB) | 0x0127903C | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B3570 | CCombatSequence_GenericLeader | FableWin (one PDB) | 0x0127908C | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B35F0 | CCombatSequence_BanditUnblockableAttack | Ego_d carved (one PDB) | 0x012790DC | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B3660 | CCombatSequence_NonInterruptableBoxStrafe | FableWin (one PDB) | 0x0127912C | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B36D0 | CCombatSequence_BanditAdvanceFar | Ego_d carved (one PDB) | 0x0127917C | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B3750 | CCombatSequence_BanditAttackFar | FableWin (one PDB) | 0x012791CC | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B37D0 | CCombatSequence_BanditAttackMiddle | Ego_d carved (one PDB) | 0x0127921C | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B3850 | CCombatSequence_BanditAttackSide | Ego_d carved (one PDB) | 0x0127926C | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B38D0 | CCombatSequence_BanditAttackNear | FableWin (one PDB) | 0x012792BC | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B3940 | CCombatSequence_BanditIdleNear | FableWin (one PDB) | 0x0127930C | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B39B0 | CCombatSequence_BanditIdleMiddle | FableWin (one PDB) | 0x0127935C | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B3A30 | CCombatSequence_BanditBoast | Ego_d carved (one PDB) | 0x012793AC | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B3AC0 | CCombatSequence_BanditKingAttack | Ego_d carved (one PDB) | 0x012793FC | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B3B40 | CCombatSequence_BanditKingAdvance | Ego_d carved (one PDB) | 0x0127944C | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |

- The BEH46 uDG form (row 0x008B5480). Each sequence header gets a new `_INLINE_CTOR` opt-in in its generated VIRTUAL_MODEL class:
  FableWin ??0<C>@@QAE@AAVCThingCreatureBase@@0@Z (one PDB) defined `: CCombatSequenceBase(creature, target) { }`. Retail evidence (tools/vstores.py,
  .text scan): each class's vftable is stored exactly twice, in the COMDAT ctor copy 0x008B3xxx-0x008B53xx and in its CreateSeq allocator 0x008B55xx-0x008B63xx,
  both right after a call to the CCombatSequenceBase ctor 0x008B0AB0, with no member stores (this includes the three 0x2C classes). The row's unnamed-namespace
  helper `new`s the class, so the TU emits the vtable and the `??_G` the compiler generates (the implicit dtor expands to ??1CCombatSequenceBase@@UAE@XZ 0x008B0A60, bound).
- Triage (agentBEH48/triage/tri60.tsv): every slot of each emitted vftable is already PDB-spelled. vtgate2 GATE2 OK 14/14 (19 / 20 slots, slot 0 `??_E` bytes EQ).
- Headers: 14 CHANGED (one sequence header per row, add-only; unpinned asserts that moved are pinned at their old lines), hdrcheck2 every macro =same;
  includer proof see logs. None is in BRIEF_DEF39.md's set.
- TABLE_CHANGES: none. No table line names these selves; they are vftable slot 0 only. The made-up `?Dtor@<C>@@QAEXXZ` callee spellings were never table lines (reloc_bindings has none).
- pk_all NEQ=0; land_check pre (no-claim): PASS pre.
- EXPECTED_MOVES: 14 addresses rtti_identified -> agree_pdb.
- After landing, the derived `??_E` slot lines see PDB `??_G` selves (no slot-0 CONFLICT).
