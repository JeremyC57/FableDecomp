# Agent BEH11 (2026-12-06): behaviour lane after BEH10, header ports first (worktree wt_BEH11 = HEAD 000d368a5e)
Tools: BEH10's tools/ copied (paths -> agentBEH11 / wt_BEH11). env.sh now WAITS while $S/LANDING_IN_PROGRESS exists (every grade / compile /
land_check script sources it); envr.sh = the same without the wait, for reads only. gradeRunNew.sh grades with STRICT_HEADERS=1 (SH=0 to relax).
rsone.sh writes objects to $A/work/<run>/obj (an .obj in a run dir fails land_check's screen). trk/rec.json = naming_status --dump-rec of an
unchanged shadow of wt_BEH11 (64,280 records).

## Run rsP (5, ready): T3 beh9rs1-R522-7 x3 closed. runs/rsP/README.md.
- None of GameMaster / PodiumEmoteNeutral / MinionSitAtHome had an engine header: three NEW headers (hdrcheck2 NEW). Podium / SitAtHome headers =
  the landed Allocs' in-row class text verbatim; the Allocs 0x00902E3B / 0x009021F9 repointed in the same run (objsec ALL_EQ).
- 0x00938ED0 matched in one attempt (made-up v00 gone). 0x0094C7B0 now reads GetCreature().IsAllowedToFollowHero() (bit 0 of +0x1C9 is
  CThingAICreature::AllowedToFollowHero:1 in the retail branch); leaf identical, object gains 3 NOADDR inline COMDATs.
- GameMaster vftable 0x0128BFC4 has 16 slots: GoToPub's 14 + new virtuals GetSeat() (14) / ChooseAction() (15), both MAE_NXZ in Ego_r + FableWin.

## Run rsQ (in progress): BEH10's R522-7 holds as header ports. Done so far (objsec ALL_EQ or leaf-equal):
- 0x00902134 onto CAIStateGroup_MinionSitOnSeat.h's landed _VIRTUAL_MODEL (already declared slot 16; no header change).
- 0x00917110 onto new opt-in CAIStateGroup_ThrowLogsOnFire.h _VIRTUAL_MODEL (: MoveGoodsBase retail branch); TABLE deletes subA/subB carried.
- 0x009174D0 onto NEW CAIStateGroup_Clean.h; 0x008FDB67 / 0x00917AD0 onto new opt-in CAIStateGroup_CleanHouse.h _VIRTUAL_MODEL (: Clean).
- rsQ ready: 12 rows (README). 0x00970610 / 0x0095B280 held: the GetCreature opt-in already exists, but using it needs the rows' local
  CAIBrain / CWorld / CThing models ported too (ruling asked).
- Getter recipe: PBrain->Creature->GetHome/WorkBuilding() with the inline body defined in the row (as landed 0x00946400): leaf identical,
  two NOADDR inline COMDATs. GetWorkBuilding needs _HOMEBUILDING + _SAVE + _WORKBUILDING (nested in CThingAICreature.h).

## Census: other landed rows that still declare a new-header class locally (debt; any later respell of them is a port)
GameMaster: 008fdd84 0090032f 0094c7d0 0094c7e0 0094c850 0094c900 0094ca80 0094cb40 0094ce60 0094d020 0121f86f
PodiumEmoteNeutral: 00902873 0096f4a0 0096f4b0 0096f510 0096f570 0121f86f
MinionSitAtHome: 008fd5f3 008ff35a 008ff36c 00938ef0 00939130 00939180 00939220 0121f86f
Clean (grep also hits CleanHouse / CleanWork rows): 008fdb27 008fdb55 008fdb7d 00917520 009175e0 00917a10 00917b50 00917bb0 00917d60 00917e30
EatAtTable: 009019aa 009019ea 00902c55 0096c880 0096c9a0 0096cb40 0096cd70 0096cfc0 0096d190 0096d200 0096d450
Prerequisites for the CleanHouse / Clean Allocs: NAME_FIXES 0x00917A10 (UAE -> MAE) and 0x00917AF0 (signature), both slot names the new models declare.

## Landing order (hand-back; rsP and rsQ independent, headers first in each)
1. rsP: headers NEW CAIStateGroup_{GameMaster,MinionBehaviourPodiumEmoteNeutral,MinionSitAtHome}.h -> runs/rsP (5) `--release-t3 beh9rs1-R522-7`
2. rsQ: headers NEW CAIStateGroup_{Clean,EatAtTable}.h + opt-ins in CAIStateGroup_{ThrowLogsOnFire,CleanHouse,EatAtHome,GazeAtWork,WorkAtSchool}.h
   -> runs/rsQ (12) `--release-t3 nf324` + TABLE_CHANGES.tsv (2 deletes)
3. rsT: header CClassFactory.h (`_CANALLOCATECLASSINFO`) -> relabel.tsv -> runs/rsT (3) + TABLE_CHANGES (1 replace) + RENAME_MAP (2 binders)
rsP, rsQ, rsT touch disjoint rows and headers: any order between runs.

## Run rsT (3, ready): BEH10's rsT sources with the local CClassFactory / CThingManager replaced by engine/CClassFactory.h (new opt-in) +
engine/CThingManager.h's retail branch. objsec ALL_EQ x3. 0x004CA1D0 keeps HEAD's row-local CThing (HEADER_POLICY under strict headers; its text is unchanged from orig/);
its port belongs to the CThing unit (item 3, ruling 2).

## Held / not reached
- 0x00970610, 0x0095B280: RULINGS 3.
- Item 2 Allocs (EatAtHome 0x00902E99, LightWorkCandle 0x00902532, SitOnSeat 0x00902D71, SitOutside 0x00902D95; Cover x3 and HoverHornetQueen
  0x00902A0E behind the two holds): not reached. BEST AFTER rsQ: grade on a shadow root holding rsQ's rows / selfs / table (trksim's
  $A/shadow has them; rebuild/include must be a real dir there), BEH8 intermediate-base recipe; each needs an Alloc declaration opt-in in the
  new _VIRTUAL_MODEL branches, and EatAtTable's ctor form by R1 (??0CAIStateGroup_EatAtTable@@QAE@XZ in both PDBs; R1_CTOR_FLAGS has no line).
- Item 3 CThing::Alloc 0x004CD4D0 (in-class attempt via CThing.h, ruling 2) + 0x004CA1D0 in the same unit: not reached (BEH10 u1 / b1 sources).
- Item 4 (0x00934920, GoToBed ??_G 0x008FEB97, remaining PRIORITY beh8, CThingMarker, JackOfBladesStage3): not reached.
- GameMaster Alloc 0x009025C7: now authorable on CAIStateGroup_GameMaster.h (after rsP lands).

## Caveats for the next agent
- vtgate2 did not exercise the new virtual models (no row in rsP/rsQ/rsT emits a ??_7 for GameMaster, Clean, CleanHouse, EatAtTable, EatAtHome,
  ThrowLogsOnFire): their slot lists rest on vfs.py + the PDB names. The first Alloc on each must pass vtgate2; NAME_FIXES 0x00917A10 / 0x00917AF0
  will show up there.
- Pure slots named from their PDB-named overrides: Clean slot 14 GetBuilding; EatAtTable slots 14 GetBuilding / 15 IsTime. DESCRIPTIVE_NAMES.tsv: none.
- No landed row includes any of the 20 rows; rsQ's subA / subB and rsT's CanAllocateThing appear in no other landed source.
