# Kit P3_D6_1: the D6 pilot. Three `_Forward` stand-ins become their PDB button-held overrides (unit NInventory::CTCInventoryBase)

**This is the D6 pilot** the owner approved ("Run the pilot"; plan5 group D6, records that share a stand-in name, here `_Forward`), run by PLAN6
producer P3 on the coordinator's instruction (2026-12-18). The three rows come from plan5/assign/parked/D6_shared_other.part1.tsv. Hand probes are proven
and assembled by `respell_batch.py prep / build --headers`. Kit input: `logs/P3_D6_1.tsv`. Edits: `logs/edits.patch`.
Built at 627fbf6284. Gated at 8ce7bdabc5 (BASE moved by gd_gate to 8ce7bdabc5): `KIT_P3_D6_1_GATES_PASS`, 77 s (`logs/gate_P3_D6_1.log`).

## Rows and evidence
Each row was `extern "C" void ForwardTarget_<base>(); extern "C" void Forward() { ForwardTarget_<base>(); }`: a gapscan stand-in whose name `_Forward`
several unrelated rows share, which is why D6 parked it. Each becomes the member override on the shared class header,
`void <Class>::X() { NInventory::CTCInventoryBase::X(); }`. VC7.1 emits the same 5-byte `jmp rel32`, and objeq passes. Ego_r.pdb and FableWin.pdb both
carry every name. The slots were read from the exe vtables and checked against the CTCInventoryBase header's slot list (55 ProcessButtonBHeld 0x005BC66E,
57 ProcessButtonYHeld 0x005BC691).
- 0x0056E60A `?ProcessButtonBHeld@CTCInventoryExperience@@UAEXXZ`: vtable 0x0124F11C slot 55 -> base 0x005BC66E.
- 0x0056E62D `?ProcessButtonYHeld@CTCInventoryExperience@@UAEXXZ`: vtable 0x0124F11C slot 57 -> base 0x005BC691.
- 0x005C2E5E `?ProcessButtonBHeld@CTCInventoryWeapons@@UAEXXZ`: vtable 0x01253FF4 slot 55 -> base 0x005BC66E. engine/CTCInventoryWeapons.h already declares it.

## Header: the guarded opt-in in engine/CTCInventoryExperience.h
CTCInventoryExperience.h did not declare these two overrides. The kit adds them, after the existing FABLE_RETAIL_CTCINVENTORYEXPERIENCE_PROCESSBUTTONBRELEASED block:
```
#ifdef FABLE_RETAIL_CTCINVENTORYEXPERIENCE_HELDFORWARDS
    virtual void ProcessButtonBHeld();                                     // 55 0x0056E60A
    virtual void ProcessButtonYHeld();                                     // 57 0x0056E62D
#endif
```
(with a comment naming the PDB spellings and vtable slots). Why guarded: declaring an override changes the class's vtable for every TU that
emits it. A CTCInventoryExperience constructor or destructor row that includes the header would then fill slots 55 / 57 with the
Experience overrides instead of the base bodies. That is the retail table, but (expected, not observed: no such row was rebuilt with the macro on) it is not what those rows prove against today. The house rule keeps header
additions add-only and off by default, so no other includer's bytes can change. Only the two rows that define the overrides set the macro. It is a declaration only,
with no layout change: both are overrides of existing base virtuals, so the class adds no new slot and sizeof is unchanged.
Step 4b in the build: 79 includers of the header checked, and 2 differ, which are the two opt-in rows themselves.

## Binders closed and measured moves (EXPECTED_MOVES.tsv, the build's tracker check matches)
- 0x005BC66E NInventory::CTCInventoryBase::ProcessButtonBHeld: last stand-in binders 0x0056E60A and 0x005C2E5E (ForwardTarget_005bc66e) respelt.
  Moves split_fixable -> agree_pdb. TABLE_CHANGES deletes _ForwardTarget_005bc66e.
- 0x005BC691 NInventory::CTCInventoryBase::ProcessButtonYHeld: last stand-in binder 0x0056E62D (ForwardTarget_005bc691) respelt. Moves
  split_fixable -> agree_pdb. TABLE_CHANGES deletes _ForwardTarget_005bc691.
- The three thunk rows move standin -> agree_pdb.
- Total: 5 moves from 3 rows. DECISIONS.tsv: 5 lines, PDB. The three D6 rows take lane PARKED (decisions_check label) and the targets take lane B. Pilot yield: 3 of 3 rows renamed. These three were chosen because their probes already matched (all thunks to one class), so this says nothing about the yield over the 1,392 D6 records. These were the only D6 `_Forward` rows that forward to a CTCInventoryBase
  virtual (found while porting the class unit, kit P3_INVFWD).

## LEFT.tsv (3 informational lines)
For each row, respell_batch notes a residual text hit of the word `Forward` in 0x00870040 (an unrelated STL resize row) with no census proof, so it
kept a table line. Checked at HEAD: rebuild/oracles/reloc_bindings.tsv binds no `_Forward` to these three addresses (only `_ForwardTarget_005bc66e` / `_005bc691`, which TABLE_CHANGES deletes), and their self_symbols lines (`_Forward`, RELOCATION_MATCH) are replaced by SELF_SYMBOLS.tsv. So the kept line binds nothing at these addresses.

## RESIDUAL_OK.tsv (1)
`_Forward`: the gate's step 3b text census matches the bare name in sources outside the kit. Every hit is another function: the 35 other rows
whose own self is `_Forward` at their own address (the rest of D6), STLport `_ForwardIter*` template parameters (no word boundary in the scan), and
history comments. There are no table lines left at the three addresses.

## Landing
- Queue subject: `land: D6 pilot, three `_Forward` stand-ins become their CTCInventoryExperience / CTCInventoryWeapons button-held overrides and close two NInventory::CTCInventoryBase virtuals, 5 tracker moves (kit P3_D6_1)`
- Body: `Three rows of plan5 D6 (records sharing the stand-in name `_Forward`) are 5-byte overrides: CTCInventoryExperience::ProcessButtonBHeld / ProcessButtonYHeld (vtable 0x0124F11C slots 55 / 57) and CTCInventoryWeapons::ProcessButtonBHeld (0x01253FF4 slot 55). Each becomes the member override calling NInventory::CTCInventoryBase::X (same jmp); CTCInventoryExperience.h gains a guarded two-line opt-in for the two Experience overrides. CTCInventoryBase::ProcessButtonBHeld and ProcessButtonYHeld lose their last stand-in binders. Built at 627fbf6284: 3 standin -> agree_pdb, 2 split_fixable -> agree_pdb.`
