# Kit Q2_NCM_1: NCreatureMode mode constructors take their PDB reference signatures, with their factories and callers, 15 rows, 11 tracker moves

Producer Q2 (PLAN7, lanes C and B), queue unit `class:NCreatureMode` (Q2.tsv order 1). Built at af62b88d9f with `respell_batch.py prep` /
`build` (no shared header changes).

**Tool first.** `hport.py plan` / `run --until prove` on the unit's 21 addresses: 16 decisions, 5 refused (`??_G` targets,
edit_kind_not_ruled), 0 ported (4 no_shared_header, 4 touches_several_rows, 3 binder virtual_optin_refused, 2 compile, 1 each
parameter_count, nested_class_not_defined, target_ctor). Everything here is a hand port.

**Constructors on the shared headers** (the SummonerSummon 0x008CC0B0 / ScreamerSuperAttack 0x008AC3F0 recipe: CModeStandBase,
the inline CAnimFilterOfGroup constructor, CMODEBASE_VIRTUALS). Each row drops its row-local CCharString / CCRC / CAnimFilterOfGroup /
CIntelligentPointer / STLport vector / CModeStandBase models and defines the header's own declaration:
- 0x00740640 `NCreatureMode::CModeThunderLightningStorm::CModeThunderLightningStorm(CThing&)` on engine/NCreatureMode_CModeThunderLightningStorm.h.
  Its factory 0x007428E0 is rewritten in the 0x0073A210 Alloc form on the same header: the generated stand-in
  `?Alloc@CModeThunderLightningStorm@@QAEPAUundefined@@XZ` read the incoming register as `*this` and called a copy constructor
  `??0CModeThunderLightningStorm@@QAE@ABU0@@Z` at 0x00740640. Its behaviour test is rewritten to the factory's real contract (the 0x0073A210 test form).
- 0x008CC180 `NCreatureMode::CModeSummonerLightningOrb::CModeSummonerLightningOrb(CThing&, CThing&)` on engine/NCreatureMode_CModeSummonerLightningOrb.h.
  Binder 0x008CB1A0 (CCreatureAction_SummonerLightningOrbInto::PerformAction) includes that header (header lookup ruling: no row-local
  model of a class a shared header defines), drops its local CBaseIntelligentPointer for the header's retail branch, and passes the owner
  through the header's inline `CIntelligentPointer<CThing>::operator*` (FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE). That keeps
  retail's argument order (owner before the target's GetPItem); `*(CThing*)PCreature.GetPItem()` graded DIFFER(173v175).
