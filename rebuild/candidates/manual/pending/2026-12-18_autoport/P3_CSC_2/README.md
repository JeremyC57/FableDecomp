# Kit P3_CSC_2: NUISystem::CTable::Update becomes the CTable override on its shared header and calls the base member under its PDB name

PLAN6 producer P3 (lane B), the held follow-up of P3_CSC_1 (0x00550C50, unblocked by the c32book one-line catalog fix 777f38fa6a).
Hand edits proven and assembled by `respell_batch.py prep / build --headers`. Kit input: `logs/P3_CSC_2.tsv`. Edits: `logs/edits.patch`.
Built at db5ffe96f5: 10 rows proven (the self row plus 9 includers of engine/NUISystem_CTable.h), 2 renames, 1 leafeq, 2 table lines, 0 left;
tracker check matches (2 moves).
Gated at 74e2a42a6b (gd_gate BASE db5ffe96f5 -> 74e2a42a6b, no staged path or included header changed): `KIT_P3_CSC_2_GATES_PASS`, 274 s (`logs/gate_P3_CSC_2.log`), step 8 `moves 2 expected 2`.

## Row
- **0x00550C50 NUISystem::CTable::Update(float)** was a free `extern "C"` forwarder `_CTable_Update` tail-calling the placeholder
  `ForwardTarget_0052c7e0`. It now includes engine/NUISystem_CTable.h (the prelude its landed includers use) and defines
  `void NUISystem::CTable::Update(float dt) { NUISystem::CChangingStateComponent::Update(dt); }`, which VC7.1 compiles to the retail
  5-byte `jmp rel32` to 0x0052C7E0 (leafeq PASS under the self and callee renames; LEAFEQ.tsv). The P3_NUIFWD forwarder recipe.

## Header opt-in (F1-H1, guarded override, declaration only)
engine/NUISystem_CTable.h gains, under `#ifdef FABLE_RETAIL_CTABLE_FORWARDS` (off by default; only this row turns it on),
`virtual void Update(float);`. It overrides the existing NUISystem::CChangingStateComponent slot 1 (`virtual void Update(float); // slot
inherited` in engine/NUISystem_CChangingStateComponent.h): no new slot, no layout change. Retail NUISystem::CTable vtable 0x0124A224:
slot 0 0x005540D0 (??_G), slot 1 0x00550C50, slot 2 0x00550DC0 (Draw). The other nine includers of the header do not define the macro
and are object-equal to HEAD (respell_batch --headers: 10 includers compiled, every one proven).

## Names and evidence
`?Update@CTable@NUISystem@@UAEXM@Z` and `?Update@CChangingStateComponent@NUISystem@@UAEXM@Z` are in Ego_r.pdb and FableWin.pdb
(DECISIONS.tsv, basis pdb). 0x00550C50 is a plan5 truth address (F2b_toolchain_c_name), so its decision line carries lane TRUTH, as the
P3_NUIFWD forwarder lines do. The row has no behaviour test of its own body beyond the existing replica; tests unchanged.

## Tracker moves (EXPECTED_MOVES.tsv, the build's tracker check matches)
2: 0x0052C7E0 split_fixable -> agree_pdb (its last stand-in binder is gone; P3_CSC_1 rebound 0x00555220), 0x00550C50 agree_unverified ->
agree_pdb. TABLE_CHANGES.tsv: 1 delete (`_ForwardTarget_0052c7e0`, every binder respelt), 1 add (the PDB spelling, bound by 0x00550C50).

## Landing
- Queue subject: land: P3_CSC_2, NUISystem::CTable::Update becomes the CTable override on engine/NUISystem_CTable.h under a guarded opt-in and calls NUISystem::CChangingStateComponent::Update under its PDB name, 10 rows, 2 tracker moves (PLAN6 kit P3_CSC_2)
- Body: The CTable::Update forwarder 0x00550C50 was a free extern C function calling a placeholder. It now includes the shared CTable header, whose guarded F1-H1 opt-in FABLE_RETAIL_CTABLE_FORWARDS declares the override of the existing base slot 1, and tail-calls the base member; leafeq under the renames, the nine other header includers object-equal. Built at db5ffe96f5: 0x0052C7E0 split_fixable -> agree_pdb, 0x00550C50 agree_unverified -> agree_pdb.
