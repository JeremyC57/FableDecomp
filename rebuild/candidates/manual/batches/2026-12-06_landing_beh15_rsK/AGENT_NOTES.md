# Agent BEH15 (2026-12-06): behaviour lane after BEH14 (worktree wt_BEH15 = HEAD 658aab53e3)
Tools: BEH14's tools/ copied (paths -> agentBEH15 / wt_BEH15, oracle tag BEH15_). Overlays are per run (runs/<run>/HEADERS = HEAD + that run's opt-ins;
tools take HOVL=<overlay>). BEH14's staged rsC headers are in staged_rsC/HEADERS (they diff cleanly over this HEAD). New tools: tools/incproof.sh
(transitive includer proof), gradeRunNew.sh FR=<shadow root> for Option S thin rows.

## Item 1: vtgate2 retail-length check (BEH14 ruling 1) -- DONE (tools/vtgate2.py)
- A retail vftable now ends at the first dword that is not a CODE address in .text. is_code(x) = x in .text AND (x is a known function
  entry: auto-re-candidates / manual-re-candidates / self_symbols / reloc_bindings / manifest functions.tsv + boundary-starts.tsv /
  ghidra_out/labels_*.tsv; OR the byte before x is 0xCC int3 padding). The function lists alone miss CThing's tiny slot stubs
  (0x004CD1F0.. `xor eax,eax; ret`), hence the padding rule. The same test replaces the per-slot ".text address" check.
- RETAIL_LONGER fires only on a code address; a .text-range non-entry prints an `END` info line (not BAD).
- CThing probe (probe/vt.cpp, ORIGINAL_VTABLE + _ORIGINAL_SAVE, VTG_EXTRA probe/intended.tsv): ??_7CThing 46 slots OK, ??_7CClass OK,
  `END next dword 00444e45` (the "END\0" string, prev byte 0x7B, mid-instruction) -> GATE2 OK.
- Control (probe/vtshort.cpp, the default 3-slot model): `RETAIL_LONGER next dword 004cd1a0 is a code address` -> GATE2 BAD (still caught).

