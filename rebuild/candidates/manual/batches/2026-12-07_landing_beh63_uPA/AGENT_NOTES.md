# Agent BEH63 (2026-12-07): the 7 remaining tier-1 rows (worktree wt_BEH63)
Tools: BEH62's tools/ copied and repointed (agentBEH63 / wt_BEH63 / BEH63), unpatched; shared symeq / vtgate2 from $S/w23/tools. No git.
Every grade / compile / pk / land_check waits on $S/LANDING_IN_PROGRESS (tools/env.sh).

## Running count (of 7)
| state | n | rows |
|---|---:|---|
| landed-ready | 1 | nPA 00902021 PerformAction Alloc (after uPA, the 7-row PerformAction unit respell) |
| held | 0 | |
| not attempted | 6 | 0073a2e0, 00742710, 00744250, 00744160, 00900d9e, 00ee9450 (HELD.tsv; BEH62 lines stand) |

## Landing order
1. uPA (land_scripted; 7 rows; 2 headers; TABLE_CHANGES 5 + DERIVED 2 (IsRunnable / Update slot lines, witness 008fef8b); descriptive_names: delete
   the 0x008FE95B line; T3 nf290 set aside and restored (T3_SETASIDE.tsv); catalog relabels (relabel.tsv) for 0x008FE95B / 0x008FEA25 / 0x008FEF9D / 0x00935160).
2. nPA (batch form; DERIVED 2 lines repeating uPA's with witness 00902021; catalog line in oracle form $S/batch/BEH63_bPA_oracle.tsv; headers = uPA's).
EXPECTED_MOVES_ALL.tsv: uPA's 8 moves, all to agree_pdb; nPA none.

## Findings
- 0x00743DB0: retail's out-of-line CModeWalkInAllDirections(CThing&) ctor copy (calls 0x008EAC40, stores 0x012687AC / 0x0122FFDC); no manifest or
  catalog row, unlanded. Third retail caller of 0x008EAC40 (others 0x00744049 in 0x00744040, 0x00744177 in the Alloc 0x00744160).
- 0x0073FD80 (slot 0 of 0x01267AE8) has the made-up free self ?CModeCarryingGoodsStand_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z (not NCreatureMode).
- CanFire 0x00935160 re-port onto the template: EQ 327 (proto/cf_v.cpp). Key: the PeekTC<CTCPerceiveThing> lookup must sit in the && chain (an early 'if (!PeekTC) return false' swaps ebx/ebp).
- PerformAction unit: all 7 sources compile EQ in the quick cmp (cl + rc.py): uPA rows 008fe95b 22, 008fea25 28, 008fef8b 18 (needs /Os for its ??_G
  `pop ecx`), 008fef9d 28, 00935160 327, 009352b0 5; nPA Alloc 00902021 36. Headers: engine/CAIStateGroup_ScriptingBase.h (opt-in
  FABLE_RETAIL_CAISTATEGROUP_SCRIPTINGBASE_UNIT) and engine/CAIStateGroup_PerformAction.h (opt-in FABLE_RETAIL_CAISTATEGROUP_PERFORMACTION, R1 macro
  _R1_IMPLICIT_CTOR), both BEH set (CAIStateGroup*.h); BRIEF_DEF53's set not touched. Gates next.
- T3: nf290 (0x00980BD0) names 0x009352C0 in 0x form as a stand-in binder of AIAction_SpeakToTarget; uPA leaves that call unchanged, so the line is
  set aside for the land and restored byte-identical (R47-2 / R58-2; uPA/T3_SETASIDE.tsv, the landing beh58 rG1 form); land_check pre ran with
  T3PORT=009352c0:nf290. T3 nf314 (0x008FCF80 port census) lists "00935160:NOTPDB": stale once uPA lands (0x00935160 is CanFire, PDB); not edited.
- Catalog relabels (uPA/relabel.tsv): 0x008FE95B / 0x008FEA25 / 0x008FEF9D / 0x00935160. With them in the oracle the regrade (logs/vland_s4.log) has
  no WARN; without them vland printed STANDIN_LEAF / RELOC_NAME on the old labels.
- Header set: CAIStateGroup_ScriptingBase.h / CAIStateGroup_PerformAction.h are BEH (BRIEF_DEF53 line 23: CAIStateGroup headers are the BEH lane's).
  CTCAIScratchpad.h not edited (HEADER_REQUESTS line; DEBT re-port line).
- Option S (nPA): link.exe with uPA's objects gives the one LNK2005 ??0CAIStateGroup_PerformAction@@QAE@XZ (0x00902021 v 0x008FEF8B), the R58-1 form
  (nPA/evidence/LINK_R52.txt).
