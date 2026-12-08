# Agent BEH64 (2026-12-07/08): the 6 remaining tier-1 rows (worktree wt_BEH64)
Tools: BEH63's tools/ copied and repointed (agentBEH64 / wt_BEH64 / BEH64), unpatched; shared symeq / vtgate2 from $S/w23/tools. No git.
Every grade / compile / pk / land_check waits on $S/LANDING_IN_PROGRESS (tools/env.sh).
Main-HEAD drift check (start): self_symbols / reloc_bindings / descriptive_names and every unit source identical between wt_BEH64 and /home/user/FableDecomp.

## Running count (of 6)
| state | n | rows |
|---|---:|---|
| landed-ready | 3 | nCG 00742710 (only if RN64-1 is answered yes, either half: uCG alone moves 0x0073FCE0 to split_fixable) CarryingGoodsStand Alloc (after uCG); nHN 00744250 HoverNormal Alloc (after uHN); nWA 00744160 WalkInAllDirections Alloc (after uHN + uHS) |
| held | 0 | (the unit binder 0x00848730 / u8G is held for RN64-1; it is not a tier-1 row) |
| not attempted | 3 | 0073a2e0 (JackOfBladesFlash unit), 00900d9e (MinionLeaveRegion), 00ee9450 (R57-2): context |

## Landing order
1. uCG (land_scripted; 2 rows 0x0073FCE0 / 0x0073FD80; TABLE_CHANGES 1 (??_7 respell, census); DERIVED 2 (GetType / GetAnimFilter slot lines, witness
   0073fce0); DESCRIPTIVE_REMOVE 0x0073FCE0; relabel.tsv 2; thin row 0x0073FD80 includes the ctor row). Alone it moves 0x0073FCE0 agree_descriptive ->
   split_fixable (its binder 0x00848730 keeps the made-up line) until u8G lands: RN64-1.
2. u8G (land_scripted; 0x00848730; TABLE_CHANGES 1 replace) -- HELD for RN64-1 (its HEAD-identical leaf-referenced NEQ GetSubDef<CCarryableDef> copy).
3. nCG (batch form; TABLE_CHANGES 1 add, witness 00742710; catalog line in oracle form $S/batch/BEH64_nCG_oracle.tsv).
4. uHN (land_scripted; 2 rows 0x008EAC40 / 0x00744040; TABLE_CHANGES 2; DERIVED 8; DESCRIPTIVE_REMOVE 0x00744040; relabel.tsv 2).
5. uHS (land_scripted; 4 slot selves 0x00743E30 / 0x007440E0 / 0x00744110 / 0x00743DD0; no TABLE_CHANGES; DERIVED 2 (witness 00744040, after uHN);
   DESCRIPTIVE_REMOVE 0x00743DD0; relabel.tsv 4; two linked tests re-declared).
6. nHN (batch form; TABLE_CHANGES 1 add, witness 00744250; catalog line $S/batch/BEH64_nHN_oracle.tsv).
7. nWA (batch form; TABLE_CHANGES 1 add ??_7CModeWalkInAllDirections@NCreatureMode@@6B@, witness 00744160, census; catalog line $S/batch/BEH64_nWA_oracle.tsv).
EXPECTED_MOVES_ALL.tsv: uCG 3 (0x0073FCE0 to split_fixable alone, to agree_pdb with u8G), uHN 3, uHS 4; the Allocs none.
New-row objects: every NEQ copy check: none NEQ (pk, worktree and main HEAD). vtgate2 BAD notes on the new / respelt objects are only the shared-header
??_ECAnimFilterBase / ??_ECAnimFilterNoGroup pick-any copies, each symeq-identical to a landed object's copy (0x0073FC10 / 0x00830F20).

## Findings
- Header set: no header edited in any run (existing opt-ins only); BRIEF_DEF53's set untouched. CTCAIScratchpad.h not touched yet.
- uCG: GoodsStand's RTTI direct base is CModeStandBase (PlateStand's is CModeCarryingStandBase). The typed CModeBase view (CMODEBASE_VIRTUALS +
  CMODESTANDBASE_PASS22_VTABLE / ACTIVATE / DEACTIVATE, SummonerSummon prelude) gives the ctor object a 12 / 12 OK vtable; the flat CModeStandBase view
  (HEAD's sibling 0x0073FC10) puts GetAnimFilter in slot 2. Ctor bytes are the same under both.
- 0x0073FD80 thin row: the ctor object emits ??_GCModeCarryingGoodsStand byte-EQ 40 (also true for PlateStand 0x0073FCB0: NAME_FIXES line, not built).
- 0x00848730 (u8G): see RULINGS_NEEDED RN64-1. Tried: trailing optimize("s") (GetSubDef EQ, but 0x00718A00 / 0x0040F020 copies go NEQ), explicit
  instantiation under a scoped pragma before / after the leaf (no effect: VC7.1 instantiates at end of TU), no visible body (leaf DIFF 295 v 275).
- uHN: 0x00744040 on the typed view emits retail's 16-slot vtable; slots 12 / 14 name PDB spellings whose targets' landed selves are made-up (NAME_FIXES).
- Main-HEAD drift after the DEF53 landing (2026-12-08 00:07): only DEF-lane self_symbols lines (CActionParam ??_G) and T3 nf383 changed; no unit file.
- uHS: the 4 hover slot selves (GetAnimPrefix x2, GetEffectName x2) were made-up / non-virtual spellings; respelt so uHN's and nWA's vtables are 16 / 16 OK.
- nWA: retail's Alloc inlines the user-declared WalkInAllDirections ctor (FableWin has it; 0x00743DB0 is retail's out-of-line copy, no row); /O2, EQ 51 first try.
- Witness sims print NOPRECHECK for the new rows (no precheck entry in the shadow); every vland grade is strict RELOCATION_MATCH + PASS.
- uHS is outside the brief's list: built because uHN's 0x00744040 and nWA's 0x00744160 vtables name the PDB slot spellings, and the 4 targets' landed selves
  were made-up / non-virtual (vtgate2 BAD slots 12 / 14). Collision check: none of the 4 is in T3, claims, nflocks or a PRIORITY line; DEF53's workspace
  names them only in tracker dumps; main-HEAD sources identical.
- Not run (context): u8G's explicit-specialization variant (the PASS26 form: a scoped optimize("s") specialization of GetSubDef<CCarryableDef> before the
  leaf) -- the next thing to try for RN64-1; wsweep and LINK_R52 checks; a witness of the new rows (the sims printed NOPRECHECK for them); a HEAD grade
  showing uCG's RELOC_NAME WARN.
- PDB sets checked with grep -H: ??0CModeHoverNormal@NCreatureMode@@QAE@AAVCThing@@@Z is in Ego_r and FableWin (BEH63's "one PDB" was wrong);
  ??0CModeHoverBase@NCreatureMode@@QAE@AAVCThing@@@Z Ego_r 0x009111A0 + FableWin 0x02AD0600; ?GetEffectName@CModeHoverBase@NCreatureMode@@MBE FableWin only.
