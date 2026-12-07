# Agent BEH60 (2026-12-07): the 20 remaining tier-1 rows (worktree wt_BEH60)
Tools: BEH59's tools/ copied and repointed (agentBEH60 / wt_BEH60 / --claim BEH60). Shared vtgate2 / vtnortti / symeq / slotscreen from $S/w23/tools, unpatched.
No git (stock land_check runs without the shim on PATH). Every grade / compile / pk / vtgate / land_check waits on $S/LANDING_IN_PROGRESS.
Header set: the CAIStateGroup headers (BEH lane); BRIEF_DEF51's set is DEF50's (CSubDefClassBase, CCountedPointer, NUISystem CActionParam*) and names the
CAIStateGroup / NCreatureMode / NScript headers as BEH's: no overlap.

## Running count (of 20)
| state | n | rows |
|---|---:|---|
| landed-ready | 9 | nK1 00901ffd MinionKidGroupTag (after rK1); nN1 00900b01 MinionReactToNoise (after rN1); nB1 008ff88e BirdFlyToFood (after rB1); nG1 00900ffa CreatureGoUnderground (after rG1); nW1 00902466 WorkAtSchool + 0090248a TellStory (after rW1); nI1 00902180 MinionSitAtInn (standalone); nO1 00902d95 MinionSitOutside (after rO1); nE1 00902c83 EatAtTavern (standalone) |
| held (reason) | 1 | 009032bc JackOfBladesStage3: draft passes every gate but pk (NF532-4 gained ~vector NEQ; RULINGS_NEEDED 1; runs/HELD_nJ1) |
| not attempted | 10 | 00900d9e MinionLeaveRegion (BEH59 HELD line stands), 00902021 PerformAction, 0090236e MeleeCombatNearby2, 0073a2e0 / 00742710 / 00744250 / 00744160 (class units), 00ee9450, 00cd4a60, 009d8690: context; BEH59 AGENT_NOTES blocker map unchanged |

## Landing order
Each pair is independent of the others; within a pair the r-run (land_scripted) lands first, then the n-run (batch form; its manifest line added first, GOTCHAS beh39).
1. rK1 (T3_PULL.tsv retires nf319 / nf321 at 0x00934100; header overlay HEADERS/engine/CAIStateGroup_MinionKidGroupTag.h), then nK1 (same header file).
2. rN1 (T3_PULL.tsv retires nf320 / nf322 / nF325 at 0x0091CC90; TABLE_CHANGES 1 delete), then nN1.
3. rB1 (T3_PULL.tsv retires nf320 / nf322 / nF325 at 0x008FD860; TABLE_CHANGES 1 delete), then nB1.
4. rG1 (T3_PULL.tsv retires nf324 at 0x00920710; TABLE_CHANGES 1 delete), then nG1.
5. rW1 (no T3, no table change), then nW1 (header overlay HEADERS/engine/CAIStateGroup_WorkAtSchool.h).
6. nI1 alone (header overlay HEADERS/engine/CAIStateGroup_MinionSitAtInn.h).
7. rO1 (T3_PULL.tsv retires access4 / nf317 at 0x00939060), then nO1.
8. nE1 alone (no header).
T3_PULL lines are the exact queue lines for that address only (the same keys nf320 / nf322 / nF325 also name other addresses; those lines stay).
EXPECTED_MOVES_ALL.tsv: 9 moves over rK1 / rN1 / rB1 / rG1 / rW1 / rO1 (the n runs move nothing).

## Findings
- 0x00934100: the PDB bool return reproduces retail's `mov eax,1 / xor eax,eax` when the `&&` is returned as an expression (`return p && p->f();`), as the landed
  0x00931200 / 0x00692EC0; the `if (...) return true; return false;` form gives `mov al,1` (the NF317 Q4 / T3 nf319 / nf321 DIFFER).
- 0x00920710: a bool `!f()` returned directly gives `sbb eax,eax ; inc eax`; `if (f()) return false; return true;` (or `f() ? false : true`) gives retail's
  byte-wide `sbb al,al ; inc al`.
- The rN1 / rB1 / rG1 respells also move the callee binding from a made-up stand-in spelling to the callee's landed self; each old binding line had that row as
  its only witness, so TABLE_CHANGES deletes it (land_check / witness: no missing pair). rG1's delete moves 0x0085F120 split_fixable -> agree_pdb.
- Classes with no engine header (BirdFlyToFood, CreatureGoUnderground) are declared in each row as their landed siblings declare them (precedent
  0x008FF84E SmallBirdWander::Alloc); the Alloc's vftable then binds every slot through the respelt rows.
- 0x00939060: a bool `return a <= b;` zero-extends (`xor edx,edx ; setle dl ; mov al,dl`); `if (a > b) return false; return true;` gives the bare `setle al`.
- 0x00902180: the MinionSitAtInn retail branch forced the older MinionSitOnSeatBase branch; an add-only guard macro lets it take the base VIRTUAL_MODEL branch.

## Combined check (runs/ALL_sim_logs: all 14 ready runs in landing order)
17 / 17 RELOCATION_MATCH; moves = exactly EXPECTED_MOVES_ALL.tsv's 9 (allsim union over the six r-runs: same 9); 0 rows miss a pair; control 7 / 7 reproduced.
Link tests for kept stand-ins: rK1 + nK1 and rN1 + nN1 objects, 0 LNK2005 (runs/rK1 / rN1 logs/LINK_R52.txt); the other r-runs keep no stand-in
(rB1 / rG1 drop theirs; rW1 / rO1 keep HEAD's row-local models, objects identical to HEAD's but the self). Not run for those.
Strict-header parity of rK1 / rN1 / rW1 / rO1 (HEADER_POLICY) is inferred from the unchanged row-local models (HEAD sources warn on the same classes), not graded at HEAD.
The comma-operand (0x009429C0), `&&`-expression (0x00934100) and `if ... return false; return true;` (0x00920710 / 0x00939060) spellings are byte-driven findings, not rulings.
Stock land_check pre (no shim on PATH) on every r-run stops only at the claim line; the no-claim copy (T3PORT = the run's T3_PULL lines) passes every r-run.
Header set used: engine/CAIStateGroup_MinionKidGroupTag.h (rK1 / nK1), CAIStateGroup_WorkAtSchool.h (nW1), CAIStateGroup_MinionSitAtInn.h (nI1),
CAIStateGroup_JackOfBladesStage3.h (held draft only): all CAIStateGroup (BEH lane), none in BRIEF_DEF51's set. No R59-1 debt added: every new declaration is
retail's own override / factory (no raw-byte member workaround), so there is no re-port line.
