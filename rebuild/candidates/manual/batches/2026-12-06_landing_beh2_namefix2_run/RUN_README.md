# runs/namefix2 (agent BEH2, 2026-12-06): BEH2's two NAME_FIXES as rename-only respells (coordinator round two, item 2)

land_scripted run dir, 3 rows, 2 units. Both are renames inside the row-local models (R522-7: namespace / parameter qualifiers only, no member, vfptr
or layout change); every leaf is raw-equal to HEAD.
- **0x008AC3C0** `??0CModeSitFloor@@QAE@PAVCThing@@ABVCCharString@@@Z` -> `??0CModeSitFloor@NCreatureMode@@QAE@AAVCThing@@ABVCCharString@@@Z`
  (Ego_r.pdb 0x008EA0E0 + FableWin.pdb 0x02A93D80). Its binders 0x008A8C60 and 0x009392A0 already bind the PDB spelling (no change). The object's
  vftable becomes `??_7CModeSitFloor@NCreatureMode@@6B@` (already in the table, witness 0x0093B1D0), so the global `??_7CModeSitFloor@@6B@` line is
  deleted: no landed object emits it any more.
- **0x008C7C00** `..@NCreatureMode@@QAE@PAVCThing@@0@Z` -> `??0CModeIceTrollGroundSmashIcicleAssault@NCreatureMode@@QAE@AAVCThing@@0@Z` (Ego_r.pdb
  0x008FF2E0 + FableWin.pdb 0x02A2C210), with its one binder **0x008C7600** CCreatureAction_IceTrollIcicleAssaultInto::Initialise (was the global
  `??0CModeIceTrollGroundSmashIcicleAssault@@QAE@PAVCThing@@0@Z`; the call passes the same pointers dereferenced). Table: 1 replace.
- The two ctor rows' `// Leaf:` lines were truncated prefixes at HEAD; they now carry the full new spelling.
- Tests unchanged (the HEAD tests pass against the new objects). No relabel, no descriptive line.

Definer note for the definer-link gate: 0x0093B1D0's object carries an inline (pick-any COMDAT) copy of the new SitFloor spelling (its row defines the
ctor in-class); 0x008AC3C0 now defines the same symbol out of line. No other landed object defines either new spelling (census mu2: the 116 landed rows that
name these classes, compiled at HEAD).
