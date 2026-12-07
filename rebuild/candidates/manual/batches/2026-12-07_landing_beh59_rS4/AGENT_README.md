# BEH59 run rS4 (land_scripted): HoverAttackUnlessTargetIsFleeing slot 15 onto its header's VIRTUAL_MODEL (unblocks nS4)
| address | old self (made-up) | new self (Ego_r + FableWin) | retail references |
|---|---|---|---|
| 0x0091E480 | ?IsRunnableLeaf@CAIStateGroup_HoverAttackUnlessTargetIsFleeing_Methods@@QAE_NXZ | ?IsRunnableLeaf@CAIStateGroup_HoverAttackUnlessTargetIsFleeing@@MAE_NXZ | 1 vftable dword (0x0128C694 slot 15) |
- The row defines the PDB member on FABLE_RETAIL_CAISTATEGROUP_HOVERATTACKUNLESSTARGETISFLEEING_VIRTUAL_MODEL (the landed sibling rows' preamble). Its only callee, the helper
  0x0091E270 (unlanded), keeps its landed binding ?IsTargetFleeing@CAIStateGroup_HoverAttackUnlessTargetIsFleeing_Methods@@QAE_NXZ through a row-local _Methods view (a stand-in
  kept: link test in runs/nS4/logs/LINK_R52.txt, no LNK2005 from it). NAME_FIXES: likely the PDB ?IsEnemyRunningAway@CAIStateGroup_HoverAttack@@IBE_NXZ (Ego_r 0x00941B40 sits
  just before IsRunnableLeaf 0x00941DC0, as 0x0091E270 before 0x0091E480), one-source inference, not applied.
- Now strict-header AND strict-leaf clean (HEAD: LEAF_MISMATCH under strict leaf).
- T3: nf319 asks for exactly this self port onto a non-flat model: retired by exact content (T3_PULL.tsv). nf322 (the IsTargetFleeing callee port) and nF325 (a carry-over whose
  text, truncated in the queue at "NF322 reason: m", carries nf322's reason) are set aside for
  pre / land and restored unchanged (T3_SETASIDE.tsv, R47-2 / R58-2).
- Census: the old spelling only in self_symbols.tsv and the row. TABLE_CHANGES: none.
## Gates
- vland --recheck-landed strict headers + strict leaf: RELOCATION_MATCH + PASS. pk_all: no copies (EQ 0 / NEQ 0). vtgate2: GATE2 OK.
- Tracker: 1 move rtti_identified -> agree_pdb. Witness (with nS4): 2 / 2 RELOCATION_MATCH, 0 missing pairs, control 1 / 1.
- land_check pre no-claim (T3PORT = the three lines) PASSES (logs/land_check_pre_noclaim.log); the stock one (no shim on PATH) stops at the claim line (logs/land_check_pre.log).
