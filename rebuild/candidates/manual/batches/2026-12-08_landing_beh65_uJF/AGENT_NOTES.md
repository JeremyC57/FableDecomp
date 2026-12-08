# Agent BEH65 (2026-12-08): the last 3 tier-1 rows (worktree wt_BEH65)
Tools: BEH64's tools/ copied and repointed (agentBEH65 / wt_BEH65 / BEH65), unpatched; shared symeq / vtgate2 from $S/w23/tools. No git.
Every grade / compile / pk / land_check waits on $S/LANDING_IN_PROGRESS (tools/env.sh).
Main-HEAD drift check (start): self_symbols / reloc_bindings / descriptive_names, the unit sources (0x008D7E60 / 0x008D7320 / 0x008C3260 /
0x008C0C00 / 0x008E3700) and the headers NCreatureMode_CModeJackOfBladesFlash.h / CCountedPointer.h / CModeStandBase.h / CTCCreatureModeManager.h
identical between wt_BEH65 and /home/user/FableDecomp.

## Running count (of 3)
| state | n | rows |
|---|---:|---|
| landed-ready | 2 | nJF 0073a2e0 JackOfBladesFlash Alloc (after uJF); nMR 00900d9e MinionLeaveRegion Alloc (after uMR) |
| held | 0 | |
| not attempted | 1 | 00ee9450 (R57-2) |

## Landing order (batch 1: JackOfBladesFlash)
1. uJF (land_scripted; 4 rows 0x008D7E60 / 0x008D7320 / 0x008C3260 / 0x008C0C00; header overlay HEADERS/engine/NCreatureMode_CModeJackOfBladesFlash.h
   (new add-only opt-in FABLE_RETAIL_CMODEJACKOFBLADESFLASH_UNIT, sizeof assert pinned at 31); TABLE_CHANGES 4 replace; DERIVED 5 slot lines (witness
   008d7e60); relabel.tsv 2; no descriptive line; tests re-declared (behaviour copies)).
2. nJF (batch form; new row 0x0073A2E0; TABLE_CHANGES 1 add (ctor, witness 0073a2e0); NEWFILES.tsv; catalog line $S/batch/BEH65_nJF_oracle.tsv; same header).
EXPECTED_MOVES_ALL.tsv: uJF 4 (0x008D7E60 / 0x008D7320 / 0x008C3260 split_unknown -> agree_pdb; 0x008C2D70 standin -> agree_pdb); nJF none
(checked with nJF's table line and uJF's derived lines applied).
New-row object 0x0073A2E0: pk_all against main HEAD bindings and the post tables: no compared copy at all (EQ 0 / NEQ 0 / NOADDR 0).

## Findings
- Header set: only engine/NCreatureMode_CModeJackOfBladesFlash.h (BEH lane: engine/NCreatureMode*.h; BRIEF_DEF54 says the NCreatureMode headers are the
  BEH lane's). Not in DEF54's set. CCreatureAction_JackFlash.h / CCombatActionBase.h / CThingAICreature.h / CCountedPointer.h used through existing opt-ins only.
- The BEH64 HELD line said "class declared in the row" (the uHN form, for a class with no header). JackOfBladesFlash HAS a shared header (3 landed
  includers), and vland's strict check would not have caught a row-local class (it looks only for engine/<Class>.h), so the unit is on the header.
- 0x008C0C00 is now fully on shared headers (HEAD's row had row-local CCombatActionBase / CCreatureAction_JackFlash, which strict headers rejects): EQ 270.
- pk NEQ: none on any of the 5 objects (main HEAD bindings and post tables). vtgate2's two pick-any notes on the ctor object are symeq-identical to
  landed objects' copies (HEAD's 0x0073FC10 for ??_GCAnimFilterBase; HEAD's 0x008D73E0 / 0x008D7430 for ??_G?$CIntelligentPointer@VCThingCreatureBase),
  compiled here from the worktree HEAD sources (runs/uJF/evidence/SYMEQ_pickany.txt).
- Witness sim of the new row works when CATADD has no header line and two copies of the catalog line (psadd skips the first, witsim appends all):
  BEH64's NOPRECHECK came from that.
- Tool fix (own copy): pkpost.sh (pk_all on each object against main HEAD bindings and a shadow with the run tables applied).

## Landing order (batch 2: MinionLeaveRegion; independent of batch 1)
3. uMR (land_scripted; 1 row 0x0091E4B0; TABLE_CHANGES 1 replace (DoNothing onto the PDB spelling); T3_PULL.tsv nf319 (retired by exact content),
   T3_SETASIDE.tsv nf322 + nF325 (pulled for pre / land, restored unchanged); no header, no relabel, no descriptive line; test replaced by a behaviour copy).
4. nMR (batch form; new row 0x00900D9E; no table change; DERIVED 2 slot lines (witness 00900d9e, ok only after uMR); NEWFILES.tsv; catalog line
   $S/batch/BEH65_nMR_oracle.tsv).
EXPECTED_MOVES_ALL: uMR 1 (0x0091E4B0 rtti_identified -> agree_pdb); nMR none.
New-row object 0x00900D9E: pk_all against main HEAD bindings: EQ 2 / NEQ 0 (no NEQ copy).

## Findings (batch 1, late)
- No destructor in the opt-in: the draft's declared `virtual ~CModeJackOfBladesFlash();` (FableWin-only ??1) was dropped after a probe: the ctor object's IMPLICIT
  ??1 COMDAT matches retail 0x008E3720 instruction for instruction (Ego_r has no ??1; 0x008E3720 sits in the inline cluster after ??_G). uJF / nJF regraded:
  4 / 4 and 1 / 1 RELOCATION_MATCH + PASS strict, no WARN; vtgate2 12 / 12 OK (slot 0 ??_G EQ 30); pk NEQ 0 (main HEAD and post); hdrcheck2 default=same;
  witness 4 / 4, 0 miss. The object now also emits the ??1 COMDAT (NOADDR: 0x008E3720 has no binding).
- RULINGS_NEEDED RN65-1: T3 nf322 / nF325 on 0x0091E4B0 (set aside and restored, or retired with nf319).

## Findings (batch 2)
- 0x0091E4B0's port is byte-EQ on the VIRTUAL_MODEL with plain member calls and a plain (not forceinline) view: BEH59's one-register DIFF is gone. The row now also
  drops its local CThing (strict headers pass; HEAD's source is HEADER_POLICY / LEAF_MISMATCH).
- HEAD's stand-in "SetPosition" at the physics component's slot 31 is CTCPhysicsBase::ResetPosition (slot 30 is SetPosition): the shared header has both right.

## Not attempted
- 0x00EE9450 (R57-2): context. Next step as BEH64 wrote it (HELD.tsv). Then the PRIORITY beh65 lines (made-up ??_G selves 0x0073FCB0 / 0x00744130 / 0x007441A0,
  0x00743D40 QAE -> UAE, 0x00739DB0's stand-in label, 0x00743DB0), then beh64 .. beh60. New NAME_FIXES from this session: 0x008E3700 and 0x00900DC2
  (made-up ??_G selves; the uJF / nMR objects emit each byte-EQ, so each is a thin-row respell in the uCG 0x0073FD80 form), 0x0091E660 (binding spelling).

## Main-HEAD drift (end of session)
- self_symbols / reloc_bindings changed on main HEAD after the worktree was cut (DEF lane: CActionParam / CActionParamString / CClickable lines). None of
  them touches a row, symbol or address of uJF / nJF / uMR / nMR, and none of the 7 graded objects references CActionParam*. Every unit source, header and
  the T3 queue the runs touch are identical between wt_BEH65 and main HEAD.
