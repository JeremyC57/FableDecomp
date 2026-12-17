# PLAN5 agent A: state, round 15 (2026-12-17; handback)

S=/tmp/claude-0/s/998039617953/scratchpad. Lane: $S/p4a. Earlier rounds: PAUSE_STATE_round14.md .. _round2.
The worktree wt_p4a15 is removed at handback. To resume:
1. Fetch, then `git -C /home/user/FableDecomp worktree add --detach $S/wt_p4a16 origin/FullDecomp`.
2. Run `sed s/wt_p4a15/wt_p4a16/g` on gate15.sh -> gate16.sh and vft2/env15.sh -> env16.sh.
3. Stage only on a CLEAN tree. Run the dry run with `source vft2/env*.sh; export S` and DRYREC set.
4. Start gates in the background with timeout 7200000. The 30-minute default killed MIX15 run g1.

## Committed this round
| kit | commit | gate | tracker moves | state |
|---|---|---|---|---|
| P4A_MIX15 | 7185f1f74a | PASS g5 at 83b6afb47c | 7 (5 -> agree_pdb from split/unverified; 008d4720 rtti_identified -> agree_pdb; 008d4740 split_fixable -> agree_pdb) | LANDED 0635e0d9b6 |
| P4A_TR1 | not committed (owner rule: agents do not commit; kit at $S/p4a/kits/P4A_TR1, handed to the coordinator) | PASS g3 at 05816006b7 | 96 (52 agree_unverified -> agree_descriptive, 42 split_unknown -> agree_descriptive, 2 rtti_identified -> agree_pdb) | awaiting coordinator commit |

Lane dirs: $S/p4a/mix15 and $S/p4a/tr1. Each has new/, cfg/, stage.py, kit/ and the gate logs g*. tr1 also has edits.tsv (binder target old new),
ed.py (the Transfer binder editor), cmp.sh (leafeq per binder), cov.txt (135 coverage rows), one.tsv / two.tsv (targets, PDB named-form sets).
Re-derived this round: p4a/tv/rtti.tsv, r12/meth_*.tsv, r12/intro_*.tsv, r12/rec.json.

## Owner rule (2026-12-17)
Agents do not commit or push (kits, docs, tools or briefs). Leave a gated kit at $S/p4a/kits/<KIT>/, laid out as it would sit under
pending/2026-12-15_plan3/<KIT>/, then message the coordinator: kit path, base commit, gate pass line, moves, other repo files touched.

## Next (work order)
- **0x0045228F** (CDefString Transfer<T>): 0x007E1E30 defines `?Transfer@CPersistContext@@QAEXAAVCDefString@@@Z` inline. Port that row
  (explicit specialization or the template body; pk_all must stay EQ), then respell the binders 0x00463BFF / 0x00458D6F / 0x004E5D08
  (edits were proven LEAFEQ in tr1; they were removed from new/ before gating).
- **0x004792CF** (C5, std::list<COpinionTransientOffset> Transfer<T>): left out of TR1.
- **CPersistTraits<> unit (79 records):** not opened. It spans B2 8, B5 4, B6a 8, B6b 3, B6d 7, B8 1, C10 6, C5 2, C6 2, C7 37, F1 1 and A2 1.
- Then E1 thin rows (500; the 0x008D4720 route works but needs VT_ACCEPT plus an expected file for the parent's vftable verdict), E3, F1,
  C7, B2/B6a. D4 waits for PILOT_D4.tsv.
- **Coordinator note for A2 0x00905FD0** (`?Reset@?$CCountedPointer@VCCreatureActionBase@@@@QAEXPAVCCreatureActionBase@@@Z`): the same symbol
  is bound at 0x00668D90 (witness 0x00664490, a row in no lane). Compare the two bodies, respell whichever binder is wrong, and carry
  0x00668D90 as an owner in the same kit.
- 0x0054E4F0 still waits on agent B.

## Lessons this round
- Step 4 runs strict headers and strict leaf. List every owner whose shared-header warnings are as at HEAD in HDR_AS_HEAD.txt, and give every
  owner a full `// Leaf:` line. A bare `Transfer` or a missing line is LEAF_MISMATCH, even on an owner whose text is otherwise unchanged.
- The census misses binders the table never recorded (0x00750010 for 0x008ED2B0; 0x004DDE50 / 0x004DF050 for 0x00431061). Compile the HEAD
  objects of every rows_touched row and grep their undefined symbols before gating.
- Step 3d also catches a non-kit row that *defines* an old spelling inline (0x007E1E30). Grep for inline member bodies as well as declarations.
- An Option S thin row inherits its parent's vftable verdict. Record it in VT_ACCEPT.tsv with logs/vt_<thin>.expected (the K02 precedent).
- A call to a member template puts `/alternatename` into `.drectve`, so prove binders with leafeq, not objeq_rename.
