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

## RESUMED 2026-12-19 08:25 (stop lifted; work until every list item is (a) gated+reported, (b) cleared at HEAD, (c) held with reason)
Ledger: `python3 tools/account.py` writes ACCOUNT.tsv (addr, group, state a/b/c/w/-, kit, note) from kits/*/KIT.tsv + kits/STATUS.tsv + holds.tsv.
Keep kits/STATUS.tsv (kit, state, note) and holds.tsv (addr, state, note) current; they are the record of what was reported.
Queue files: kits/run_q*.out (one build/gate at a time, $W is shared). Start: `bash tools/run_kits.sh KIT...`.

### Kits since the resume (state in kits/STATUS.tsv)
- reported: ANON_1, PDBSELF_1, FWD_1, CODAFREE_1, PDBSELF_3 (all committed/queued or landed by main).
- gating / queued: ANON_2 (two anon callee respells; needs MOVES_ADD.tsv + table dedupe), PDBSELF_2 (CAFile::GetSafeSectorSize 00997b30,
  CTexture::IsBusy 009f9d50, CThingAICreature::PeekPLoudestDetectableSound 0082fec0; 4th binder 00933ae0 added after a tracker stop),
  CODAFREE_2 (34 parked ??_G rows, callee only; rebuild at tip, then tools/strongdef_trim.sh + post_gate.sh), PDBSELF_4 (CTCInventoryBase::Draw
  005bc4d8 with callers 0061b3c0 0072dac0; CUserProfileManager::Release 00406df0 with caller 00401b80), DELDATA_1 (six
  CCountedPointer<NPlayerGui::CDraw*>::DeleteData), DEFDTOR_1 (11 implicit def destructors; owner ruling: implicit destructors are outside rule 3,
  four conditions cited per row), CPTR_1 (4 DeleteData, 2 ShareData, 2 Reset + 3 callers; header opt-in CTCSpotLight class key), GFSER_1 (four
  GFSerialiseVectorBinaryOut<T>; row-local template body as landed 0x005665B0: tell main, may count as rule 3).

### Rulings since the resume
- Anonymous-namespace callee respells: "renamed, moved to the anon-across-TU bucket", never "cleared".
- Flat-form (GENERATED) header opt-ins are fine when guarded, add-only and listed in the kit NOTES.
- Parked plan5 rows are free for callee-only respell (plan6 queue line addr:LF-CX1:CODAFREE_2).
- A COMPILE_FAIL candidate in step 3d is never waved through: report row + log to main (fixed once in cc.py, add945de8f).
- Table adds: one spelling per target once the ?A0x hash is stripped; finish_cx1.py drops later adds (say which in NOTES).
- Rule 3: strong -> pick-any needs a pilot slot (pilot full). NOT rule 3: explicit template instantiation from a shared header; compiler-generated
  destructors in the implicit form (owner 2026-12-19, EXTRA_RULES 9ae962fe7f; cite PDB compgenx flag via plan4_lane/p4a/vft1/pdb/meth.py on
  $S/tpi_chk/{Ego_r,FableWin}.tpi, no own-vftable store, RELOCATION_MATCH, PDB name + RTTI class). The ~233 vftable-slot ??_G rows stay held.
- STRONGDEF.txt over 400 KB that is all HEAD debt: tools/strongdef_trim.sh KIT (keeps the full list in strongdef_full/, re-runs step 10).
- 00c3c370 (group 3): after CODAFREE_2 lands report "cleared except 00c3cd00"; 00c3cd00 is a hold with its attempts listed.
- 007aed40: dropped (already fixed at HEAD).

### Gotchas learned since the resume
- Before building a self respell, list every binder: `bash tools/binders.sh ADDR` (table lines at tip + census cache). A binder left on an old
  spelling keeps the address split (tracker stop: split_unknown -> split_fixable).
- Stale census cache entry for another row (text hit on an old stand-in in its comment): refresh with
  `FABLE_ROOT=$W S=$S CENSUS_TAG=cx1 python3 $S/census/drv.py 0 1 <file with addresses>`; then respell_batch writes RESIDUAL_OK itself.
- A caller must not gain COMDAT copies: for a template member call use an explicit specialisation declaration without a body
  (`template <> void CCountedPointer<T>::Reset(T*);`), so the object only references the retail copy.
- Class key: VC7.1 mangles by the first declaration's key; a nested `struct` in a shared header can be given the `class` key by an opt-in that
  wraps the opening line (#ifdef class X { public: #else struct X { #endif), add-only.
- A shared header included without the defines other includers use can make cl.exe spin (CTCSpotLight.h with _BASES alone): copy the define
  block of a landed includer; always run tries under `timeout`.
- Def-class implicit destructors: tools/gen_defdtor.py (members from the Ego_r layout; emission harness as landed 0x00458111).
- README queue subject counts rows.txt (fixed in finish_cx1.py).
- Header patches must be regenerated against the fetched tip (w/<H>.tip.h -> proot edit -> diff into hdr/<H>.patch) once an earlier kit touching
  the same header has landed.

## CX1b (Opus successor) took over 2026-12-19 09:42
- Tip = 1ba99f4f9b (CODAFREE_1, PDBSELF_1, FWD_1, PDBSELF_3 landed). Orphaned CX1 background chain still running, left alone:
  q8 = run_kits PDBSELF_2 DEFDTOR_1 CPTR_1 (pid 13808); then q9 = GFSER_1 (META finished, 005665b0 in in-flight, reserved run);
  then q10 = PDBSELF_4 (Release half only; KIT.tsv already split to 00406df0).
- q7 (09:32-09:39, at 1ba99f4f9b = tip): ANON_2 GATES_PASS (TABLE_DEDUP of the duplicate anon add), CODAFREE_2 GATES_PASS (STRONGDEF trimmed).
  Both still to be checked against main's rulings and reported by CX1b.
- Open: INVDRAW_1 (port 0061b3c0 / 0072dac0 onto engine/NInventory_CTCInventoryBase.h), DELDATA_1 (q6 CHAIN_STOP tracker, look).

### CX1b stop (owner order, 2026-12-19 ~09:50). CX1b started no build, gate or background job; changed no file except this STATE and TOOLS_CX1b.txt.
What CX1b did: read the brief/state/logs, checked tip (1ba99f4f9b, no newer commit), confirmed q7 results, inspected the ANON_2 and CODAFREE_2 output kits.
Nothing was reported to main by CX1b before the stop (the two GATES_PASS kits below were never sent).

Still running at stop (CX1's orphaned chain, NOT CX1b's; left alone per order; main decides whether to let it finish or kill it):
- pid 13808 `run_kits.sh CX1_PDBSELF_2 CX1_DEFDTOR_1 CX1_CPTR_1` > kits/run_q8.out (PDBSELF_2 at RESERVED_OK, gating); pid 30383 is its waiting parent.
- pid 30900 subshell: after ALL_DONE in run_q8.out runs `run_kits.sh CX1_GFSER_1` > kits/run_q9.out.
- pid 5180 subshell: after ALL_DONE in run_q9.out runs `run_kits.sh CX1_PDBSELF_4` > kits/run_q10.out.
  These write $W (wt_cx1) and the gate slot; if killed mid-run, $W must be reset (`git -C $W checkout --detach -f FETCH_HEAD` + clean) before reuse.

Kit status and next step:
- CX1_ANON_2: GATES_PASS at 1ba99f4f9b (= tip), q7. Output $S/codex_review/kits/CX1_ANON_2, 3 rows, 2 moves (00697a50, 00925780 split_fixable -> agree_pdb).
  NOTES already say the duplicate anon reloc_bindings add (caller 0069b650, ?A0xf3ed0a83) was dropped and both callers still bind (anon bucket, renamed not cleared).
  Next: report to main as KIT_CX1_ANON_2_GATES_PASS (README heading "Link items cleared (2)" contradicts its own text "not cleared": reword to "renamed").
- CX1_CODAFREE_2: GATES_PASS at 1ba99f4f9b (= tip; CODAFREE_1 d6f5cdd727 is under it, so main's "rebuild at tip" is already met), q7. 34 rows, 0 moves.
  STRONGDEF trimmed to 2 HEAD-debt summary lines + regenerate command; full list $S/p9_cx1/strongdef_full/CX1_CODAFREE_2.STRONGDEF.txt, noted in README.
  Next: report; 00c3c370 = "cleared except 00c3cd00". 00c3cd00 (reaches CodaFree via `delete` on a class operator) has NO attempts yet: needs >=6 attempts or a ruling before it is a hold.
- CX1_PDBSELF_2: in q8 (running). Next: read run_q8.out; if GATES_PASS, check build.log rows proven / LEFT.tsv header-only, report.
- CX1_DEFDTOR_1: in q8 after PDBSELF_2. Approved by owner ruling (not rule 3). README per row must cite: compgenx flag both PDBs, no own-vftable store, RELOCATION_MATCH (gate 5, strongdef, link clean), PDB name + RTTI class. Check after gate.
- CX1_CPTR_1: in q8 after DEFDTOR_1. Explicit CCountedPointer instantiations, not rule 3. Report if pass.
- CX1_GFSER_1: queued as q9 (META finished by CX1 per ruling (b), 005665b0 in in-flight, reserved check done). Check 005665b0 stays RELOCATION_MATCH; else drop it from the kit.
- CX1_PDBSELF_4: queued as q10, Release half only (KIT.tsv = 00406df0 + caller 00401b80; META Draw evidence removed). Re-gate result to report on its own.
- CX1_INVDRAW_1: work dir has KIT.tsv, META.json, HDRS.txt, src/005bc4d8.cpp 0061b3c0.cpp 0072dac0.cpp; port of the two callers onto
  engine/NInventory_CTCInventoryBase.h (FABLE_RETAIL_CTCINVENTORYBASE_DRAW, hport first pass, no local class / reinterpret_cast) NOT started by CX1b. Not built.
- CX1_DELDATA_1: q6 CHAIN_STOP tracker (6 mismatches). Output dir exists but no pass. Next: read gate/CX1_DELDATA_1.log + FINDINGS.tsv, likely binders (tools/binders.sh) or census refresh, rebuild.
- Rest of the 952 list: as in the survey above (groups 2/3, non-libpk collisions, libpk block); ~233 vftable-slot ??_G rows held "awaiting rule-3 pilot decision".
In-flight file $S/p7_inflight/CX1.txt still lists every address of the open kits above (keep until they are reported or dropped).
Only in CX1b's head: nothing beyond the above.

## CX1c (Opus, third producer) took over 2026-12-19 14:33 (container restarted; no CX1/CX1b process alive)
- Landed since the stop: CX1_ANON_2 (ca904e9e2a), CX1_CODAFREE_2 (5e4add26dc), LF_CODAFREE_3 (00c3cd00 cleared), LF_SPAWN1_1, MCH_JAMES_1, MCH_WILLENFLAME_1.
- $W synced to d0eeeb824c. Stash "CX1 orphaned chain (q8-q10)" kept: it is only PDBSELF_2 applied mid-gate; kits are rebuilt from kits/ dirs.
- q11 = run_kits PDBSELF_2 DEFDTOR_1 CPTR_1 at d0eeeb824c (kits/run_q11.out). Then GFSER_1, PDBSELF_4 (Release), INVDRAW_1, DELDATA_1.
### CX1c progress (15:05)
- Tools added by CX1c: tools/tryc.sh + tools/symdiffc.sh (try / symbol diff against proot_c = git archive of the tip include tree + kit
  opt-ins, so tries never read $W while a build runs; re-make proot_c when the tip moves). mk_cx1.sh: LEFT_ADD.tsv appended to LEFT.tsv.
  finish_cx1.py: META `renamed` (list) -> "Link items renamed (n)" and `cleared_n` overrides the cleared count.
- Ruling (main, 15:00): binders that are template instances / small rows are respelt in the same kit; for real-function binders keep the old
  spelling, MOVES_ADD split_unknown->split_fixable, LEFT_ADD line "binder respell left for a follow-up kit", README "renamed" not "cleared".
  Follow-up kit later: 008113c0 (->008119a0), 009d58d0 (->009d6a60), 00461acd (->00461b5c).
- PDBSELF_2 reported (d0eeeb824c). PDBSELF_4 (Release) reported (286118c08c). CPTR_2 (0067fc10) HOLD, 7 attempts in holds.tsv.
- q12: INVDRAW_1 gating (expect tracker stop on 005bc6d6 split_fixable -> MOVES_ADD written, rebuild). q13 queued: GFSER_1 (005665b0 dropped,
  pragma moved before the instantiation), DEFDTOR_1 (HAND lines 0045720a/00457e03, vector<CCharString> dtor specialisation decl, 3 tests),
  DELDATA_1 (+6 Reset binders), CPTR_1 (+4 binders, 3 ruled follow-ups, 005c1981 VECTOR_DTOR_OUTOFLINE, ORACLE_EDITS.in).
### CX1c progress (16:0x)
- DELDATA_1 GATES_PASS (reported; landed 48f8c6e344). Tools: CXROOT=<root> picks the include root for tryc/clerr/symdiffc/runtest
  (env.sh exports PROOT, so do not use that name). proot_t = git archive of 4b52f20ccf include tree + INVDRAW/PDBSELF_5 patches.
- q13 results: GFSER_1 regrade LINK_FAIL (tests called the old stand-in) -> new tests; DEFDTOR_1 header-policy gain (local classes in
  tests) -> tests now forward-declare and call the row's Destroy<C>; CPTR_1 strongdef stop: landed Reset 0x005C1E91 (local vector
  skeleton) emitted a DIFFERENT DeleteData<vector<CCharString>> copy -> 005c1e91 added to CPTR_1 (shared STLport vector, copy IDENTICAL).
- q14 (GFSER_1, DEFDTOR_1, PDBSELF_5): GFSER_1 BUILD_FAILED again (tests defined CDefIndex/CDefString) -> forward declarations.
- Ruling (main, 15:1x) on 005bc6d6: (ii) full fix. INVDRAW_1 merged into CX1_INVDRAW_2: self 005bc6d6 on the PDB name; binders
  0055d5d0, 0056f090 (Experience, new opt-in), 00581ebd (CTCInventory), 0059c7c7 (Trade), 005faf50 (Map, new opt-in, /GS), 0061b3c0,
  plus 005bc4d8/0072dac0. All RELOCATION_MATCH on the shared headers; 005bc6d6 test links the row.
- q15 queued after q14: GFSER_1, CPTR_1, INVDRAW_2. Next: PKCTRList pilot, then the (b) binder follow-up kit.

## CX1c (19:3x, after the usage-limit break)
- Chain had stopped (no processes); wt_cx1 reset clean; q17 = CPTR_1 INVDRAW_2 DEFDTOR_1 PDBSELF_5 GFSER_1 (run_q17.out).
- CX1_PKLIST_1 built (kits/CX1_PKLIST_1; sources kitwork/pk): 7 respells + NEW row 00c09de0 (new/), TABLE_ADD ??_7 binding,
  VT_ACCEPT + logs (vtnortti, vt_*.expected, vt_012b1bc0_hand.txt), DESCRIPTIVE_ADD, ORACLE_EDITS.in. Queued q18 after q17 (run_q18.out).
- mk_cx1.sh now stages new rows (NEW_ROWS.in/BOUNDS.in/LABELS.in/SELF_NEW.in + new/<a>.cpp,_test.cpp) and copies TABLE_ADD,
  DESCRIPTIVE_ADD, VT_ACCEPT.tsv, logs/ (backup mk_cx1.sh.bak_pk).
- Next: other PKCTRList instances ~4 per kit (cheapest first), interleaved with non-libpk list items; (b) follow-up after CPTR_1 lands.
- NAME_FIXES candidate (CX1c 20:0x): landed self/binding 00c2dde0 = ??1?$PKCTRList@UCSegment@@@@UAE@XZ (witness 00c2dfc0) is the CSegmentList destructor:
  00c2dfc0 is slot 4 of 0x012B4788 (concrete CSegmentList table: slots 0-3 CSegmentNameComparator, slot 16 TransferAllFrom@CSegmentList 0x00C2DEB0).
  PKCTRList<CSegment>::~PKCTRList is 0x00C2DCC0 (called by ??_G 0x00C2DDC0, slot 4 of the abstract table 0x012B4740, ctor 0x00C2DCD0).
  So the CSegment PKCTRList instance is held until 00c2dde0/00c2dfc0 are respelt (one name per address).
- PKLIST_2 (CDriver CEvent CEventScript CLoadMessage) and PKLIST_3 (SDriverIndexNode SSampleIndexNode) built (kitwork/pk2/gen.py + mkpk.py),
  all rows graded (fwd MATCH, dtor/??_G/ctor RELOCATION_MATCH, tests PASS, ??_G copies IDENTICAL); waiting for the pilot to gate before queueing.
  Note for main: for 4 of the 6 tables RETAIL_LONGER's next dword is slot 0 of the list's stack-visitor table (code-referenced in its ForEach), not _purecall.

## 20:10 DEFDTOR_1 strongdef fix
- q17 DEFDTOR_1 CHAIN_STOP 6b: the ctor owners 00456795/00457e90/004583bd had no respell pair, so respell_batch reverted them (LEFT "no kit pair") and the gate compiled the HEAD copies.
- Fix: mk_cx1.sh OWNERS_ADD.in (backup tools/mk_cx1.sh.bak_own) stages them as FILES replace + OWNERS + LEAFEQ (leaf from self_symbols, else the Leaf line) and drops their LEFT lines.
- Requeued as q20 (waiter pid 10750, waits for run_q19 ALL_DONE). CPTR_1 got OWNERS_ADD.in 005c1e91 (main told).
- CSegmentList collision reported to main (00c2e030 is already ??1CSegmentList, table 012B47D0). Awaiting a class name for 012B4788 before PKLIST_SEG.
- 20:15 main ruled: (A) the 012B4788 class is CSegmentListBase (descriptive): 00c2dde0 ??1CSegmentListBase@@UAE@XZ, 00c2dfc0 ??_G, ctor 00C2DE90 ??0CSegmentListBase@@QAE@XZ; add-only in the header if the landed CSegmentList rows keep their bytes, else declaration-only; TransferAllFrom@CSegmentList and the other landed spellings stay. OWNERS_ADD approved (documented in TOOLS_CX1b.txt); CPTR_1 005c1e91 via OWNERS_ADD approved.
- 20:40 main: PKLIST_SEG NOT approved (six unresolved externals); CSegment instance + CSegmentListBase held (holds.tsv 00c2dde0 line, full analysis). DEFDTOR_1 at 10 rows approved; 00457ed6 + 00457e90 held (alignment 16 vs 1). gen.py unchanged (no CSegment instance).
- 20:32 chain: q23 = CHUNKSAVE_1 DEFDTOR_1 PDBSELF_5 GFSER_1 CPTR_1 PKLIST_1 (run_q23.out), then q24 = PKLIST_2..5 if PKLIST_1 passes (run_q24.out); one bash chain pid 15877.
  Fixes since q17: PDBSELF_5 (00aa7580 moved to CHUNKSAVE_1; HAND 0055a3d0 callee CClickable::Initialise), GFSER_1 (4 caller respells via template
  specialisation declarations, LEAFEQ because VC7.1 adds /alternatename; 0074de50 LEFT + MOVES_ADD for 004e89c5), CPTR_1 (005c1e91 full Leaf line:
  strict-leaf regrade fails on a cut-short Leaf), PKLIST_1 (census refreshed for 16 residual-hit rows via census/drv.py on proot_t; HAND line
  ??_7T@@6B@ -> ??_7CTypedListBase@@6B@ for every PKCTRList dtor row, also in mkpk.py). mk_cx1.sh now git-cleans untracked rebuild/src, rebuild/tests and
  labels_cx1_* after p5_reset (a stopped gate leaves new-row files; that dirtied q19/q20/q21).
- PKLIST_4 (SSampleHeader SDriverRecord CEventRecord CBufferedSample) and PKLIST_5 (SRegionNode CAmbientTrigger CAmbientChannel) built: gen.py + mkpk.py;
  all rows graded (grade_p45.out), ??_G copies IDENTICAL, binders only the ??_G rows, residual census complete. tools/resid_miss.py finds residual rows missing census.

## CX1c wind-down (20:36-20:45, owner order via main)
Chain stopped: killed my own pids 15877 (q23->q24 bash chain) and 15879 (run_kits.sh q23) at 20:36:27 while the DEFDTOR_1 gate ran; let that gate
(gd_gate 18872/18876) finish (20:36:45), then reset $S/wt_cx1 (only the regenerable DEFDTOR_1 kit build was in it; no stash needed). No CX1 process left.
Tip of wt_cx1: 5758d601c8 (INVDRAW_2 landed). Queue logs: kits/run_q23.out (CHUNKSAVE_1, DEFDTOR_1 ran), run_q24.out (never ran).

Kit status (kits/STATUS.tsv is authoritative):
- passed+reported this lane: INVDRAW_2 (landed 15278ad3e7), earlier PDBSELF_2/3/4, DELDATA_1 (see STATUS.tsv).
- CX1_CHUNKSAVE_1  STOPPED q23 tracker: own row 00aa7580 (??1T -> ??1CChunkedFileSaver@@UAE@XZ) fails objeq_rename (the new object also
  emits ??_7CChunkedFileSaver / ??_G pick-any copies: 4 sections vs 1) and the self leafeq also failed (not yet diagnosed: run
  kit/leafeq.py on the HEAD vs new objects with leaf ??1T@@QAE@XZ / ??1CChunkedFileSaver@@UAE@XZ). Possible fix: keep the destructor
  defined but stop emitting the vftable (declare a non-inline virtual elsewhere), or a HAND/leafeq map. Callers 00a9a2c0/00a9ce00 bind it.
- CX1_DEFDTOR_1    STOPPED q23 pk (step 5): OWNERS_ADD owners 00456795 / 004583bd now emit NEQ ??_GCCameraManagerDef@@UAEPAXI@Z /
  ??_GCSpecialAbilitiesCreatureTintDef@@UAEPAXI@Z copies "unbooked and reached by the leaf (book it or bind it)": the ??_G retail
  addresses are in the ctor's vftable slot; book them (pk-debt / bind to their retail ??_G rows) or drop OWNERS_ADD and accept LEFT.
  gate log: $S/p9_cx1/gate/CX1_DEFDTOR_1.log lines 59-68.
- CX1_PDBSELF_5, CX1_GFSER_1, CX1_CPTR_1, CX1_PKLIST_1: built, all fixes in (see 20:32 section), never gated (chain stopped).
- CX1_PKLIST_2..5: built and graded; queue only after PKLIST_1 passes (they reuse its pattern and HAND line).
- holds: holds.tsv (34 lines: CPTR_2/0067fc10, 00457ed6+00457e90 alignment, 00c2dde0 CSegment/CSegmentListBase, 15 placeholder-item
  PKCTRList instances x2, 007aed40).
- ACCOUNT.tsv refreshed 20:4x: a 27, b 12, c 32, built 44, w 1, open (-) 836 of 952.

Next steps, in order:
1. Requeue q25 = CX1_PDBSELF_5 CX1_GFSER_1 CX1_CPTR_1 CX1_PKLIST_1 (bash tools/run_kits.sh ... > kits/run_q25.out), then PKLIST_2..5 if PKLIST_1 passes.
   Report each GATES_PASS to main (kit path, gate line, rows, queue subject; GFSER_1: 0074de50 left as (b) follow-up; PDBSELF_5: 00aa7580 moved to CHUNKSAVE_1).
2. Fix DEFDTOR_1 (??_G booking, above) and CHUNKSAVE_1 (vftable emission / leafeq), requeue each.
3. (b) follow-up kit: 008113c0, 009d58d0, 00461acd, 0074de50 (after CPTR_1 lands).
4. Bulk classification of the rest (836 open): kitwork/gdel_survey.tsv (263 ??_G/vecdel: 71 rows sit in a vftable bound to a real class name
   (CSalRender*, CVSConstant*, CReverb*, CSample, CMemorySample, CRowTable, PKCDeferredBank, ...), 149 in placeholder vftables, 10 unbound, 33 unreferenced)
   -> holds tagged `awaiting rule-3 pilot decision (gthin)` with a one-line reason unless the class vftable can be emitted; kitwork/dtor_survey.tsv
   (141 dtor rows, mostly placeholder base vtables) likewise. Named candidates: 00c14770 CTCBaseShell, 00c10730/60/70/a0/d0 (CItemVisitor family),
   0067f560 CPhysicalPrimitiveBase, 00a2b6d0 ??_GCMeshData@C3DMeshInfo.
