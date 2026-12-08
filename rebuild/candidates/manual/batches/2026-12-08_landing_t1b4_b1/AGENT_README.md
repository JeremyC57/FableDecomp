# T1B4 batch b1: 0x0062B8E0 CWorld::EAControlledCreatureUnsheatheMeleeWeapon (lands AFTER run p4379a0)
- 1 row, RELOCATION_MATCH + test PASS, strict headers + strict leaf, `// Flags: /GS`, graded on run p4379a0's HEADERS overlay
  (`FABLE_HDR_OVERLAY=$A/runs/p4379a0/HEADERS`). Oracle: `python3 $T/chunk_pool/oracle_from_exe.py rows.tsv T1B4_b1`.
- Form: the landed sibling 0x0062BB70 (EAControlledCreatureUnsheatheRangedWeapon) with the event byte (inline GetUBYTE `== 1`), the melee
  weapon (CTCInventoryWeapons ACTIVEMELEE opt-in, existing), CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().OnEventUnsheatheWeapon() and
  RemoveMode(PLAYER_MODE_USE_PROJECTILE_WEAPON). Existing opt-ins only, plus p4379a0's CPlayerGui.h declaration.
- vland WARN RELOC_NAME on 0x004379A0 (catalog label `_global::Forward_OnEventAttack_via0x1e8_004379a0`): run p4379a0's relabel clears it.
- relsym (logs/RELSYM.txt): every target bound to a PDB spelling except 0x004379A0, bound by this batch's TABLE_CHANGES add (the self of run
  p4379a0). No reloc_bindings line deleted or respelt.
- COMDAT copies (pick-any, logs/pk_0062b8e0.tsv): 4 EQ, 0 NEQ, 25 NOADDR.
