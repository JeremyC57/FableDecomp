# Agent BEH20 (2026-12-06): behaviour lane after BEH19 (worktree wt_BEH20 = HEAD 08fb8bfc51)
Tools: BEH19's tools/ copied (paths -> agentBEH20 / wt_BEH20, claim BEH20) + tools/binds.py (every spelling bound to an address: self_symbols,
reloc_bindings with binder, landed // Leaf:). newpay.py now takes a run test's `<addr>_TEST PASS` as the pass pattern and relabel.tsv's name
(head/payload.json stays HEAD's, so land_check's stale check passes). Shared vtgate2 from $S/w23/tools with VTG_EXTRA = the cascade runs' SELF_SYMBOLS.

## Runs (landing order: rsPA, rsPB, then rsPC; rsC after rsPC and the CThingNoise binders)
| run | rows | status |
|---|---|---|
| rsPA | 0x005297A0 IsFragile, 0x005297F0 PeekPMaterial, 0x006A68F0 ModifyHealth: self respells onto engine/CThingPhysical.h (slots 54 / 58 / 59) | **READY** (2 MATCH + 1 RELOCATION_MATCH PASS strict, pk 0 NEQ, no ??_7, land_check no-claim PASS) |
| rsPB | 0x006A4BA0 CThingPhysical::Save UAE -> MAE (slot 2) + binder 0x0083BF90 CThingSwitch::Save onto CThingSwitch.h | **READY** (2 RELOCATION_MATCH PASS strict, pk 0 NEQ, land_check no-claim PASS) |
| rsPC | binder 0x005296B0 CThingPhysical ctor onto the header (??_7CThingPhysical GATE2 OK) + thin ??_G row 0x005297D0 | **graded, HELD: T3 nf374 names 0x005296B0** (RULINGS_NEEDED 1) |