## Coordinator note received (2026-12-06): engine/CThingComponentSet.h and engine/CSmallVector.h are DEF12's now (not touched by BEH15).
HEAD moved to 3998102d63 (DEF11: CEngineVideoOptionsDef.h, CCombatAction_ControlledStrafeJump.h; none of BEH15's headers).

## run rsK (READY): the CClass ctor 0x00A372D0 onto CClass.h `_CTOR` (PRIORITY beh14) -- runs/rsK/README.md
- port (R522-7): CClass_Calls / CClassFactory_Calls stand-ins gone; CClass.h _CTOR (BEH14 staged, asserts pinned) + NEW CClassFactory.h
  FABLE_RETAIL_CCLASSFACTORY_REGISTERALLOCATEDCLASS (friend class CClass + protected RegisterAllocatedClass, Ego_r + FableWin).
- strict RELOCATION_MATCH PASS; pk 0 NEQ (NOADDR 1); vtgate2 GATE2 OK (??_ECClass EQ 30); hdrcheck2 all =same; includer proof 5,117 SAME / 0 DIFF.
- TABLE_CHANGES: ??_7CClass_Calls@@6B@ -> ??_7CClass@@6B@ (0x0129CF60, witness 0x00A372D0). EXPECTED_MOVES: 00a372d0 split_fixable->agree_pdb,
  0129cf60 agree_std->agree_pdb (trksim).
- land_check pre: FAIL only at the claim test (logs/land_check_pre.log); the no-claim copy PASSes every stage (logs/land_check_pre_noclaim.log).

## run rs44 (READY, one unit): slot 44 IsFrameUpdated -- runs/rs44/README.md
- 0x004C78F0 IsRenderedThisFrame QAE->QBE: Option S OWNER, also defines IsFrameUpdated (retail thing.obj TU; /Ob2 inlines it). Port.
- 0x004C7BF0 IsFrameUpdated QAE->UBE: Option S thin row. 0x0051EAB0 binder: rename (const). 0x007040E0 binder: PORT (no vptr locally):
  CThingObject.h new _ISFRAMEUPDATED; the made-up CTC47 is CTCCarryable (TCI_CARRYABLE 71, PCarryingTC +0x10). Self QBE -> UBE.
- New opt-ins: NGraphicAppearance_CTCGraphicAppearance.h FABLE_RETAIL_CTCGRAPHICAPPEARANCE_ISCHANGED (public inline IsChanged, FableWin one PDB,
  debug\thing.obj #41 between IsRenderedThisFrame #40 and GetUpdatePrimitiveReasons #42; NOT WasRenderedLastFrame: RULINGS_NEEDED 1); CThingObject.h FABLE_RETAIL_CTHINGOBJECT_ISFRAMEUPDATED.
- strict: MATCH/MATCH/RELOC_MATCH PASS; 0x0051EAB0 non-strict RELOC_MATCH PASS (pre-existing locals). pk 0 NEQ; GATE2 OK x4; hdrcheck2 =same;
  includers 409 SAME / 0 DIFF; trksim = EXPECTED_MOVES (3 moves). land_check pre: claim-only FAIL; no-claim PASS.
- Recipe: a thin row grades only against a shadow FABLE_ROOT (tools/mkshadow.py) holding the new owner at its landed path (gradeRunNew.sh FR=).
- s_unit_check.py (shadow root, --objdir): OK owner 004c78f0 members 004c7bf0 (DEF checked). UNITS kind `S` on owner + thin row.
- apply_table --dry: rsK replace 1 / misses 0; rs44 replace 2 / misses 0; multi-target 22 -> 22 both.

## Staged rsC headers ($A/staged_rsC/HEADERS)
CClass.h `_CTOR` now lands with rsK, so the staged rsC set is only CThing.h `_ORIGINAL_SAVE` (BEH14; diff wholly inside a new #ifdef).

## Landing order (so far)
1. rsK (independent). 2. rs44 (independent of rsK; one unit, with its TABLE_CHANGES and RENAME_MAP). Either order works.

## Not reached / held (context), with the triage done
- Slot 41 0x004C8DA0 OnCollision (self ?OnCollision@CThing@@QAEXJJJPAV1@@Z -> Ego_r + FableWin ?OnCollision@CThing@@UAEXW4ECollideType@@ABVC3DVector@@1PAV1@@Z):
  a CASCADE, not a pair. Binder 0x00839080 CThingGameObject::OnCollision binds the QAE ECollideType spelling AND its own self is QAE
  (?OnCollision@CThingGameObject@@QAEXW4ECollideType@@ABVC3DVector@@1PAVCThing@@@Z; PDB is UAE, Ego_r 0x00814110), so its two binders
  0x007037D0 (ABV spelling) and 0x00667310 (PAV spelling, itself a second alias) move with it. Callee 0x004CC000 (call at 0x004C8E21): its
  landed self is the made-up ?AssignTarget_004cc000@CClass_004cc000@@QAEXPAVCBaseObject@@@Z and 0x004C8DA0 binds it as
  ?OnThingCollision@CTCCollisionHandler_0xA8@@QAEXPAVCThing@@@Z (also made up); its PDB name was not searched yet. Unit = 0x004C8DA0 +
  0x00839080 + 0x007037D0 + 0x00667310 (+ the 0x004CC000 name). HELD: not attempted.
- Slot 15 0x004CA930 CreateFromDef (T3 nf374 line 0x004CC9B0 / binder 0x004CA930; self ?CreateFromDef@CThing@@QAEXPBUCThingDef@@@Z, PDB
  ?CreateFromDef@CThing@@MAEXABVCThingBaseDef@@@Z): the port needs CThingBaseDef's component records (+0x39 / count +0x3D) through
  engine/CThingBaseDef.h _COMPONENTS (engine/CThingComponentSet.h, DEF12's now): NOT CHECKED whether an edit there is needed
  (may need a def-lane opt-in); plus the 0x004CC9B0 reserve
  respell (?reserve@CComponentMap@@ stand-in binding -> the vector<pair<ETCInterfaceType,CTCBase*>>::reserve self). HELD: not attempted.
- rsC (0x004C9030 + binders 0x005296B0 / 0x008385B0, NoThings 0x013B8A20): HELD until slots 15 and 41 are respelt (the ctor stores
  ??_7CThing, whose slots 15 / 41 must bind PDB spellings). Note T3 line 2777 names binder 0x005299C0 (CThingPhysical ctor model), which
  is not in the brief's rsC list; closing nf374 may need it in the run. Staged: CThing.h _ORIGINAL_SAVE only (CClass.h _CTOR lands in rsK).
- Item 4 (0x00970610 / 0x0095B280, MinionSitAtWork declarers, 0x00934920, CThingMarker, JackOfBladesStage3, BackAway / HeroTitle /
  Marriage, nested script Allocs): not attempted.
- vtgate2 note (advisor): the 0xCC-padding rule could miss packed /Os functions whose previous byte is a ret; widen before the CAIStateGroup work.

## Final state (hand-back)
- rsK READY (1 port). rs44 READY (one unit: 3 ports + 1 rename), pending RULINGS_NEEDED 1-2 (confirmations, not blockers).
- land_check pre (real): FAIL only at the claim test for both (logs/land_check_pre.log); the no-claim copy PASSes every stage
  (logs/land_check_pre_noclaim.log). HEAD grade dirs deleted for disk.
- No batches/ (no new rows). NAME_FIXES / HEADER_REQUESTS / DESCRIPTIVE_NAMES: header lines only (no made-up names introduced; IsChanged is a
  FableWin (one PDB set) name, used as proven).
- Overlay bases: the worktree copies of CClass.h, CClassFactory.h, CThingObject.h, NGraphicAppearance_CTCGraphicAppearance.h are identical to
  HEAD 3998102d63's; hdrcheck2 and the includer proofs ran on the worktree at 658aab53e3.
- ppcheck not run: both runs are ports / renames of landed rows (no new Alloc row, no ctor-declaration count to check).
- vtgate2 open gap (unsafe direction): a longer retail table whose next dword is neither a listed entry nor after 0xCC prints END, not
  RETAIL_LONGER; widen is_code (preceding C3 / C2 xx 00) before the CAIStateGroup rows.
