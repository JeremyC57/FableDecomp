# PLAN4 agent A: state, round 12 (2026-12-16; paused between kits at handback)

S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Lane: $S/p4a. Earlier rounds: PAUSE_STATE_round11.md .. _round2.
Worktree wt_p4a12 removed at handback. To resume: fetch, `git worktree add --detach $S/wt_p4a13 origin/FullDecomp`, then
`sed s/wt_p4a12/wt_p4a13/` on gate12.sh -> gate13.sh and vft2/env12.sh -> env13.sh, and point r11b1|r11b3/cmpall.sh at env13. Also fix W in
r11b*/edit.py and in r12/*.py (they read wt_p4a12).

## Committed this round
| kit | commit | gate | tracker moves | state |
|---|---|---|---|---|
| P4A_R11B1 | 37be1ba698 | PASS run 2 at 0d90d0cb08 | 31 agree_unverified -> agree_pdb (R11b base anchors) | pushed; reported |
| P4A_R11B3 | 4171353b3a | PASS run 5 at 37be1ba698 | 18 agree_unverified -> agree_pdb, plus 2 name corrections (PC swap) | pushed; reported |

## R11b family tools (no build), in $S/p4a/r12
- slotcount.py: R11b four tests over the r11 proof tables -> SLOT_COUNT.tsv, pass_kinds.tsv, pass_flags.tsv.
- calib.py: R11c calibration -> CALIB.tsv.
- intro.py / virt.py: TPI introducing virtuals / all methods -> intro_egor|fw.tsv, meth_egor|fw.tsv, from $S/p4a/vft1/pdb/*.tpi.
- tpiwit.py: R11d TPI anchor + witness -> TPI_WIT.tsv.
- shiftcount.py: R11d item 5 count.
- xref.py: retail E8/E9 + absolute refs (needs FABLE_EXE from wine/env.sh).
- Kit build: r11b1|r11b3/{edit.py (letters-only respell), stage.py, cmpall.sh, cfg/}.
- Lesson 1: rtti.tsv has one bogus entry, CTCBase slot 28 = 0x00646E45 (the string "End"). Drop it.
- Lesson 2: a QAE -> UAE respell must remove a row-local `void* __vftable` word. A pad-only or empty local base needs `virtual ~Base();`,
  otherwise base calls get `this+4`. The flat engine/CTCBase.h branch takes the existing FABLE_RETAIL_CTCBASE opt-in.
- Lesson 3: a respelt self whose TU carries same-TU stand-in bodies can NEQ them (0x007E9410, nf299 stay-off set): screen for nf299.
- Lesson 4: residual census flags standalone tests that mention the old method text: RESIDUAL_OK line.

## Open / next (in order)
1. P4A_R11B2: 19 + 1 base-anchored signature / split rows (pass_kinds.tsv kind `signature` with anchor base; plus 0x008ED2B0 with binder 0x0074E240).
   F1B-style: parameter types change (P -> A, J -> _N, PAU -> PAV).
2. P4A_R11B4 (ruling NAME-R1: it also carries the PC swap rows' catalog / manifest / label relabel, as in EP8's kit; find which field
   STANDIN_LEAF reads, and the warning must be gone after the kit): the CTCBase slot-2 OnRemove family (17 rows; R11d item 3 checks done: no direct callers, both PDBs declare a virtual OnRemove).
   - 12 are `extern "C"` forwarder stand-ins `jmp FinalCleanup`. Port each onto the landed OnKill pattern (0x0078FD40:
     `void CTCX::OnRemove() { FinalCleanup(); }`). That also clears each FinalCleanup target's split (the 0x0078FAF0 kind, `_ForwardTarget_` binder).
   - 5 are empty `ret` bodies, agree_pdb under the FinalCleanup name.
   - 1 is descriptive (0x007E5CC0).
   - Headers declaring OnRemove already: CTCDivineWrath, CTCUnholyPower, CTCPhysicalShieldSpell, CTCFireballSpell, CTCMultiStrike.
     Others need an override-only opt-in (F1-H1 test) or a row-local model.
3. The remaining sibling-anchored signature rows (20) -> after R11B2, same route.
4. T3 lines added this round: 0x007E9410 (R11B1) and 0x007E9360 (R11B3), both nf299.
5. TPI no-witness rows (0x00548790, 0x00550BE0, 0x0059A238, 0x00658020) and 6 CTC shifted rows stay descriptive (R11d).
6. Round 11 queue, untouched this round: 0x007F77C0 (CTCActivationReceptorBase.h, F1-H1), F1B unit 0x008CFF60, T3 leftovers 0x00857F30 / 0x006AF700
   (the latter needs a CTCPhysicsBase.h claim: ask first), then KIT_QUEUE.
