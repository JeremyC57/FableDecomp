# runs/sheatheG (agent DEF10, 2026-12-06): 0x006A08F0 ??_GCCreatureAction_SheatheItemToInventory as one unit with its owners (DEF9 landing ruling 5)

land_scripted run dir, 3 rows (UNITS.tsv: one unit keyed by the owner 0x0069FFD0, lands whole), worktree wt_DEF10 8e8b1d0314. Supersedes DEF9's runs/sheatheG.

| row | change | grade (strict headers + strict leaf) |
|---|---|---|
| 0x0069EF80 ??0 (CCharString form) | owner TU gains an anonymous-namespace `DestroyOne` (destroy by name: the landed 0x0048C950 emitter form) | RELOCATION_MATCH PASS, self unchanged |
| 0x0069FFD0 ??0 (followUp form) | same; it is the Option S owner of 0x006A08F0 | RELOCATION_MATCH PASS, self unchanged |
| 0x006A08F0 ??_G | thin row (kind `S`) including 0x0069FFD0, no emitter of its own; self = Ego_d ??_GCCreatureAction_SheatheItemToInventory@@UAEPAXI@Z (one PDB set: proven) | RELOCATION_MATCH PASS |

- **Why (ruling 5 / NF532-4):** both owners store vftable 0x0125C83C, so each emits the slot-0 ??_G as a pick-any COMDAT. At HEAD that copy is
  43 bytes (calls ~CCountedPointer out of line) and would read NEQ at 0x006A08F0 once the name is bound. VC7.1 inlines the counted-pointer
  release into the ??_G (retail's 96 bytes) only when the implicit ??1 is also instantiated in the TU. evidence/COMDAT_G.txt (symeq.py, redone per the coordinator note): the HEAD owners'
  copy (14 insns) v the new owners' and the thin row's (27 insns, one hash: the RELOCATION_MATCH copy). Other landed TUs (source reading,
  not an object scan): every landed source naming the class's ctor / virtual dtor (10 files) was read; besides the two owners only the copy
  ctor 0x006A0C50 defines a ctor, over a local model whose vtable has one `v00` slot and no virtual dtor (no ??_G of this name), and the
  others (0x0069F060 / 0x0069F090 / 0x0069F0C0 derived ctors, 0x0062B7C0, Clone 0x006A0C20, 0x0072CD00 / 0x0072CE20) only declare it, so
  no other TU stores vftable 0x0125C83C (retail: the derived ctors call 0x0069EF80 and store their own vftables).
- **Grading note:** the thin row includes `../src/compiled/.../_0069ffd0.cpp`; the new grade ran with FABLE_ROOT = a symlink sandbox of the
  worktree carrying the two new owner rows (gen/mksbx.py), as land_scripted's step 3 will see the landed tree (all rows copied first).
- **Checks:** pk_all 0 NEQ HEAD / new on all three; relsym 0 problems; vtgate 3 objects x 1 vftable, 70 slots, 0 unbound. No header edited.
  Includers of the owner files: none besides 0x006A08F0 (grep `_0069ffd0.cpp` / `_0069ef80.cpp` in rebuild/src, rebuild/tests).
- **Names / tables:** relabel.tsv (catalog `scalar_deleting_destructor' with underscores -> `scalar deleting destructor', precedent 0x0062E0B0;
  standin_leaf reads the underscore form as another function). No table change. Tracker (EXPECTED_MOVES.tsv, measured): 0x006A08F0
  rtti_identified -> agree_pdb; the owners do not move.
- **T3:** route4-identity 0x006A08F0 (the queue's only mention of the address) is this identity fix: `--release-t3 route4-identity`.
- **R522-7:** 0x006A08F0 PORT (a local pair model replaced by the shared header via the owner); 0x0069EF80 / 0x0069FFD0 neither rename nor
  port (self, model and header unchanged; one emitter added).
- **Tests:** HEAD's, unchanged (the ??_G test and both ctor tests PASS under the new rows).
