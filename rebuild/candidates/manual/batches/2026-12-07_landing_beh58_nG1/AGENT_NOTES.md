# Agent BEH58 (2026-12-07): the 37 remaining tier-1 rows (worktree wt_BEH58, HEAD = landing beh57)
Tools: BEH57's tools/ copied and repointed (agentBEH58 / wt_BEH58 / --claim BEH58). New: ccheck.sh (clang pre-check only; never call clc.sh
without an object argument: it wrote an object over the source once), rgrade.sh (run regrade, strict leaf), headobjs.sh (HEAD objects of landed
rows), vtsim.sh (vtgate2 with earlier runs' selves applied), combo.sh (combined trksim2 + witsim over runs in landing order; CATADD gives new rows
a catalog line in the witness shadow too), pknew.sh (pk_all --row-length on new rows), dcheck.py (derived slot line screen).
Shared vtgate2 / vtnortti / symeq from $S/w23/tools, unpatched. No git (stock land_check ran without the shim). Every grade / compile / pk /
vtgate / land_check waited on $S/LANDING_IN_PROGRESS. Header set: the CAIStateGroup / NCreatureMode / NScript headers (BEH lane); none of them is
in BRIEF_DEF50's set.

## Running count (of 37)
| state | n | rows |
|---|---:|---|
| landed-ready | 7 | nG1: 008fee09 008fee49 (after rG1); nM4: 0073a250 00743cc0 00743f90 (after rM4); nM5: 00742430; nM6: 007427b0 |
| held (reason) | 1 | 0073a2e0 JackOfBladesFlash: its landed second caller 0x008C0C00 models the class outside NCreatureMode with made-up CCountedPointer / SetTarget spellings (SetTarget 0x008D7320's self is the made-up ?AssignTarget_008d7320@CClass_008d7320@@): a class-unit respell, as 0x00742710 / 0x00744250 |
| not attempted | 29 | 23 CAIStateGroup (blocking slot rows below; 0x00902180 / 0x00902D95 / 0x00902C83 / 0x009032BC base-model or NF532-4 holds carried); 0x00742710 / 0x00744250 (class-unit namespace respell, BEH57 hold) and 0x00744160 WalkInAllDirections (its base ctor 0x008EAC40 is bound only by 0x00744040's stand-in ??0CBase_008eac40: one run with the HoverNormal class unit); 0x00EE9450 (R57-2); 0x00CD4A60; 0x009D8690 (R56-4) |

## Landing order
1. rG1 (land_scripted; T3_PULL.tsv retires access4; nf317 / nf321 set aside for pre / land and restored, T3_SETASIDE.tsv), then nG1 (batch form).
2. rM4 (land_scripted), then nM4 (batch form; its TABLE_CHANGES binds rM4's IceTroll self). Independent of 1.
3. nM5, nM6 (batch form; each adds its ??_7 line after an R41-1 census). Independent of 1 and 2 and of each other.
Every new row needs its manifest line added first (landed-pool format; GOTCHAS beh39). EXPECTED_MOVES_ALL.tsv: 7 moves over all six runs
(runs/ALL_sim_logs: 12 / 12 RELOCATION_MATCH, 0 rows miss a pair, control 8 / 8 reproduced).

## Findings
- CAIStateGroup triage (tools/aitri.py, full slot list in work/aitri.txt): slot 0 (??_G stand-ins, gated by bytes) and slot 1 0x008FCEC0
  (split_fixable, self = PDB) block nothing (80 landed Allocs carry them). The real blockers are 21 distinct slot rows; four rows are blocked by base
  models, not slots: 0x00902180 / 0x00902D95 (MinionSitOnSeatBase virtual order, missing slot 14), 0x00902C83 (EatAtTable flat header),
  0x009032BC (NF532-4 ~vector NEQ).
- The inline CAIStateGroup Allocs newly fail a VC7.1 link with their class's landed ctor row (strong user-declared ctor vs the implicit ctor's
  COMDAT): Option S, one retail compiland (FableWin ai_brain_tables.obj), same as HEAD's StandStill pair.
- CAIStateGroup blocking slot rows still to port (each releases the rows after it), from tools/aitri.py:
  cheap (access / const / param only): 0x0094C850 (GameMaster 0x009025C7), 0x0092B3E0 (SkillPractice 0x00901DC5), 0x00953FE0 (Teleport 0x00902777; its
  header also needs Initialise / IsRunnable declarations), 0x0093D720 + 0x008FF9A0 (MeleeCombatNearby2 0x0090236E; 0x008FF9A0 is a _Methods stand-in);
  return type long -> bool: 0x009429C0 (WorkAtSchool 0x00902466, TellStory 0x0090248A); stand-in class / free function -> member: 0x00920710,
  0x009352B0, 0x0091CC90 + 0x0091CDC0, 0x008FD860, 0x0091E480, 0x0091E4B0, 0x0092BCB0, 0x00934100 + 0x00934920, 0x00954CD0, 0x00970610; NONE (no
  row, no PDB-set name read yet): 0x009552C0 (0x0090272F), 0x00970DF0 (0x009033E4 / 0x009034B5).
- NCreatureMode inline Allocs (CModeNull / CModeBlock): the landed CModeBasic::Alloc 0x00742460 form emits a 2-slot CModeBasic table (no
  FABLE_RETAIL_CMODEBASE_VIRTUALS): HEAD debt; the new rows add the macro and their tables are retail's 12 slots.
- rG1 deletes a made-up binding line its row never emitted (?GetPItem@CBaseIntelligentPointer@@QBEPAVCThing@@XZ, witness 0x0090CB80): the post
  witness stage reported it NOT_REPRODUCED.
- rM4 also respells 0x00743990's own self (CModeDragonStrafeBurninate, CThing* -> the PDB CThing&): with only its callee model respelt it graded
  LEAF_MISMATCH under strict leaf (partial `// Leaf:`, as at HEAD); now every rM4 row is strict-leaf clean. Its retail caller 0x00743D10 keeps its
  separate made-up binding (HEAD split; NAME_FIXES open line).
- Ports (rG1, rM4) are R57-3 narrow: strict headers fail (HEADER_POLICY) exactly as at HEAD; they are not strict-header clean.