- Both leaves prove by leafeq with two HAND map lines each (HAND.tsv): the "" literal of the inline CRC becomes `?NullChar@CCharString@@1DB`
  (0x0129AAF4, the header's CCharString), and `??_7CIntelligentPointerThing@@6B@` becomes `??_7?$CIntelligentPointer@VCThing@@@@6B@` (0x01238C6C).

**Constructors with no shared header** (signature respell of the row-local model; the callers' local models move into NCreatureMode):
0x008C35D0 BriarRoseTeleportInvulnerable (binder 0x008C1E80), 0x008C3700 BriarRoseTeleportIntangible (binder 0x008C1F70),
0x008D84F0 DragonRearUp (binder 0x008F39A0), 0x008D82B0 ScorpionKingExhausted (factory 0x0073A290), 0x0094B530 SitTavernStool. `CThing*` / `CThingCreatureBase*` become references and the callers pass `*p`. The
objects are equal under the rename map. engine/NCreatureMode_CModeSitFloor.h declares CModeSitTavernStool under an opt-in with an opaque
filter and no GetAnimFilter, so 0x0094B530 keeps its local model (wrapped in NCreatureMode) rather than porting onto it. That also gives its
vftable the RTTI name `??_7CModeSitTavernStool@NCreatureMode@@6B@` (data record 0x01292FF8, lane A).

**Callee and self respells.** 0x006622D0 CThingCreatureBase::UpdateBodyReorientation calls `NCreatureMode::IsIncapacitated(const CThing&)`
(the IsLyingDown form already in that row) in place of the free stand-in. 0x008DF680 `OnDeactivate` wraps its row-local class in
NCreatureMode (rename only). Its PDB spelling is slot 6 of the retail vftable 0x01267DF4 that 0x00740640 now emits. That record is lane
TRUTH in plan5/assign: reserved.py allows it, and decisions_check accepts lane TRUTH.

**vtgate2 (VT_ACCEPT.tsv, logs/vt_<row>.expected).** Seven kit rows read GATE2 BAD, and all seven read GATE2 BAD at HEAD as well.
- Four are line-for-line unchanged: 008c35d0, 008c3700, 008d82b0, 008d84f0.
- Two improve: 00740640 and 008cc180. Each class vftable goes from 1 BAD slot to 12 OK slots, and the slot-0 `??_E` bytes are EQ.
  The one line left is `??_7CAnimFilterBase@@6B@` slot 2, the same line the landed recipe row 0x008CC0B0 gives.
- One is the same kind: 0094b530. Its one-slot table is now found under the RTTI name and reads short, like its siblings' tables.

**No-home copies (NOHOME_BOOK.tsv, 5 `addr:` bookings).** The two header ports emit pick-any copies the leaf reaches through its
vftables and members, with no table home. Each grades NOHOME_EQ against its retail address (pk_all --nohome --reach-vtables, measured
on the gate objects): `??_GCModeThunderLightningStorm@NCreatureMode` at 0x00742910 (slot 0 of 0x01267DF4),
`??_GCModeSummonerLightningOrb@NCreatureMode` at 0x008CC260 (slot 0 of 0x01282BDC) and the destructor it calls,
`??1CModeSummonerLightningOrb@NCreatureMode` at 0x008CC280, `??_G?$CIntelligentPointer@VCThing@@` at 0x004A9710 (slot 0 of
0x01238C6C), and `??_GCAnimFilterOfGroup` at 0x0073E970 (slot 1 of 0x01267568; the 33-byte slot 0 is not it). The landed rows at
0x00742910 / 0x008CC260 / 0x008CC280 keep their stand-in names (route G, later kit).

**Gate.** `gd_gate.sh Q2_NCM_1` at af62b88d9f: KIT_Q2_NCM_1_GATES_PASS (logs/gate_Q2_NCM_1.log). Run 1 stopped on the seven
unbooked no-home copies (now NOHOME_BOOK.tsv); run 2 on the 0x008E31A0 stub (008d8620 taken out, below).

**Gate step 4** (`pl_regrade.py`, before the gate): 15 of 15 rows MATCH / RELOCATION_MATCH + PASS.

**Addresses taken.** Selves 008c35d0, 008c3700, 008d84f0, 008d82b0, 00740640, 008cc180, 0094b530, 007428e0 (lane B), 008df680 (TRUTH);
binders 008c1e80, 008c1f70, 008f39a0, 0073a290, 008cb1a0, 006622d0 (record 0085f0c0); data 01292ff8 (lane A). Lane letters per record
in DECISIONS.tsv.

**Moves (11).** split_unknown -> agree_pdb: 008c35d0, 008c3700, 008d84f0, 00740640, 008cc180. agree_unverified -> agree_pdb: 008d82b0,
008df680. split_fixable -> agree_pdb: 0094b530, 0085f0c0, 007428e0. rtti_conflict -> agree_pdb: 01292ff8.

**Left in the unit (measured, not staged).**
- `??_G` records 0073da30, 00740400, 00743fc0, 008e37a0, 008e3a00, and the binder records 00742930 / 00743120 / 00743fe0 / 008d7580, whose only stand-in
  binders are those `??_G` rows (00742910, 00743100, 00743fc0, 0073da30): route G, its own kit after this one. After this kit,
  0x00740640 / 0x008CC180 emit `??_G` bytes EQ with 0x00742910 / 0x008CC260.
- 008d8620 `??0CModeDragonFireBeam(CThing&)` (and its factory 0x0073A540): taken out after the first gate run. The landed row
  0x008E31A0 (`~CModeDragonHover`) defines that same constructor strongly as a stub on a row-local CModeDragonFireBeam, so that its
  object emits the FireBeam vftable and `??_G` (S2_CST-2: a landed object defines the new self). Respelling 0x008D8620 needs 0x008E31A0
  to stop defining it (the header-less FireBeam class moved to a shared header, or the stub dropped with its vftable bindings): a later kit.
- 00743000 `??1CModeDragonFlying`: binder 00743a40 is a CODEX RESERVED row (D12).
- 008d7ca0 `??0CModeSitBase`: binder 0x0090F830 keeps row-local CModeSitBase / CCountedPointer / CCreatureAction_SitDown models. Moving
  them to NCreatureMode also respells the SitDown constructor callee (record 008ab9d0); that is a rewrite of the row.
- 008e1150 `??0CModeDragonFlying` (self + 4 binders with STLport vector stand-ins): a header port of five rows, not taken in this kit.

## Landing
- Queue subject: `land: Q2_NCM_1, NCreatureMode mode constructors take their PDB reference signatures with their factories and callers, 15 rows, 11 tracker moves (PLAN7 kit Q2_NCM_1)`
- Body: `Seven NCreatureMode mode constructors take the PDB CThing& signatures, two of them (ThunderLightningStorm, SummonerLightningOrb) ported onto their shared headers. Their factories and callers follow, along with the ThunderLightningStorm factory and OnDeactivate, the IsIncapacitated callee of UpdateBodyReorientation, and the CModeSitTavernStool vftable name. Tool first: hport ported none. No shared header changes. Built at af62b88d9f: 11 moves to agree_pdb.`
