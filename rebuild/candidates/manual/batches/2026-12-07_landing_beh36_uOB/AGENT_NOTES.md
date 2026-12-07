# Agent BEH36 (2026-12-07): behaviour lane after BEH35 (worktree wt_BEH36)

Tools: BEH35's tools/ copied and repointed (agentBEH36 / wt_BEH36 / claim tag BEH36). git: none run (naming_status under the `nogit` shim; lcnc.sh drops the
shim for land_check's own read-only `git show`). Every compile / grade / land_check / tracker call waited on $S/LANDING_IN_PROGRESS (a landing held it once
mid-session; nothing ran meanwhile; read-only steps used tools/envnl.sh). Base check (read-only cmp with /home/user/FableDecomp after the grades): every orig/
source, every base header of the three runs, T3_PORT_QUEUE.tsv and every reloc_bindings line the runs touch are unchanged in main (main's reloc_bindings
differs only by DEF's NUISystem lines).

## Landing order (disjoint rows and disjoint headers; each run stands on HEAD alone; any order works; each run's runs/<run>/HEADERS/ is authoritative, $A/HEADERS is empty)
1. **runs/uOB** (ACCEPT x3, one unit; READY PENDING RULING on vtgate2) -- scope 1: 0x00858CC0 OnBlowBlocked port onto SetCurrentAction(const CCreatureActionBase&),
   with its ctor callee 0x0087CF90 (port + respell to the PDB reference ctor) and the other emitter of the made-up SetCurrentAction form, 0x008C52C0
   CCreatureAction_WaspQueenDeath::FinishAction (port + respell UAE; binds Detach). Needs `T3PORT="00858cc0:nf324 008c52c0:nf314"` (nf324 closed by this run; nf314 follows the vtgate2 ruling).
   TABLE_CHANGES 2 delete + 2 replace; HAND_TABLE_CHANGES 1 rewitness (witness 0x008CF610, outside the run). Moves: 0x006644F0 / 0x006927F0 split_fixable ->
   agree_pdb, 0x0087CF90 agree_unverified -> agree_pdb, 0x008C52C0 rtti_identified -> agree_pdb, 0x006E0DE0 split_unknown -> split_fixable.
2. **runs/uHQ** (ACCEPT x1) -- scope 1: 0x0095B280 CAIStateGroup_HoverHornetQueenTakeDamage::Update full port + self respell (made-up Methods class -> UAE).
   TABLE_CHANGES 2 delete + 1 replace. Moves: 0x0095B280 rtti_identified -> agree_pdb, 0x0095CAC0 split_fixable -> agree_pdb.
3. **runs/uMF** (ACCEPT x1; READY PENDING RULING: partial port) -- scope 1: 0x009212C0 binder port onto NCreatureMode.h. TABLE_CHANGES 2 delete.
   Moves: 0x0085F3E0 / 0x0085F600 split_fixable -> agree_pdb.

## Gates per run
strict headers + strict leaf grade (gsub.sh: vland --recheck-landed, overlay = run HEADERS) for every row except 0x009212C0 (strict leaf, headers non-strict as HEAD:
its untouched row-local helper models fail strict headers exactly as HEAD); relocation-symbol check (logs/relocs.txt: every `??` an existing reloc_bindings line,
a landed self, or bound by the run's own TABLE_CHANGES replace); pk_all NEQ=0 on every row (no NEQ pick-any copy to symeq); vtgate2 GATE2 OK on uHQ 1/1, uMF 1/1,
uOB 1/3 (0x0087CF90 / 0x008C52C0: stand-in slot selves, RULINGS_NEEDED); land_check pre (no-claim) PASS x3; hdrcheck2 `=same` for default and every pre-existing
macro, includer proof uOB 3/3, uHQ 7/7 SAME (uMF: no header). ppcheck: not applicable (no Alloc row). EXPECTED_MOVES measured with trksim2 after TABLE_CHANGES
(no relabel needed: manifest and catalog read the right class::name for all five rows, checked; 0x006E0DE0's catalog label is a lead; no derived ??_E slot line).

## Header notes (add-only; declarations only; no layout change)
- CCreatureAction_GeneralInterruptedAttack.h `FABLE_RETAIL_CCREATUREACTION_GENERALINTERRUPTEDATTACK_CTOR` (inside `_VIRTUAL_MODEL`): the PDB ctor; the size
  static assert pinned at its old line 30 (`FABLE_STATIC_ASSERT_AT`: the first includer proof showed only that line move).
- CCreatureAction_WaspQueenLashOutAttack.h `FABLE_RETAIL_CCREATUREACTION_WASPQUEENLASHOUTATTACK_CTOR` (inside `_VIRTUAL_MODEL`): the PDB ctor; assert pinned at 35.
- Neither header is in BEH's set or BRIEF_DEF29's (DEF28's + CCountedPointer.h: CDefClassBase.h, CSubDefClassBase.h, *Def.h, C2DVector.h, COpinionReactionManager.h,
  CReactionFrequencyTraitsArray.h, CSmallVector.h, CThingComponentSet.h, CCountedPointer.h); edited add-only under the brief's rule; listed in HEADER_REQUESTS.
  CCombatTypeDef.h (DEF set) is used read-only (`FABLE_RETAIL_CCOMBATTYPEDEF`: RecoilStyle +0x98).

## Recipe notes
- CCombatActionBase.h's first branch (the full PDB class, sizeof 0x114) is taken whenever `FABLE_RETAIL_KRAKEN_ROAR` (or LEADER_INITIALISE / BRIAR_ROSE /
  JACK_STAGE1_UPDATE) is defined; the `_MELEE*` / `MAZE_DEFENSIVE_MELEE_PASS27` defines of the 0x0087E710 preamble then do nothing for CCombatActionBase, and
  MAZE_DEFENSIVE_MELEE_PASS27 breaks CAIBrain.h (CBrainOutput) in an AI TU: drop it there (uHQ).
- A ctor that stores a CCombatActionBase-derived vftable emits all 81 (82) slots; slot 43 (0x00857D10) and the WaspQueenDie Clone / HasFrameUpdate selves are
  stand-ins, so vtgate2 flags any such TU until those rows are respelt.
- Census before a delete: grep the row-local declaration form in rebuild/src/compiled (e.g. `SetCurrentAction(const CCombatActionBase&` found 0x008C52C0 as a
  second emitter, which joined the unit; `FinishAction();` non-virtual on a local CCombatActionBase is in ~10 rows, hence the HAND rewitness).
- A callee whose landed leaf is the PDB spelling but which has no self_symbols row (0x0095CAC0) needs a binding line: `replace`, not `delete`.
- CAIStateGroupBase::GetWorld needs `FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD`; AIAction_CombatPerformActionAndWait `_COMBATPERFORMACTION`; CTCBoss
  IncrementBossPhase + IsReadyForPhaseChange `FABLE_RETAIL_CTCBOSS_EFFECTS`.

## Not done / held (HELD.tsv)
0x008FD010 (the brain's +0x05 stopping flag has no PDB name), 0x00669230 SetKiller (verified, port not done: unit with binder 0x00663F50), 0x0093D180 full port,
the behaviour pool (61 rows), the 0x006E0DE0 Detach self (ClearAttachments access unit). Leads in NAME_FIXES.tsv (0x00857D10, the WaspQueenDie family, 0x00962A90,
0x0097DA40, 0x00859A20's QAE binders).
- Workspace kept small: trk/rec.json (HEAD tracker dump) and the trk_sim outputs removed after the moves were measured; regenerate with tools/headrec.sh. work/<run>/head/ keeps each run's HEAD oracle (bytes; outside the run dirs).
