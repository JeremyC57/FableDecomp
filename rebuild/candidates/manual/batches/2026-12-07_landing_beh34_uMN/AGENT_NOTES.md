# Agent BEH34 (2026-12-07): behaviour lane after BEH33 (worktree wt_BEH34)

Tools: BEH33's tools/ copied and repointed (agentBEH34 / wt_BEH34 / claim tag BEH34); new: tools/envnl.sh (env without the lock wait, read-only
steps only), tools/finish.sh (mkres + post2 + trksim2 + lcnc), tools/hdrall.sh (hdrcheck2 + includer proof). git: none run (naming_status under the
`nogit` shim; lcnc.sh drops the shim only for land_check's own read-only `git show`). Every compile / grade / land_check / tracker call waited on
$S/LANDING_IN_PROGRESS (DEF27's landing was up at start; nothing ran until it cleared). land_check_noclaim.py = the worktree coordinator/land_check.py
except the claim hunk and the T3PORT skip (diffed at start).

## Landing order (each run stands on HEAD alone; disjoint rows; uMN / uIS change no header; uES carries the NEW header, uPW one add-only opt-in,
## each in its own runs/<run>/HEADERS/ (authoritative; $A/HEADERS is empty); any order works)
1. **runs/uMN** (ACCEPT x1) -- 0x005D9050 stand-in self -> `?GetMaxNumberOfItems@CTCInventoryItem@@QBEJXZ` (Ego_r + FableWin), the GetInventoryType
   0x005D9030 twin form; relabel. MATCH PASS strict (new test, PassPattern `PARITY_OK`). Move 0x005D9050 split_fixable -> agree_pdb.
2. **runs/uIS** (ACCEPT x1) -- 0x006621A0 stand-in self -> `?IsAbleToStrafe@CThingCreatureBase@@QBE_NXZ` (Ego_r + FableWin), `PDef->AbleToStrafe`;
   relabel. MATCH PASS strict (new test). Move 0x006621A0 split_fixable -> agree_pdb. land_check needs `T3PORT=006621a0:nf296`; hand step: close
   T3 nf296 line 334 (T3_PORTED.tsv); line 349 stays open (RULINGS_NEEDED).
3. **runs/uES** (ACCEPT x2, one unit; READY PENDING RULING on vtgate2) -- 0x0084AF30 port + respell to `??0CEventSoldItem@NEntityEvents@@QAE@AAVCThing@@0_N@Z` on the NEW
   engine/NEntityEvents_CEventSoldItem.h (landing beh33 ruling 1); 0x00849380 moved onto it (object identical to HEAD). Move 0x0084AF30
   split_fixable -> agree_pdb. One vtgate2 finding (GATE2 BAD: a CEventBase ??_G pick-any copy, pk NOADDR, symeq-identical to landed copies): RULINGS_NEEDED.
   SLOT_TABLE_CHANGES_ok.tsv: one NF501 slot add (GetType -> 0x00811CF0, the landed self's own spelling).
4. **runs/uPW** (ACCEPT x1) -- 0x006AD9D0 CThingPlayerCreature::WorldUpdate full port (uUA debt); CThingPlayerCreature.h add-only `_WORLDUPDATE`.
   RELOCATION_MATCH PASS strict (HEAD test). No move.

## Gates per run
strict headers + strict leaf grade (vland --recheck-landed, overlay = run HEADERS); relocation-symbol check (logs/relocs.txt: every `??` is an existing
reloc_bindings line or a landed row); pk_all (PK_post.tsv): NEQ=0 in every row; vtgate2 GATE2 OK except uES 0x0084AF30 (above); land_check pre
(no-claim) PASS x4 (uIS with T3PORT). hdrcheck2: uPW default + all macro checks `=same`, includer proof 344 / 344 SAME; uES NEW header, 0 includers.
ppcheck: not applicable (no Alloc row in these runs). EXPECTED_MOVES measured with trksim2 after relabel.tsv and the uES slot line (no TABLE_CHANGES: relocdiff HEAD v new shows no line
witnessed by a run row stops being emitted; uMN / uIS have no relocations, uPW 9 same, uES only spellings witnessed elsewhere).
Base check (read-only cmp with /home/user/FableDecomp after the grades): the five orig/ sources and the seven base headers are unchanged in main; the
reloc_bindings lines these runs rely on and the T3 lines 334 / 349 / 1015 are the same in main.

## Header notes
- New: engine/NEntityEvents_CEventSoldItem.h (outside both lanes' sets; DEF28's set = DEF27 = DEF26's). Declares the ctor and the three protected Ego_r
  members always (0x00849380's shape); `FABLE_RETAIL_NENTITYEVENTS_CEVENTSOLDITEM_VIRTUALS` adds `virtual ~CEventSoldItem()` (both PDBs UAE) and
  `GetType() const` (FableWin only: one PDB set) for a row that emits the vtable (the ctor). Plain FABLE_STATIC_ASSERT (rebuild_abi.h rule for new asserts).
- CThingPlayerCreature.h `FABLE_RETAIL_CTHINGPLAYERCREATURE_WORLDUPDATE` (BEH's CThing*.h set): WorldUpdate override + public UpdatePlayerControl, at the class end.
- Reused read-only: CThingCreatureBase.h `FABLE_RETAIL_GROUP_ACTION_FACING` (IsAbleToStrafe), CTCInventoryItem.h `_GETMAXNUMBEROFITEMS_MEMBER`,
  NEntityEvents_CEventHitBase.h `FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION` (CEventBase with inline ctor + inline dtor in retail slot order).

## Recipe notes
- An event ctor on the shared CEventBase: the PASS26 branch declares ~CEventBase out of line, so the CEventBase ??_G the TU emits calls it and is NEQ;
  the COLLISION branch (inline empty dtor) gives retail's body except /O2 `add esp,4` v the /Os `pop ecx` retail kept (pick-any). The HEAD stand-in dodged
  it with `__declspec(novtable)` on a local base.
- CTCLook.h's inline bodies need `FABLE_RETAIL_C3DVECTOR` + `_NOT_EQUAL`, `_CTCPHYSICSBASE` (include CTCPhysicsBase.h) and `_CLOOKDEF`; with them the
  0x00834760 WorldUpdate form matched 0x006AD9D0 on the first compile.
- A stand-in self respell: the twin row's define set and body form (0x005D9030 / 0x006620E0) match first time; keep the registered PassPattern
  (0x005D9050's is `PARITY_OK`) and the registered flags (`/Oa`).

## Not done / held (HELD.tsv)
- 0x006644F0 full port: CCreatureActionBase.h (outside BEH's set) lacks the retail slots / members the body uses (HEADER_REQUESTS); nf310 line 1015 would
  need the beh32 ruling-1 set-aside.
- The behaviour pool (61 rows): not started (context). The smallest rows each need their callee ctor ported first (pointer stand-in self v the PDB's
  CThing& spelling, e.g. 0x00742730 -> 0x0073FDB0 CModeCrouch ctor with CModeBase + CAnimFilterOf2Groups + CCharString members).

## Leads (NAME_FIXES.tsv)
0x0093E5E0 / 0x0096EE90 emit the made-up `?IsInCombatMode@CThing@@QAE_NXZ` for 0x006621A0 (no table line left, so the tracker cannot see it; T3 nf296
line 349); 0x00811040 dtor self QAE (PDB UAE); 0x00811E90 deleting-dtor stand-in self; 0x0084AE80 CEventReceivedItem ctor stand-in (the uES twin).
