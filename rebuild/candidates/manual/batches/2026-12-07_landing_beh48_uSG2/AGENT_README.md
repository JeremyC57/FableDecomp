# runs/uSG2 (agent BEH48, 2026-12-07): 14 CCombatSequence `??_G` rows from made-up `?ScalarDeletingDestructor@<C>@@` selves to the PDB `??_G` members (nf293 family) -- READY (independent)

14 rows, ACCEPT 14/14 strict headers + strict leaf, first attempt (RELOCATION_MATCH + HEAD's registered tests PASS; the tests are standalone `PASS_<addr>` printers).

| address | class | `??_G` name source | vftable | grade |
|---|---|---|---|---|
| 0x008B3BC0 | CCombatSequence_BanditKingBackOff | FableWin (one PDB) | 0x0127949C | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B3C40 | CCombatSequence_BanditKingSpinAround | Ego_d carved (one PDB) | 0x012794EC | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B3CC0 | CCombatSequence_FodderMainAttack | FableWin (one PDB) | 0x0127953C | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B3D40 | CCombatSequence_FodderUnblockableMainAttack | FableWin (one PDB) | 0x0127958C | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B3DC0 | CCombatSequence_FodderSecondaryAttack | Ego_d carved (one PDB) | 0x012795DC | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B3E60 | CCombatSequence_FodderCombatIdle | FableWin (one PDB) | 0x0127962C | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B3F10 | CCombatSequence_ScorpionLungeAttack | FableWin (one PDB) | 0x0127967C | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B4030 | CCombatSequence_TrollDoubleSwipe | FableWin (one PDB) | 0x0127971C | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B40B0 | CCombatSequence_TrollDoubleSwipeNonMelee | Ego_d carved (one PDB) | 0x0127976C | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B4140 | CCombatSequence_TrollOpeningGroundPound | Ego_d carved (one PDB) | 0x012797BC | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B41C0 | CCombatSequence_TrollProjectileAttack | Ego_d carved (one PDB) | 0x0127980C | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B4230 | CCombatSequence_TrollBurrowPursue | FableWin (one PDB) | 0x0127985C | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B42A0 | CCombatSequence_TrollBurrowPursueNoZone | Ego_d carved (one PDB) | 0x012798AC | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |
| 0x008B4310 | CCombatSequence_TrollRockPursue | Ego_d carved (one PDB) | 0x012798FC | RELOCATION_MATCH + test PASS (strict leaf, strict headers) |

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
