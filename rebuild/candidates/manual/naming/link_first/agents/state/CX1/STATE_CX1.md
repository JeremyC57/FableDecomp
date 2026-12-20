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

## CX1d (Opus, fourth producer) took over 2026-12-19 21:2x (new container; no CX1c process; census final_refresh17 running)
Setup: $S/p9_cx1 restored from agent_tools/CX1 (tools/, hdr/, env.sh) and wip/2026-12-19/CX1 (kits/, kitwork/); state files from state/CX1.
- env.sh: `export S=...` added as line 1 (p9_cx1.env now says `S=$S`); /home/user/FableDecomp literals in resid_miss.py, kitwork/pk2/{gen,mkpk}.py point at $S/wt_cx1.
- The hand-back lost every kit's META.json, HDRS.txt, *.in (HAND.in, OWNERS_ADD.in, NEW_ROWS.in, BOUNDS.in, LABELS.in, SELF_NEW.in, ORACLE_EDITS.in)
  and logs/. Recovered: HAND.in = HAND.tsv minus header; header opt-ins = kits/<K>/hdr.patch (the rebuild/include part of edits.patch; all bases
  still equal HEAD blobs at 2754d84571), applied by a new mk_cx1.sh hook (`git apply $K/hdr.patch`; backup tools/mk_cx1.sh.bak_cx1d);
  META.json rewritten by hand from the row comments + STATE (PDBSELF_5, GFSER_1, CPTR_1 so far); CPTR_1 OWNERS_ADD.in = 005c1e91.
  kitwork/pk2 lacks test.tmpl / ctest.tmpl / out/, so gen.py / mkpk.py cannot rerun: PKLIST kits need their .in files + META + logs rebuilt from
  the kit contents (tools/pkmeta.py, to write).
- New tool: tools/build_only.sh KIT... = run_kits.sh without the gate (build, reserved, move accept, finish).
- In-flight $S/p7_inflight/CX1.txt pruned to the 159 addresses of the open kits (old list kept in $S/p9_cx1/CX1_inflight_inherited.txt).
- b01 (21:26, base 2754d84571, census mid-refresh): PDBSELF_5 built, 10 rows, 9 moves, RESERVED_OK; 2 LEFT lines "residual text hit with no
  census proof" (00838930, 006621a0 cache entries missing while the census refresh runs) -> rebuild after FINAL_OK. Tracker mismatch 00bdf0d0
  standin->catalog_standin is the pre-finish view (ORACLE_EDITS renames the catalog name; the gate applies it).
- RULING (main, ~22:00, owner; EXTRA_RULES "2026-12-19 night owner decision", 9d39a2b21c): rule 3 home changes approved at scale, pilot closed at 19.
  No slot needed for: inline + address-of scaffolding pick-any home (r16 / ET_1), Option S thin home, PeekTC / selection-fix forms.
  gthin (??_G / vecdel homes made thin) NOT approved: CX1d runs a 5-home mini-pilot (5 cheap ??_G rows from gdel_survey.tsv, ideally in vftables bound
  to a real class name; one or two kits) and reports; main rules on the other ~228 after. Guardrails: each home passes the full gate alone; README lists
  each home change (address, class, form, copies retired); a shape failing on two homes in a row stops for that family -> main with residue.
  Items held only as "awaiting rule-3 pilot decision" in an approved shape are workable again.
- 21:5x PKLIST: tools/pkmeta.py rebuilt HAND.in / ORACLE_EDITS.in / NEW_ROWS.in / BOUNDS.in / LABELS.in / SELF_NEW.in / META.json for PKLIST_1..5;
  proot_c (tools/mkproot_c.sh) + kitwork/pk2/tryc_all.sh compiled all ctor / ??_G objects (all RELOCATION_MATCH); tools/pklogs.py regenerated
  logs/ (vtnortti, vt_<a>.expected, vt_<vt>_hand.txt; w/vtroot2). PKLIST_5: SRegionNode instance dropped and held (HEAD binds its ??_7 spelling at
  0x012B7DF8, a derived CRegionList-like table; holds.tsv 00c469c0). DEFDTOR_1: NOHOME_BOOK.in (??_G copies booked addr:004567bf / 004583de;
  mk_cx1.sh hook appends it to OUT/NOHOME_BOOK.tsv, land_check 3n) + OWNERS_ADD.in 00456795 004583bd. finish_cx1.py now counts LEFT lines.
- AMENDMENT (main): home-change kits (incl. the gthin mini-pilot) are surveyed and prepared but NOT gated until main sends "RULE 3 CONFIRMED". Non-home-change kits unaffected.
- SCOPE LIMIT (main, EXTRA_RULES 6818530aa5, binding after RULE 3 CONFIRMED too): a home change retires only copies comdat_cmp reads IDENTICAL to the home (selection, bytes, relocation names); a differing copy keeps its own address and name. Applies to the gthin mini-pilot.
- RULINGS (main, 22:1x): (1) plan6/queue/P1.tsv line 85 addr:LF-CX1:PKLIST (75 parked PKLIST addresses), b81071d125. (2) DEFDTOR_1 (b) approved: 10 ??_G
  binders keep old callee spellings (LEFT "binder respell left for the gthin mini-pilot", MOVES_ADD split_unknown->split_fixable, "renamed" not "cleared",
  not in the queue subject). NOHOME_BOOK 004567bf / 004583de fine. (3) SRegionNode hold agreed. (4) gthin mini-pilot plan accepted (after DEFDTOR_1
  lands, gate only after RULE 3 CONFIRMED, retire only identical copies). (5) keep pkmeta.py / pklogs.py in tools for hand-back.
- CX1_BFOLLOW_1 prepared (kits/CX1_BFOLLOW_1; X_binder rows 008119a0/009d6a60/00461b5c, binders 008113c0 / 009d58d0 / 00461acd; all three tryc
  RELOCATION_MATCH, 009d58d0 with DELETEDATA_DECL_ONLY so no NEQ DeleteData copy). Build after CPTR_1 lands. 0074de50 not in it (needs a std::vector port
  of its own self + 0x0074D5D0 + binders: separate kit).
- 23:08 PDBSELF_5 GATES_PASS at d8f3355b8f (census FINAL_OK 5eb979f7b7), reported. g02 chain (tools/bg.sh = build_only + gate when LEFT has only ruled lines): GFSER_1 CPTR_1 PKLIST_1 CHUNKSAVE_1 DEFDTOR_1 (kits/g02.out).
- 23:3x GFSER_1 GATES_PASS at 677a0dc13b, reported. 0074de50 -> separate kit CX1_GFSER_2 (self is TransferVector<CDefIndex> per map; binder 0074b900).
- main: GFSER_1 queued afa03d96ec; GFSER_2 approved (0074de50 self -> TransferVector<CDefIndex> + std::vector port, binder 0074b900 callee); confirm name in PDB sets, README lists the sets.
- 23:44 CPTR_1 CHAIN_STOP tracker (8: catalog_standin x4 = lost ORACLE_EDITS.in -> rewritten; 009a42b0 split_fixable: binders 009d6060/009d6100 use ?Destroy_009a42b0 -> LEFT_ADD + MOVES_ADD, added to BFOLLOW_1). Requeued g03 after g02.
- 23:5x PKLIST_1 CHAIN_STOP pk: ??_GCTypedListBase copy (reached) unbooked -> NOHOME_BOOK.in addr:00c09890 for PKLIST_1..5; requeued g04 after g03.
- 23:48 CHUNKSAVE_1 GATES_PASS 6a21e66a73 (HAND ??_7T->??_7CChunkedFileSaver at 0129e46c), reported.
- 23:5x main: CHUNKSAVE_1 must use a shared model -> CChunkedFile.h opt-in FABLE_RETAIL_CCHUNKEDFILESAVER (Ego_r layout 12 bytes), rows + tests include it (old local versions in kitwork/chunk_local). Queue runner tools/qrun.sh + kits/QUEUE.txt (waits for g03 pid 6651): PKLIST_1, CHUNKSAVE_1. proot_k = proot_c + CHUNKSAVE hdr.patch (tryc CXROOT).
- 23:57 DEFDTOR_1 CHAIN_STOP vtgate2 owner 00456795 differs from HEAD (better: slot 0 OK; slot 19 BAD is HEAD debt) -> VT_ACCEPT.tsv + logs/vt_00456795.expected; 004583bd goes GATE2 OK. Requeued.
- R4b (advisor, EXTRA_RULES): differing caller pick-any copy of a header-inline fn -> declaration via guarded opt-in, 5 checks. CPTR_2 hold (0067fc10) may qualify; wait for one of LF6's six CCountedPointer ctor callers to land first.
- DEFDTOR_1: CreatureTint def model (local in 004583bd at HEAD and added in 004583fa) moved to a guarded opt-in in engine/CTCCreatureTintEffect.h (FABLE_RETAIL_CSPECIALABILITIESCREATURETINTDEF_CLASS); hdr.patch now CSoundDef + Tint (old: hdr.patch.sound); tryc RELOCATION_MATCH on proot_d.
- gthin mini-pilot candidates (prepare after DEFDTOR_1 lands): ??_G rows 00457116 / 004571ee / 0045728b / 004576bf / 004579a6 -> Option S thin rows of their landed ctors 004570d3 / 00457178 / 0045725b / 0045767e / 00457973 (each HEAD ctor object already emits a 28-byte size-form ??_G<Class> copy, retail ??_G is 28 bytes); precedent P3_CPG_1 (716b4e2d86, ??_GCPlayerGui thin row of the ~CPlayerGui TU). Alternates: 004567bf (home 00456795), 004583de (home 004583bd), 00457de7 (00457da9). 00457ac8 / 0045845a homes emit 30-byte copies (speed form): not candidates.
- 00:12 CPTR_1 GATES_PASS 53a3847b5f, reported. BFOLLOW_1 waits for it to land.
- main accepted CHUNKSAVE/DEFDTOR fixes; Tint opt-in comment now says why it lives in CTCCreatureTintEffect.h. CPTR_1 queued e390640512.

### CX1d resume point (00:3x 2026-12-20)
Kits (kits/STATUS.tsv authoritative):
- landed: PDBSELF_5 (677a0dc13b), GFSER_1 (a6ac22bd0c). Queued by main: CPTR_1 (e390640512).
- queue (kits/QUEUE.txt, runner tools/qrun.sh -> kits/qrun.out, one at a time through bg.sh): PKLIST_1 (NOHOME_BOOK ??_GCTypedListBase addr:00c09890),
  CHUNKSAVE_1 (shared CChunkedFileSaver opt-in), GFSER_2 (TransferVector<CDefIndex>), DEFDTOR_1 (VT_ACCEPT 00456795 + Tint opt-in + LEFT/MOVES (b)).
- after CPTR_1 lands: CX1_BFOLLOW_1 (binders 008113c0 009d58d0 00461acd 009d6060 009d6100; all tryc RELOCATION_MATCH).
- after PKLIST_1 passes: PKLIST_2, 3, 4, 5 (5 without SRegionNode).
- after DEFDTOR_1 lands + "RULE 3 CONFIRMED": gthin mini-pilot (respell_batch --gthin, P3_CPG_1 shape), homes 00457116/004571ee/0045728b/004576bf/004579a6.
- later: CPTR_2 hold (0067fc10) via R4b once an LF6 CCountedPointer ctor caller lands.
Bulk: 230 vftable-slot ??_G rows added to holds.tsv ("awaiting gthin mini-pilot decision", one-line reasons, from kitwork/gdel_slotcls.tsv);
  33 unreferenced ??_G rows in kitwork/gdel_noslot_todo.tsv (workable: delete-p form with class proof); dtor_survey 141 rows open (CHUNKSAVE pattern:
  self ??1<Class>@@UAE@XZ + HAND ??_7T->??_7<Class> + a SHARED class model; main insists on shared models). Open-list classes: python in STATE (std 151, onesrc 129).
Tools added by CX1d (p9_cx1/tools): build_only.sh, bg.sh, qrun.sh, mkproot_c.sh, pkmeta.py, pklogs.py; mk_cx1.sh hooks (hdr.patch, NOHOME_BOOK.in);
  finish_cx1.py LEFT count; kitwork/pk2/tryc_all.sh. Roots: proot_c (tip include/oracles copy), proot_k (+CHUNKSAVE hdr), proot_d (+DEFDTOR hdr).
- 00:36 CHUNKSAVE_1 GATES_PASS 1d17ddcc40 (shared model), reported. PKLIST_1 CHAIN_STOP vtgate2 owner 00c098b0 (T->CTypedListBase name only) -> VT_ACCEPT + logs/vt_<dtor>.expected for every PKLIST dtor row; requeued.
- 00:48 GFSER_2 GATES_PASS 773be97ada, reported.
- 00:5x DEFDTOR_1 build failed: --headers includer 004583bd objeq fails -> 004583bd back to HEAD local model (OWNERS_ADD + LEAFEQ), only 004583fa uses the Tint opt-in; main told. bg.sh/build_only.sh now require RENAME.tsv + build: line. Queue: PKLIST_1 (running), BFOLLOW_1, DEFDTOR_1. CPTR_1 landed f3dc2eb0be.
- main: DEFDTOR (a) approved; README note added (004583bd moves onto CTCCreatureTintEffect.h in a later respell kit). Tool follow-up: respell_batch includer LEAFEQ proof.
- R4b pilot LF6_CPCALL_1 landed 22edefb3da: CPTR_2 via R4b allowed after the chain.
- 00:55 PKLIST_1 CHAIN_STOP tracker: ??_G agree_descriptive (not std), new ctor '- -> standin' (placeholder param type, ruled), vftable '- -> agree_unverified' -> MOVES_ADD for PKLIST_1..5 + build_only fix; requeued.
- 01:35 (CX1d) BFOLLOW_1, DEFDTOR_1, PKLIST_1, PKLIST_3 GATES_PASS, all reported. PKLIST_2 tests fixed (CEventScript opaque), requeued.
  CPTR_2: ruling (A) pilot; kit kits/CX1_CPTR_2 (hdr.patch: RESET_OWN_RELEASE + RESET_DECL_ONLY; src 0067fc10 + caller 0067f810); queued after PKLIST_2.
  Queue: PKLIST_4 (gating), PKLIST_5, PKLIST_2, CPTR_2. Next: gthin mini-pilot after DEFDTOR lands + RULE 3 CONFIRMED; 00556930 (CRedefinerList pick-any home, rule 3 shape).

## libpk CTypedListBase-vftable destructor survey (CX1d, 2026-12-20; coordinator: hold all 40, "awaiting libpk hierarchy recovery")
40 ??1T@@QAE@XZ destructors whose body is `mov dword ptr [ecx],12B1AB0h ; ret` (CTypedListBase vftable). None is ~PKCTRList<T>: each sits (through its ??_G, slot 4) in a derived list table whose slots 0-3 are concrete key compares (the abstract PKCTRList<T> tables have _purecall there; e.g. ~PKCTRList<CDriver> = 0x00C0EF80 in 012B2288, while 0x00C0F040 is in 012B2488). Every such table pairs with a second table sharing slots 0-3 (two derivation levels), so a slot-0 owner name does not prove which level a destructor belongs to. Codex's ??1?$PKCTRList@..@@UAE@XZ proposals for these addresses would give a second address the same name: do not use them.
Trial: 0x00C098C0 as `template PKCTRKeyedList<CListItem, unsigned long, &CListItem::GetSecondaryKey>::~PKCTRKeyedList();` (local PKCTRKeyedList<T,V,Getter> : PKCTRList<T> model, FABLE_RETAIL_PKCTRLIST_DTOR, user-declared virtual dtor) reads RELOCATION_MATCH (7 bytes, reloc ??_7CTypedListBase@@6B@); its object also emits NOADDR pick-any ~CTypedListBase, ??_GCTypedListBase (book addr:00c09890 as PKLIST) and ~PKCTRList<CListItem> (EQ 00c098b0 once PKLIST_1 lands). Source: kitwork/keyed/k1.cpp; table: kitwork/keyed/survey.md, kitwork/keyed/map.tsv (all 141 dtor_survey rows).