No run closes a T3 line (rsPC would not close nf374 either: that line's port is binder 0x005299C0, item 2).
PRIORITY beh20 sub-units, each leaving no address with two spellings it did not already have: A has no binders; B moves self + its only binder
together; C moves 0x004C9030's binder 0x005296B0 onto a spelling already bound (IAE, witness 0x004CA1D0) and 0x004C73B0's binder 0x005297D0 from a
made-up spelling to the PDB one. Slot 2 (Save) was not in the brief's list: the probe found it (both PDBs: protected MAE; HEAD self + binder UAE).

## Item 1: the CThingPhysical cascade
- New add-only opt-ins in engine/CThingPhysical.h (all in rsPA's copy; rsPC's copy is the same file):
  - `FABLE_RETAIL_CTHINGPHYSICAL_OVERRIDES` (needs _ORIGINAL_VTABLE): ~CThingPhysical (UAE) + slots 3 SerialiseGameState, 4 ConstructFromLevelScript,
    7 CopyGameState, 19 WorldUpdate, 25 DrawGetEditDrawInfo, 35 DrawGetPhysicsDebugInfo, 36 DrawPreparePrimitivesForRendering (public) and 2 Save,
    8 OnCreate, 9 InitialActivate, 11 OnDie (protected), access per Ego_r + FableWin. The four already in older opt-ins (SERIALISE, LEVELSCRIPT,
    DEBUGDRAW_PASS24, SAVE_CALLED) are skipped under `#ifndef` when those are defined. VSLOTS / VSLOTS2 cannot be combined with ORIGINAL_VTABLE
    (they redeclare its slot 47..57 / 55 virtuals), so the cascade does not use them.
  - `FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEEFFECTS`: `#ifdef` / `#else` around the opaque `unsigned char HealthOverTimeEffects[4]`; the typed
    `std::list<CHealthOverTimeHelper>` with a public nested forward declaration (defined by the existing _HEALTHOVERTIMEHELPER). STLport's list
    takes the incomplete type; the ctor's inline list construction matched first try.
  - `FABLE_RETAIL_CTHINGPHYSICAL_INTERNALMODIFYHEALTH` (private, Ego_r AAE; 0x006A62E0's landed self).
- engine/CThing.h: new `FABLE_RETAIL_CTHING_OPERATORDELETE` (protected static __fastcall operator delete(void*), Ego_r + FableWin ??3CThing@@KIXPAX@Z
  = 0x004C73B0). Without it the CThingPhysical ??_G calls the global delete (`push esi ; call ; add esp,4`) and its bytes differ from 0x005297D0.
  rsPB / rsPC also carry BEH14's ORIGINAL_SAVE hunk (rsC's text) because CThingPhysical::Save calls CThing::Save.
- engine/CThingSwitch.h: new `FABLE_RETAIL_CTHINGSWITCH_SAVE` (public override, Ego_r + FableWin).
- Checks: every row strict headers + strict leaf; vland relocation check; pk_all 0 NEQ in all 7 objects; vtgate2 GATE2 OK on every object
  (??_7CThingPhysical 60 slots + ??_E bytes in rsPC, with rsPA/rsPB/rsPC SELF_SYMBOLS as VTG_EXTRA); hdrcheck2 every pre-existing macro =same
  (only the new CTHINGSWITCH_SAVE shows DIFF); includer proofs 2053 / 5026 SAME, the one DIFF = __FILE__ path only (verified by path-normalised
  diff); trksim EXPECTED_MOVES per run; land_check pre claim-only FAIL, no-claim PASS (rsPA, rsPB), holds FAIL (rsPC, T3 nf374).
- Grades: rsPA / rsPB regraded with their own runs/<run>/HEADERS (the landing overlay) after the head-payload restore: verdicts unchanged, no
  RELOC_IDENTITY; rsPC graded with runs/rsPC/HEADERS. No landed thin row includes any re-landed source (grep of the `_<addr>.cpp"` include lines in rebuild/src/compiled: no hit).
- NF532-4 / symeq: five selves flip (005297a0, 005297f0, 006a68f0, 006a4ba0, 005297d0), each leaf byte-EQ to retail, and none of the new self
  symbols is bound to any address in self_symbols.tsv / reloc_bindings.tsv or defined by another landed row's // Leaf:, so there is no second copy
  to compare; symeq not needed.
- ppcheck: not run (no new Alloc row; all seven are ports of landed rows, BEH15/18/19 precedent).

## Item 2 triage (not started: context), for the next agent
Probe (CThingVillage() : CThingGameObject(4) on the headers + this cascade): ctor bytes DIFF at +0x24 (CThingGameObject's inline ctor: retail also
default-constructs PThingStandingOn, 0x005299C0 / 0x0083D481..), and with rsPA-C in VTG_EXTRA:
- ??_7CThingGameObject 0x01244F7C (71 slots): BAD 0 (??_G 0x005298C0 bytes; self `?ScalarDeletingDestructor@CThingGameObject@@QAEPAXI@Z` made-up ->
  thin row), 4 ConstructFromLevelScript, 7 CopyGameState, 8 OnCreate (0x00838A40: self QAE + binders QAE / UAE / MAE / two made-up -> PDB MAE),
  9 InitialActivate, 19 WorldUpdate (0x00838BA0: self `?EditWorldUpdate@CThingCreatureBase@@QAE_NXZ` + 3 made-up GetState binders; PDB
  ?WorldUpdate@CThingGameObject@@UAE_NXZ), 37 SetThingStandingOn (0x005298E0 self `?AssignTarget_005298e0@CClass_005298e0@@...` -> PDB
  ?SetThingStandingOn@CThingGameObject@@UAEXPAVCThing@@@Z), 38 / 39 GetThingStandingOn, 41 OnCollision: overrides CThingGameObject.h does not declare.
- ??_7CThingVillage 0x012451BC (71 slots): the GameObject ones plus 8 OnCreate (0x0083B610 self QAE -> PDB ?OnCreate@CThingVillage@@MAE_NXZ),
  22 IsEntitySerialisable, 25 DrawGetEditDrawInfo, 27 DrawIsDrawable, 36 DrawPreparePrimitivesForRendering, 47 IsAffectedByDamage, 48 GetProperties,
  59 ModifyHealth (0x00529A20 self `?ModifyHealth@CThingVillage@@QAEXHH@Z` -> PDB ?ModifyHealth@CThingVillage@@UAEXM_N@Z).
- So 0x005299C0 (nf374's port, which also releases rsPC) needs: CThingGameObject.h + CThingVillage.h override opt-ins, self respells 0x005298E0,
  0x00838A40 (+ its 5 binders), 0x00838BA0 (+ 4 binders), 0x0083B610, 0x00529A20, and thin ??_G 0x005298C0. Several sub-units.
- CThingNoise (0x008385B0 Create / 0x00838530 ctor, needed for rsC): BEH19's triage stands (??_7CThingNoise BAD in 8 / 19 / 36 + ??_G 0x00838740,
  which calls ~CThing through a non-PDB spelling: nf310's dtor unit). The two CThingNoise rows are what still bind 0x004C9030 wrongly once rsPC lands.

## Item 3 (rsC): still held
BEH19's staged runs/rsC: its CThing.h diff applies cleanly to this HEAD (08fb8bfc51); rsC was NOT regraded on this HEAD. $A/HEADERS (agentBEH20/HEADERS) is this
workspace's cumulative overlay (HEAD + every opt-in of rsPA..rsPC + rsC's staged hunks: CThing.h = ORIGINAL_SAVE + NOTHINGS + OPERATORDELETE,
CThingPhysical.h = rsPA's, CThingSwitch.h = rsPB's, stlport/fable_containers.h = rsC's BITSET_CTOR). If run headers are copied whole, rsC landing
after rsPC must take agentBEH20/HEADERS/engine/CThing.h, not BEH19's runs/rsC copy (which lacks _OPERATORDELETE). After rsPB lands, rsC's CThing.h hunk reduces to NOTHINGS (ORIGINAL_SAVE already in). 0x004C9030's binders
0x008385B0 (QAE) and 0x00838530 (made-up) remain.

## Item 4: not reached.
