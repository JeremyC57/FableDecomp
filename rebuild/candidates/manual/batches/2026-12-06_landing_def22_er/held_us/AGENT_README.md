# runs/us (DEF22): the 0x00531EC0 slot-1 conflict -- 0x0052C7E0 port, 0x005367F3 / 0x0054BA20 binder respells. HELD: RULINGS_NEEDED line 1

0x00531EC0 CComponent::Update was split_fixable only because 0x0052C7E0 (CChangingStateComponent::Update, row-local QAE model) bound the
stand-in `?Update@CComponent@NUISystem@@QAEXM@Z` to it. Porting 0x0052C7E0 exposed two more stand-in lines on 0x0052C7E0 itself:
0x005367F3 CList::Update's model binds `?Update@CComponent@NUISystem@@UAEXM@Z` (0x00531EC0's self!) to 0x0052C7E0 -> RELOC_CONFLICT for the
port, and 0x0054BA20 CSlider::Update binds the junk `?Update@CChangingStateComponent@@QAEXM@Z`.
- 0x0052C7E0: engine/NUISystem_CChangingStateComponent.h (unchanged): ChangedState slot 49, GetState(unsigned long) slot 135,
  UpdateStateChange slot 136; stores ParentColour +0x90 / ParentPosition +0x4C / ParentZoom +0x74 (the header's retail layout; the old model
  used Ego_r names for those offsets). Strict RELOCATION_MATCH PASS; full instruction compare 40/40. Test: the HEAD test with the header's
  member names. Self QAE -> UAE (Ego_r + FableWin; reloc_bindings already binds it here, witness 0x00541020).
- 0x005367F3: the model gains an empty `CChangingStateComponent : CComponent` layer (CList : CChangingStateComponent, NUISystem_CList.h) and
  the base call names it; bytes unchanged, non-strict RM PASS, strict HEADER_POLICY exactly as HEAD (row-local model). Leaf line added.
- 0x0054BA20: the model moves into namespace NUISystem with Update as slot-1 virtual (v01 placeholder replaced); self
  `?Update@CSlider@@QAEXM@Z` -> `?Update@CSlider@NUISystem@@UAEXM@Z` (Ego_r + FableWin); strict RM PASS (HEAD strict: LEAF_MISMATCH).
- TABLE_CHANGES: 3 deletes, each witness is a row of this run and its only emitter: QAE CComponent::Update -> 0x00531EC0 (0x0052C7E0),
  UAE CComponent::Update -> 0x0052C7E0 (0x005367F3), junk CChangingStateComponent::Update -> 0x0052C7E0 (0x0054BA20). No add needed.
- pk (FABLE_ROOT = worktree) HEAD 0 / new 0 NEQ x3; relsym 0 problems (non-strict objects; 005367F3 has no strict object); ppcheck same x6;
  no ??_7 emitted; no header changed.
- EXPECTED_MOVES (after er, fa, fd): 0x00531EC0 split_fixable -> agree_pdb, 0x0052C7E0 split_pdb_multi -> agree_pdb, 0x0054BA20
  agree_unverified -> agree_pdb. With 0x0052C7E0 alone (QAE delete only) the tracker gave 0x00531EC0 -> agree_pdb but the RELOC_CONFLICT
  stays; 0x0054BA20 is independent of the other two and could land alone.

Addendum (DEF22, after review):
- Retail call scan (evidence/retail_calls.txt): 0x00531EC0 has one direct caller (0x0052C7E0), 0x0054BA20 none; 0x0052C7E0 has 21 (20 landed
  NUISystem Update rows + 0x00548790). All 22 rows (the 21 callers + 0x0052C7E0) re-graded --recheck-landed with FABLE_ROOT = a sandbox carrying
  er/fa/fd/us's tables (self changes + the 3 deletes): 22 RELOCATION_MATCH PASS, 0 RELOC_CONFLICT (evidence/RECHECK_callers_postland.txt).
- Instruction compare 40 / 40 for 0x0052C7E0: evidence/CMP_0052c7e0.txt. Unfiltered grade warnings: no new WARN for 0x005367F3 / 0x0054BA20.
- Derived slot line (HAND_TABLE_CHANGES.tsv, evidence/SLOTS.txt): 0x005334A0's ??_7CComponent slot 1 names ?Update@CComponent@NUISystem@@UAEXM@Z;
  after the QAE delete 0x00531EC0 has no table line (it has no self_symbols row), so the line is NEW: add, witness 0x005334A0. Re-measured with
  it: moves unchanged (0x00531EC0 agree_pdb, spellings 005334a0 + self). 0x0054C050's ??_7CSlider slot 1 is SELF for 0x0054BA20.
- 0x0054BA20 alone (independent of the ruling): passes strict and its base call binds the line 0x00541020 already witnesses; it could be split
  into its own run (0x0052C7E0 would then stay split_pdb_multi with the QAE self) if the ruling is slow.