| dtor | its table | paired table (shares slots 0-3) | slots 0-3 (landed leaf of slot 0) | paired table slot 4 ??_G -> dtor it calls |
|---|---|---|---|---|
| 00c098c0 | 012b1d98 (G 00c0a4f0) | 012b1b78 | 00c09d20 00c09d50 00c09d70 00c09d90 (?IsEqual@?$PKCTRKeyedList@UCListItem@@K$1??_9@$B3AE@@UBEHPBUCListItem@) | 00c09dc0 -> 00c09b70 (??1CItemList@@QAE@XZ) |
| 00c09b60 | 012b1d50 (G 00c0a4b0) | 012b1c40 | 00c0a010 00c0a040 00c0a060 00c0a080 (?IsEqual@?$PKCTRKeyedList@UCListItem@@K$1??_9@$BA@AE@@UBEHPBUCListItem) | 00c0a450 -> 00c09f30 (-) |
| 00c09db0 | 012b1de0 (G 00c0a530) | 012b1c98 | 00c0a220 00c0a240 00c0a250 00c0a300 (-) | 00c0a470 -> 00c0a160 (-) |
| 00c0f040 | 012b2488 (G 00c0fd50) | 012b2350 | 00c0f660 00c0f680 00c0f6a0 00c0f6c0 (-) | 00c0fb80 -> 00c0f580 (-) |
| 00c0f050 | 012b24d0 (G 00c0fd90) | 012b23a0 | 00c0f860 00c0f880 00c0f8a0 00c0f8c0 (-) | 00c0fba0 -> 00c0f780 (-) |
| 00c0f060 | 012b2518 (G 00c0fdd0) | 012b23f0 | 00c0fa60 00c0fa80 00c0faa0 00c0fac0 (-) | 00c0fbc0 -> 00c0f980 (-) |
| 00c0f4d0 | 012b2440 (G 00c0fd10) | 012b2560 | 00c0fc90 00c0fcb0 00c0fcd0 00c0fcf0 (-) | 00c0ff80 -> 00c0fe40 (-) |
| 00c15170 | 012b2968 (G 00c158e0) | 012b28d8 | 00c155d0 00c155f0 00c15620 00c15640 (-) | 00c15660 -> 00c154f0 (-) |
| 00c15440 | 012b2920 (G 00c158a0) | 012b29b0 | 00c15710 00c15730 00c15740 00c157f0 (-) | 00c159f0 -> 00c15950 (-) |
| 00c227d0 | 012b3df0 (G 00c25190) | 012b3860 | 00c230a0 00c230c0 00c230e0 00c23100 (?IsEqual@CVtable_012b3860@@UBEHPBX0@Z) | 00c234d0 -> 00c22ef0 (-) |
| 00c227e0 | 012b3e38 (G 00c251d0) | 012b38a8 | 00c23200 00c23220 00c23240 00c23260 (-) | 00c234f0 -> 00c23120 (-) |
| 00c227f0 | 012b3e80 (G 00c25210) | 012b38f0 | 00c23340 00c23360 00c23370 00c23420 (-) | 00c23510 -> 00c23280 (-) |
| 00c22eb0 | 012b3cd0 (G 00c25090) | 012b3ac8 | 00c24600 00c24620 00c24640 00c24660 (-) | 00c24be0 -> 00c24520 (-) |
| 00c22ec0 | 012b3d18 (G 00c250d0) | 012b3b10 | 00c24760 00c24780 00c247a0 00c247c0 (?IsEqual@CUnprovenKeyedList_00c24760@@UBEHPAVCUnprovenItem_00c24760@@0) | 00c24c00 -> 00c24680 (-) |
| 00c22ed0 | 012b3d60 (G 00c25110) | 012b3b58 | 00c248c0 00c248e0 00c24900 00c24920 (-) | 00c24c20 -> 00c247e0 (-) |
| 00c22ee0 | 012b3da8 (G 00c25150) | 012b3ba8 | 00c24ac0 00c24ae0 00c24b00 00c24b20 (-) | 00c24c40 -> 00c249e0 (-) |
| 00c24310 | 012b3bf8 (G 00c24da0) | 012b3ec8 | 00c24d10 00c24d40 00c24d60 00c24d80 (?IsEqual@?$PKCTRKeyedList@VCPooledResource@@K$1??_9@$BA@AE@@UBEHPAVCPo) | 00c25640 -> 00c25280 (-) |
| 00c243c0 | 012b3c40 (G 00c24f00) | 012b3f10 | 00c24e70 00c24ea0 00c24ec0 00c24ee0 (?IsEqual@?$PKCTRKeyedList@VCSoundControl@@K$1??_9@$BA@AE@@UBEHPBVCSoun) | 00c25660 -> 00c25320 (-) |
| 00c24470 | 012b3c88 (G 00c25050) | 012b3f58 | 00c24fd0 00c24ff0 00c25010 00c25030 (-) | 00c25680 -> 00c253c0 (-) |
| 00c2acd0 | 012b4388 (G 00c2b850) | 012b4268 | 00c2b300 00c2b320 00c2b340 00c2b360 (-) | 00c2b640 -> 00c2b220 (-) |
| 00c2ace0 | 012b43d0 (G 00c2b890) | 012b42b0 | 00c2b460 00c2b480 00c2b4a0 00c2b4c0 (-) | 00c2b660 -> 00c2b380 (-) |
| 00c2acf0 | 012b4418 (G 00c2b8d0) | 012b42f8 | 00c2b5c0 00c2b5e0 00c2b600 00c2b620 (-) | 00c2b680 -> 00c2b4e0 (-) |
| 00c2b170 | 012b4340 (G 00c2b810) | 012b4460 | 00c2b750 00c2b780 00c2b7b0 00c2b7e0 (?Equal@CGridCursorComparator@@UBEHPBUCGridCursor@@0@Z) | 00c2ba80 -> 00c2b940 (-) |
| 00c2bfa0 | 012b45a0 (G 00c2c460) | 012b4510 | 00c2c250 00c2c270 00c2c290 00c2c2b0 (?IsEqual@CEmitterKeyIndex@@UBEHPAVCSoundEmitter@@0@Z) | 00c2c2d0 -> 00c2c170 (-) |
| 00c2c0c0 | 012b4558 (G 00c2c420) | 012b45e8 | 00c2c3a0 00c2c3c0 00c2c3e0 00c2c400 (-) | 00c2c570 -> 00c2c4d0 (-) |
| 00c2dcc0 | 012b4740 (G 00c2ddc0) | many | 00bfea08 00bfea08 00bfea08 00bfea08 (-) | - |
| 00c2f970 | 012b4a70 (G 00c2fff0) | 012b4b48 | 00c2ff70 00c2ff90 00c2ffb0 00c2ffd0 (-) | 00c303a0 -> 00c302b0 (-) |
| 00c2fbc0 | 012b4ab8 (G 00c30140) | 012b4b90 | 00c300c0 00c300e0 00c30100 00c30120 (-) | 00c303c0 -> 00c30300 (-) |
| 00c2fe10 | 012b4b00 (G 00c30290) | 012b4bd8 | 00c30210 00c30230 00c30250 00c30270 (?EqualValue@CEventCriteriaComparator@@UAEHPBX0@Z) | 00c303e0 -> 00c30350 (-) |
| 00c30bd0 | 012b4c78 (G 00c30db0) | 012b4cc0 | 00c30d30 00c30d50 00c30d70 00c30d90 (-) | 00c30e70 -> 00c30e20 (-) |
| 00c368b0 | 012b5138 (G 00c36a90) | 012b5180 | 00c36a10 00c36a30 00c36a50 00c36a70 (-) | 00c36b50 -> 00c36b00 (-) |
| 00c37460 | 012b5238 (G 00c37700) | 012b51f0 | 00c37530 00c37550 00c37560 00c37610 (-) | 00c376c0 -> 00c37470 (-) |
| 00c38060 | 012b52e0 (G 00c38240) | 012b5328 | 00c381c0 00c381e0 00c38200 00c38220 (-) | 00c38300 -> 00c382b0 (-) |
| 00c3ade0 | 012b5530 (G 00c3afd0) | 012b5578 | 00c3af40 00c3af70 00c3af90 00c3afb0 (?EqualValue@CDriverIndexComparator@@UAEHPBX0@Z) | 00c3b090 -> 00c3b040 (-) |
| 00c3b370 | 012b5608 (G 00c3b560) | 012b5650 | 00c3b4d0 00c3b500 00c3b520 00c3b540 (?EqualValue@CSampleIndexComparator@@UAEHPBX0@Z) | 00c3b620 -> 00c3b5d0 (-) |
| 00c45210 | 012b7c10 (G 00c45400) | 012b7ca0 | 00c45380 00c453a0 00c453c0 00c453e0 (-) | 00c457a0 -> 00c456b0 (-) |
| 00c452c0 | 012b7c58 (G 00c45640) | 012b7ce8 | 00c454b0 00c454d0 00c454e0 00c45590 (-) | 00c457c0 -> 00c45750 (-) |
| 00c46ae0 | 012b7db0 (G 00c46cc0) | 012b7df8 | 00c46c40 00c46c60 00c46c80 00c46ca0 (?IsEqual@CUnprovenKeyedList_00c46c40@@UBEHPAVCUnprovenItem_00c46c40@@0) | 00c46d80 -> 00c46d30 (-) |
| 00c47820 | 012b7ef8 (G 00c47ab0) | 012b7f88 | 00c47a30 00c47a50 00c47a70 00c47a90 (-) | 00c47e50 -> 00c47d60 (-) |
| 00c478d0 | 012b7f40 (G 00c47cf0) | 012b7fd0 | 00c47b60 00c47b80 00c47b90 00c47c40 (-) | 00c47e70 -> 00c47e00 (-) |
- 02:05 (CX1d) PKLIST_4/5 GATES_PASS reported (main queued 9449a8a30d and PKLIST_5). 40 libpk list-table dtors held (survey above).
  New kits: CX1_PPBASE_1 (0067f560), CX1_GDEL_1 (4 noslot ??_G delete-p form; main OK), CX1_REDEF_1 (waits RULE 3 CONFIRMED).
  Census final_refresh19 running: queue paused by tools/qwait.sh (restarts qrun after FINAL_OK); QUEUE: PKLIST_2 CPTR_2 PPBASE_1 GDEL_1.
  CPTR_2 build was left running orphaned (bg.sh killed so it cannot gate mid-refresh); rerun via queue.
  Disk cleanup per main: landed kits' _work/gate trees removed (858M).
  Next candidates: GameCODA CSalRender* implicit dtors (00c554e0 00c55510 00c55540 00c55570 00c555a0 00c555d0; `jmp base` forwarders on
  the `_Forward` 56-home stand-in; headers engine/CSalRender*.h say the dtor is implicit; binders = held ??_G 00c554c0.. -> LEFT (b)); trial kitwork/sal/t1.cpp.
- 02:50 (CX1d) RULE 3 CONFIRMED (main, f7887154cc). Queue: CPTR_2, PKLIST_2 (rebuild; a stray kitwork_tmp file of mine broke the 02:34 build),
  PPBASE_1, GDEL_1, SALDTOR_1 (6 GameCODA implicit dtors), DSPIN_1 (00ca85e0), REDEF_1, GTHIN_1 (gthin pilot: report pass/fail; gate no other gthin kit).
  GTHIN_1 form: grow = comments + #include of ctor row (P3_CPG_1 form), KIT X_self ??_G<Class>, HAND old dtor stand-in -> ??1<Class> (closes DEFDTOR LEFT).
  NAME_FIXES candidate (unproven, 1 source): 0x00C3CF40 landed ??1CAIStateGroup_CreatureUseCoverBase@@QAE@XZ is the jmp target of
  ~CCoda2DSource 00c3d0d0 / ~CCoda3DSource 00c3d0e0 (Codex SDK names) -> likely ~CCodaSource (engine/CCodaSource.h virtual ~CCodaSource); needs a second source.
  Finding: cl.exe under wine HANGS (not errors) on engine/CSalRender*.h without FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23 (static assert / #error path).
- 03:3x survey correction: 00c2dcc0 is NOT a derived-list dtor: its ??_G 00c2ddc0 sits in the ABSTRACT table 012b4740 (slot 11 GetFirst<CSegment>):
  it is ~PKCTRList<CSegment>; the landed 00c2dde0 (NF63, funclet-only) is the derived one. Same for CEvent: 00c15150 real, landed 00c2cd90 derived
  (??_G 00c2cfc0 in derived table 012b4670, ctor 00c2cda0). NAME_FIXES.tsv lines for 00c2cd90 / 00c2dde0; both held (ruling (a)). Sweep of all 14
  ~PKCTRList rows (tip + kits): only those two are funclet-only; the 12 others have an abstract-table slot-4 ??_G caller.
- 2026-12-20 GTHIN_1 pilot RESULT: FAIL as planned (EMPTY_KIT, not gated). Cause: 4 of 5 HEAD homes (004570d3, 00457178, 0045767e, 00457973) model
  their vectors with no destructor, so the home ??_G calls ??1CParentDefClassBase directly (leafeq: reloc +4 ??1C vs ??1CParentDefClassBase); retail
  calls ~C (the DEFDTOR rows). My earlier "RELOCATION_MATCH" trial was not a real check (gth2 = HEAD text). 0045728b: leafeq OK, pk_all NEQ
  ??0CDefString @0042d9d0 (home HEAD debt) is gained in the thin TU. Amended form tried (kitwork/gth3, root proot_g with kitwork/gth3/hdr.patch):
  homes take the dtor rows' models (004570d3 local PDB model; 0045767e/00457973 shared headers + existing DEF_OVERRIDES; 00457178 shared header +
  new guarded MULTISTRIKEDEF_DEF_OVERRIDES ctor decl + CDEFSTRING_DEFAULTCTOR_OUTOFLINE; 0045725b unchanged): every ctor leaf relocation-only vs
  retail, every home ??_G 28 bytes calling ??1C + ??3, every home ??1C comdat_cmp IDENTICAL to the DEFDTOR row copy. Tool gap: no respell_batch
  route proves stand-in self -> ??_G thin row + home model change (--gthin needs grow self ??_G and home equal except ??_G). Reported; awaiting main.
- 2026-12-20 NOTE (main): CX1_SALDTOR_1 (queued ee5e694cd1) gated files still say "left for the gthin mini-pilot"; the gthin hold ruling in EXTRA_RULES b8c4958b4e supersedes that wording (binders 00c554c0..00c555b0 stay on the gthin hold).
## Resume point (CX1d, 2026-12-20 04:30)
- Passed + reported this stretch: REDEF_1, GDEL_1, DSPIN_1, SALDTOR_1 (MOVES_ADD standin->split_unknown x6), PPBASE_1 (inline-dtor opt-in after the class
  assert; rule 3 pick-any home + DEFDTOR harness; addr:0067f570 booking; vftable 0125b97c MOVES_ADD). Earlier: BFOLLOW_1, DEFDTOR_1, PKLIST_1..5, CPTR_2.
- GTHIN_1 held (main b8c4958b4e). 230 slot-??_G holds: 0 meet --gthin precondition (1).
- Gotcha: a header opt-in inserted above a FABLE_STATIC_ASSERT shifts its __LINE__ typedef name, so every includer "differs" in equiv_check (4b);
  put opt-in blocks after the assert / at the end.
- ACCOUNT.tsv refreshed from gate/CX1_PPBASE_1/base.json: 546 open (163 group-1 + 65 group-2 + 10 group-3 outside libpk; 215 + 88 + 3 in libpk 0x00C0-0x00C8),
  305 holds, 22 cleared by others.
