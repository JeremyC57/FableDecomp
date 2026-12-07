# Agent BEH61 (2026-12-07): the 11 remaining tier-1 rows (worktree wt_BEH61)
Tools: BEH60's tools/ copied and repointed (agentBEH61 / wt_BEH61 / BEH61); aitri57.py = BEH57's aitri.py. Shared symeq / vtgate2 / vtnortti / slotscreen from
$S/w23/tools, unpatched. New: tools/vtq.py (a retail vftable's slots with the landed self and Leaf, no tracker), tools/vtsimN.sh (vtsim.sh with vtnortti, R56-1).
No git. Every grade / compile / pk / vtgate / land_check waited on $S/LANDING_IN_PROGRESS (env.sh). Census objects: census/vec1, census/vec2 (HEAD, non-strict).
Header set: BEH60's (CAIStateGroup headers, BEH lane), plus engine/CAIStateGroup_MeleeCombatNearby2.h (CAIStateGroup*, BEH lane). engine/CalextestData.h is
used unchanged. No BRIEF_DEF52 exists. BRIEF_DEF51's set (CSubDefClassBase, CCountedPointer, NUISystem CActionParam*) does not overlap.

## Running count (of 11)
| state | n | rows |
|---|---:|---|
| landed-ready | 2 | nM1 0090236e MeleeCombatNearby2 (after rM1); nC1 00cd4a60 CalextestData (after rC1) |
| ready, ruling to confirm | 1 | nJ1 009032bc JackOfBladesStage3: every gate passes (pk NEQ 0) with optimize("s") scoped to the leaf; RULINGS_NEEDED 1 (else held as BEH60's draft + NF532-4 waiver) |
| held / not attempted (context) | 8 | 00902021 PerformAction, 00900d9e MinionLeaveRegion, 0073a2e0 / 00742710 / 00744250 / 00744160 (class units), 00ee9450 (R57-2), 009d8690 (R56-4): HELD.tsv blocker map |

## Landing order
Independent pairs; within a pair the r-run (land_scripted) lands first, then the n-run (batch form; its manifest line added first, GOTCHAS beh39).
1. rM1 (T3_PULL.tsv retires nf319 / nf322 / nF325 at 0x008FF9A0; header overlay HEADERS/engine/CAIStateGroup_MeleeCombatNearby2.h, add-only), then nM1 (same header file).
2. rC1 (no T3, no table change, no header), then nC1 (no header).
3. nJ1 alone, only if RULINGS_NEEDED 1 is accepted (header overlay HEADERS/engine/CAIStateGroup_JackOfBladesStage3.h = BEH60's add-only opt-in).
EXPECTED_MOVES_ALL.tsv: 3 moves (rM1 1, rC1 2); the n runs move nothing.

## Findings
- R60-1 (0x009032BC): the gained ~vector<CIntelligentPointer<CThing> > copy only depends on the optimize state at the end of the TU. The STLport model gives the
  landed 0x004406D0 body under /O2 (31 landed objects emit it, symeq 5137f1727e42) and the 30-byte body under /Os. The 0x004406D0 source with optimize("s")
  prepended reproduces the held draft's copy exactly (c44b6c0afac1). No landed object emits that copy (673 HEAD objects, census/). Scoping optimize("s") to the
  leaf (`#pragma optimize("", on)` after it) leaves the leaf /Os and makes the gained copy EQ. That is the DEF46 / R45-1 pick-any form.
- 0x0090236E: model the new Alloc on the base branch its landed siblings use (R1_DECLS), through a new `#elif` opt-in in the class header. The MOVE branch
  would spell slot 15 MAE, which the landed self (UAE) does not define.
  - vtgate2 still prints GATE2 BAD for one reason: "??_7CAIStateGroup_MeleeCombatNearbyBase@@6B@ retail vftable ambiguous 0128b954,01449880". It prints the same
    for HEAD's sibling objects. Our base table matches 0x0128B954 slot for slot.
- NScript data classes have no RTTI: gate their tables with vtnortti (R56-1). The only remarks are RETAIL_LONGER, and in each case the next bound vftable follows.
- rC1's tracker move is standin -> catalog_standin, not agree_pdb: the catalog labels are still gapscan sub_00cd4640 / sub_00cd4650 (NAME_FIXES relabel line).
- ngates.sh's "vtgate2 at HEAD: N BAD slots" counts NOTE lines that contain the word BAD; read the log.

## Combined check (runs/ALL_sim_logs: the 5 runs in landing order rM1, nM1, rC1, nC1, nJ1)
6 / 6 graded (3 MATCH, 3 RELOCATION_MATCH). Moves = exactly EXPECTED_MOVES_ALL.tsv's 3. 0 rows miss a pair. Control: 0 table lines.
The 2 slot rows with missing slot pairs (nM1, nJ1) are the derived lines each run proposes.
Link (R52-1 / Option S): every n-run gives LNK2005 only on an implicit ctor COMDAT against its landed out-of-line ctor row, as HEAD's siblings do
(0x00902392 v 0x008FF94E; 0x00CD4AC0 v 0x00CD4660). FableWin puts each pair in one compiland (each run's evidence/).
Stock land_check pre on rM1 / rC1 stops only at the claim line, as for BEH60. The no-claim copy passes; rM1's uses T3PORT="008ff9a0:nf319 008ff9a0:nf322 008ff9a0:nF325".
Def-lane check: main repo HEAD has the same sources for 0x008FF9A0 / 0x00CD4640 / 0x00CD4650 / 0x0093D720 / 0x00CD4620 and the same 5 headers as the worktree.
R1: all 3 classes are compiler-generated in both PDBs (R1_CTOR_FLAGS.tsv, landing beh2).
