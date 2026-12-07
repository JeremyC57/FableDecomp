# Agent BEH35 (2026-12-07): behaviour lane after BEH34 (worktree wt_BEH35)

Tools: BEH34's tools/ copied and repointed (agentBEH35 / wt_BEH35 / claim tag BEH35); new: tools/gsubfr.sh (gsub.sh with FABLE_ROOT=${FR:-$W}: a thin
??_G row that includes a ctor ported in the same run grades on a shadow root holding the new ctor). git: none run (naming_status under the `nogit` shim;
lcnc.sh drops the shim only for land_check's own read-only `git show`). Every compile / grade / land_check / tracker call waited on $S/LANDING_IN_PROGRESS
(DEF28's landing held it 01:34-01:5x; nothing ran meanwhile). Base check (read-only cmp with /home/user/FableDecomp after the grades): every orig/ source and
test, every base header of the three runs, the reloc_bindings lines they rely on and T3_PORT_QUEUE.tsv are unchanged in main.

## Landing order (disjoint rows and disjoint headers; each run stands on HEAD alone; any order works; each run's runs/<run>/HEADERS/ is authoritative, $A/HEADERS is empty)
1. **runs/uSC** (ACCEPT x4, one unit) -- 0x006644F0 CThingCreatureBase::SetCurrentAction full port (scope 1) + its callees respelt: 0x00669280
   SetPPreceedingAnimationEntry, 0x007332A0 CTCCombat::SetPossibleQueuedAction, 0x00661F20 CThingCreatureBase::HasQueuedActions. Needs `T3PORT=006644f0:nf310`
   (line 1014 set aside, restored unchanged: RULINGS_NEEDED). TABLE_CHANGES 2 replace; relabel.tsv 2 lines. Moves: 0x00661F20 / 0x00669280 / 0x007332A0 -> agree_pdb.
2. **runs/uMB** (ACCEPT x4, one unit) -- 0x0093E5E0 / 0x0096EE90 ported to bind IsAbleToStrafe (scope 2; T3 nf296 line 348 unit 4: close it), 0x0093D140 port
   + access respell, 0x0093D180 R522-7 in place (access + const). Needs `T3PORT="0093e5e0:nf296 0096ee90:nf296"`. TABLE_CHANGES 3 rewitness + 2 replace.
   Moves: 0x0093D140 / 0x0093D180 agree_unverified -> agree_pdb.
3. **runs/uEV** (ACCEPT x5, one unit; READY PENDING RULING on vtgate2 = beh34 ruling 1 again) -- scope 3: 0x00811040 / 0x00810FE0 virtual dtors, 0x00811E90 /
   0x00811E70 ??_G thin rows, 0x0084AE80 CEventReceivedItem ctor (the uES recipe). SLOT_TABLE_CHANGES_ok.tsv 1 add. Moves: five rows -> agree_pdb.
   0x00811E70 includes this run's new 0x0084AE80 source: land_scripted must write the ctor before it grades the thin row (rows.txt order); else land it after.

## Gates per run
strict headers + strict leaf grade (vland --recheck-landed, overlay = run HEADERS) for every row except 0x0093D180 (in place on its HEAD row-local model:
strict leaf, headers non-strict as HEAD); relocation-symbol check (logs/relocs.txt + relocdiff HEAD v new: every `??` is an existing reloc_bindings line, a
landed row, or this run's own respelt self bound by its TABLE_CHANGES); pk_all NEQ=0 on every row; vtgate2 GATE2 OK on uSC 4/4, uMB 4/4, uEV 0/5 (the waived
CEventBase ??_G copy only; symeq evidence); land_check pre (no-claim) PASS x3 (uSC / uMB with T3PORT); hdrcheck2 `=same` for default and every pre-existing
macro, includer proof uSC 2,530 / 2,530, uMB 435 / 435, uEV 1 / 1 SAME. ppcheck: not applicable (no Alloc row). EXPECTED_MOVES measured with trksim2 after
relabel.tsv and with TABLE_CHANGES / SLOT_TABLE_CHANGES_ok applied (no derived ??_E slot line).

## Header notes (add-only; declarations or one-line inline accessors; no layout change)
- CCreatureActionBase.h (granted, landing beh34 ruling 4) `FABLE_RETAIL_CCREATUREACTIONBASE_SETCURRENTACTION` (needs `_FULL_MEMBERS`): HasPrecedingAction,
  GetPrecedingAction, SetPPreceedingAnimationEntry (Ego_r + FableWin); inline GetPAnimationEntry() non-const and IsFinished() (FableWin only: one PDB set).
- CTCCombat.h `FABLE_RETAIL_CTCCOMBAT_SETPOSSIBLEQUEUEDACTION` (SetPossibleQueuedAction(const CCreatureActionBase&)). Not in BEH's set nor BRIEF_DEF28's
  (= DEF27's: CDefClassBase.h, CSubDefClassBase.h, *Def.h, C2DVector.h, COpinionReactionManager.h, CReactionFrequencyTraitsArray.h, CSmallVector.h,
  CThingComponentSet.h); edited add-only under the brief's rule, listed in HEADER_REQUESTS for visibility.
- CThingCreatureBase.h `FABLE_RETAIL_CTHINGCREATUREBASE_HASQUEUEDACTIONS` (BEH set).
- CAIStateGroup_MeleeCombatNearby2.h `FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBY2` (needs `_MELEECOMBATNEARBY_MOVE`): the retail class (Update, the three
  private members, the inline private GetCombatManager, Archer). Placed right after the include guard: a block placed before `#pragma pack` left a
  blank-line-only `clang -E -P` diff in two includers (the skipped lines shift the line marker); hdrcheck2 cannot see that, the includer proof can.
- NCreatureMode.h `FABLE_RETAIL_NCREATUREMODE_REMOVEMOVEMENTBLOCKINGMODES` (BEH set).
- NEntityEvents_CEventReceivedItem.h: the PASS26 class also under the neutral `FABLE_RETAIL_NENTITYEVENTS_CEVENTRECEIVEDITEM`, plus `_VIRTUALS` (virtual
  ~CEventReceivedItem, GetType const); not in either lane's set (as above).
- Reused read-only: NEntityEvents_CEventSoldItem.h `_VIRTUALS`, NEntityEvents_CEventHitBase.h `FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION` (beh34 ruling 3),
  CThing.h `GETTC_EXPANDED`, CCountedPointer.h `RESET_CAMERA_DECL`, the 0x0093E2D0 (BEH33) AI header set.

## Recipe notes
- The retail CCreatureActionBase slots (CBaseObject's two first): +0x10 FinishAction, +0x2C Clone, +0x30 Initialise, +0x68 IsQueuable. HEAD's row-local
  OnReplaced / Start / IsCombatAction / TakeOver names were made up; the shared retail branch matched first time (EQ 384).
- A callee whose self is a stand-in moves with its binder: a port that binds the PDB spelling leaves the callee split unless its self is respelt in the
  same run (uSC 0x00669280 / 0x007332A0 / 0x00661F20; uMB 0x0093D140 / 0x0093D180). Where the PDB spelling is already bound under another witness, the
  made-up line is a `delete` -- unless another landed row still emits it (grep rebuild/src/compiled): then `rewitness` it to that row
  (uMB); otherwise a `replace` keeps the witness.
- ??_G thin rows (NF422): leaf ??_G even where both PDB sets spell the slot ??_E (VC7.1 emits ??_G with a weak ??_E alias; landed precedents count agree_pdb).
  A thin row that includes a ctor ported in the same run needs FABLE_ROOT on a shadow holding the new ctor (tools/gsubfr.sh); the plain worktree gives NOLEAF.
- Event dtors on the shared CEventBase (COLLISION branch) emit the CEventBase vftable too, so they carry the same vtgate2 ??_G finding as the ctor.
- finish.sh deletes every $A/lvw_<run>_* at its end: grade all of a run's groups, then post2, before deleting (a second finish after a partial regrade
  leaves NOOBJ pk lines).

## Not done / held (HELD.tsv)
- The behaviour pool (scope 4, $S/w23/beh_unlanded.tsv, 61 rows): not started (context spent on scopes 1-3, all gated).
- 0x0093D180 full port (XY float math on the shared vectors): in place only (debt).
- Leads in NAME_FIXES.tsv: 0x00669230 (SetKiller@CThingDeadCreature candidate by Ego_r neighbour order), 0x00858CC0's made-up SetCurrentAction(const
  CCombatActionBase&) binder (with T3 nf310 0x008C2810: why 0x006644F0 stays split_fixable), 0x008FD010 IsStopping self (QBEJ v PDB IBE_N).
- Workspace kept small: trk/rec.json (the HEAD tracker dump) removed after the moves were measured; regenerate with tools/headrec.sh. work/<run>/head/ keeps each run's HEAD oracle (bytes; outside the run dirs).
