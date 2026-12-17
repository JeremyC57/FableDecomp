# PLAN5 agent A: state, round 17 (2026-12-17; handback)

S=/tmp/claude-0/s/998039617953/scratchpad. Lane: $S/p4a. Earlier rounds: PAUSE_STATE_round16.md .. _round2.
The worktree wt_p4a17 is removed at handback. To resume: fetch; `git -C /home/user/FableDecomp worktree add --detach $S/wt_p4a18 origin/FullDecomp`;
`sed s/wt_p4a17/wt_p4a18/g` gate17.sh -> gate18.sh, vft2/env17.sh -> env18.sh, W= in r11b2/proof.py, r11b5/proof.py. Clean tree after every gate.
Per-lane staging: <lane>/{new,cfg,edits.tsv,gencfg.py,stage.py} (copies of mix16's with M= changed); run gencfg/stage from the worktree:
`python3 <lane>/gencfg.py; python3 <lane>/stage.py $W $KD <KIT> <lane>/cfg`, copy README in, `nohup bash gate18.sh <KIT> <out> > <out>.log &`.

## Round 17 kits
- P4A_MIX16 PASSED (base dc2a33275b, 4 moves) -> committed 2112f5f022 (docs) / queued.
- P4A_CPT1 PASSED (base 7c778e2a31, 1 move: 00405940) -> committed 86c398076b, queued. Coordinator accepted reusing an existing opt-in
  whose body is identical (no header edit); apply that to the unit kit.
- P4A_U228 (0045228f, 1 move; lane $S/p4a/u228): g2 stopped on a gate blind spot (coordinator fixed land_check in 8407f689fe);
  g3 on 11055be43e: step 5 passes; CHAIN_STOP strongdef 6b (007e1e30 pick-any NEQ copy v home 0x0045228F strong). $S/p4a/u228/FINDINGS.md; ruling asked.

## CPersistTraits unit (next): coordinator ruling (S2_SUBDEF-4, EXTRA_RULES 757-762)
- Route: homes emit pick-any via an anonymous-namespace address-taking helper (`Fidelity: scaffolding ... never called; r16's form`),
  as 0x008C3510 lines 43-56 and the pilot $S/p4a/cpu/new/CPersistTraitsunsignedchar_TransferBinaryIn_00405940.cpp. Bodies from
  engine/CPersistTraits.h: reuse an existing guarded opt-in when its body is identical, else a NEW guarded opt-in, off by default (361 includers;
  4b must show only kit rows differ). Homes drop row-local CPersistTraits models. _K: out-of-class `inline` member of the class
  specialization (as bool / float at header 253-256). A member-spec opt-in and a class-spec opt-in for the same T can't share a TU (header line 110).
- 004c84b0 / 004ca390 drop their local strong defs (short, signed char, _K, bool) for the header inline; LEAFEQ must stay unchanged
  (inline may let c2 expand calls: use the guarded __declspec(noinline) form if needed, precedent 0045ec72).
- bool must join (004c84b0 / 004ca390 strong bool defs lose HEAD-debt standing once they are kit rows); pick-any bool copies 0045df5e 0045e37f 0045ec72.
- S2_SELFIX-5: _K 0044b890 v 0057f9e9 DIFFERENT (108 v 121) and TransferOut<K> 005d8185 v 0040f970 DIFFERENT (31 v 30): port those copies in the kit
  or leave LEFT with T3 lines; 0040f970 sits below its home, so the DIFFERENT copy may win the link: fix it at once if referenced (752-753).
  If _K is held, check that 004c84b0 keeping one strong def still gates.
- Proofs: regrade match, comdat_cmp IDENTICAL to witness copies, 7b showing each symbol leaves the LNK2005 set, 4b, copy census (772-774).
- Measurements: $S/p4a/cpu/FINDINGS.md (home bodies IDENTICAL to 004c84b0 / 004ca390 and all pick-any copies but the two above).
- Held inputs: mix16/held/cps (selves 0044b890 004cbc70 004cbd50 005d8185, binder 00619130; 00405940 is landed); cfg lines in mix16/cfg/*.r16.
- Also CPersistTraits members, for the unit or right after: 0040fe60 (<long>, 28 landed objects define the new spelling) and 00452335
  (<CDefIndex>, defined by 004e89f7). 007e3820, 007e3930 and 004b85d0 have no landed definer of the new spelling, and the witnesses
  007e37f0 / 00816000 / 00816150, 007e3900 and 004b05c0 / 004b8d70 already reference it. Self-only respells (X_self records), 3 moves: could ride with the unit.

## Queue after the unit
0x0040EFB0 / 0x00464D23 and 0x005CC6C0 (step-3d orphans 0057f78f 006c78f0 00755a30) stay T3 until built.
0x0054E4F0 (agent B: not blocked; the row includes engine/CCountedPointer.h inside namespace NUISystem, so it emits NUISystem::CCountedPointer;
move the include to global scope and respell). Then E1 thin rows, E3, F1, C7, B2 / B6a. D4 waits for assign/a/PILOT_D4.tsv.
