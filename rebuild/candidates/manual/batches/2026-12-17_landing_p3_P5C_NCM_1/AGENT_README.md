# P5C_NCM_1: two NCreatureMode scalar deleting destructors become Option S thin rows that bind their PDB ??_G / ??1 spellings, and FrameUpdate binds NCreatureMode::IsAvailableForHeroSprint, 3 rows, 5 tracker moves

First NCreatureMode unit kit (agent C, PLAN5 round 10, brief item 1: class units by size; the ??_G addresses were moved into lane C by the
coordinator, assign/c/PILOT_NCM_GDTORS.tsv, d90a442f18).

**Rows (3).** Two `??_G` rows were made-up free `__fastcall` stand-ins (`?CModeX_scalar_deleting_destructor@@YIPAXPAUCModeX@@HI@Z`)
calling a second stand-in `?CModeX_dtor@@YIXPAUCModeX@@@Z`. Each becomes an Option S thin row, following the 0x008E3700 CModeJackOfBladesFlash
precedent: `// Leaf: ??_G...` plus an `#include "../src/compiled/..."` of a landed row of the same class whose TU stores the vptr and emits the
30-byte ??_G as a pick-any COMDAT. Proof: leafeq on the ??_G COMDAT with one callee pair (stand-in _dtor -> PDB ??1). OPTION_S.tsv names the parents.
- 0x00741370 `??_GCModeScreamerAggressive@NCreatureMode@@UAEPAXI@Z` (Ego_d carved set); parent is the ??1 row 0x00741390; vftable 0x012681EC slot 0.
- 0x008AC4B0 `??_GCModeScreamerSuperAttack@NCreatureMode@@UAEPAXI@Z` (Ego_d carved set); parent is the constructor row 0x008AC3F0, whose ??_G
  copy is comdat_cmp IDENTICAL to the ??1 row 0x008AC4D0's; vftable 0x01278338 slot 0.
- 0x007E0750 CTCHeroSpecialMovement::FrameUpdate (binder): it drops the free `?IsAvailableForHeroSprint@@YI_NPAVCThing@@@Z` stand-in for
  `NCreatureMode::IsAvailableForHeroSprint(const CThing&)` (Ego_r / FableWin; the Leaf of the landed self row 0x0085F470), declared beside the
  IsAvailableForHeroRun it already binds. The object is equal under the rename map.
Slot 0 of each vftable is the ??_G address in rebuild/manifest/rtti-vtables.tsv. The self-contained tests are unchanged.

**vtgate2 (VT_ACCEPT.tsv).** Each thin row's object is its parent's TU, so step 6 reads the parent's vftables. Both verdicts are,
line for line, the landed parent's HEAD verdict (CAnimFilterBase ??_G slot 2 NEQ; 0x00741390's slot 6 OnDeactivate naming):
logs/vt_<row>.expected.

**Basis note.** Both ??_G names are in one PDB name set (Ego_d carved), so DECISIONS.tsv carries an empty basis and
the kit adds no descriptive line. (Ego_r also lists ??_G for JackOfBladesFloat, IceTrollGroundSmashIcicleAssault, ScorpionKingTailPlunge,
ScorpionKingVulnerable and OutOfActionBase, so those four take an empty basis too when their kit comes, not `compiler`.)

**Tables.** TABLE_CHANGES deletes the stand-in pairs that have no binder left and adds the ??_G / ??1 / IsAvailableForHeroSprint pairs;
SELF_SYMBOLS / RENAMED respell the two selves.

**Moves (5).** 00741370 / 008AC4B0 agree_unverified -> agree_pdb; 00741390 / 008AC4D0 / 0085F470 split_fixable -> agree_pdb.

**LEFT (NCreatureMode ??_G stand-ins).**
- JackOfBladesFloat 00740400, IceTroll 00743FC0, ScorpionKingTailPlunge 008E37A0: the only rows that emit their ??_G are the ??1 rows,
  whose stub constructors are NEQ pick-any copies of the ctor homes (00740340 / 00743BE0 / 008D81F0). That needs PK_DEBT lines or a ctor
  port, so they were not built.
- ScorpionKingVulnerable 008E3A00: the gate stopped on the thin row of 0x008E3A20. That TU's pick-any
  `??_G?$CIntelligentPointer@VCThingCreatureBase@@@@UAEPAXI@Z` copy differs from its booked shape (nohome_copies addr:004d6915). The
  ctor row 0x008D8120 emits no ??_G.
- 0x0085F0C0 IsIncapacitated (binder 0x006622D0, an agent-A C7 self) and 0x008D7CA0 CModeSitBase ctor (binder 0x0090F830): not staged.
- OutOfActionBase 0073DA30: the ??1 row 0x008D7580 inlines the dtor into its ??_G (leafeq fails).
- Shield / Heal / Speed / SitBase: a ctor row emits a 39-byte DIFFERENT ??_G (gate step 6b).
- JackOfBladesScream / ThunderLightningStorm / BriarRoseConcentrate / BriarRoseTeleportInvulnerable: no landed row emits the ??_G.

- Queue subject: `land: P5C_NCM_1, two NCreatureMode scalar deleting destructors become Option S thin rows binding their PDB ??_G / ??1 spellings, and FrameUpdate binds NCreatureMode::IsAvailableForHeroSprint, 3 rows, 5 tracker moves`
- Body: `PLAN5 lane C round 10, unit class:NCreatureMode. Rows 0x00741370 / 0x008AC4B0 drop their free __fastcall scalar_deleting_destructor / _dtor stand-ins and become Option S thin rows (0x008E3700 precedent) of 0x00741390 / 0x008AC3F0, whose TUs emit the 30-byte ??_G; leaf ??_GCModeX@NCreatureMode@@UAEPAXI@Z (Ego_d), leafeq with the stand-in -> PDB ??1 callee pair. Binder 0x007E0750 takes NCreatureMode::IsAvailableForHeroSprint(const CThing&) (0x0085F470). Moves: 2 ??_G agree_unverified -> agree_pdb, 2 ??1 + 0x0085F470 split_fixable -> agree_pdb.`