- In-flight: $S/p7_inflight/CX1.txt = the 38 rows/owners of the unlanded kits PKLIST_2, REDEF_1, GDEL_1, DSPIN_1, SALDTOR_1, PPBASE_1.
- Env: env.sh exports FABLE_VC71_VS2003 (main note 2026-12-20).
- 2026-12-20: main ship check: a 6b line 'N define the self: M identical' with M<N stops until main reads the differing copy; name the differing definer in the README.
## Next kit surveyed, not built: CX1_MTYPE_1 (DirectShow mtype.cpp family; list item 0x00CB2020 + split 0x00CB1F70)
- Landed rows spell AM_MEDIA_TYPE as a struct tag (local `struct AM_MEDIA_TYPE`), but the vendor-proof lines in the rows themselves (strmbase sum2004 mtype.obj)
  give `_AMMediaType`: 00cb1bd0 ?CopyMediaType@@YGJPAU_AMMediaType@@PBU1@@Z, 00cb1f70 ?CreateMediaType@@YGPAU_AMMediaType@@PBU1@@Z (00ca93f0 already binds
  this one: split), 00cb1e50 ?Set@CMediaType@@QAEJABU_AMMediaType@@@Z (landed ABU1 = Set(const struct CMediaType&), wrong), 00cb2020 (list; _Forward) ->
  ?Set@CMediaType@@QAEJABV1@@Z (00ca80a0 already binds it; body `return Set((const AM_MEDIA_TYPE&)rt);`, jmp 0x00CB1E50).
- Census binders of the AM_MEDIA_TYPE spellings: CopyMediaType <- 00ca8370, 00cb1d60, 00cb1e50, 00cb1f70; ??0CMediaType@@QAE@ABUAM_MEDIA_TYPE@@PAJ@Z (00cb1d60)
  <- 00cac4a0 (landed as ?OnRenderEffect@CEngineScreenEffectRenderer..., looks misnamed); ConnectionMediaType 00ca8370 (+01216c60) also AM_MEDIA_TYPE.
- Shape: shared engine/CMediaType.h (FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23; has `_AMMediaType`); add a guarded opt-in declaring the two Set overloads inside
  the class and pin the assert with FABLE_STATIC_ASSERT_AT(27, ...) so no includer's tokens change (CBasePin.h includes CMediaType.h). Whole family in one
  kit (~7-9 rows) or keep AM_MEDIA_TYPE owners via HAND callee renames; decide after re-reading 00cac4a0 / 00ca8370.
