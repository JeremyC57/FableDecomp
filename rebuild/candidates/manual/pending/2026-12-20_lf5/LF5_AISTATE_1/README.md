# LF5_AISTATE_1: Three CThingAICreature PBrain forwarders define their PDB names instead of the shared Run@T stand-in

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF5_AISTATE_1.tsv`, `logs/edits.patch`). Built at ce3bcca617. Gated at ce3bcca617: `KIT_LF5_AISTATE_1_GATES_PASS` (`logs/land_check.log`).

**Rows (3).** 0x008302C0 `?IsStateGroupPresentAndEnabled@CThingAICreature@@QBE_NABVCCharString@@@Z` (was `?Run_0088b980@Sub@@QAEXXZ`), 0x008302D0 `?SetStateGroupEnabled@CThingAICreature@@QAEXABVCCharString@@_N@Z` (was `?Run_0088b9e0@Sub@@QAEXXZ`), 0x008302E0 `?SetAllStateGroupsEnabled@CThingAICreature@@QAEX_N@Z` (was `?Run_0088b8c0@Sub@@QAEXXZ`).

**Headers.** Guarded add-only declaration opt-ins: engine/CThingAICreature.h FABLE_RETAIL_CTHINGAICREATURE_ISSTATEGROUPPRESENTANDENABLED (IsStateGroupPresentAndEnabled, 0x008302C0) and engine/CAIBrain.h FABLE_RETAIL_CAIBRAIN_STATEGROUPENABLED (CAIBrain::IsStateGroupPresentAndEnabled 0x0088B980 / SetStateGroupEnabled 0x0088B9E0, Ego_r 0x0082F840 / 0x0082F890 + FableWin). No layout change.

**Rows.** CThingAICreature::IsStateGroupPresentAndEnabled 0x008302C0, SetStateGroupEnabled 0x008302D0, SetAllStateGroupsEnabled 0x008302E0: each `mov ecx,[ecx+1A8h] ; jmp` to the CAIBrain method of the same name (landed 0x0088B980 / 0x0088B9E0 / 0x0088B8C0, PDB spellings), written as `PBrain->X(args)` on the shared headers with the include set of the landed sibling 0x00830130. All three RELOCATION_MATCH.
**Callers.** The landed callers 0x006DE8C0 (SetStateGroupEnabled) and 0x0088F6E0 (SetAllStateGroupsEnabled) already bind the PDB spellings through the existing opt-ins; this kit supplies their definitions.
**Ownership.** link_first ownership; only codex and in-flight addresses are refused. LF5 (merged LF1 / LF3 collision queue).

**Link items cleared (3).** all three are group-1 collisions (C_strong, C_shared_spelling_head) on the made-up stand-in ?Run@T@@QAEXXZ: each stops defining it and defines its own PDB spelling; their callee bindings move from ?Run_<addr>@Sub@@QAEXXZ to the CAIBrain PDB spellings (HAND_ADD, 3 lines).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (6).** 008302d0 split_fixable -> agree_pdb; 008302e0 split_fixable -> agree_pdb; 0088b8c0 split_fixable -> agree_pdb; 0088b980 split_fixable -> agree_pdb; 0088b9e0 split_fixable -> agree_pdb; 008302c0 split_unknown -> split_fixable.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: Three CThingAICreature PBrain forwarders define their PDB names instead of the shared Run@T stand-in, 3 rows, 6 tracker moves (LF3 kit LF5_AISTATE_1)`
- Body: `Three CThingAICreature brain forwarders (state-group queries and toggles) take their PDB names. Built at ce3bcca617: 6 tracker moves expected (EXPECTED_MOVES.tsv).`
