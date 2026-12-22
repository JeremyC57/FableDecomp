# B_STRONG_4: CAnimSet::SetAsFinished is a pick-any header inline, and SetMainAnim and GetAllCombinationAnims become one unit

Account B link-first kit (B5, strong-copy rows, group 2: wrong binding), fourth B_STRONG kit. It holds one Option S unit. Built with `respell_batch.py prep / build --headers`
(hand row edits; `logs/B_STRONG_4.tsv`, `logs/edits.patch`). Built at 11851dc076. Gated at bcbf7b4e7f.

**Problem.** 0x0070D100 defined CAnimateThing::GetAllCombinationAnims under a wrong name, with a row-local copy of the vector and its `_M_insert_overflow`. It belongs to the same object as its caller 0x0070D580. As a thin
row of that unit it shows the unit's pick-any copy of CAnimSet::SetAsFinished, whose home 0x00668A50 was still strong, so gate step 6b stopped the unit when it was tried in B_STRONG_3.

**Fix (3 rows).**

| Row | What changes |
|---|---|
| 0x00668A50, home | drops its row-local CAnimSet with pads and uses engine/CAnimSet.h, whose inline SetAsFinished it emits through an address-of. The COMDAT becomes pick-any (rule 3). Grade MATCH, as before |
| 0x0070D580, unit owner | gains the body of GetAllCombinationAnims; its own code is unchanged |
| 0x0070D100, thin row | includes the owner (Option S) and takes the PDB name |

**One object, both PDBs** (`ghidra_out/egor_obj_functions.tsv`, `fablewin_obj_functions.tsv`): animate_thing.obj holds GetAllCombinationAnims (Ego_r 0x005764A0, FableWin 0x01E97170) and SetMainAnim.

**0x0070D100 had a wrong name.** HEAD: `?ProcessLoading@CGraphicBankManager@@QAEXAAUCRetailVector_ptr@@@Z`. Both PDBs list ProcessLoading as `(bool, double)` in lib_graphic_bank_manager.obj, which this function is not.
The landed rows 0x0070D580 and 0x0066B370 already call this address as `?GetAllCombinationAnims@CAnimateThing@@...`, the name both PDBs have.

**The pick-any change is safe.** The orphan-cache census lists every landed row whose object defines SetAsFinished(long): 0x00665860 and 0x0070D580. Both copies are comdat_cmp IDENTICAL to the new home copy (42 bytes, no
relocations; `logs/HOMECMP.txt`). The third binder, 0x00694430, only declares it.

**Moves.** EXPECTED_MOVES.tsv. The name of 0x0066C3F0 (vector<CAnimSet*>::_M_insert_overflow) has two wrong binders at HEAD: 0x0070D0A0, fixed in B_STRONG_3, and 0x0070D100, fixed here. It moves with whichever kit lands second.

**One table line corrected by hand.** 0x00668A50 and 0x0070D580 respell no name, so the builder needs an identity HAND line for each. For 0x00668A50 that line names the function itself, and the builder then listed it in RENAMED.tsv
as an old name. The name does not change, so that line is removed; otherwise the residual-binder census reports 0x00694430, which declares the right name.

**Local models.** None left; one is dropped (`CAnimSet` in 0x00668A50). The invented class CRetailVector_ptr goes from 0x0070D100 as a side effect. **Headers.** None edited.

**Left.** The unit CTCSoundPlayer (0x0066BC10, 0x0066BD00, 0x0066BDF0) waits for kit B_SOUNDDEF_1 (builder B6), which takes its home 0x0065F604 (`GetSubDef<CEntitySoundDef>`) with every row that emits it.

## Landing
- Independent of B_STRONG_3; either order works.
- Queue subject: `land: CAnimSet::SetAsFinished turns pick-any and CAnimateThing::GetAllCombinationAnims takes its PDB name, 3 rows, 1 tracker move`
- Body: `Link-first group 2 (account B, B5, fourth B_STRONG kit). 0x00668A50 uses engine/CAnimSet.h and emits its inline SetAsFinished pick-any, identical to both landed copies. SetMainAnim and GetAllCombinationAnims, one object in both PDBs, become one unit (Option S, owner 0x0070D580). Leaves unchanged, no header edit. Built at 11851dc076.`

**One more expected move, added before landing (2026-12-22).** 0066c3f0 split_unknown -> agree_std: B_STRONG_3 is before this kit in the queue, so this kit lands second and takes the move.