- Also open and cheap-looking: 00cb1900 CBaseList::RemoveHeadI (binder 00cb1030 stand-in), 00ca7200 ~CRendererInputPin (jmp 0x00CA8940 whose self is the
  stand-in ??1CVolume_00ca8940; that is ~CBaseInputPin), CGenericList dtors 00ca7a10 / 00caeea0 (parents' funclet spellings first; DSPIN_1 notes).

## CX1e (Opus, fifth producer) took over 2026-12-20 04:2x
- PPBASE_1 landed 70572202b1. wt_cx1 reset to tip (it held the PPBASE_1 build). In-flight $S/p7_inflight/CX1.txt = CODASRC/CODADTOR + MTYPE addresses.
- 0x00C3CF40 = ~CCodaSource (NAME_FIXES.tsv, contested line + 0x00C44170 = ?Release@CCodaSource@@UAEXXZ). Evidence: CODAApi.lib CodaContext.obj
  ??1CCodaSource sequence (vptr, Release, [esi+54h] queue Release, ~CCodaObject) = retail under /EHsc (NOT byte-equal: retail is an older native
  build; 0x00C44170 182 v 186 bytes, IsCreated at [eax+8] v [eax+0Ch]); vftable 0x012B5A88 per engine/CCodaSource.h; real ~CAIStateGroup_
  CreatureUseCoverBase is 0x00902F71 (MAE, landed, ??_G 0x00902F9D in RTTI 0x0128D31C; class 80 bytes v the +0x54 member). Main: correction, not contest.
- CODASRC_1 as first scoped is blocked by a cascade: ~CCodaSource on CCodaSource.h emits ?Release@CCodaBufferQueue@@AAEXXZ (0x00C44550, landed
  ?Release@CircularQueue@@QAEXXZ; SDK CodaBufferQueue.obj body byte-identical, 48 bytes) and ??1CCodaBufferQueue@@QAE@XZ (0x00C3CF30, landed
  ??1CircularQueue). Their binders 0x00C43810 / 0x00C43EC0 are CCodaSource members on local CircularQueue models -> the whole CircularQueue family.
  Main ruled: (C) now = CX1_CODADTOR_1; (A) later = planned family kit CX1_CODAQ_1 (CircularQueue -> CCodaBufferQueue on the shared header, SDK names
  checked one by one: only Release proven byte-identical), then CX1_CODASRC_1 (0x00C3CF40 + funclets 01214f80/88 + ??_7 012b5a88 + 0x00C42D60),
  then CX1_CODASRC_2 (0x00C44170 port). Keep the NAME_FIXES lines until then. Do CODAQ_1 after the cheaper link clears.
  CircularQueue family: selves 00c3cf30 00c442c0 00c442d0 00c442f0 00c44360 00c443d0 00c44430 00c44460 00c44550; rows naming it: 00c432f0 00c43370
  00c437c0 00c43810 00c43910 00c43a10 00c43b30 00c43de0 00c43e20 00c43ec0 00c43f80 00c44270 00c44320 00c5b300 00c72c40 00c73050 (+ 00c3cf40).
- CX1_CODADTOR_1 (kits/CX1_CODADTOR_1): 0x00C3D0D0 ~CCoda2DSource, 0x00C3D0E0 ~CCoda3DSource, implicit form (DEFDTOR harness) via guarded add-only
  opt-ins FABLE_RETAIL_CCODA{2D,3D}SOURCE_IMPLICIT_DTOR (hdr.patch; the user-declared empty dtor stores its vptr: DIFFER 11 v 5). Callee
  ??1CCodaSource@@UAE@XZ unresolved until CODASRC_1 (ruled). LEFT_ADD (b): 00c3d8b0 / 00c3d910 (slot ??_E placeholder rows), 00c449a0 (noslot ??_G).
  proot_s = proot_c + that patch (tries). Started bg.sh 04:44 (kits/codadtor.out).
- CX1_MTYPE_1 (kits/CX1_MTYPE_1): 7 X_self (00cb1bd0 00cb1d60 00cb1f70 00cb1e50 00cb2020 00ca8370 00cac4a0) + X_binder 00cab990 (owner 00cac4a0);
  local-model tag fix `typedef struct _AMMediaType {..} AM_MEDIA_TYPE`; 00cb1e50 param -> const AM_MEDIA_TYPE&; 00cb2020 new body (class CMediaType,
  Set(const CMediaType&) -> Set((AM_MEDIA_TYPE&)rt)); 00cac4a0 -> CDynamicOutputPin::ChangeOutputFormat(const AM_MEDIA_TYPE*, __int64, __int64, double).
  orig/ = HEAD sources. Open question: funclet rows 01216c60 (parent 00ca8370) and 012170e0 (parent 00cac4a0) keep the old parent self in
  self_symbols.tsv unless the tool updates them; watch the tracker step. Queued by qrun.sh after CODADTOR (kits/qrun.out).
- 05:0x MTYPE_1 first build: 00ca8370 objeq FAIL (a typedef shifts EH $L/$T numbering -> 00ca8370 names the tag _AMMediaType directly, no typedef:
  objeq PASS); 00cb2020 / 00cac4a0 header-policy gains (local CMediaType / CDynamicOutputPin where shared headers exist) -> moved onto
  engine/CMediaType.h (opt-in FABLE_RETAIL_CMEDIATYPE_SET) and engine/CDynamicOutputPin.h (FABLE_RETAIL_CDYNAMICOUTPUTPIN_CHANGEOUTPUTFORMAT);
  both asserts pinned with FABLE_STATIC_ASSERT_AT(27 / 42) (hdr.patch; roots proot_m). Rows on those headers need #include "rebuild_abi.h"
  (CMediaType.h does not include it). META evidence needs a key per KIT address (finish_cx1 KeyError otherwise).
- Tests link the row object only for symbols they reference (unresolved row externals are tolerated): a test that calls the row's old
  spelling LINK_FAILs (00cb1900); standalone tests (most mtype ones) need no change.
- Census residual entries refreshed for 00c554e0 00c55510 00c55540 00c55570 00c555a0 00c555d0 00ca85e0 (drv.py, w/resid1.txt).
- CX1_BLIST_1 (kits/CX1_BLIST_1): 00cb1900 -> ?RemoveHeadI@CBaseList@@IAEPAXXZ (list item), 00cb13f0 RemoveI QAE->IAE, binder 00cb1030 via
  CGenericList<CMsg>::RemoveHead (pick-any copy; retail out-of-line at 0x00CB0CC0, no row); LEFT (b) 00caff70; new test src/00cb1900_test.cpp.
- CX1_RIPIN_1 (kits/CX1_RIPIN_1): 00ca8940 -> ??1CBaseInputPin@@UAE@XZ on engine/CBasePin.h (local novtable CBaseInputPin), 00ca7200 implicit
  ~CRendererInputPin, X_binder 00ca7c80; LEFT (b) 00ca71e0.
- Queue (kits/QUEUE.txt, qrun2.out): CODADTOR_1 (gating 05:08), BLIST_1, MTYPE_1, RIPIN_1.
- Open-list survey outside libpk: w/open_nonlib.tsv (239 open: 150 std, 45 no-proposal collisions, rest pdb/one-pdb/sdk). Looked at 00bfc410
  (self right; binders 00be6090 real fn on Native::EdgeStrip local model + 00bfc860 slot ??_G): needs a 00be6090 port.
- 05:12 CODADTOR_1 GATES_PASS 01d78d3928, reported; main queued it 57d821bb97. Main: 3d "1 symbol loses its last address" for a retired
  stand-in no landed object defines/references is a clean retirement (say so in README).
- Main: placeholder ??1CUnprovenObject_00c3d8b0/_00c3d910 binders = slot-0 ??_E of the 2D/3D vftables -> NAME_FIXES lines written
  (??_ECCoda2DSource@@UAEPAXI@Z / ??_ECCoda3DSource@@UAEPAXI@Z; gthin shape, under the slot hold).
- Gotchas: (1) EH-framed self respell: the tool's leafmap lacks the __ehhandler$<self> pair -> add a map-only HAND line
  (owner, __ehhandler$OLD, __ehhandler$NEW, target `-`). (2) Behaviour test pass string is the catalog PassPattern (00cb1900:
  PERSISTTRAITS_DTOR_OK), not always "<addr>_TEST PASS". (3) A local typedef in an EH row shifts $L/$T numbering (objeq).
- 05:2x queue qrun3.out: BLIST_1 (test fixed), RIPIN_1 (+ehhandler HAND), MTYPE_1 (+2 ehhandler HAND lines, hdr opt-ins).
- 05:3x main stopped BLIST_1 at ship check (CBaseList modelled locally twice) -> new shared header engine/CBaseList.h (hdr.patch, new file;
  vendor wxlist.h model incl. CGenericList<T>); 00cb13f0 / 00cb1900 / 00cb1030 + the new 00cb1900 test on it (test uses a probe on raw storage).
  Local CBaseList models elsewhere at tip: 38 rows (class CBaseList), CGenericList: 29 (main's follow-up list). proot_b = proot_c + the header.
- RIPIN_1 cut to 0x00CA8940 (+X_binder 00ca7c80): 0x00CA7200's new self ??1CRendererInputPin@@UAE@XZ clashes with strong stand-in
  definitions in the adjustor-thunk rows 0x00CA6170/80/90 (empty ~CRendererInputPin written to emit the vftables) -> 00ca7200 held
  (kits/CX1_RIPIN_1/held/), needs those rows' emission changed first.
- MTYPE_1: --headers stop "012170e0: HEAD text does not compile" (funclet row including the parent) -> funclet rows 012170e0 / 01216c60 added
  as X_self owners + ehhandler map-only HAND lines. Queue qrun4.out: BLIST_1, RIPIN_1, MTYPE_1.
- 05:3x RIPIN_1 GATES_PASS 87e184094c (reported); BLIST_1 regated GATES_PASS 5c187df471 on engine/CBaseList.h (main committed it alone ef067316bb).
- MTYPE_1 header problem: --headers recompiles the funclet row 012170e0 (includes 00cac4a0's source) against HEAD headers -> fails. Main ruling (c):
  header-only kit CX1_MTYPEHDR_1 (no rows; hdr.patch = the two opt-ins + pinned asserts) GATES_PASS f0d734b444 (4b 3 includers 0 differ), reported.
  MTYPE_1's hdr.patch moved away; tools/wait_mtypehdr.sh (kits/qrun8.out) waits for the opt-ins at tip, then queues MTYPE_1. Report on pass.
- Wrapper fixes: mk_cx1.sh cleans untracked rebuild/include too; skips an empty src/ glob.
- Main follow-up list (not mine): 38 CBaseList / 29 CGenericList local models; adjustor rows 00ca6170/80/90 strong ~CRendererInputPin (blocks 00ca7200);
  respell_batch gap (including row compiled against HEAD headers with parent's new text).
- CODAQ_1 evidence (CX1e, w/coda/cmp.py: CODAApi.lib Release objects v retail, relocations masked): byte-IDENTICAL: 00c44360 ?Create@CCodaBufferQueue@@AAE_NI@Z
  (100), 00c442f0 ?GetDesc@CCodaBufferQueue@@QAEXPAU_CQUEUEDESC@@@Z (35), 00c442c0 ?GetBuffer@CCodaBufferQueue@@QBEAAVCSalBuffer@@I@Z (12),
  00c442d0 ?GetBufferTime@CCodaBufferQueue@@QBE_JI@Z (17), 00c44430 ?IsBufferValid@CCodaBufferQueue@@QBE_NI@Z (39), 00c3cf30 ??1CCodaBufferQueue@@QAE@XZ
  (5, CodaSource.obj), 00c44550 ?Release@CCodaBufferQueue@@AAEXXZ (48). Native fork (structure only, like RemoveBuffer): 00c443d0 Flush (86 bytes, 39 diffs),
  00c44460 AddBuffer (229, 69 diffs). Landed names today: CircularQueue::Allocate/GetInfo/GetItem/GetTime/GetItemAtIndex/~/Release/Clear/Enqueue.
  Note access: Create/Flush/AddBuffer/Release are private (AAE) in the SDK -> CCodaSource (and the queue's other users) need friendship as the SDK header has.

## CX1e resume point (2026-12-20 ~07:3x, context nearly full)
- Landed: CODADTOR_1 (db1b06b0ce), RIPIN_1 (205a86557c), BLIST_1 (1e9915a525). MTYPEHDR_1 queued by main (6690f11cfe), not landed at hand-back.
- CX1_MTYPE_1: built, no hdr.patch (moved to MTYPEHDR_1). tools/wait_mtypehdr.sh (still running, output kits/qrun8.out) polls every 5 min; when
  the opt-ins are at tip it queues MTYPE_1 through qrun.sh (build_only + gate). Successor: read kits/qrun8.out + gate/CX1_MTYPE_1.log;
  on GATES_PASS report to main (7 X_self + 2 funclet X_self + X_binder 00cab990; cleared 00cb2020, 00cb1f70 split, 00cab990 binding); on a
  stop, check the funclet owners 012170e0 / 01216c60 first (first time funclet rows are X_self owners) and the 2 ehhandler HAND lines.
- In-flight: the 10 MTYPE_1 addresses only.
- Next by order: CX1_CODAQ_1 (family plan + evidence above) -> CODASRC_1 -> CODASRC_2; then the open list (w/open_nonlib.tsv).
- Holds added: 00ca7200 (adjustor-thunk clash), 00c3cf40 (behind CODAQ). NAME_FIXES: 00c3cf40, 00c44170, 00c3d8b0, 00c3d910 (all contested, sent).

## CX1f (Opus, sixth producer) took over 2026-12-20 07:2x
- Main ruling (A) for the CircularQueue family: CX1_CODASRCQ_1 first (CCodaSource queue members), then CX1_CODAQ_1 (queue respell,
  `friend class CCodaSource;` + SDK access in the guarded opt-in), then CODASRC_1 / CODASRC_2.
- CX1_CODASRCQ_1 (kits/CX1_CODASRCQ_1): selves 00c437c0 FlushQueue, 00c43810 ReleaseQueue, 00c43f80 QueueBuffer (SDK CodaSource.obj 0 diffs),
  00c43ec0 CreateQueue (native fork); binders 00c43a10 00c35d50 00c43e20 00c44170 00c359e0 00c35a10 (HAND.in for the 5 non-self spellings).
  hdr.patch: CCodaSource.h opt-in FABLE_RETAIL_CCODASOURCE_QUEUE_API (after `int Play(bool)`). Proot proot_q (tip 6e839efab6 + patch);
  orig/ = HEAD sources, h/ = HEAD copies for tryc. All rows RELOCATION_MATCH; symbol diffs only the intended ones.
  Pitfall: `m_Queue.GetSize()` in a row emitted an unreached 4-byte pick-any ?GetSize@CCodaBufferQueue copy -> used the stand-in field.
- Driver: tools/drive_f1.sh (kits/drive_f1.out) replaced wait_mtypehdr.sh (stopped): runs kits/QUEUE.txt, then polls for MTYPEHDR_1, then MTYPE_1.
  Append kit names to kits/QUEUE.txt; the driver picks them up every 5 min while waiting.
- GetBuffer/GetBufferTime/IsBufferValid: retail out-of-line (00c442c0/00c442d0/00c44430, caller 00c72c40), SDK strong sel 1 ->
  CODAQ_1 uses the existing declaration opt-in FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31; 00c57b60 (QUEUE_API inline defs) emits no copy.
  Main: fold into CODAQ_1 if cheap: make QUEUE_API_PASS31 declare (not define) them, only if 00c57b60 stays OBJEQ and 4b "kit rows only";
  else leave it and note why here.
- SDK CCodaBufferQueue comdat: ~ is pick-any (sel 2, CodaSource/CodaContext/Coda2DSource objs, `jmp Release`); the other 8 are strong sel 1.
- 08:16 CODASRCQ_1 built (BASE d1aebb273d, 10 rows proven, 4 moves) but gate stopped: a DESCRIPTIVE `replace` line needs `was:<old symbol>` in
  column 5 (land_check.sh l.239). Fixed in DESCRIPTIVE_ADD + kit output; regate (kits/regate_sq.out), then drive_f1.sh restarts.
- CX1_CODAQ_1 prepared (kits/CX1_CODAQ_1: KIT/HAND/DESCRIPTIVE_ADD/META/hdr.patch, src/ 16 rows; proot_q2 = tip + both patches; all try
  MATCH/RELOCATION_MATCH, 00c3cf40 with /EHsc). Builds only after CODASRCQ_1 lands (shares 00c437c0 00c43810 00c43ec0 00c43f80).
  HAND has speculative map-only $T345->$T504 / $T348->$T507 lines for 00c3cf40 + funclets 01214f88 / 01214f80 (EH table renumbering from the
  header include; $L is mapped by lmap.py). Drop them if the build says a map line is unused.
  Clears: unresolved ?Clear@CircularQueue (3 objs -> 00c443d0) and strong duplicate ??1CircularQueue (00c3cf30 strong v 00c3cf40 copy).
- For CODASRC_1: 00c42d60 = CCodaSource ctor (local model, vftable spelt ??_7CAIStateGroup_CreatureUseCoverBase_00c42d60, funclet 012152f0);
  00c44250 = ??0CCodaBufferQueue@@QAE@XZ (SDK strong, 31 bytes, byte-identical; landed ??0CCoverMember_00c42d60, consistent binding today).
- 08:4x MTYPE_1 GATES_PASS 151bb00e6d and CODASRCQ_1 GATES_PASS 3ace766490, both reported. MTYPE_1 first stopped at regrade 7/9: finish_cx1 renamed
  the funclet rows' oracle names (`_global::Unwind@<addr>` -> parent name) so vland graded them as plain rows (LEAF_MISMATCH); finish_cx1.py
  now keeps Unwind@ names. CODASRCQ_1 also needed its EXPECTED_MOVES 00c437c0 line dropped (a `replace` descriptive row stays agree_descriptive).
- drive_f1.sh has exited (MTYPE done). Next: wait for CODASRCQ_1 to land, then build CODAQ_1 (bash tools/bg.sh CX1_CODAQ_1 via a new driver).
- Main queued MTYPE_1 (d5b978dd5f) and CODASRCQ_1 (f080b65e43). tools/drive_f2.sh (kits/drive_f2.out) waits for CODASRCQ_1 at tip, then
  builds+gates CX1_CODAQ_1. On GATES_PASS send main the five review items (kit 2 of 3, inline dtor + harness): retail inline evidence
  (0x00C3CF40 expands ~ -> direct Release call; funclet 0x01214F88 calls the copy; SDK sel-2 COMDATs), the 6b line, comdat_cmp of every copy
  of ??1CCodaBufferQueue (00c3cf40 / 01214f80 / 01214f88 objects v the 00c3cf30 home), the 4b "kit rows only" line, the Homes line.
- Open-list notes: _Forward 00ca7a10 (~CGenericList<CBasePin>; binders = funclets 01216c00 / 01217020 of 00ca7a20 / 00cabe00 on local
  models) and 00caeea0 (~CGenericList<CDeferredCommand>; funclets 0121723b/46/6b/76 of 00caf500, V v U tag mismatch) need EH-parent ports
  onto engine/CBaseList.h: not cheap. The 150 `std` items are big STL stand-in families (SortTreeRecursively 17, CTCCarryable_OnKill 14, ...),
  family-by-family per the LF7 ruling.
- CODASRC_1 plan (not started): 00c3cf40 -> ??1CCodaSource@@UAE@XZ on CCodaSource.h emits ??_7CCodaSource@@6B@ (slots must match 0x012B5A88:
  needs PASS22_CCODA3D_CREATE + CCODASOURCE_EAX opt-ins); the ctor 00c42d60 emits the same table as ??_7CAIStateGroup_CreatureUseCoverBase_00c42d60
  and calls 00c44250 (= ??0CCodaBufferQueue, SDK strong 31 B identical; landed ??0CCoverMember_00c42d60) -> best as one kit: ctor + dtor +
  funclets 01214f80/88 + 012152f0 + 00c44250; the dtor's call to 0x00C44170 is CCodaSource::Release (CODASRC_2; maybe fold in).
- Census refresh by hand: cd $S/p9_cx1/proot_t (mkproot_c.sh at tip, wt_cx1 clean); source $S/wine/env.sh; FABLE_ROOT=proot_t FABLE_VC71_VS2003=$S/wine/vc71rtm_vs2003 CENSUS_TAG=cx1f python3 $S/census/drv.py 0 1 ADDRFILE. Without wine/env.sh it writes EXC cache entries that block later runs (delete them). Done for CODASRCQ_1's 10 rows 10:1x.
- 10:0x CODAQ_1 build stopped at --headers on funclets 01214f80/88 (they include 00c3cf40, HEAD compile = new parent text + HEAD headers).
  -> header-only kit CX1_CODAQHDR_1 (hand-assembled output dir from MTYPEHDR_1's layout; stage = tip header + CODAQ_1 hdr.patch) GATES_PASS
  04eb9e4efd (4b 97 includers 0 differ), reported. CODAQ_1's hdr.patch moved aside; tools/drive_f3.sh (kits/drive_f3.out) builds+gates
  CODAQ_1 once CODAQHDR_1 is at tip. The $T map-only HAND lines may need fixing: the funclet objects number $T differently from 00c3cf40
  ($T463/$T468 at HEAD in the funclet compile v $T345/$T348 in 00c3cf40's); lmap maps $L only.
- 10:3x census refilled for CODAQ_1's 18 owners (resid3.txt) after main's census move; rebuilding (kits/codaq2.out).
- CODAQHDR_1 landed ffa7d5de61. CODAQ_1 at tip: 16 rows proven; funclet 01214f88 "not edited" (no text of its own) left its table line
  ??1CircularQueue -> 00c3cf30 (3b residual). Fix: TABLE_ADD.tsv delete line + RESIDUAL_OK.add + LEFT_DROP.in (mk_cx1.sh now applies the
  last two; CX1f). Regrade then LINK_FAILed two tests that link the row object (00c432f0 stubbed CircularQueue::GetInfo; 00c442f0 called it):
  new tests src/00c432f0_test.cpp (GetDesc stub) and src/00c442f0_test.cpp (probe on raw storage), both PASS locally. Rebuild 10:5x
  (kits/codaq3.out). After GATES_PASS: fill META notes GATE_6B / GATE_4B placeholders from gate/CX1_CODAQ_1.log, regate or rerun post_gate,
  report with the five review items.
- Gotcha: a DESCRIPTIVE 'replace' row stays agree_descriptive (no move); build_only's MOVE_ACCEPTED adds a wrong move for it: fix EXPECTED_MOVES by hand (CODASRCQ_1, CODAQ_1).

## CX1f resume point (2026-12-20 ~11:10, context nearly full)
- Landed: MTYPE_1 (8675969671), CODASRCQ_1 (277a8442a4), CODAQHDR_1 (ffa7d5de61). GATES_PASS + reported, not yet landed: CODAQ_1 (74ca15ec99;
  main reviews it as kit 2 of 3 of the inline-dtor + harness shape; README has the five items).
- In-flight ($S/p7_inflight/CX1.txt): CODAQ_1's 18 addresses. Prune once it lands.
- Next by order: CX1_CODASRC_1 (plan above: ctor 00c42d60 + dtor 00c3cf40 + funclets 01214f80/88 + 012152f0 + 00c44250 ??0CCodaBufferQueue +
  vftable 0x012B5A88 emitted under ??_7CCodaSource; 00c3cf40's call to 0x00C44170 = CCodaSource::Release, CX1_CODASRC_2, maybe one kit),
  then the open list (w/open_f.tsv, 237; notes above: _Forward CGenericList dtors need EH-parent ports; std families are big).
- Tools changed by CX1f: finish_cx1.py (funclet Unwind@ oracle names kept), mk_cx1.sh (RESIDUAL_OK.add, LEFT_DROP.in), drive_f1/f2/f3.sh
  (one-shot waiters, all exited). No background job of mine is running.
- Holds unchanged; NAME_FIXES unchanged (00c3cf40 / 00c44170 / 00c3d8b0 / 00c3d910 lines still open; 00c3d8b0 / 00c3d910 under the slot hold).

## CX1g (Opus, seventh producer) took over 2026-12-20 ~11:15
- CODAQ_1 landed a073307f7a; CX1.txt pruned. Main rulings (2026-12-20, advisor): CODASLOT_1 withdrawn; order CODASRCHDR_1 -> CODASRC_1;
  0x00C3CFC0 joins CODASRC_1 as an Option S include row of 0x00C3CF40's unit (one-row grant, not gthin); slots 1/2 inline under a default-off
  opt-in (Option S include rows too); SetLPFilter / SetEQFilter / Release = LEFT (b) (cap: net new unresolved 2; Release is a swap for the
  unresolved ?Cleanup@CAIStateGroup_CreatureUseCoverBase); vtgate2 must check all 9 slots (vtnortti + VT_ACCEPT).
- CX1_CODASRCHDR_1 GATES_PASS 42010bb3b1 (145 includers 0 differ), landed 847c5a640f: CCodaSource.h INLINE_DTOR + INLINE_QUERIES,
  CCodaBufferQueue.h CTOR. IsCreated text `(bool)(m_ffCaps!=(unsigned int)-1)`: SDK debug build CODAApiDbg.lib shows the same (main accepted).
- CX1_CODASRC_1 (kits/CX1_CODASRC_1): 6 rows (00c3cf40 dtor home kit 3 of 3, 00c42d60 ctor, 00c44250 ??0CCodaBufferQueue, Option S rows 00c3cfa0
  Is3D / 00c3cfb0 IsCreated / 00c3cfc0 ??_G), funclets 01214f80/88, 012152f0 X_self (no text). CATALOG_EDITS.in (/EHsc on the 3 Option S rows),
  OPTION_S.in, TABLE_ADD (SetLPFilter / SetEQFilter adds; delete of the funclet-witnessed ??1CAIStateGroupBase_00c3cf40), RESIDUAL_OK.add,
  LEFT_ADD (3 lines), VT_ACCEPT + logs/vt_*.expected + vtnortti logs. Ctor binders 0x00C3D970 / 0x00C44580 still call ??0CIcicleData
  (pre-existing unresolved, unchanged; their retype = CCoda3DSource / CCoda2DSource ctor ports, owed family) -> tell main.
- Tools changed (CX1g): mk_cx1.sh (CATALOG_EDITS.in pre-applied to the worktree catalog during respell_batch, assume-unchanged, restored;
  OPTION_S.in), tools/catedit.py, tools/trye.sh (tryc with /EHsc), tools/objsec.py (object sections + retail compare).
- Owed after CODASRC_1 (scope note first): slice 1 = 00c43780 / 00c437a0 + helpers 00c43420 / 00c434a0 + binders 00c447a0 / 00c44800 (and
  00c41880 / 00c44720 / 00c418a0 / 00c44760); slice 2 = 00c44170 + 00c436c0 / 00c3c5f0 (label_trust + vtable lookup first) / 00c4d070.
  Main wants a count of group 1-3 link items among the 68 CAudioObject rows.

## CX1g resume point (2026-12-20 ~12:15, context nearly full)
- Landed: CODASRCHDR_1 (847c5a640f), CODASRC_1 (9d457c00c9). GATES_PASS + reported, not landed at hand-back: CX1_CODAFILT_1 (owed slice 1,
  gated d15f9e4f7e: 10 rows, 8 moves, 4 link items cleared, 0 added; 4b "144 includers, 10 differ (kit rows only: yes)"; vtnortti 0x012B5A88 9/9 OK).
  CODAFILT_1 rebuild gotcha: build_only's MOVE_ACCEPTED re-adds wrong moves for 00c43420 / 00c434a0 (descriptive `replace` lines): drop them;
  DESCRIPTIVE_ADD already has the replace + was: form; MOVES_ADD.tsv holds 00c447a0 / 00c44800.
- In-flight ($S/p7_inflight/CX1.txt): CODAFILT_1's 10 addresses (00c43780 00c437a0 00c43420 00c434a0 00c41880 00c418a0 00c44720 00c44760
  00c447a0 00c44800). Prune when main says it landed.
- Next: owed slice 2 (CX1_CODAREL_1, Release 0x00C44170 + 0x00C436C0 SetNotPlaying (SDK 1-byte diff) + 0x00C3C5F0 (DecRefCount? native
  layout, ruling pending) + 0x00C4D070 (ReleaseVoice, native fork) + binders): scope note sent; wait for main's ruling and a census recount
  (the cache was being refilled at 12:10). Data aliases 0x0143BB5C / 0x0143BB70 (CODA members?) stay out unless ruled.
- Main filed the CAudioObject family follow-up (1 group 2, 17 group 4, 50 group 6, from BY_ADDRESS2 snapshot): low priority.
- After slice 2: the open list (w/open_f.tsv; _Forward CGenericList dtors need EH-parent ports; std families need a plan first).
- NAME_FIXES.tsv: 00c3cf40 closed by CODASRC_1; 00c43780 / 00c437a0 closed by CODAFILT_1; 00c44170 open (slice 2).
- Gotchas (CX1g): (1) Option S include rows of an /EHsc parent need CompilerFlags /EHsc in the catalog (CATALOG_EDITS.in; mk_cx1.sh pre-applies it
  for respell_batch). (2) vtgate2 cannot find no-RTTI GameCODA tables: VT_ACCEPT + logs/vt_<a>.expected (vtgate2 output) + vtnortti logs (run
  with W=the gate tree so the kit's table lines are visible). (3) A binding-table add for a target whose status does not move stops step 8
  ("gain a spelling outside EXPECTED_MOVES"); an EXPECTED_MOVES line with no move reads MISSING. (4) The gate leaves wt_cx1 dirty (kit applied);
  clean with git checkout/clean before fetch+checkout.
- No background job of mine is running.

## CX1h (Opus, eighth producer) took over 2026-12-20 ~12:3x
- Census FINAL_OK at c6de225b61 (main). wt_cx1 synced to 1a0afc28ba. CODAFILT_1 queued (a87206e72d), not landed: CX1.txt keeps its 10.
- New tools: tools/curbind.py ADDR... (binders from census entries whose sha1 = current row source in $W; STALE flagged);
  tools/cvtypes.py LIB CLASS... (CodeView /Z7 class layouts from a static lib's .debug$T; parses ST and non-ST leaves).
- Recount (current-sha): 00c3c5f0 <- 00c43e20 (?Release@CSoundBuffer), 00c43ec0 00c44170 00c44270 00c443d0 (?Release@CReferenceLease);
  00c3c5d0 <- 00c43e20 00c44460 (?AddRef@CSoundBuffer); 00c436c0 <- 00c437c0 00c43810 00c43e20 (?Reset@CAudioObject), 00c43ec0 00c44170
  (?Cleanup@CMarkedBufferOwner); 00c4d070 <- 00c43570 00c436c0 00c43b30 00c43e20 (?Release@CVoiceManager), 00c43ec0 00c44170
  (?Release@CResourceManager); 00c44170 <- 00c3cf40 (?Release@CCodaSource).
- DecRefCount three checks DISAGREE -> ruling request sent to main (options A/B/C, recommended A):
  SDK: CCodaRefCounter 4-byte non-polymorphic 2nd base of CSalBufferBase (+0xC release), body reads [ecx], callers lea +0xC.
  Retail: 00c3c5d0/00c3c5f0 read [ecx+0xC], callers pass the bare buffer; ctor chain 00c3c670 (vt 012b4f84) -> 00c3c3b0 (vt 012b4f74) ->
  00c3c590 (??0CCodaObject 00c4cf20, vt 012b5860 [00c3c600 ??_G, 00c3c5b0 ret], +0xC=0); dtor 00c3c5c0 -> ~CCodaObject 00c4cf40.
  Landed CSalBuffer.h: SDK shape (CCodaRefCounter 2nd base). (A) = opt-in CCodaRefCounter : CCodaObject in CSalBuffer.h.
- ?CODA@@3VCCodaContext@@A binds at 0x0143BB58 (landed 00c35e30 / 00c33690; SDK IncRefCount reloc = retail mov ecx,0x143bb58).
- 12:5x CX1_CODAREF_1 GATES_PASS (a53b58885f; regated with LEFT_ADD for 00c43e20), reported; main queued it. 7 rows, 0 moves, 2 cleared
  (?Release@CReferenceLease, ?g_errSink), LEFT (b) 00c43e20 x2. In-flight: its 7 addresses (prune when landed).
- Rulings: order CODAREF -> CODALIST (a) -> CODALIST (b) -> CODAVOICE (ReleaseVoice + DecPlayingVoices 0x00C3EB00) -> CODASNP -> CODAREL.
  The leafeq data-addend extension landed (EXTRA_RULES "Data relocation with a changed addend"; kit file DATA_ADDEND.tsv old<TAB>new):
  0x0143BB5C may be spelt CODA.m_pSal (?CODA@@3VCCodaContext@@A +4) in kits 2-4; cite the CODA binding evidence (landed 00c35e30 / 00c33690).
- SDK facts: SetNotPlaying +0x57 = CSalVoice::Stop(0) slot 19 (SDK) v 11 (retail order, CSalVoice.h RETAIL_SLOT_ORDER); DecPlayingVoices
  0x00C3EB00 = SDK SalPlatform.obj body with voice slot shift only; ReleaseVoice 0x00C4D070 = SDK SalContext.obj + an IsCreated early exit;
  00c3cde0 = SDK Global.obj CodaReleaseBuffer (CODA_Buffers 0x0143BC00; Release slot 1); 00c3d610 / 00c3d660 / 00c3d6a0 = CCodaContext::
  ReleaseSource / ReleaseListener / ReleaseEnvironment (structure). All 10 CCodaObjectList / CCodaObject list primitives (0x00C3C8C0..0x00C3CA50,
  0x00C4CED0 Insert, 0x00C4CEF0 Remove) are SDK ObjectList.obj / Object.obj byte-identical.
- CODALIST (a) plan: 10 selves + binders whose spellings equal the old selves (00c4d240, 00c3dde0, 00c3d610, 00c4d1f0 retyped; 00c3caa0 and
  00c4d070 LEFT: +3 names) -> cleared 6 (Add/CreateStatic/GetFree/RemoveFree@CCodaObjectList, GetFree/PushActive@CNodePool PAV) net -3.
- 13:0x CX1_CODALISTHDR_1 (header-only, hand-assembled in $S/codex_review/kits/CX1_CODALISTHDR_1 from CODALIST_1's hdr.patch) GATES_PASS
  5320e9a488 (4b 9321 includers 0 differ), reported. Gate it by hand: write kitwork/<KIT>/BASE first, then gate_slot gd_gate.sh <KIT>, then
  scrub the gate log into logs/land_check.log and fix "Gated at" in README.
- CX1_CODALIST_1 (kits/CX1_CODALIST_1: KIT/HAND.in/DESCRIPTIVE_ADD/LEFT_ADD/META/hdr.patch, src/ 13 rows) is ready: rebuild with
  `bash tools/bg.sh CX1_CODALIST_1` once CODALISTHDR_1 is at tip; FIRST drop hdr.patch (move aside) since the headers land with HDR_1.
  All rows try MATCH/RELOCATION_MATCH (00c3dde0 needs trye /EHsc); 13 HEAD tests PASS against the new objects. Net 0 (6 cleared, 6 LEFT).
- CODAVOICE_1 plan: 0x00C4D070 ReleaseVoice + 0x00C3EB00 DecPlayingVoices + 0x00C4D240 AllocateVoice (SDK private, fork) onto
  engine/CSalPlatform.h CSalContext / CSalPlatform; binder 0x00C43EC0 retyped (CODA.m_pSal + DATA_ADDEND); CAudioObject-model binders
  (00c43570 00c43b30 00c43890 00c43980 00c43e20) LEFT (b); 00c436c0 / 00c44170 = kits 3 / 4. Retires 5 CNodePool spellings from CODALIST.
- In-flight CX1.txt: CODAFILT_1's 10 (landed? main has not said), CODAREF_1's 7 (queued), CODALIST_1's 13.

## CX1h resume point (2026-12-20 ~13:2x, context getting full)
- Passed + reported: CX1_CODAREF_1 (queued by main), CX1_CODALISTHDR_1 (header-only; queued by main). CODAFILT_1 is still QUEUED per main
  (not confirmed landed); prune its 10 from CX1.txt only when main says so.
- In-flight CX1.txt: CODAFILT_1 10, CODAREF_1 7 (00c3c5f0 00c3c5d0 00c43ec0 00c44170 00c44270 00c443d0 00c44460), CODALIST_1 13
  (00c4ced0 00c4cef0 00c3c8c0 00c3c930 00c3c9a0 00c3c9b0 00c3c9e0 00c3ca00 00c3ca30 00c3ca50 00c3d610 00c3dde0 00c4d1f0). Prune each set when
  main says it landed.
- NEXT 1: CX1_CODALIST_1 once CODALISTHDR_1 is at tip (hdr.patch already moved aside to hdr.patch.landed_in_CODALISTHDR_1; META header updated),
  clean+sync wt_cx1, `setsid nohup bash tools/bg.sh CX1_CODALIST_1 > kits/codalist_b2.out &`. Expect net 0 (6 cleared / 6 LEFT, ruled OK).
  If build_only's MOVE_ACCEPTED adds a wrong move for 00c3ca50 (descriptive `replace`), drop it from EXPECTED_MOVES (CX1g gotcha).
- NEXT 2: CX1_CODAVOICE_1 (scope approved by main: ReleaseVoice 0x00C4D070 + DecPlayingVoices 0x00C3EB00 + AllocateVoice 0x00C4D240;
  descriptive lines; CAudioObject-model binders 00c43570 00c43b30 00c43890 00c43980 00c43e20 LEFT (b); 0x00C43EC0 retyped with CODA.m_pSal
  via DATA_ADDEND.tsv citing the CODA binding at 0x0143BB58 (landed 00c35e30 / 00c33690); README gives the net across CODALIST + CODAVOICE).
  Done so far (kits/CX1_CODAVOICE_1): src/00c4d070.cpp (RELOCATION_MATCH) and src/00c3eb00.cpp (MATCH) against proot_c (see proot_c/TIP; it was rebuilt and no longer carries CODAREF_1's CSalBuffer.h opt-in) +
  CODALIST hdr.patch + hdr.patch.after_CODALISTHDR (CCodaContext.h FABLE_RETAIL_CCODAOBJECTLIST_EQ inline operator==, CSalPlatform.h
  FABLE_RETAIL_CSALCONTEXT_VOICES: CSalContext::ReleaseVoice, CSalPlatform::DecPlayingVoices). The rows need full comment headers (copy
  the style of CODAREF_1 rows) before the build. 0x00C4D070 has thin/include rows? check with git grep before building (the CODALIST lesson:
  an include row of an edited parent forces a header-only precursor kit when the parent needs new header opt-ins).
  Open: AllocateVoice 0x00C4D240 = SDK private ?AllocateVoice@CSalContext@@AAEHPBVCCodaSource@@AAVCCodaObjectList@@AAH2W4SAL_VOICETYPE@@
  PAPAVCSalVoice@@@Z (SAL_VOICETYPE HW2DVOICE 0 / HW3DVOICE 1 / SW2DVOICE 2 / SW3DVOICE 3, CodeView). Its factory calls are CSalContext vftable
  0x012B5B80 slots 4..7 (Create Hw2D / Hw3D / Sw2D / Sw3D Voice). Declaring them needs slots 1..3: slot 1 0x00C3E320 `ret 4` = SDK
  ReleaseBufferStream(CSalBuffer*); slot 2 0x00C3E330 `jmp 0x00C4D440` = NOT in SDK 2.10 (Fable fork; name unknown -> ruling needed);
  slot 3 0x00C4D1F0 = ?Release@CSalContext@@MAEXXZ (SDK 66 bytes; landed CAudioPlatform::Shutdown). Ask main before declaring slot 2.
  0x00C4D440 / 0x00C4D4B0 (binders of 0x00C4D240) look like SDK AllocateHw2DVoice / AllocateHw3DVoice (check sizes 110 / 112).
- THEN: CODASNP_1 (SetNotPlaying 0x00C436C0: SDK text on CCodaSource.h with retail CSalVoice slot order; CODA.m_pSal->DecPlayingVoices /
  ReleaseVoice via DATA_ADDEND), CODAREL_1 (Release 0x00C44170; closes CODASRC_1 LEFT slot 4), then the open list (w/open_nonlib.tsv).
- Later kits noted: X-rows of CCodaRefCounter (0x00C3C590 ctor, 0x00C3C5C0 dtor, 0x00C3C600 ??_G, 0x00C3C5B0 Release slot; ??_G matches only
  when ~X is defined outside the vftable unit); CCodaObjectList dtor 0x00C3CAA0 (15 binders bind ??1CNodePool); CSalContext::Release 0x00C4D1F0;
  CodaReleaseBuffer 0x00C3CDE0 (SDK Global.obj, 1 slot-shift diff); CCodaContext::ReleaseSource / ReleaseListener / ReleaseEnvironment
  (0x00C3D610 / 0x00C3D660 / 0x00C3D6A0, SDK structure, native-fork bytes).
- Tools added by CX1h: tools/curbind.py (current-sha binders), tools/cvtypes.py (CodeView class/enum layouts from a /Z7 lib), w/coda/sdkdis.py
  (SDK COMDAT disassembly with retail diff marks). No background job of mine is running.
- Checked: no include/thin rows include 0x00C4D070 / 0x00C3EB00 / 0x00C4D240 sources (git grep), so CODAVOICE_1 needs no header-only precursor beyond CODALISTHDR_1 if its own opt-ins are add-only (4b will tell).
- Corrections (advisor): CODALIST_1 thin rows 0x00C33100 / 0x01215040 include 0x00C3DDE0's source; added to CX1.txt; at the build check OPTION_S /
  include_gate read them as carried, else list them as owner rows (CODASRC_1 form); expect $T renumbering in funclet objects (CODAQ_1 lesson).
  Update META "header" of CODALIST_1: the opt-ins land with CODALISTHDR_1, the kit itself changes no header.
  CODALIST_1 keeps static_cast downcasts of GetFree() in 0x00C3DDE0 / (00c4d240 is LEFT); landed 0x00C3DA60 / 0x00C3DB80 take GetFree() into a
  CCodaObject* and convert later: told main.
  CODAVOICE_1 builds at a HEAD holding CODAREF_1 AND CODALIST_1 (0x00C43EC0 shared with CODAREF_1). CX1.txt now also lists 00c4d070 00c3eb00 00c4d240.
  Verify FABLE_RETAIL_CCODAOBJECTLIST_EQ's operator== against SDK SalContext.obj ??8CCodaObjectList (33 bytes) and the implicit ??4 before
  building; read EXTRA_RULES "Data relocation with a changed addend"; try CCodaContext::GetSal() (PASS22_CCODA3D_CREATE) for CODA.m_pSal.
- NAME_FIXES.tsv: 14 CX1h lines appended (LEFT binders and proven-wrong landed names of the GameCODA family).
- Sent main (13:3x): AllocateVoice slot-2 ruling request (recommended (b): split to CX1_CODAALLOC_1; CODAVOICE_1 = ReleaseVoice + DecPlayingVoices + 0x00C43EC0 binder) and the CODALIST_1 static_cast disclosure. Await answer.

## CX1i (Opus, ninth producer) took over 2026-12-20 ~13:4x
- wt_cx1 synced to 392d93076e+. CODAFILT_1 landed (8af9642df9), CODAREF_1 landed (467f89b681): both pruned from CX1.txt; their _work trees deleted.
- Rulings received (EXTRA_RULES "CSalContext slot 2 name" d77f864d21, "CSalContext / CSalPlatform vtable precursor" d5f749924b):
  slot 2 (0x00C3E330) = ?AllocateHw2DStreamVoice@CSalContext@@UAEHPBVCCodaSource@@PAPAVCSalVoice@@@Z (descriptive; U because called from
  0x00C43B30); 0x00C4D440 / 0x00C4D4B0 = AllocateHw2DVoice / AllocateHw3DVoice (sdk lines); order now CODALIST, CODAVOICE, CODASALVT,
  CODAALLOC, CODASNP, CODAREL. CODALIST_1 static_cast condition met by SDK CodeView (CCodaEnvironment : CCodaObject @+0): cite in README.
- Evidence (sent to main): no RTTI on 0x012B5B80 / 0x012B5BC0 (8 slots each; slot 2 extra vs all four SDK libs CODAApi/Dbg, OpenAL32/Dbg);
  PDB sets 0 GameCODA names; FSE manifest 0 hits; no string in 0x00C43B30; fork branch = buffer IsRemote && IsStreaming && ffFormat 1|0x40.
  0x00C3DDE0 = CCodaContext::CreateEnvironment (m_Environments +0x58, ReleaseEnvironment 0x00C3D6A0 pushes +0x58) -> NAME_FIXES.
- SALVT_1 survey sent (counts message): ~19 rows (00c4d000 00c3e2a0 00c3e520 ctor/dtor; ??_G 00c3e380 00c3f360 as Option S include rows
  (both call out-of-line dtors); inline homes 00c3e320 00c3e330 00c3e340..70; Release 00c4d1f0 (SDK diff 0) 00c3e580 (67 diffs, fork);
  CSalPlatform Create*Voice 00c3ec10 00c3ec20 (0 diff) 00c3f970 (18) 00c3ebb0 (9); 00c3f380 ??1CSalPlatform + funclet 012151c0); 00c4d340
  CSalContext::Create LEFT; 00c4d520/00c4d5f0 AllocateSw2D/Sw3DVoice follow-up. Slot 2's AllocateHw2DVoice: option (b) LEFT recommended. Await pick.
- New tool: tools/cursym.py REGEX (current-sha census selves/refs matching a regex).
- CX1_CODAVOICE_1 ready to build (kits/CX1_CODAVOICE_1: KIT.tsv, src 00c4d070 / 00c3eb00 with full headers, hdr.patch (= after_CODALISTHDR),
  LEFT_ADD 10 lines, DESCRIPTIVE_ADD 2, META). Probe (proot_v = tip + CODALISTHDR patch + hdr.patch): 00c4d070 RELOCATION_MATCH, 00c3eb00
  MATCH (true length 84; 96 incl. int3). 0x00C43EC0 retype + DATA_ADDEND moved to CODASNP_1 (edits the row once). Net -2.
  Build only after CODALIST_1 has landed (its callees Remove/AddFree are CODALIST selves).
- CODALIST_1 LEFT_ADD / META now name CODAALLOC_1 for ?GetFree / ?PushActive / ?PopFree@CNodePool.
- 13:3x CODALISTHDR_1 landed cbdbe9c206. CODALIST_1 first gate: step 3b needed RESIDUAL_OK.add; step 8 stopped (0x00C3C930/9E0/A00 gain a
  spelling: LEFT binders bound the exact old selves). Ruling (EXTRA_RULES "A self respell ships with every exact-spelling binder", 1562c422d7):
  REGROUP (A): CODALIST_1 = CODALIST minus 0x00C3C930 / 0x00C4D1F0 plus CODAVOICE (0x00C4D070 + 0x00C3EB00, hdr.patch, 10 LEFT lines);
  CODAVOICE_1 retired as a name. CODALISTCD_1 = list ctor/dtor/??_G + 0x00C3C930 Release + 0x00C4D1F0 retype; 0x00C3D7D0 binder-only retype
  (binds ??0CNodePool exactly); 0x00C3CB30 + funclets and 0x00C3D160 / 0x01224B80 / 0x0122AE10 LEFT. Order: CODALIST, CODALISTCD, SALVT, ALLOC, SNP, REL.
- CODALIST_1 rebuild needed a HAND line for 0x00C4D070's data rename ?g_audioConfig -> ?g_SalCaps (0x0139C988; leafeq map), and the
  MOVE_ACCEPTED 00c3ca50 drop. Net -3 (3 PAU names owed to CODAALLOC_1). pre_regroup/ keeps the old spec files.
- New tool: tools/curbind_rev.py (curbind against a committed REV, for when wt_cx1 is dirty).
- Gotchas: (1) respell_batch keeps (rewitnesses) an old self's table line while any binder binds it exactly -> gate step 8 refuses the
  n_spellings rise; every exact-spelling binder must be a kit row. (2) A data spelling change at the same address needs a HAND line or leafeq fails.
- 14:0x CODALIST_1 (regrouped) GATES_PASS at 25f8bf55d2, reported; main queued it cdf9053a6d (landing). 13 rows, 1 move, net -3.
  Thin rows 0x00C33100 / 0x01215040 carried (INCLUDE_GATE "carried", regrade RELOCATION_MATCH PASS).
- CODALISTCD_1 ready (kits/CX1_CODALISTCD_1): KIT 5 lines (00c3c8a0 ctor, 00c3caa0 dtor, 01214ee0, 00c3cb00 ??_G include row, 00c3c930
  Release) with owner rows incl. binder-only retypes 00c4d000(+01216060..7e) 00c3e2a0(+012150c0..e9) 00c3d7d0(+01214fa0..be) 00c4d1f0;
  src/ 8 files (00c3c8a0 00c3caa0 00c3cb00 00c3c930 00c4d000 00c3e2a0 00c3d7d0 00c4d1f0; all RELOCATION_MATCH/MATCH on proot_v);
  hdr.patch (CCodaContext.h CDTOR + CodaCaps.h SAL_DEFAULTCAPS; context = HEAD after CODALIST_1); HAND.in (vtable ??_7CNodePool->
  ??_7CCodaObjectList at 012b586c, ehhandler map lines, 00c3d7d0 + funclets ??1CNodePool@@QAE, 00c3cb00 ?Dtor_00c3caa0@T, 00c4d1f0
  g_audioConfig->g_SalCaps and k_defaultAudioConfig->SAL_DefaultCaps); LEFT_ADD 8 (01224b80 0122ae10 00c3cb30+4 funclets 00c3d160);
  OPTION_S.in, CATALOG_EDITS.in (/EHsc on 00c3cb00), DESCRIPTIVE_ADD 5, FINDINGS_ADD.tsv (append by hand to OUT/FINDINGS.tsv after build:
  0143bc00 five refs, 012b5ad8 two names, 0143bc2c two names), META. 00c3cb30 retype (RELOCATION_MATCH) kept in dropped/ (main: LEFT).
  BUILD: when main says CODALIST_1 landed: clean+sync wt_cx1, git apply --check hdr.patch, bg.sh CX1_CODALIST_1? NO: bg.sh CX1_CODALISTCD_1.
  Expect: MOVE_ACCEPTED fixes; VT_ACCEPT for ??_7CCodaObjectList (vtgate2 no RTTI; copy CODASRC_1 VT_ACCEPT wording + logs/vt_*.expected);
  residual LEFT lines from respell_batch for kept old spellings (book in LEFT_ADD only if they are consequences of ruled LEFTs).
- SALVT_1 plan (ruled 19 rows; not drafted yet; HEAD sources in w/salvt/head/):
  header engine/CSalPlatform.h opt-in FABLE_RETAIL_CSALCONTEXT_VTABLE, all slots in one edit, SDK access letters:
   CSalContext: ~CSalContext() inline {Release();} (pick-any, home 00c3e2a0 + harness), ReleaseBufferStream(CSalBuffer*) {} (U, slot1),
   AllocateHw2DStreamVoice(const CCodaSource*,CSalVoice**) {return AllocateHw2DVoice(..);} (U, slot2, descriptive, AllocateHw2DVoice
   declared, LEFT line naming CODAALLOC_1 under its exact SDK spelling), protected: Release() (M, slot3, 00c4d1f0 strong: lists Release,
   g_SalCaps = SAL_DefaultCaps, g_pSal = 0), CreateHw2D/Hw3D/Sw2D/Sw3DVoice() {return 0;} (M, slots 4-7 pick-any 00c3e340..70),
   protected ctor CSalContext() (I, 00c4d000 strong, empty body).
   CSalPlatform: ~CSalPlatform inline (home 00c3f380 + harness; retail: vptr 0x012B5BC0, Release 00c3e580, ~CSalContext out of line),
   Release() (U, 00c3e580 strong, fork port of HEAD body), CreateHw2DVoice {return m_pHw->Create2DVoice();} (slot 4 of CSalHw = SDK
   pure slot 4; CSalOpenAL.h CREATE_VOICE opt-in names them Create2DVoice/Create3DVoice), CreateHw3DVoice (m_pHw slot 5), CreateSw2DVoice
   {return new CSalSw2DVoice;} / CreateSw3DVoice {return new CSalSw3DVoice;} (HEAD free-function bodies already match retail), ctor
   0x00C3E520 (SDK diff 0; port HEAD member stores onto header members).
  Include rows (Option S, CATALOG_EDITS /EHsc): 00c3e380 ??_GCSalContext (= SDK SalContext.obj copy, 0 diffs), 00c3e320, 00c3e330,
  00c3e340..70 in 00c3e2a0's unit; 00c3f360 ??_GCSalPlatform in 00c3f380's unit. Funclets 012150c0..e9 (00c3e2a0), 01216060..7e (00c4d000),
  012151c0 (00c3f380) follow parents. VT_ACCEPT both tables (no RTTI; ctor stores). 00c4d340 CSalContext::Create LEFT (binds ??0CMaster).
  SDK COMDAT selections: ??1 both + ??_G both + slots 1,4-7 = any; ctors, Release x2, CSalPlatform Create*Voice = nodup.
- 14:0x CODALIST_1 landed 36698379dc (pruned from CX1.txt). CODALISTCD_1 build stopped at --headers (funclets 01214ee0 / 01214fa0..be
  include edited parents) -> header-only precursor CX1_CODALISTCDHDR_1 (hand-assembled in codex_review/kits from CODALISTCD hdr.patch;
  GATES_PASS 6848bc17a0, 4b 136 includers 0 differ), reported. CODALISTCD hdr.patch moved to hdr.patch.in_CODALISTCDHDR_1.
  Added HAND lines for funclets: 01214ee0 (??1CNodePool@@UAE, ?Clear), 01214fa0..be (??0CNodePool). NEXT: when main says CODALISTCDHDR_1
  landed: clean wt_cx1 (gate leaves it dirty), sync, bg.sh CX1_CODALISTCD_1; append FINDINGS_ADD.tsv to OUT/FINDINGS.tsv (cols: address source move note? adapt);
  VT_ACCEPT for ??_7CCodaObjectList if vtgate2 asks; drop wrong MOVE_ACCEPTED for descriptive replace lines.
- Main notes: 0x012B5AD8 two data names until a CSalContext::Create port; 0x0143BC2C g_pAudioMaster PAU/PAV pair -> FINDINGS (done in FINDINGS_ADD).
  CODAALLOC_1 must also: HAND lines retiring ?g_audioConfig in 0x00C4D520 / 0x00C4D5F0 (AllocateSw2D/Sw3DVoice join CODAALLOC_1 or a _2).
- 14:2x CODALISTCDHDR_1 landed f075cf38d6. CODALISTCD_1 rebuilt (no hdr.patch) with: funclet HAND lines; TABLE_ADD delete of the
  funclet-rewitnessed ??1CNodePool@@UAE line + LEFT_DROP.in (10 funclets "not edited") + RESIDUAL_OK.add (CODAQ_1 funclet form);
  NOHOME_BOOK.in ??_GCAudioPlatform addr:00c3e380 (copy now calls CodaFree = retail; EQ); VT_ACCEPT + logs/vt_<a>.expected for
  00c3c8a0 00c3caa0 01214ee0 00c3cb00 (no-RTTI ??_7CCodaObjectList). FINDINGS appended by hand to OUT/FINDINGS.tsv (redo after any rebuild).
  head_pairs miss check: no kit row / binder missing (main warned the census is being refreshed ~15:xx; check again before any rebuild).
  Regate running 14:40 (codalistcd_g2.out).

## CX1i resume point (2026-12-20 ~15:1x, context full; hand-back)
- Landed this session: CODAREF_1 (467f89b681), CODALISTHDR_1 (cbdbe9c206), CODALIST_1 regrouped with CODAVOICE (36698379dc),
  CODALISTCDHDR_1 (f075cf38d6). CX1.txt pruned for all of them.
- CX1_CODALISTCD_1: built at 9e75244aea (8 rows in FILES.tsv; 1 move 00c3cb00 standin->agree_descriptive); regate started 14:40 stalled in
  step 6b under census-pass load and its process DIED (killed ~15:05 with the session), NO verdict. NEXT: check the census refresh status
  with main (head_pairs miss check was clean at build time), clean wt_cx1 (git checkout -- . ; git clean -fdq -- rebuild ghidra_out),
  then `bash tools/regate.sh CX1_CODALISTCD_1` (kit OUT already has VT_ACCEPT, logs/vt_*.expected, NOHOME_BOOK, TABLE_ADD, FINDINGS rows).
  If the HEAD moved and regate rebases, fine; if a rebuild is needed: bg.sh CX1_CODALISTCD_1, then re-append FINDINGS_ADD (awk form above),
  copy VT_ACCEPT/logs are applied by mk_cx1 automatically. Report to main with FILES.tsv count and the exact-binder check (clean at 8426b2db26).
- In-flight CX1.txt: 00c3c930 00c4d1f0 00c4d240 + CODALISTCD's 20 (selves, binders, funclets). Keep 00c4d240 (CODAALLOC_1).
- Then: CX1_CODASALVT_1 (plan in the CX1h/CX1i notes above; 19 rows; nothing drafted beyond HEAD sources in w/salvt/head/), CODAALLOC_1
  (+0x00C4D520/0x00C4D5F0 AllocateSw2D/Sw3DVoice + g_audioConfig HAND retirement), CODASNP_1 (with 0x00C43EC0 retype + DATA_ADDEND),
  CODAREL_1. Every self respell ships with every exact-spelling binder (EXTRA_RULES 1562c422d7): run tools/curbind_rev.py first.
- Tools added: tools/cursym.py, tools/curbind_rev.py, w/coda/sdksel.py (COMDAT selection), sdkdis.py SDKOBJ= filter.

## CX1j (Opus, tenth producer) took over 2026-12-20 ~15:15 (container restart; census final_refresh25 running)
- wt_cx1 cleaned, synced to 0da6dfa284; gate dir CX1_CODALISTCD_1 removed; regate started 15:18 (kits/codalistcd_g3.out).
- CODALISTCD exact-binder check (curbind at 0da6dfa284, clean tree): all exact-HEAD-spelling binders are kit rows. Exe-based xrefs
  (new tools/xrefs.py: rel32 calls + abs32 refs mapped to row starts, cache-independent) agree; 0xC33395's call is in an unlanded gap
  function (0x00C33390). head_pairs miss ∩ kit = empty; hpcheck (new tools/hpcheck.py ADDR...: current-sha entry + '#' line) all ok.
- SALVT survey: hpcheck MISS 00c3f970 00c3ebb0 (asked main for priority census pass, + 00c3cd00). ??1CScriptDefinitionManager@@QAE@XZ is
  the self of 00c331a0, 00c3cec0, 00c3f380 (3 addresses) -> respelling 00c3f380 is a collision clear.
- SDK (CODAApi Release): ~CSalPlatform has NO COMDAT (inlined into ??_GCSalPlatform 43 any); ??1CSalContext any (SalContext 115 /
  SalPlatform 54); slots 1,4-7 @CSalContext any; ??0CSalContext IAE nodup; Release@CSalContext MAE nodup; Release@CSalPlatform UAE nodup;
  CSalPlatform Create*Voice MAE nodup; ??0CSalPlatform QAE nodup. CSalHw CodeView slots: ~, Create, Release, SetCaps, Create2DVoice,
  Create3DVoice, CreateReverb, SetHeadroom, EAXSet, EAXGet, ProcessStart, ProcessEnd. CSalOutputConfig (8 bytes): no header anywhere ->
  asked main (new header vs opt-in). Plan: header-only precursor CX1_CODASALVTHDR_1 (CSalPlatform.h + CSalOpenAL.h opt-ins).
- 15:5x main committed engine/CSalOutputConfig.h (ed973e9b1e; from hdr/CSalOutputConfig.h). Census full refresh STOPPED by main (restart after
  B's last kit); priority passes on request (done: 00c3f970 00c3ebb0 00c3cd00 01215260 01215120).
- CX1_CODASALVTHDR_1 assembled (codex_review/kits/CX1_CODASALVTHDR_1, copied from CODALISTCDHDR_1 skeleton; stage = proot_sv headers;
  tools/hdrkit_files.sh KIT REV regenerates FILES.tsv + logs/edits.patch). Opt-ins: CSalPlatform.h FABLE_RETAIL_CSALCONTEXT_VTABLE,
  CSalOpenAL.h FABLE_RETAIL_CSALHW_VIRTUALS (needs CSALOPENAL_CREATE_VOICE too). NOT gated yet (wt_cx1 busy with CODALISTCD regate).
  Gate by hand: echo <tip> > kitwork/CX1_CODASALVTHDR_1/BASE; clean+sync wt_cx1; gate_slot gd_gate.sh; scrub log -> logs/land_check.log; fix
  "Gated at BASE" in README.
- CX1_CODASALVT_1 spec drafted (kits/CX1_CODASALVT_1: src 18 files, KIT 30 lines incl. funclet X_self lines, HAND.in 38, CATALOG_EDITS.in
  (/EHsc for include rows + 00c3e520), OPTION_S.in 8, DESCRIPTIVE_ADD 18, LEFT_ADD 2 (00c4d340, 00c3e330->AllocateHw2DVoice)). Probes
  (tools/cc.sh against proot_sv, odiff): every leaf reloc-only; tools/comdatx.py: copies identical across 4 vtable units once 00c3e520
  has /EHsc. Build needs: CODALISTCD_1 landed, HDR landed, census entries at that HEAD (ask main). VT_ACCEPT + logs/vt_*.expected after
  the first build (no RTTI). Expect funclet table-line handling like CODALISTCD (TABLE_ADD / LEFT_DROP / RESIDUAL_OK). Remove the
  CODALISTCD NOHOME booking ??_GCAudioPlatform addr:00c3e380 if the gate complains (copy no longer emitted).
- Gotchas: CSalPlatform.h includers need FABLE_RETAIL_CCODAOBJECTLIST_API (or PASS22 / SETERROR) else CCodaObject is defined twice
  (CCodaContext.h vs CodaEnvironment.h). CSalMixer.h needs FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23, which needs CodaPlatformDesc.h
  first. Do NOT use PASS22_CCODACONTEXT_CREATE in 00c3e580 (adds CCodaObjectBase operator delete[]; retail's empty-array path calls
  ::operator delete 0x00BFE9BC). VC7.1 vtables reference ??_E as a weak alias of ??_G: harmless.
- CODASNP_1 survey (exe xrefs): 0x00C436C0 (HEAD self ?Reset@CAudioObject@@QAEXXZ) is called by 00c437c0 FlushQueue / 00c43810 ReleaseQueue
  (already CCodaSource rows; call Reset through a reinterpret_cast local CAudioObject -> become plain SetNotPlaying() calls), 00c43e20
  (CAudioObject::SetBuffer, row-local model, binds the EXACT spelling -> must join under the exact-binder rule: needs a SetBuffer port
  onto CCodaSource or a ruling), 00c43ec0 (CreateQueue; ?Cleanup@CMarkedBufferOwner) and 00c44170 (Release; CODAREL). Census passes
  done by main for 00c437c0 00c43810 00c43e20 00c43ec0 00c44170 00c359e0 00c3cf40 00c41060 00c3dfd0.
- CODAALLOC_1 survey: 00c4d240 (self ?CreatePooledEvent@CRenderLayerWin32..) <- 00c4d440 / 00c4d4b0 (selves ?ApplySlotA/B@CRenderLayerWin32@@QAEJJJ@Z,
  bind it as ?UpdateSlot@CRenderLayerWin32..); 00c4d440 <- 00c3e330 (after SALVT: AllocateHw2DVoice), 00c43b30; 00c4d4b0 <- 00c43b30;
  00c4d520 <- 00c43b30, 00c449c0; 00c4d5f0 <- 00c41060 (binds the exact SDK ?AllocateSw3DVoice: cleared by the respell), 00c43b30.
- 0x007ADD50: LF15_RTREEDTOR_5 not landed yet (only _2/_3 in the log) -> wait.
- CODAALLOC_1 drafted (kits/CX1_CODAALLOC_1/src: 00c4d240 AllocateVoice, 00c4d440 Hw2D, 00c4d4b0 Hw3D, 00c4d520 Sw2D, 00c4d5f0 Sw3D), all
  relocation-only vs retail on proot_sv (HDR now also carries FABLE_RETAIL_CSALCONTEXT_ALLOCATE: SAL_VOICETYPE + allocator declarations).
  Sw rows need a local `CCodaObjectList& voices = m_Sw2DVoices;` (retail computes the list address first). Spec files not written yet.
- CODAALLOC_1 spec written (KIT 5, HAND.in 19, DATA_ADDEND.tsv 3 (g_slotStateA/B, g_sharedSlotState -> g_SalCaps), DESCRIPTIVE_ADD 5,
  LEFT_ADD 5 (00c43b30 x4, 00c449c0: CVoiceManager spellings, CAudioObject-model LEFT (b))); row headers written.
- CODASNP_1 started: src/00c436c0.cpp matches (reloc-only) on proot_sv with a NEW CCodaSource.h opt-in FABLE_RETAIL_CCODASOURCE_SETNOTPLAYING
  (private SetNotPlaying decl + SDK inline accessors IsMixing / IsVoiceOwned = `(bool)(m_ffStatus & 0x200 / 0x20000)`, the CODAApiDbg COMDAT
  shape; the `!= 0` form gives `test ch,2` and fails). Edited only in proot_sv's CCodaSource.h (not in the HDR kit): CODASNP carries
  it itself (no include rows) unless 4b says otherwise. Scope: 00c436c0 + exact binders 00c437c0, 00c43810, 00c43e20 (SetBuffer port
  onto CCodaSource: the exact-binder rule supersedes the old LEFT (b) for it), + 00c43ec0 retype (DATA_ADDEND CODA.m_pSal) per plan.
- 17:18 CX1_CODASALVTHDR_1 GATES_PASS at ad98352e96 (gated in a temporary second worktree $S/wt_cx1b by main's grant via tools/gate_b.sh;
  worktree removed after). 4b 104 includers, 0 differ. Reported. Includes the ALLOCATE opt-in for CODAALLOC_1.
- CODALISTCD_1 regate STOPPED on main's request (census refresh final_refresh26 running; re-gate after main posts FINAL_OK:
  `bash tools/regate.sh CX1_CODALISTCD_1`, wt_cx1 cleaned, gate dir removed). Exact-binder check clean at 0da6dfa284.
- Ruling asked: CODASNP_1 scope (a) = 00c436c0 + 00c437c0 + 00c43810 + 00c43e20 SetBuffer port + 00c43d30 CanPlayBuffer + 00c43ec0 retype.
- CODASNP_1 APPROVED at 7 rows (main): 00c436c0, 00c437c0, 00c43810, 00c43e20 SetBuffer, 00c43d30 ?CanPlayBuffer@CCodaSource@@AAE_NPAVCSalBuffer@@@Z
  (SDK name only), 00c43f80 QueueBuffer binder-only retype (plain CanPlayBuffer, no cast), 00c43ec0 retype + DATA_ADDEND (evidence:
  SDK symbol + landed ?CODA binding 0x0143BB58). Conditions: no casts; CODAREF_1 LEFT(b) lines on 00c43e20 (?Release@/?AddRef@CSoundBuffer)
  must retire; descriptive lines basis sdk + SDK diff counts for SetBuffer / CanPlayBuffer; header-only precursor if a funclet/thin row
  includes an edited parent. LEFT: 00c35990 (?SetSource@CAudioObject), 00c35d50 (?SetTarget@CMarkedBufferOwner_00c43810; it binds
  00c43810 as ?ReleaseQueue@CCodaSource = unchanged self, so no pull-in).
- CODASNP_1 probe notes (kits/CX1_CODASNP_1/src/00c436c0.cpp done; proot_sv CCodaSource.h carries the draft opt-in
  FABLE_RETAIL_CCODASOURCE_SETNOTPLAYING: add `bool SetBuffer(CSalBuffer*)`? (check: SetBuffer is NOT declared in CCodaSource.h yet) and
  private `bool CanPlayBuffer(CSalBuffer*)` to it). SetBuffer 0x00C43E20 vs SDK (170 bytes): same through CanPlayBuffer; retail passes the
  bare buffer to IncRefCount / DecRefCount (CODAREF opt-in FABLE_RETAIL_CCODAREFCOUNTER_OBJECT + FABLE_RETAIL_CSALSW_UPDATE_PASS30 in
  CSalBuffer.h; Use() needs FABLE_RETAIL_CSALBUFFER_USE_PORT30), and on a voice SetBuffer failure (voice slot 3) retail calls
  CODA.GetSal().ReleaseVoice(m_pVoice); m_pVoice = 0 (SDK: DecRefCount + SetError). Body sketch = HEAD 00c43e20 text on CCodaSource members
  (m_Queue.IsCreated() for [esi+5C], m_pBuffer +0x78, m_pVoice +0x50). CanPlayBuffer 0x00C43D30 vs SDK (176 bytes): only vtable-slot
  diffs (voice slot 4 +0x10 IsSoftware-ish, source slot 1 Is3D +4); SDK inlines CanPlayRemote (voice IsHardware/IsSoftware test, then
  g_SalCaps.HW3DVoice/HW2DVoice.ffCaps vs m_ffCaps) and IsFilter (= IsStereoFilter() || ptr +0x24 || ptr +0x28 in release layout);
  GetDesc call = ?GetDesc@CSalBufferBase@@QBEABU_CBUFFERDESC@@XZ at 0x00C3C4A0 (self there is the stand-in ?M@C_00c3c4a0: stays
  unresolved, net 0 vs ?GetDesc@CSoundBuffer). SetError(-14) on CODA (C_ERR_BUFFERTYPE). Data: g_audioSystem / g_voiceCaps -> CODA /
  g_SalCaps (same addresses 0x0143BB58 / 0x0139C988: HAND lines, not DATA_ADDEND, unless the field offset changes the addend).
- 18:28 CX1_CODALISTCD_1 GATES_PASS at 4294e9d769 (regate after the census refill; 6b 264 s), reported. 8 rows, 1 move, net -2. Not yet
  landed: when main says so, prune its 20 addresses from CX1.txt except 00c4d000 00c3e2a0 00c4d1f0 + funclets (SALVT re-owns them).
- NEXT (CX1j or successor): when CODALISTCD_1 + CODASALVTHDR_1 have landed: copy kits/CX1_CODASALVT_1 spec (src 18, KIT, HAND.in,
  CATALOG_EDITS.in, OPTION_S.in, DESCRIPTIVE_ADD, LEFT_ADD) -> clean+sync wt_cx1 -> `setsid nohup bash tools/bg.sh CX1_CODASALVT_1 >
  kits/codasalvt_b1.out &`. bg.sh will stop at NOT_GATED on unruled LEFT lines; read OUT/LEFT.tsv, then add VT_ACCEPT.tsv (+ logs/vt_<a>.expected
  copied from the gate's vt_<a>.txt, CODALISTCD form) for every object with a vftable, TABLE_ADD/LEFT_DROP/RESIDUAL_OK for funclet table
  lines (CODALISTCD form), README notes (META.json: title/group/header/evidence/notes/renamed/cleared_n/body/link; copy CODALISTCD META
  shape), then regate. hpcheck all kit rows + binders first (tools/hpcheck.py). Then CODAALLOC_1 (same flow), then CODASNP_1 (7 rows,
  approved; header opt-in in the kit unless a funclet/thin row includes an edited parent -> precursor), then CODAREL_1.
- CODASNP_1: src/00c43e20.cpp (SetBuffer) MATCHES reloc-only on proot_sv (opt-in now also declares public SetBuffer(CSalBuffer*) and private
  CanPlayBuffer(CSalBuffer*)); it binds ?IncRefCount / ?DecRefCount@CCodaRefCounter (exact selves of 00c3c5d0 / 00c3c5f0), so CODAREF_1's
  two LEFT (b) lines on 00c43e20 retire. CanPlayBuffer 0x00C43D30 still to write: needs SDK inline ?IsRemote@CSalBufferBase@@QBE_NXZ
  (`(bool)(m_ffStatus & 4)`, CODAApiDbg COMDAT; release m_ffStatus at +0x2C) -> a CSalBuffer.h opt-in too; IsFilter (SDK: IsStereoFilter()
  || two pointers at release +0x24 / +0x28; check what the header's m_LPFilter / m_EQFilter are at those offsets); voice IsSoftware slot 4.
  Still to write: 00c437c0 / 00c43810 (replace the cast call with SetNotPlaying()), 00c43f80 retype (CanPlayBuffer), 00c43ec0 retype.
  The proot_sv CCodaSource.h draft opt-in is the source for the kit's header edit (diff proot_sv vs tip).

## CX1j resume point (2026-12-20 ~19:55, context nearly full; hand-back)
- Landed this session: CX1_CODASALVTHDR_1 (a18802f287), CX1_CODALISTCD_1 (b5f19df312); main committed engine/CSalOutputConfig.h (ed973e9b1e).
  CX1.txt pruned of CODALISTCD's own addresses; it holds the SALVT(+ALLOC) rows + funclets (35 lines).
- CX1_CODASALVT_1 = SALVT + ALLOC merged (main ruling (A), 23 rows; CODAALLOC_1 name retired; kits/CX1_CODASALVT_1 is the merged spec,
  kits/CX1_CODASALVT_1.18rows the old 18-row spec, kits/CX1_CODAALLOC_1.merged_into_SALVT the old ALLOC spec). Why merged: the 18-row kit's
  regrade stopped 29/30 on 0x00C3E330 strict leaf (reloc_identity RELOC_NAME: ?AllocateHw2DVoice -> 00c4d440 labelled ApplySlotA).
- BLOCKER (merged build 19:44 at 5b3d3816b8): 21 of 23 rows proven; 0x00C4D440 / 0x00C4D4B0 fail in respell_batch ("objeq_rename and leafeq
  fail") because their data relocations change spelling AND addend (?g_slotStateA@@3JA 0x0139C98C / ?g_slotStateB@@3JA 0x0139C9A4 /
  ?g_sharedSlotState@@3JA 0x0139CA10 -> ?g_SalCaps@@3U_CCAPS@@A 0x0139C988 +4 / +0x1C / +0x88). respell_batch has no DATA_ADDEND support; only
  gate step 7d (leafeq --data-addend) has. Options for main: (i) a private respell_batch copy honouring DATA_ADDEND.tsv in its objeq/leafeq
  check (patch back to main); (ii) stage the two rows like OWNERS_ADD (replace owners) with hand SELF/TABLE lines and let 7d prove them;
  (iii) anything else main rules. Without them, 0x00C3E330 fails strict again. Sources are proven reloc-only (kits/CX1_CODASALVT_1/src).
- After the blocker: copy DATA_ADDEND.tsv into OUT (mk_cx1 does not), write VT_ACCEPT.tsv + logs/vt_<a>.expected from a first gate's vt_*.txt
  (no RTTI on 0x012B5B80 / 0x012B5BC0), fix META.json evidence keys (finish_cx1 KeyError on every row without an evidence key: add
  00c4d240 00c4d440 00c4d4b0 00c4d520 00c4d5f0), fill META renamed / cleared_n / link + the ALLOC README sections (main's list: SDK COMDAT
  selections, slot table, slot-2 made-up name + descriptive line, DATA_ADDEND evidence = SDK symbol + ?CODA binding, ?g_audioConfig
  retirement, LEFT (b) 0x00C43B30 / 0x00C449C0) and the net-unresolved number (must fall), hpcheck all rows + binders, then gate.
  The funclet 0x012151C0 handling (TABLE_ADD delete / LEFT_DROP / RESIDUAL_OK) is in the spec.
- Then CODASNP_1 (7 rows approved; 00c436c0 + 00c43e20 done on proot_sv; notes above), then CODAREL_1.
- Tools added by CX1j: tools/hpcheck.py, tools/xrefs.py (exe call/abs32 xrefs -> row), tools/comdatx.py (COMDAT copies across objects),
  tools/cc.sh (quick VC7.1 compile against proot_sv), tools/hdrkit_files.sh / hdrkit_files2.sh (header-only kit FILES + patch),
  tools/gate_b.sh (gate in a second worktree; only with main's grant), jenv.sh (env + cd). proot_sv = tip + draft header opt-ins
  (CSalPlatform.h / CSalOpenAL.h as landed, CCodaSource.h draft FABLE_RETAIL_CCODASOURCE_SETNOTPLAYING for CODASNP).

## CX1k (Opus, eleventh producer) took over 2026-12-20 ~20:00
- CX1_CODASALVT_1 rebuilt at 865693f0c3 (23 rows in FILES.tsv, all `replace`): 21 by respell_batch + 0x00C4D440 / 0x00C4D4B0 staged by the new
  HANDOWN step (ruling "DATA_ADDEND rows in the build step"): kits/CX1_CODASALVT_1/HANDOWN.in -> tools/handown.py (called from mk_cx1.sh, also
  copies DATA_ADDEND.tsv into OUT): FILES replace line, OWNERS, SELF_SYMBOLS, RENAMED, LEAFEQ (callee pair only; data pairs are NOT map lines),
  RENAME notes, LEFT lines of the address dropped. Table deletes (?UpdateSlot@CRenderLayerWin32 00c4d240, three g_slot* data lines) + the
  ?AllocateHw3DVoice add are in TABLE_ADD.tsv; RESIDUAL_OK.add answers the tests' text hits. Hand leafeq --data-addend PASS on both.
- New tools: tools/predmoves.py OUT (gate steps 1-3 applied in $W, tracker before/after, verdict vs EXPECTED_MOVES; writes OUT.predmoves.tsv;
  run after every build and copy it over EXPECTED_MOVES: build_only's prediction misses funclet agree_std moves and vanishing data addresses),
  tools/vtpre.sh OUT (gate step 6 ahead of the gate: vtgate2 on every row/owner object; feeds VT_ACCEPT + logs/vt_<a>.expected).
  finish_cx1.py: old spelling from the RENAME self line; META 'reservation' text; notes one paragraph each.
- SALVT spec now carries VT_ACCEPT.tsv + logs/vt_*.expected (12 owners, no RTTI), EXPECTED_MOVES.predicted (35 moves), META evidence/basis/
  renamed/cleared_n/link/reservation + README sections main asked for. RESERVED_HIT 42 = 0x00C3E320..370 in plan5 parked D6 (ruled rows; README says so).
- Stray empty dir /CX1_CODASALVT_1.vt (two empty files) created by a vtpre call without env; rm was blocked by a safety check: left for main/owner.
- Waiting: main's FINAL_OK for the B_RTREEDTOR_15 census delta, then clean wt_cx1, hpcheck + curbind closure at the gate HEAD, `bash tools/regate.sh CX1_CODASALVT_1`.
- Main rulings on CODASNP_1 (20:4x): (a) 0x00C43530 joins as row 8, ?CanPlayRemote@CCodaSource@@AAE_NXZ (SDK nodup 61 bytes = retail's
  out-of-line home), same unit as 0x00C43D30 (00c43d30's text defines CanPlayRemote then CanPlayBuffer; /O2 expands it; 00c43530 = Option S
  include row). (i) SetBuffer + QueueBuffer bind ?Use@CSalBuffer@@QAEHXZ at 0x00C3C750 (net 0); the 0x00C3C750 Use port is the NEXT kit after
  SNP_1, then CODAREL_1. 0x0143BB5C alias spellings retire through DATA_ADDEND (SDK symbol + ?CODA binding).
- CX1_CODASNPHDR_1 assembled (codex_review/kits/CX1_CODASNPHDR_1; CCodaSource.h SETNOTPLAYING opt-in + CSalBuffer.h CSALBUFFERBASE_ISREMOTE;
  kitwork BASE 963fea16ee); gate after FINAL_OK (wt_cx1, gd_gate; scrub log -> logs/land_check.log; fix GATE_BASE in README).
- CX1_CODASNP_1 spec (kits/CX1_CODASNP_1): src 8 (all reloc-only on proot_sv), KIT 4 self lines, HAND.in 6, HANDOWN.in 12 (00c436c0,
  00c43e20, 00c43ec0: data addend rows), DATA_ADDEND 2, TABLE_ADD 10, RESIDUAL_OK.add 6, LEFT_ADD 3 (00c35990, 00c35d50, 00c44170),
  DESCRIPTIVE_ADD 4 (00c43530 replace), OPTION_S.in, META (evidence/basis; notes still to write), hdr.patch (= HDR kit patch; DELETE it before
  the real build once HDR has landed). Probe build started 20:5x (kits/codasnp_b1.out).
- handown.py now: census self from _work/head_pairs.json, binder-only rows (old == new self) write no SELF/RENAMED line, data pairs only where
  the HEAD text names them, TABLE_DROP.in (symbol target) removes respell_batch table lines.
- GOTCHA: proot_sv/rebuild/src is a SYMLINK into wt_cx1 (copying a probe source there dirties wt_cx1). Use a separate probe dir.
- Main (21:0x): after CODAREL_1, cheap group-1: 0x00720130 / 0x0079F070 / 0x00566BA0 (CX1-owned) = lone 51-byte _Rb_tree<..>::clear bodies
  over proven _M_erase 0x0071F8F0 (after LF17_RTREECALLEE_3 lands) / 0x0079EEC0 / 0x00566110; stand-in ?CTCCarryable_OnKill, made-up
  ?Detach_<callee>@CTCCarryable table lines; B_RTREECLEAR_2 form, one-source:callee-tree descriptive line, no pair order needed (batch-3).
- CODASNP probe build: --headers hard stop (expected: HANDOWN rows fail in respell_batch, so hdr.patch can't ride along) -> build only after
  CX1_CODASNPHDR_1 has landed; hdr.patch removed from the spec.
- CX1_RTREECLEAR_1 draft started (p9_cx1/w/rtc/0079f070.cpp, 00566ba0.cpp: explicit `template void std::_Rb_tree<..>::clear();` on
  fable_map.h with FABLE_RETAIL_STLP_MAP, B_RTREECLEAR_2 form). Both VC7.1 compiles ran >5 min at 99% CPU and were killed (census delta
  load, or a compiler loop on this form?) -> retry when the machine is quiet; callers checked by xrefs: each is the only clear body over its callee.
- RTREECLEAR_1 spec drafted (kits/CX1_RTREECLEAR_1: src 2 reloc-only, KIT 2, HAND 2, DESCRIPTIVE_ADD 2; META to write). GOTCHA: tools/cc.sh has no CRT include path (STL headers fail / hang): probe STL rows with $W's lane cc.py (FABLE_ROOT=$W).
- CX1_CODAUSE_1 (next after SNP_1, main ruling): src/00c3c750.cpp reloc-only on proot_sv (opt-in CSalOpenALBuffer.h FABLE_RETAIL_CSALOPENALBUFFER_ISCREATED_INLINE drafted in proot_sv + w/CSalOpenALBuffer.h.draft; CSalPlatform USE_PORT30 IsHwCreated already landed). Binds ?Create@CSalOpenALBuffer at 0x00C4DC40 (swap of the unresolved ?Create@CDeviceBuffer_00c3c750; 0x00C4DC40 is a 285-byte SDK fork, 96 diff lines: own port later). Spec not written.
- CODASNPHDR_1 now also carries CSalOpenALBuffer.h ISCREATED_INLINE (CODAUSE_1) and CCodaEAX.h FABLE_RETAIL_CCODAEAX_SOURCE_FRIEND (CODAREL_1): 4 headers. CODAREL_1 draft w/snp/00c44170.cpp (CCodaSource::Release on the header; reloc-only on proot_sv; HANDOWN row: CODA+4 and CODA+0x18 (GetEAX, was gRegistrationContext alias 0x0143BB70) data addends; gErrorState? none here). Kit spec not written.
- 21:3x SALVT regate (after FINAL_OK 1fe1e5c776; closure + hpcheck clean at 3c111abf10) STOPPED step 4 34/35: funclet 012151c0.
  Cause: grader block selection. The 00c3f380 object holds two EH blocks (~CSalContext's inline copy $L759..763 first, ~CSalPlatform's
  0x12 block second). verify_and_land.funclet_extractor takes the first masked match, i.e. $L759 (jmp ??1CCodaObjectBase), and reloc
  identity then fails against retail 0x00C3E2A0. Proof: tools/fxsel.py (run from $W). The second block is exactly retail.
  Ruling asked from main: (a) a tool fix preferring __ehhandler$<parent self> / reloc-identity among matches, or (b) a decl-only
  ~CSalContext opt-in (needs a header precursor). No false table line. Waiting.
- 21:43 CX1_CODASNPHDR_1 GATES_PASS b8e6951634 (4b 160 includers 0 differ), log scrubbed, README fixed, reported. Next after it lands:
  bg.sh CX1_CODASNP_1, predmoves, vtpre (env sourced), hpcheck, closure, gate.
- Main ruling 012151c0: (a). Main is making the tools fix (prefer the $L block whose __ehhandler$ names the parent self). Re-gate SALVT
  when main posts that the tools commit is pushed (`bash tools/regate.sh CX1_CODASALVT_1`). SALVT META gained a funclet note naming the
  second source: retail rows 0x012150C0..E9 (parent 0x00C3E2A0) hold the 0x3e block, first jmp 0x00C3C830; all 5 RELOCATION_MATCH PASS
  in the gate (DIFFER at HEAD). Backup META.json.bak_funclet.
- CODASNPHDR_1 shipped and queued (main). Build CODASNP_1 once main says it landed (landq.log).
- CODAUSE_1 META written. CODAREL_1 spec written: src/00c44170.cpp (header comment), KIT 1, HANDOWN.in 2 (callees SetNotPlaying 00c436c0,
  ReleaseVoice 00c4d070), DATA_ADDEND 2 (gResourceManager, gRegistrationContext -> CODA), TABLE_ADD 4 deletes, DESCRIPTIVE_ADD 1, META.
  The SDK relocates CODA at +0xC/+0x20 (fork +4/+0x18). Build after SNP_1 and USE_1 land; check RESIDUAL hits (the 00c43ec0 test names
  gRegistrationContext / CResourceManager::Release at the tip, before SNP).
- CODASNPHDR_1 landed 0bf9b0aeba. CODASNP_1 built at 0bf9b0aeba (build_only): 8 rows replace. predmoves (fixed: now applies DESCRIPTIVE
  replace / delete; backup predmoves.py.bak_cx1k2) gives 3 moves: 00c3c5d0 / 00c3c5f0 split_unknown->agree_descriptive, 00c43d30
  agree_unverified->agree_descriptive (copied to EXPECTED_MOVES + spec EXPECTED_MOVES.predicted). vtpre: no vtable rows, VT_ACCEPT empty.
  curbind closure + hpcheck clean at 0bf9b0aeba. META link: -2 code, -1 data alias (gErrorState), +0; cleared_n 2. Gate running 21:57
  (kits/codasnp_g1.out).
- RTREECLEAR_1 META written (2 rows; 00720130 waits for LF17_RTREECALLEE_3).
- 22:00 CODASNP_1 gate stopped 7d (R-B2-1 guard: HEAD reloc_audit has no line for 00c436c0 / 00c43e20); main fixed (1f27558ec3: census
  reading of HEAD's file). Regate CODASNP_1 after SALVT (main's ship order: SALVT first).
- 22:07 SALVT regate on ff0cbbac5e (funclet fix): steps 4..7d PASS; step 8 crashed (land_check tracker snippet KeyError on moves to '-',
  0139c98c / 9a4 / a10; moves 35 = expected 35). Reported to main as a tool bug; regate after its fix.
- Kit land_check.sh in OUT is a 2-line wrapper to the tree's copy: no refresh needed.
- 22:14 CX1_CODASALVT_1 GATES_PASS at 095395c622 (23 rows, 35 moves, -13 code / -4 data), reported. CODASNP_1 regate started 22:15.
- 22:18 CX1_CODASNP_1 GATES_PASS at c9d3049ec7 (8 rows, 3 moves, -2 code / -1 data), reported; shipped, queued after SALVT.
- TOOL (main-approved): tools/predmoves.py applies DESCRIPTIVE replace / delete lines as gate step 3 does (without it a `replace`
  descriptive row predicts a false agree_descriptive -> agree_unverified move). Use predmoves for every kit's EXPECTED_MOVES.
- Next: when main sends SNP_1's landing commit, build CODAUSE_1 (build_only), predmoves, vtpre, curbind+hpcheck, META link, regate;
  then CODAREL_1 (same flow; HANDOWN). Then RTREECLEAR_1.
- 22:2x SALVT landed acc71aea68 (pruned its 23 rows from p7_inflight/CX1.txt; backup w/CX1.txt.bak).
- 22:31 CX1_RTREECLEAR_1 GATES_PASS at 8943a6176a (3 rows: 0079f070, 00566ba0, 00720130 added after LF17_RTREECALLEE_3 landed; 4 moves;
  -3 code), reported. SNP_1 landed d1bddab846 -> building CODAUSE_1 then CODAREL_1.
- 22:41 CX1_CODAUSE_1 GATES_PASS at bab796b469 (1 row 00c3c750, 1 move, -2 code / -1 data), reported, shipped.
- 22:49 CX1_CODAREL_1 GATES_PASS at d6f3f5714d (built bab796b469; 1 HANDOWN row 00c44170, 3 moves, -3 code / -2 data), reported.
  build_only prints EMPTY_KIT when respell_batch proves 0 rows even though handown staged the row: the OUT is complete; run predmoves,
  append RESIDUAL_OK.add to OUT/RESIDUAL_OK.tsv by hand if mk_cx1 did not, then regate (finish runs there).
- Ordered list done (SALVT, SNPHDR, SNP, USE, REL + RTREECLEAR). 0x007ADD50 held. Waiting on main: continue or pause (owner instruction).

## RESUME POINT (CX1k paused, 2026-12-20 ~22:55, owner instruction via main)
- Queued for landing (all GATES_PASS, shipped by main): CX1_RTREECLEAR_1 (8943a6176a; 3 rows 0079f070 / 00566ba0 / 00720130),
  CX1_CODAUSE_1 (bab796b469; 0x00C3C750), CX1_CODAREL_1 (d6f3f5714d; 0x00C44170). p7_inflight/CX1.txt holds exactly these 5
  addresses; prune each kit's rows when main posts its landing commit. Landed this session: CODASNPHDR_1 0bf9b0aeba, CODASALVT_1
  acc71aea68, CODASNP_1 d1bddab846.
- Held: 0x007ADD50 (RunCutsceneMacro /Os follow-up; LF15_RTREEDTOR_5 dependency, unchanged).
- Follow-ups (not started):
  * 0x00C4DC40 own port: CSalOpenALBuffer::Create (SDK ?Create@CSalOpenALBuffer@@QAEHABU_CBUFFERDESC@@@Z; 285-byte native fork,
    ~96 diff lines vs SDK). HEAD self ?Create@CAudioBuffer@@QAEJPBUSAudioBufferDesc@@@Z; binders 00c3c6b0 (?Create@CAudioBuffer..),
    00c3c750 (?Create@CSalOpenALBuffer, after CODAUSE_1), 00c4e1b0 (?Create@CAudioSoundBuffer@@QAEJPBUSWaveData@@@Z). Exact-binder
    rule: 00c3c6b0 binds the exact HEAD spelling, so it must join the kit.
  * CODASNP_1 LEFT binders of SetBuffer 0x00C43E20: 0x00C35990 (?SetSource@CAudioObject@@QAE_NPAUCAudioSource@@@Z, API wrapper
    ?AudioObject_SetSource@@YGHPAUCAudioObject@@PAUCAudioSource@@@Z) and 0x00C35D50 (?SetTarget@CMarkedBufferOwner_00c43810..., self
    ?Uninitialise@@YGXPAUCMarkedBufferOwner_00c43810@@@Z, tail-jump). Both are GameCODA API wrappers (CODAApi exports, e.g.
    CODA_SetSourceBuffer-style); port each onto CCodaSource with SDK export names (check CODAApi.lib for the C wrapper symbols).
  * 0x0143BB70: after CODAREL_1 it is agree_unverified (one remaining spelling); look at what still binds it (CODA+0x18 alias).
  * Other CAudioObject-model binders left by earlier kits: 0x00C43B30 / 0x00C449C0 (CVoiceManager spellings, CODAALLOC LEFT (b)).
- Remaining CX1_owned (p7_inflight/CX1_owned.txt, 953 lines, leave the file alone): the open-list surveys are w/open_nonlib.tsv
  (238) / w/open_f.tsv (237): ~150 std stand-in families (need a plan to main before any large family), ~45 no-proposal collisions,
  rest pdb / one-pdb / sdk. Notes above: _Forward CGenericList dtors need EH-parent ports; libpk notes at lines ~430-500.
- Tools (this session): tools/handown.py (HANDOWN.in replace owners with DATA_ADDEND), mk_cx1.sh hook (backup mk_cx1.sh.bak_cx1k),
  tools/predmoves.py (OUT -> OUT.predmoves.tsv; now applies DESCRIPTIVE replace / delete as gate step 3; main-approved; backup
  predmoves.py.bak_cx1k2), tools/vtpre.sh (gate step 6 preview; ONLY with env.sh sourced), tools/relpair.py, tools/fxsel.py
  (funclet block selection probe, run from $W). Flow per kit: build_only.sh -> predmoves (copy to EXPECTED_MOVES + spec
  EXPECTED_MOVES.predicted) -> vtpre -> curbind closure + hpcheck (rows + binders; MISS => ask main for census) -> META link/cleared_n
  -> regate.sh. Report base = the log's GATED_AT (BASE auto-moves), not the build HEAD.
- Main tools fixes this session: ff0cbbac5e (funclet row graded on its parent's own $L block), 1f27558ec3 (R-B2-1 HEAD grade from the
  census when reloc_audit lacks the row), 095395c622 (step-8 print with moves to '-').
- Stray dir /CX1_CODASALVT_1.vt at filesystem root (vtpre without env): left for the user; do not remove.
- No CX1 process running at pause.
