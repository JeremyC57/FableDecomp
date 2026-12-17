# P5C_NCM_1: three NCreatureMode scalar deleting destructors become Option S thin rows that bind their PDB ??_G / ??1 spellings, 3 rows, 6 tracker moves

First NCreatureMode unit kit (agent C, PLAN5 round 10, brief item 1: class units by size; the ??_G addresses were moved into lane C by the
coordinator, assign/c/PILOT_NCM_GDTORS.tsv, d90a442f18).

**Rows (3).** Each `??_G` row was a made-up free `__fastcall` stand-in (`?CModeX_scalar_deleting_destructor@@YIPAXPAUCModeX@@HI@Z`) calling
a second stand-in `?CModeX_dtor@@YIXPAUCModeX@@@Z`. Each becomes an Option S thin row (the 0x008E3700 CModeJackOfBladesFlash precedent:
`// Leaf: ??_G...` plus `#include "../src/compiled/..."` of a landed row of the same class whose TU stores the vptr and emits the 30-byte
??_G as a pick-any COMDAT). Proof: leafeq on the ??_G COMDAT with one callee pair (stand-in _dtor -> PDB ??1); OPTION_S.tsv names the parents.
- 0x00741370 `??_GCModeScreamerAggressive@NCreatureMode@@UAEPAXI@Z` (Ego_d carved set), parent the ??1 row 0x00741390; vftable 0x012681EC slot 0.
- 0x008AC4B0 `??_GCModeScreamerSuperAttack@NCreatureMode@@UAEPAXI@Z` (Ego_d carved set), parent the constructor row 0x008AC3F0 (its ??_G
  copy is comdat_cmp IDENTICAL to the ??1 row 0x008AC4D0's); vftable 0x01278338 slot 0.
- 0x008E3A00 `??_GCModeScorpionKingVulnerable@NCreatureMode@@UAEPAXI@Z` (Ego_r.pdb, egor_pdb_names.tsv), parent the ??1 row 0x008E3A20;
  vftable 0x0128582C slot 0.
Slot 0 of each vftable is the ??_G address in rebuild/manifest/rtti-vtables.tsv. The self-contained tests are unchanged.

**Basis note.** All three ??_G names are in one PDB name set (two Ego_d carved, one Ego_r), so DECISIONS.tsv carries an empty basis and
the kit adds no descriptive line. (Ego_r also lists ??_G for JackOfBladesFloat, IceTrollGroundSmashIcicleAssault, ScorpionKingTailPlunge
and OutOfActionBase, so those four take an empty basis too when their kit comes, not `compiler`.)

**Tables.** TABLE_CHANGES deletes the three stand-in `_dtor` pairs (no binder left) and adds the ??_G / ??1 pairs; SELF_SYMBOLS / RENAMED
respell the three selves.

**Moves (6).** 00741370 / 008AC4B0 / 008E3A00 agree_unverified -> agree_pdb; 00741390 / 008AC4D0 / 008E3A20 split_fixable -> agree_pdb.

**LEFT (NCreatureMode ??_G stand-ins).**
- JackOfBladesFloat 00740400, IceTroll 00743FC0, ScorpionKingTailPlunge 008E37A0: the only rows that emit their ??_G are the ??1 rows,
  whose stub constructors are NEQ pick-any copies of the ctor homes (00740340 / 00743BE0 / 008D81F0). That needs PK_DEBT lines or a ctor
  port, so they were not built.
- OutOfActionBase 0073DA30: the ??1 row 0x008D7580 inlines the dtor into its ??_G (leafeq fails).
- Shield / Heal / Speed / SitBase: a ctor row emits a 39-byte DIFFERENT ??_G (gate step 6b).
- JackOfBladesScream / ThunderLightningStorm / BriarRoseConcentrate / BriarRoseTeleportInvulnerable: no landed row emits the ??_G.

- Queue subject: `land: P5C_NCM_1, three NCreatureMode scalar deleting destructors become Option S thin rows binding their PDB ??_G / ??1 spellings, 3 rows, 6 tracker moves`
- Body: `PLAN5 lane C round 10, unit class:NCreatureMode. Rows 0x00741370 / 0x008AC4B0 / 0x008E3A00 drop their free __fastcall scalar_deleting_destructor / _dtor stand-ins and become Option S thin rows (0x008E3700 precedent) of 0x00741390 / 0x008AC3F0 / 0x008E3A20, whose TUs emit the 30-byte ??_G; leaf ??_GCModeX@NCreatureMode@@UAEPAXI@Z (Ego_d / Ego_r), leafeq with the stand-in -> PDB ??1 callee pair. Moves: 3 ??_G agree_unverified -> agree_pdb, 3 ??1 split_fixable -> agree_pdb.`
