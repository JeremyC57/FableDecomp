# STATE_CX1 (link-first producer CX1: Codex-released items). Stopped 2026-12-19 08:00 on the owner's stop order.
Nothing committed or pushed by CX1. Nothing in the main clone touched. $W = $S/wt_cx1 is reset by the tools at each build.
List: $S/p9_cx1/cx1_list.tsv (952). open.tsv = the list at head (addr, group, status, n_def, self, tracker, fam[dtor/gdel/vecdel/o], map_tier, map_name,
cxd folder, cxd_name, cxd_basis, cxd_left, file). w/: survey.tsv join.tsv evid.tsv triples.tsv g2_wb.tsv. ns/ = fresh tracker (NAMES.tsv).
env: `source $S/p9_cx1/env.sh` (main's p9_cx1.env + FABLE_LANE=P1 FABLE_LANE_ALSO="P2 P3 CODEX", FABLE_PENDING=.../2026-12-19_cx1, PROOT).
Kit dir kits/<KIT>: KIT.tsv, src/<addr>.cpp, HDRS.txt (names of hdr/<Header>.patch = diff HEAD header vs proot header), META.json, optional HAND.in.
Build + gate one kit: `bash tools/run_kits.sh <KIT>` (mk_cx1.sh -> reserved.py --kit -> finish_cx1.py -> gd_gate.sh -> post_gate.sh). One at a time ($W is shared by builds).
Header opt-ins live only in the proot copy ($S/p9_cx1/proot/rebuild/include/engine) and as patches in hdr/. `tools/mkproot.sh` rebuilds proot from $W
and wipes them: re-apply with `patch -p0 rebuild/include/engine/<H>.h < hdr/<H>.patch` inside proot.

## Kits

### CX1_MINIMAP_1: GATES_PASS, reported, main committed and queued it
- Output: $S/codex_review/kits/CX1_MINIMAP_1 (gated at c522d03c3b). Work dir: $S/p9_cx1/kits/CX1_MINIMAP_1.
- Rows: 0066c7a0 -> ?ReleaseSurface@CRegionMinimap@@QAEXXZ (Ego_r + FableWin), caller 00829d90. Group 1, one collision cleared.
- Next step: none.

### CX1_ANON_1: IN PROGRESS (sources proven, kit not built with the needed HAND lines; NOT gated)
- Work dir: $S/p9_cx1/kits/CX1_ANON_1 (KIT.tsv, src/ 7 callers, HAND.in, META.json). No output dir (I deleted the stale one, see below).
- Rows (group 3, unresolved without alias): callers 0068d700, 008090e0, 00862ec0, 00859a70, 00788555, 004c11f0, 004bc4f0 now declare six file-static helpers
  in `namespace { }` with the PDB signatures: 0068d5f0 PreProcessStickVector, 00802b60 GetTargetingRangeForTarget, 008619c0 AddCombinationIdles,
  00859040 GetThingDoingDamageFromCreatureAndEventName, 00787c62 GetUpdateTimeForThing, 004bbf00 GetRenderPositionForThing (2 callers). Each name is in
  Ego_r.pdb + FableWin.pdb and equals the target row's own self (hash aside). All seven caller sources grade RELOCATION_MATCH in try.sh.
- What happened: first build proved 0 rows ("no kit pair is respelt in the new object") because the new objects carry path hashes
  (004bc4f0 ?A0x28baedcf, 004c11f0 323a1a9a, 0068d700 e26aac0b, 00788555 a6d5f000, 008090e0 988dcc5c, 00859a70 5be7a080, 00862ec0 43d6e4f1), not the
  PDB hash. That empty kit still passed the gate (a pass over nothing), so I deleted $S/codex_review/kits/CX1_ANON_1. I wrote HAND.in (owner, old, new with the
  emitted hash, target) and restarted; the rebuild was still waiting for a gate slot at the stop order and I stopped it. It has never run with HAND.in.
- Next step: `bash tools/run_kits.sh CX1_ANON_1`; check build.log says 7 rows proven and LEFT.tsv is header only before trusting the gate.
- Open risk: the hashes in HAND.in come from try.sh objects built from the kit path; if the build in $W emits other hashes (the hash follows the source path),
  read them from kits/CX1_ANON_1/_work objects and correct HAND.in. Attempts so far: 1 build.

### CX1_PDBSELF_1: IN PROGRESS (fully prepared, never built)
- Work dir: $S/p9_cx1/kits/CX1_PDBSELF_1. Headers: hdr/NInventory_CTCInventoryBase.patch, CTCBuyableHouse.patch, CTCActionUseBase.patch.
- Rows (group 1): 005bc4cb -> ?SetBuildingThing@CTCInventoryBase@NInventory@@QAEXPAVCThing@@@Z (caller 00773b20); 006bf890 ->
  ?GetIsInitiallyEmpty@CTCBuyableHouse@@QBE_NXZ (caller 0072f9e0); 007eabe0 -> ?SnapsToActionPoint@CTCActionUseBase@@QBE_NXZ (caller 0069fce0). Ego_r + FableWin each.
- try.sh: three selfs MATCH; 0072f9e0 and 0069fce0 RELOCATION_MATCH; 00773b20 DIFFER under default flags, and so does its HEAD source (the row needs its
  catalog flags; the kit build uses them). reserved.py address check: all six free.
- Next step: `bash tools/run_kits.sh CX1_PDBSELF_1`. If 00773b20 is LEFT, compare against HEAD with the catalog flags.

### CX1_PDBSELF_2: IN PROGRESS (fully prepared, never built)
- Work dir: $S/p9_cx1/kits/CX1_PDBSELF_2. Headers: hdr/CAFile.patch, CTexture.patch, CThingAICreature.patch, CDrawMiniMap.patch.
- Rows (group 1): 00997b30 -> ?GetSafeSectorSize@CAFile@@SIJXZ (caller 00502170); 009f9d50 -> ?IsBusy@CTexture@@QBE_NXZ (callers 00a69810, 00a69830);
  0082fec0 -> ?PeekPLoudestDetectableSound@CThingAICreature@@QBEPBVCThingGameObject@@XZ (callers 00911630, 00933aa0); 00643ea2 ->
  ?ForceToBeNotCentered@CDrawMiniMap@NPlayerGui@@QAEXXZ (caller 004378e0). Each: Ego_r + FableWin and the address order of its neighbours (tools/nbr.py);
  evidence per row in META.json.
- try.sh: four selfs MATCH, six callers RELOCATION_MATCH. reserved.py address check: all ten free.
- Next step: `bash tools/run_kits.sh CX1_PDBSELF_2`.
- Note: 004378e0 keeps its own stand-in self `T::Run` (one of the 89 definers of that spelling; not on my list).

### CX1_FWD_1: IN PROGRESS (sources and headers done; KIT.tsv, HDRS.txt, META.json not written)
- Work dir: $S/p9_cx1/kits/CX1_FWD_1/src (7 files). Headers: hdr/CPlayerGui.patch, CThingPhysical.patch, CGameScriptInterface.patch (two blocks: NSCRIPT form and
  flat form), CDisplayEngine.patch.
- Rows (group 1; three of the 89 rows that all define the pad forwarder `T::Run`): 00437910 ->
  ?GetPerceivedThings@CPlayerGui@@QAEXAAV?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@@Z (caller 008a8440); 006a4dc0 ->
  ?ApplyAcceleration@CThingPhysical@@QAEXABVC3DVector@@@Z (callers 007038d0, 00846410); 006e7280 -> ?StartLetterBox@CGameScriptInterface@@IAEXMMM@Z
  (caller 0089b110). Each: Ego_r + FableWin and neighbour address order (nbr.py output: 004378f0/00437900/00437920; 006a4d90/006a4dd0; 006e7270/006e7290).
- try.sh: all seven RELOCATION_MATCH.
- The three selfs now bind their callees under the tracker names (0064d3a5 NPlayerGui::CDrawPerceivers::GetPerceivedThings, 006b0210
  CTCPhysicsBase::ApplyAcceleration, 00434ba0 CDisplayEngine::StartLetterBoxMode). Those three target rows are tracker `split_fixable`: their own selfs are still
  stand-ins (00434ba0 defines `StartLetterBoxMode` on a local `CDisplayEngine_Methods`). CHECK before gating that the link probe resolves these through an
  alias; if not, the kit moves an unresolved item rather than clearing one, and the callee rows must be respelt in the same kit.
- 008a8440 keeps its global `g_HeroPerceptionManager` under its landed type (so the data symbol is unchanged) and casts it to the bodiless CPlayerGui; it also
  keeps its three-pointer view of the vector and casts it. Honest but not pretty; a retype onto engine/CPlayerGui.h would be the clean form.
- Next step: write KIT.tsv (three X_self self_other lines, owners as above), HDRS.txt (CPlayerGui, CThingPhysical, CGameScriptInterface, CDisplayEngine),
  META.json (copy the shape of CX1_PDBSELF_2), run reserved.py on the ten addresses (not done yet), then run_kits.sh.

## Survey of the list at head (open.tsv, 952 lines)
| group | libpk/LHA block 0x00C0-0x00C8 | elsewhere |
|---|---|---|
| 1 collision | 551: 169 dtor, 166 `??_G` (free stand-in), 121 `VecDel` stand-in, 95 other | 215: 208 other, 2 dtor, 2 gdel, 3 vecdel |
| 2 wrong binding | 91 | 68 |
| 3 unresolved, no alias | 4 | 20 |
| HOLDS | 1 | 2 |
- 007aed40 is on the list but already fixed at head (LF1_BOSS_1): drop it.
- Group 1 elsewhere (215) by Codex proposal basis: 36 pdb, 23 one-pdb, 100 std (STLport template instances), 2 one-source, 6 sdk (DirectShow), 48 no proposal.
  Covered by my kits: 0066c7a0 (gated); 005bc4cb 006bf890 007eabe0 00997b30 009f9d50 0082fec0 00643ea2 00437910 006a4dc0 006e7280 (in progress).
  Next proven candidates, not started: 00406df0 ?Release@CUserProfileManager@@SIXXZ (caller 00401b80), 005bc4d8 Draw@CTCInventoryBase, 005c1981 and 008119a0
  CCountedPointer DeleteData, 00aa7580 ~CChunkedFileSaver, 00af2910 RegisterPSC, 00bdc4f0 CloseStaticMap, 00bddb90 / 00bddc00 CQuadTreeElement ClearCache / Clear,
  0055a3d0 CDraggable::Initialise, eleven Def-class destructors 004567db .. 00458476. None re-proved by me yet.
  The 100 `std` rows are pick-any template instances whose stand-in spelling is shared by up to 146 rows; each needs its real T proven (never made up) and its
  callers respelt. Not started.
- Group 3 elsewhere: 7 callers staged in CX1_ANON_1. Notes on the rest: 00697a50 (caller 0069ac30 declares a static __stdcall CGameCameraManager member; the PDB
  name is an anonymous-namespace __fastcall taking CCountedPointer<const NCameraModes::CBase>), 00815f00 (callers 008168b0 / 008169b0; PDB signature uses
  NHitLocations::THitLocationIntersectionElement const*), 00925780 (caller 00924a90; sibling 00924930 is already anonymous), 00970420 (caller 0096ff10 binds the
  wrong class), 0098dd10 / 0098dd90 (CShaderStats anonymous ctor / dtor; callers 01223ce0, 0098de70, 0122a4b0). Not looked at: 004adcb0, 004cb640, 004cfd80,
  0071edd0, 0080e530, 0080e5d0, 0081e030, 00c14a50, 00c1c820, 00c3c370, 00c8e790, 00cb0ca0.
- Group 2 (159): 88 are "strong" items (the caller row defines its own copy under another stand-in than the target's self, e.g. 004b96f0 <- 00944730); each
  needs a declaration edit plus a respell by hand. LF4's triage is in $S/p9_lf4/w/codex_released.tsv. Not started.
- HOLDS (3), no attempt made: 0055af30 (name fix from MC3_SLOTS_3 -> ?OnDeactivate@CClickable@NUISystem@@MAEXXZ), 00a5fb70 (retype 0x00A60050 onto the shared
  input headers first), 00c0f440 (MC4_LIBPK_1 name fix -> PKCTRList<...>::GetFirst, descriptive).

## libpk/LHA destructor block under main's rulings (no kit built, no row attempted)
- 171 destructors all define `??1T@@QAE@XZ`; 292 scalar deleting destructors: 168 under the free `CLandscapeBackgroundPatch_vector_deleting_destructor`
  stand-in, 124 under `?VecDel@T@@QAEPAXI@Z`. (Counts from the first survey; the table above is the list at head.)
- Of the 292: 233 sit in a retail vftable slot; 59 have no absolute reference. 213 call a destructor on my list (167 of those have a Codex name), 79 call one
  outside it. Many destructors store a base vftable (e.g. 0x012B1AB0), so the stored constant alone does not name the class.
- Split under the rulings (planned, not verified row by row): the 233 slot rows may only become the virtual `??_G<Class>@@UAEPAXI@Z` emitted with the class
  vftable; every one that cannot goes to hold with tag `awaiting rule-3 pilot decision (gthin)`. The 59 unreferenced rows may take the `delete p` form only with
  no slot / data reference and a class proven from the destructor they call, each with a descriptive_names line. The 171 destructors: exact retail spelling
  (`UAE` when virtual) or hold.
- Not checked yet: whether 0x00C09810 / 0x00C13590 sit in a retail vftable slot (main asked for a NAME_FIXES line if so). Data to start from: w/triples.tsv
  (family, first call target, vslot refs) and tools/absref.py.

## Holds
None formally. No item has had six attempts. The three HOLDS-group items and everything listed as "not started" above are simply untouched.

## NAME_FIXES
None proven. Candidates I noticed but did not prove: 00434ba0 self should be ?StartLetterBoxMode@CDisplayEngine@@QAEXMMM@Z (Ego_r; now on a local
`CDisplayEngine_Methods`); 004378e0 self is the pad forwarder `T::Run` (a CPlayerGui forwarder to ForceToBeNotCentered; I found no PDB name for it).
RETAIL BUG lines: none.

## Only in my head
- A gate pass does not mean the kit did anything: check `rows proven` in build.log and that LEFT.tsv is header only (CX1_ANON_1 passed empty).
- Anonymous-namespace respells need HAND.in with the hash the new object emits; respell_batch's kit-pair check is exact.
- Never put an old stand-in mangled spelling or old `Class::member` in a source comment (land_check 3b residual grep).
- Do not change the type of a landed global in a caller (it changes the data symbol); cast instead.
- try.sh with an empty LEN argument takes the row length from the tables (landed rows).
- A header anchor can occur in several class forms of one header (CTexture.h, CDrawMiniMap.h): insert by line, then read the diff. All patches in hdr/ are
  add-only (0 removed lines, checked for the eight written today).
- Engine CGameScriptInterface.h has two forms (FABLE_RETAIL_NSCRIPT and flat); 0089b110 is on the flat one, hence the second opt-in block.

## Rulings (main, 2026-12-19) on the libpk/LHA dtor block
- CX1_MINIMAP_1 committed+queued. env wrapper OK (lane P1 + ALSO, DECISIONS lane CODEX). Keep CX1_owned.txt out of own pause files.
- ??_G: vftable-slot rows (233): ONLY the virtual `??_G<Class>@@UAEPAXI@Z` emitted with the class vftable, per class, where the header models
  the vftable (or guarded opt-in can) and vtgate2 is not worse. Non-virtual `delete p` form REFUSED for slot rows. gthin = rule 3: do not ask.
  Slot rows that cannot: HOLD, tag `awaiting rule-3 pilot decision (gthin)` + one-line reason each.
- 59 unreferenced ??_G rows: `delete p` form OK only where no vftable slot / data ref anywhere and class proven from the dtor it calls;
  descriptive_names line per row. Else hold with the same tag.
- If 0x00C09810 / 0x00C13590 sit in a retail vftable slot -> NAME_FIXES.tsv, do not copy.
- Class identity: from the vftable whose slot holds the ??_G; dtor class from the ??_G calling it; first vftable stored = own class; cross-check RTTI.
  Never make up T; no evidence -> descriptive per-class name + descriptive line, or hold.
- Spelling conflicts: TPI name only after re-proving from two sources myself; respell landed callers in same kit (guarded opt-in). If class must turn
  virtual and that cannot be a guarded opt-in: report + hold (never fall back to callers' wrong spelling). Proven beats descriptive; list the line to strike.
- 171 dtors: exact retail spelling (UAE when virtual) or hold.
