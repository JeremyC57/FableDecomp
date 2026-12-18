# Kit P3_CTS_1: NUISystem::CTextSlider::GetValueFromProfile moves onto engine/NUISystem_CTextSlider.h under its PDB name

PLAN6 producer P3 (lane B), unit group:NUISystem::CTextSlider (queue/P3.tsv line 15), header-port pass. The hport first pass
(hport.py plan) refused every address of the unit (name_evidence_too_thin for 0x00548790 / 0x00549A00, the ??_G as compiler-generated,
the vftables as data records), so this is a hand port under the same gates. It is the first kit built on the tools patch 0dd66ec705
(kit/lmap.py keys `$L` labels through the rename map), which is what lets a self respell of a row with jump tables prove.
Hand edit proven and assembled by `respell_batch.py prep / build --headers`. Kit input: `logs/P3_CTS_1.tsv`. Edits: `logs/edits.patch`.
Built at 2fed363f86: 1 row proven (objeq_rename), 1 rename, 1 table line, 0 left; tracker check matches (1 move).
Gated at 2fed363f86 (gd_gate BASE 2fed363f86): `KIT_P3_CTS_1_GATES_PASS`, 113 s (`logs/gate_P3_CTS_1.log`), step 7c regenerated 21 `$L` label lines through the rename map, step 8 `moves 1 expected 1`.

## Row
- **0x00548790 NUISystem::CTextSlider::GetValueFromProfile()** (538 bytes of code plus two dword jump tables and a byte index table).
  It modelled CTextSlider as a row-local global class (pads to SelectedChild +0x15C, PreviouslySelectedChild +0x160, StartSelectedChild
  +0x164, PDefAction +0x188, MaxChild +0x19C) with a public non-virtual `GetValueFromProfile`. The local class is gone; the row includes
  engine/NUISystem_CTextSlider.h, whose protected virtual `GetValueFromProfile` (slot 143) and members sit at the same offsets, and defines
  the member inside namespace NUISystem. The row-local CUserProfileManager model is unchanged (no shared header port in this kit).
  The object is equal to HEAD's under the self rename plus the compiler-local switch-table labels ($L map regenerated from the two objects).

## Names and evidence
`?GetValueFromProfile@CTextSlider@NUISystem@@MAEXXZ` is in Ego_r.pdb and FableWin.pdb (DECISIONS.tsv, basis pdb). Retail vtable
0x01248A8C (.?AVCTextSlider@NUISystem@@) slot 143 = 0x00548790; slot 142 = 0x005491A0 RevertValue, as the header says. No header edit.
Tests unchanged.

## Tracker moves (EXPECTED_MOVES.tsv, the build's tracker check matches)
1: 0x00548790 agree_unverified -> agree_pdb. TABLE_CHANGES.tsv: 1 add (the PDB spelling, bound by 0x00548790).

## Not in this kit (held: see the producer report)
- 0x00549A00 ~CTextSlider on the header (FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL form) proves leafeq under its 5 callee pairs now, but
  respell_batch's pick-any check reverts it: the header form emits an unreferenced pick-any ??1?$CCountedPointer@VCAction@NUISystem@@@@QAE@XZ
  (NEQ against the 5-byte retail 0x00429B72) that HEAD's 0x00549A00 object lacks. The same copy is comdat_cmp IDENTICAL to the one the
  landed rows 0x0054A390 / 0x0054A3A0 already emit. With it wait 0x0054A440 (??_G thin row), 0x0054A390 / 0x0054A3A0 (thin rows) and the
  three vftable records 0x01248A60 / 0x01248A68 / 0x01248A8C.

## Landing
- Queue subject: land: P3_CTS_1, NUISystem::CTextSlider::GetValueFromProfile drops its row-local class model for engine/NUISystem_CTextSlider.h and takes its PDB name, 1 row, 1 tracker move (PLAN6 kit P3_CTS_1)
- Body: The row 0x00548790 modelled CTextSlider as a local global class with a public non-virtual GetValueFromProfile. It now includes the shared CTextSlider header and defines the protected virtual slot-143 member; the object is equal under the self rename and the regenerated switch-table labels. Built at 2fed363f86: 0x00548790 agree_unverified -> agree_pdb.
