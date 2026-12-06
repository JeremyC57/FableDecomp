# Agent BEH17 (2026-12-06): behaviour lane after BEH16 (worktree wt_BEH17 = HEAD f52cc32f33)
Tools: BEH16's tools/ copied (paths -> agentBEH17 / wt_BEH17, claim BEH17). New: tools/headgrade.sh (HEAD payload graded with the empty
overlay into lvw_<run>_head, for comdatcmp HEAD-vs-new); tools/lcpre.sh now exports FABLE_HDR_OVERLAY=<run>/HEADERS when the run has one.
Overlays are per run (runs/<run>/HEADERS = HEAD + that run's opt-in only). Tracker baseline $A/trk/rec.json (naming_status --dump-rec).

## Item 1 (PRIORITY beh17) -- both READY
- rsI 0x0051EAB0: new add-only macro FABLE_RETAIL_CENGINEPRIMITIVEPREPAREINFO_INTERPOLATE (engine/CEnginePrimitivePrepareInfo.h), cast
  dropped; object identical to HEAD; strict RELOCATION_MATCH PASS.
- rsBD 0x004CC000: new add-only macro FABLE_RETAIL_CTCBATTLECHARGE_SETTHINGCOLLISIONPTR (engine/CTCBattleCharge.h), local model dropped;
  object identical to HEAD; strict RELOCATION_MATCH PASS (HEAD was non-strict).
- hdrcheck2 (logs/hdrcheck2_1.txt): both CHANGED, default and every pre-existing macro =same; includers 83 SAME / 0 DIFF (logs/inc1_*).

## Item 2: CThing slot 41 -- run rs41 READY (6 rows, one unit; 0x004CC000 already landed via rsBC, its header via rsBD)
- Identity by retail RTTI (tools/slot41.py, second source beside the PDB names); closure = the 5 old-spelling reloc_bindings lines, all
  witnessed inside the unit, plus 0x007C81F0 (unlanded callee of 0x00667310) moved to its PDB spelling. TABLE_CHANGES 6 replace lines.
- Ports onto the shared headers with six new add-only macros (list): FABLE_RETAIL_CTHINGGAMEOBJECT_ONCOLLISION, _CTHINGOBJECT_ONCOLLISION,
  _CTHINGCREATUREBASE_ONCOLLISION, _CTHINGAICREATURE_ONCOLLISION, _CTHINGPLAYERCREATURE_ONCOLLISION, _CTHINGMANAGER_ADDTOUPDATELIST.
- 6/6 RELOCATION_MATCH PASS (strict leaf; non-strict headers for the component stand-ins kept local, as HEAD); pk 0 new NEQ; GATE2 OK x6;
  trksim 7 moves to agree_pdb (EXPECTED_MOVES); land_check pre claim-only FAIL, no-claim PASS.
- Recipe notes: CThing.h _GETTC_EXPANDED reproduces every HEAD local GetTC / GetInterface form in this unit (the key homed in a dead
  argument slot comes out by itself). VC7.1 picks the dead argument slot for an address-taken local differently when a called member
  template is only declared vs defined (noinline) in the TU (0x006AD580): keep HEAD's in-TU specialisation, and write its body without
  calls (bitset test() under auto_inline(off) went out of line: pk NEQ 29 v 27; the raw UsingComponents word test is EQ).
- VC7.1 rejects a discarded call returning a reference to an incomplete class (CThing::GetWorld() -> CWorld&, C2027) where clang accepts it:
  include engine/CWorld.h.
- Name findings (no landed symbol changes beyond the selves): the old local slot-54 name IsBreakable is CThingPhysical::IsFragile; component
  0x2A in 0x00839080 is TCI_ROTATE; 0x007037D0's stand-in fields are CTCCarryable ForceFragility / PCarryingTC and CTCPhysicsBase Moving.

## Not reached (context)
- Item 3 slot 15 0x004CA930 CreateFromDef (T3 nf374 port + 0x004CC9B0 reserve respell): not started. It can now use DEF12's
  FABLE_RETAIL_CTHINGCOMPONENTSET_ENTRIES as landed.
- Item 4 rsC (0x004C9030 + binders, NoThings 0x013B8A20): slot 41 is now ready; it still waits on slot 15.
- Item 5 (0x00970610 / 0x0095B280, MinionSitAtWork, 0x00934920, CThingMarker, JackOfBladesStage3, BackAway / HeroTitle / Marriage, nested
  entity-script Allocs): not started.

## Landing order
1. rsI (independent). 2. rsBD. 3. rs41 (after rsBD, or together: rs41/HEADERS/engine/CTCBattleCharge.h is rsBD's file byte for byte).
