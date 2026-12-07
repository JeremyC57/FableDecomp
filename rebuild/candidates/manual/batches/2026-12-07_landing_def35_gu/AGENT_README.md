# runs/gu (DEF35 scope 2): 0x0056FC5D CTCInventoryExperience::GlobalUpdate onto the shared headers -- READY pending R35-2 (nf288 text)

| row | old self (row-local model) | new self (Ego_r.pdb + FableWin.pdb) | grade |
|---|---|---|---|
| 0x0056FC5D (358 B) | ?GlobalUpdate@CTCInventoryExperience@@QAEX_N@Z (non-virtual, local class chain) | ?GlobalUpdate@CTCInventoryExperience@@UAEX_N@Z (CTCBase slot-26 override) | strict RELOCATION_MATCH PASS |

- Header: HEADERS/engine/CTCInventoryExperience.h (granted to DEF35) = the worktree's (identical to the repo's) + two opt-ins:
  FABLE_RETAIL_CTCINVENTORYEXPERIENCE_GLOBALUPDATE (add-only virtual declaration) and FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDEVENT
  (Ego_r.pdb global struct ExperienceSpendEvent {enable, initiate, time}, 8 bytes, and `#ifdef` typed ExperienceSpendAdd / Remove over the
  unchanged `#else` byte arrays: same offsets, the static asserts are line-pinned). Granted by BRIEF_DEF35; BRIEF_BEH42.md names none of CTCInventoryExperience.h / NInventory_CTCInventoryBase.h (grepped). hdrcheck2: CHANGED, default
  and every existing macro =same (evidence/HDRCHECK2.txt). Preprocess compare of its 68 landed includers (rows + tests): all same
  (evidence/PPINCLUDERS.txt). NInventory_CTCInventoryBase.h, NUISystem_CList.h, NUISystem_CListState.h, CSliderAnimator.h used unchanged.
- Callees on PDB spellings: base ?GlobalUpdate@CTCInventoryBase@NInventory@@UAEX_N@Z (bound at 0x005BDD39, witness 0x005B3E4E),
  ?Update@CSliderAnimator@@QAEXXZ 0x0056EB48 (line kept: still witnessed by this row), CComponent GetColour / SetColour (slots 14 / 13),
  this's CloseInventoryInternalPC (slot 90) / OpenInventoryInternalPC (slot 87) with false, Components[1] (the screen CList) SaveState /
  RestoreState (slots 159 / 160), and the inline ~CListState's ~_List_base<pair<long,long> > 0x0053C965 (the self's STLport spelling).
- Shape lever: the two optimize pragmas follow the includes (R29-2, as 0x0053852B): with them first the _List_iterator_base non-template
  inline members compile /Os and pk_all reads three NEQ (0x0041C780 / 0x0041C7A0 / 0x0041C7C0); after the includes all three are EQ.
- TABLE_CHANGES: delete the made-up ??1CPickupList@@QAE@XZ -> 0x0053C965 line (R33-2; witness 0x0056FC5D only). No add lines. Orphan
  check: `CPickupList` appears in no other landed source, header or test except a comment in 0x006DB7E0 (grep at wt_DEF35 HEAD).
- T3 (R35-2): land_check pre stops at holds because nf288's text names 0x0056FC5D as a binder (evidence/NF288_LINE_exact.tsv). nf288 (0x005BDD39) is NOT retired: 0x005BDD39's self is still the stand-in ?GlobalUpdate@CTCInventoryBase_Retail@@UAEXM@Z and
  0x00591E8C still binds the QAE spelling. This run removes 0x0056FC5D from nf288's binder list (it now calls the bound PDB spelling): proposed replacement text in evidence/NF288_LINE_proposed.tsv (precedent: landing def34 dropped 0x006D8B00 from nf386's list). lcrest was run with REL=nf288.
- Test: the landed behaviour test, unchanged (standalone model, pass line `0056fc5d_TEST PASS`).
- Gates (evidence/): strict grade no warnings; relsym 0 problems; ppcheck same; pk_all head 4 NOADDR (local model) / new 5 EQ, 15 NOADDR,
  0 NEQ; no ??_7 emitted (VTGATE2.txt); land_check pre stops at the claim check and at holds (nf288, R35-2); lcrest with REL=nf288 PASS
  (evidence/land_check_rest.txt).
- Orphan check: 0x0056FC5D has no E8 caller and no reloc_bindings line targets it; its one absolute reference is the CTCInventoryExperience
  vftable slot. The old QAE self was non-virtual, so no landed object can reference it. Header base, orig/ and the touched table lines
  (0x0056FC5D, 0x0053C965) equal the repo's (cmp at hand-back).
- EXPECTED_MOVES (measured, gen/trkrun.sh): 0x0053C965 split_unknown -> agree_std, 0x0056FC5D agree_unverified -> agree_pdb.
