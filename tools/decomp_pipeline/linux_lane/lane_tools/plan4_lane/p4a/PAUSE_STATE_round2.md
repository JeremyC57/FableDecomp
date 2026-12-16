# PLAN4 agent A: state at handback, round 2 (2026-12-16)

S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Lane: $S/p4a. Worktree $S/wt_p4a is removed.

## Committed (pushed to FullDecomp)
| kit | commit | gate | tracker moves | state |
|---|---|---|---|---|
| N1_FWD1 | d16df70108 | PASS | 6 | landed as ff71d1466c |
| P4A_E1R1 | c7e37fb142 | PASS | 9 | landed as 99a70bdc96 |
| P4A_E1R2 | cbcc159fe1 | PASS on fda5b0d9b3 | 7 | landed as d6ce665b86 |
| P4A_VFT1 | cabc9b8107 (README fix 9926845009) | PASS on 2da40eccac (run 2) | 13 | queued behind P4B_EP1 (coordinator) |
| P4A_E1N1 | b24cd69407 (comment fix 9926845009) | PASS on 0d33878b4d (run 3, after the comment-only rewording) | 5 | accepted; held until the census after VFT1 |

Lane copies of the kits: $S/p4a/P4A_VFT1, $S/p4a/P4A_E1N1. Gate logs: $S/p4a/g_vft1_2(.log), $S/p4a/g_e1n1_3(.log).

## Done this round (no build)
- **P4A_VFT1 extras:** I measured the 5 CPersistContext_TransferableVector vftables and wrote one T3 line each (the emitters' PDB spellings take std::vector<T>, which is STLport; 2 of the 5 change the argument type itself). The Bar vftable 0x0125A444 also has a T3 line (slot-1 owner 0x006463FF is a stand-in).
- **P4A_D4S:** D4 parks: 7 of 542 addresses have a unique RTTI owner, 336 are in vftables with no COL, 199 are unreferenced.
  - Files: $S/p4a/d4/ (SLOT_OWNERS, MULTI_OWNER (empty), NO_OWNER, noowner_refs, scan.py). The coordinator accepted the park.
  - The D4 T3 family line is in P4A_E1N1's T3_ADD. The 7 owned addresses were screened as E1 thin rows in $S/p4a/e1n1/d4: none fits.
  - P4A_D4A is skipped (D4 parked).
- **P4A_E1N1 particle half:** probed, with T3 line p4a_e1n1. The probe objects and pk_all output are in $S/p4a/e1n1.
- **for_B.tsv:** 3 lines: 0x00A46420 (round 1), 0x0064F885 (CQuestInfoElementBar counted pointers), 0x006F5C10 (E1 NEQ cluster b, STLport). The coordinator relayed all of them.

## In flight
Nothing: no gate, no staged kit, no background job.

## Open questions sent to the coordinator (answers go to the next agent A)
- **TransferableVector:** 0x01257178, 0x0125718C and 0x012571A0 have the PDB and RTTI arguments agreeing and 0 @std@@ table lines. I put them on T3 for the std::vector<T> parameter in the emitter's self, which is inconsistent with how I read the CDraw ctors. Asked for a ruling; the T3 lines stay meanwhile.
- **VFT follow-on (P4A_VFT2):** the route passed its pilot (6 closed, threshold 5). Asked where it sits relative to P4A_E3A. Pre-screens: (a) a compile plus vtgate2 showing every slot OK (HEAD reads "retail vftable not found"); (b) a rename map with no @std@@ self.

## Exact next step: wave 3 (or P4A_VFT2 if the coordinator says so)
1. **P4A_E3A:** 20 of the 141 untried E3 addresses, classes with the most lines first. Threshold 40 %.
2. **P4A_E1U** (no build): why pk_all lists no verdict for 117 E1 emitters.
3. Class and vft-coupled kits per the brief.
- D4 follow-on kits are off (D4 parked).

## Tools in the lane
- `$S/p4a/gate.sh KIT OUT`: the shared gate on wt_p4a. Recreate the worktree first: `git -C /home/user/FableDecomp worktree add --detach $S/wt_p4a origin/FullDecomp`.
- `$S/p4a/dry/dry_check.sh KITDIR OUT` with DRYREC (export S first). The kit must sit inside the worktree. Reset the tree after: `git checkout -- rebuild; git clean -fdq rebuild/src rebuild/tests rebuild/include rebuild/oracles rebuild/manifest ghidra_out`.
- `$S/p4a/vft1/pdb/msf.py` + `tpi.py`: read the TPI stream of Ego_r / FableWin, which llvm-pdbutil refuses ("Too many directory blocks"). `python3 msf.py PDB OUT.tpi`, then `python3 tpi.py OUT.tpi REGEX` lists LF_CLASS/STRUCT/UNION records with their unique names. Extracted: $S/p4a/vft1/pdb/{Ego_r,FableWin}.tpi.
- `$S/p4a/vft1/gen/{cdraw,qi}.py`: the VFT1 row generators (examples for in-place ctor respells).
- `$S/p4a/e1r2/tools/`: the E1 tools (see round 1 notes).

## Lessons
- Step 3b's text census flags callers that spell the same function under its PDB name (`Class::member` text match). Use a RESIDUAL_OK line citing the step 3d object census (0 objects reference the old spelling).
- vtgate2 improvement-only for rtti_conflict vftables: HEAD reads only "retail vftable not found", so any slot BAD is an added line. Every slot must be OK; check with a compile plus vtgate2 before staging.
- A ctor ported onto a shared header whose base has an STLport vector emits an unreferenced implicit base `??1` COMDAT. It is listed, not stopping. The test must define the out-of-line `vector<T>::~vector` / `_Vector_base` dtor.
- Parents edited in place keep their HEAD local models: list them in HDR_AS_HEAD.txt before the first gate.
- In-place E1 kits: thin rows and edited parents both go in OWNERS.tsv (ROWS.txt empty). OPTION_S maps thin to parent. The thin rows need VT_ACCEPT with the parent's verdict.
