# Agent BEH27 (2026-12-06): behaviour lane after BEH26 (worktree wt_BEH27 = HEAD a97a0180b1)

Tools: BEH26's tools/ copied, paths repointed to agentBEH27 / wt_BEH27, claim tag BEH27; new: tools/cmpp.sh + rcp.py (parallel-safe trial compare,
scratch in the source's directory), tools/relsyms.sh (relocation-target symbols per defined function; ignores the `$L` local labels). Shared
$S/w23/tools/vtgate2.py and slotscreen.py used as is. git disclosure as BEH22-26: naming_status runs with the `nogit` shim; lcpre.sh drops the shim only
for land_check's own read-only `git show`. I ran no git command myself. PDB type records read from agentBEH/pdbq (read-only).

## Landing order (independent of each other; all on HEAD a97a0180b1). uPS and uVL are READY now; uOB waits only on the COccupiableDef.h grant,
## so do not queue uPS / uVL behind it.
1. runs/uOB -- the CThingObject ctor unit (scope 1), 6 rows: 0x007031C0 ctor, 0x007032F0 OnCreate (MAE), 0x00703780 IsCover, 0x0087C420
   IsOfType (QBE_NW4EOccupyType), 0x007042A0 ??1CThingObject / 0x00704280 ??_GCThingObject as thin rows of the ctor (HEAD's /Oa flag on 0x007042A0 dropped, noflags.txt). RELOCATION_MATCH x6, every test
   PASS strict; vtgate2 GATE2 OK (ctor + both thin objects); pk 0 NEQ (HEAD's six objects: 2 NEQ, cured); land_check pre (no-claim copy) PASS.
   **READY pending HEADER_REQUESTS 1** (engine/COccupiableDef.h, agent DEF's: an add-only StatGetTypeName opt-in the IsOfType port needs; the run's
   HEADERS/ carries the exact diff, graded with it). Headers: CThingObject.h (_CTOR), CTCSinglePersonOccupiable.h (_ISOFTYPE), new EOccupyType.h,
   NGraphicAppearance_CTCGraphicAppearanceSprite.h (_ROTATION; size assert pinned), COccupiableDef.h (_STATGETTYPENAME; asserts pinned). hdrcheck2
   =same for default + every existing macro; includer proof 248 SAME / 0 DIFF. TABLE_CHANGES 4 deletes; 20 slot lines (slotscreen ok, manifest names
   checked); relabel.tsv 2 lines (0x00703780 vfunc_64 -> IsCover, 0x007042A0 _unattributed ~CSharedOwner_007042a0 -> CThingObject ~CThingObject);
   EXPECTED_MOVES 7 (5 to agree_pdb from agree_unverified / standin, 0x00838A00 and 0x0087C490 split_fixable -> agree_pdb; 0x0087C420
   split_unknown -> split_fixable, NAME_FIXES 1-2).
2. runs/uPS -- 0x0083D940 CThingPhysicalSwitch::SerialiseGameState (scope 3), respell QAE_NPAV (made-up) -> UAE_NAAV (Ego_r + FableWin), port.
   RELOCATION_MATCH PASS strict; pk 0 NEQ; land_check pre (no-claim) PASS. Header CThingPhysicalSwitch.h new add-only _SERIALISE (hdrcheck2 =same,
   17 includers 0 differ). No table lines; EXPECTED_MOVES 1 (agree_unverified -> agree_pdb). READY.
3. runs/uVL -- 0x0083B3B0 CThingVillage::DrawIsDrawable onto PeekComponent (scope 2, one of 0x004C7A70's five made-up binders). RELOCATION_MATCH PASS
   strict; pk 0 NEQ; land_check pre (no-claim) PASS. No header change. TABLE_CHANGES 1 delete (?GetDisplayEngine@@YAPAVCDisplayEngine@@XZ).
   EXPECTED_MOVES none (0x004C7A70 stays split on its four other made-up binders). READY.

## T3 lines a run ports
- uPS: T3 nf310 line 1021 (0x006A5AF0 binders): ports 0x0083D940, the last binder its reason column names that was still declared non-virtual with
  CPersistContext* (0x0083C230 landed in beh26_uSW, 0x00837CE0 earlier); binds.py 006a5af0 now shows only the PDB spelling
  (self, binder 0x006628E0, landed leaf); 0x00837CE0's self is the PDB virtual. Whether the line closes is the coordinator's call. It names the binders only in its reason
  column, so the holds stage passes without T3PORT.
- uOB, uVL: none (holds.py: no T3 line names their rows).
- nf437 line 3086: not started (HELD.tsv); no change.

## Recipe notes
- OnCreate 0x007032F0: retail's sprite test is CThing::GetTCOfLeafType<NGraphicAppearance::CTCGraphicAppearanceSprite> (FableWin instantiation at
  0x01D87B00, in thing_object's COMDAT run): FABLE_RETAIL_CTHING_GETTC_EXPANDED + _GETTCOFLEAFTYPE with the sprite's inline StatGetInterfaceType /
  StatGetClassTypeName gives the 380 bytes on the first trial. ValidateInitialisation (protected) is reachable through the existing
  FABLE_RETAIL_CREATURE_ONCREATE_PASS27 declarations in CThingPhysical.h (declarations only; nothing else in CThingPhysical.h depends on it), so no
  CThingPhysical.h edit.
- IsOfType 0x0087C420: an external GetSubDef<COccupiableDef> DIFFs under all four CDefPointer release forms (95 bytes; POINTEE 119) (the escaped out-pointer: zero
  store before the push, `mov edx,[eax+4] ... add eax,4 ; dec edx ; mov [eax],edx`). The shared CDefClassBase_GetSubDef.h body with
  FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE (0x0066BC10 precedent) gives EQ 76, and its COMDAT is EQ 182 against 0x0087C490 (retail's same TU).
  It needs T::StatGetTypeName(), hence the COccupiableDef.h request.
- The ctor TU's implicit ~CThingObject and ??_G both match retail (EQ 41 / EQ 28), as BEH26 measured; the thin rows drop the HEAD /Oa flag
  (noflags.txt).
- 0x00415FD3's real name is ?ConvertWFToSeconds@CMainGameComponent@@SIMM@Z (Ego_r + FableWin): a static __fastcall whose single float argument
  goes on the stack, which explains the `ret 4` with ecx unused (NAME_FIXES 3); it blocks 0x00702C60 (HELD.tsv).
- vland's WARN RELOC_NAME on 0x00704280 (`??1CThingObject@@UAE@XZ -> 007042a0 labelled '_unattributed::~CSharedOwner_007042a0'`) is the catalog
  name relabel.tsv fixes (expected to clear after the relabel; not regraded after it).

## Headers touched
Mine: engine/CThingObject.h, engine/CTCSinglePersonOccupiable.h, engine/CThingPhysicalSwitch.h. Not named in my set and not in BRIEF_DEF21's set
(checked the DEF header-set chain: engine/*Def.h, the def-base headers, the listed DEF-touched headers, COpinionReactionManager.h, the NUISystem
headers, the six granted BEH headers): engine/NGraphicAppearance_CTCGraphicAppearanceSprite.h (edited), engine/EOccupyType.h (new). In DEF's set:
engine/COccupiableDef.h (HEADER_REQUESTS 1; not in agentDEF21/HEADERS at hand-back, which holds only NUISystem_CComponent.h). No CThing.h macro added.

## Not reached / held (HELD.tsv)
0x00702C60 (needs the 0x00415FD3 ConvertWFToSeconds respell and the 0x0096F570 port as one unit); 0x00849700 / 0x00849380 / 0x00833010 (large ports,
not started for context); 0x00411010's template Transfer respell (needs the 49-site caller object scan); scope 4 (T3 nf437 six rows; the behaviour pool
rows in beh_unlanded.tsv) not started for context.

RULINGS_NEEDED.tsv: none. HEADER_REQUESTS.tsv: 1 (COccupiableDef.h). NAME_FIXES.tsv: 3 (0x0087C420's two remaining binders 0x006A89E0 / 0x006A8930;
0x00415FD3). DESCRIPTIVE_NAMES.tsv: none (every name is a PDB spelling; one-PDB-set names marked in the rows: ??_GCThingObject, ??1CThingObject,
COccupiableDef::StatGetTypeName, the sprite statics, GetTCOfLeafType<Sprite>, CMainGameComponent::IsEditorActive).
Cleanup at hand-back: trk/rec.json, work/trk_*, shadow, lvw_*, lc/ and scratch/ deleted (tools/headrec.sh rebuilds rec.json); the working overlay copies
($A/HEADERS, HREQ, base) were removed: each runs/<run>/HEADERS is authoritative.
