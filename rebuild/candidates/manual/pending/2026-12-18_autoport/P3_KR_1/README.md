# Kit P3_KR_1: NUISystem::CKeyRedefiner::OnLeftClicked becomes the CKeyRedefiner override on its shared header and calls NUISystem::CClickable::OnLeftClicked under its PDB name

PLAN6 producer P3 (lane B), queue/P3.tsv order 141 (coordinator release 2026-12-18 of the parked D6 record 0x00557850,
plan5/assign/b/HANDOFF_P3_KR.tsv), built with its base 0x0055AF60. Hand edits proven and assembled by `respell_batch.py prep / build
--headers`. Kit input: `logs/P3_KR_1.tsv`. Edits: `logs/edits.patch`.
Built at 3d4fcf75ba: 1 row proven (object equal under the renames), 2 renames, 1 self respell, 2 table lines; tracker check matches
(2 moves). The 7 includers of engine/NUISystem_CKeyRedefiner.h were compiled; only this row preprocesses differently.
Gated at 3d4fcf75ba (gd_gate BASE 3d4fcf75ba): `KIT_P3_KR_1_GATES_PASS`, 63 s (`logs/gate_P3_KR_1.log`), step 8 `moves 2 expected 2`.

## Row
- **0x00557850 NUISystem::CKeyRedefiner::OnLeftClicked()** was a free `extern "C"` forwarder named with the shared stand-in `Forward`
  (`_Forward`), tail-calling the placeholder `ForwardTarget_0055af60`. It now includes engine/NUISystem_CKeyRedefiner.h (as its landed
  includers do, no prelude) and defines `void NUISystem::CKeyRedefiner::OnLeftClicked() { NUISystem::CClickable::OnLeftClicked(); }`,
  which VC7.1 compiles to the retail 5-byte `jmp rel32` to 0x0055AF60. The P3_NUIFWD / P3_CSC_2 forwarder recipe.
- The old self `_Forward` is a shared D6 stand-in spelling: the residual census greps it as a bare token, which matches 2032 landed
  rows and 821 tests; RESIDUAL_OK.tsv answers them from the object census (none binds `_Forward` at 0x00557850). Sixteen of those rows
  had no census entry for their current source and got fresh census-cache entries (the residual-binder census driver, those rows only).

## Header opt-in (F1-H1, guarded override, declaration only)
engine/NUISystem_CKeyRedefiner.h gains, under `#ifdef FABLE_RETAIL_CKEYREDEFINER_FORWARDS` (off by default; only this row turns it on),
`protected: virtual void OnLeftClicked();`. It overrides the existing NUISystem::CClickable slot (`virtual void OnLeftClicked();` in
engine/NUISystem_CClickable.h): no new slot, no layout change. Retail NUISystem::CKeyRedefiner vtable 0x0124ADBC slot 146 = 0x00557850;
NUISystem::CClickable vtable 0x0124BD2C slot 146 = 0x0055AF60 (the base body). Access is protected as in both PDBs (`MAEXXZ`).

## Names and evidence
`?OnLeftClicked@CKeyRedefiner@NUISystem@@MAEXXZ` and `?OnLeftClicked@CClickable@NUISystem@@UAEXXZ` are in Ego_r.pdb and FableWin.pdb
(DECISIONS.tsv, basis pdb); the second is the landed self of 0x0055AF60 (P3_CLK_1). Tests unchanged.

## Tracker moves (EXPECTED_MOVES.tsv, the build's tracker check matches)
2: 0x00557850 standin -> agree_pdb, 0x0055AF60 split_fixable -> agree_pdb. TABLE_CHANGES.tsv: 1 delete (`_ForwardTarget_0055af60`, its
only binder respelt), 1 add (the PDB spelling, bound by 0x00557850).

## Landing
- Queue subject: land: P3_KR_1, NUISystem::CKeyRedefiner::OnLeftClicked becomes the CKeyRedefiner override on engine/NUISystem_CKeyRedefiner.h under a guarded opt-in and calls NUISystem::CClickable::OnLeftClicked under its PDB name, 1 row, 2 tracker moves (PLAN6 kit P3_KR_1)
- Body: The forwarder 0x00557850 was a free extern C function under the shared stand-in name Forward calling a placeholder. It now includes the shared CKeyRedefiner header, whose guarded F1-H1 opt-in FABLE_RETAIL_CKEYREDEFINER_FORWARDS declares the protected override of the existing CClickable slot 146, and tail-calls the base member; object equal under the renames. Built at 3d4fcf75ba: 0x00557850 standin -> agree_pdb, 0x0055AF60 split_fixable -> agree_pdb.
