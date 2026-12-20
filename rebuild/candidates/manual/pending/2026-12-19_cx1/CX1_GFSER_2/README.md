# CX1_GFSER_2: CPersistContext::TransferVector<CDefIndex> defines its PDB name on the shared STLport vector, and CTCCreatureGenerator::OnSerialise calls it by that name

CX1 link-first hand kit (group 1, collisions: the follow-up of CX1_GFSER_1's ruled LEFT line (coordinator approval 2026-12-19)). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/CX1_GFSER_2.tsv`, `logs/edits.patch`). Built at 773be97ada. Gated at 773be97ada: `KIT_CX1_GFSER_2_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x0074DE50 `??$TransferVector@VCDefIndex@@@CPersistContext@@QAEXPBDAAV?$vector@VCDefIndex@@V?$allocator@VCDefIndex@@@std@@@std@@@Z` (was `??0?$CPersistContext_TransferableVector@VCDefIndex@@@@QAE@AAU?$vector@VCDefIndex@@@@@Z`), 0x004E89C5 `??$GFSerialiseVectorBinaryOut@VCDefIndex@@@@YIXAAVCDataOutputStream@@AAV?$vector@VCDefIndex@@V?$allocator@VCDefIndex@@@std@@@std@@@Z` (was `?`).

**Headers.** No header change. 0x0074DE50 moves from a row-local `vector<T>` model onto std::vector from stlport/fable_containers.h and engine/CDefIndex.h; 0x0074B900 types CreatureFamilies (CArray<CDefIndex>, a std::vector<CDefIndex>, +0x0C) as that vector.

**Binders.** 0x0074B900 CTCCreatureGenerator::OnSerialise calls TransferVector<CDefIndex> (was a ??$Transfer@UCDefIndexArray@@... stand-in). Inside 0x0074DE50 every callee takes the std::vector spelling: GFSerialiseVectorBinaryOut<CDefIndex> 0x004E89C5 (clears CX1_GFSER_1's ruled LEFT line), GFSerialiseVectorBinaryIn<CDefIndex> 0x004E89F7 (FableWin.pdb ??$GFSerialiseVectorBinaryIn@VCDefIndex@@...; the unlanded row the address-order run of CX1_GFSER_1 places there; HAND line), and std::vector<CDefIndex>::clear 0x0074D5D0 (its landed self; out of line in this module through an explicit specialisation declaration, HAND line).
**Names.** PDB names: TransferVector<CDefIndex> in Ego_r.pdb and FableWin.pdb; GFSerialiseVectorBinaryIn / Out<CDefIndex> in FableWin.pdb (one PDB, used as proven). No descriptive_names line.

**Link items cleared (2).** 0x0074DE50 (its self and its binder's stand-in disagreed) and 0x004E89C5 (CX1_GFSER_1's ruled binder 0x0074DE50 now calls the defined spelling).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (3).** 004e89c5 split_fixable -> agree_pdb; 0074d5d0 split_fixable -> agree_pdb; 0074de50 split_unknown -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CPersistContext::TransferVector<CDefIndex> defines its PDB name on the shared STLport vector, and CTCCreatureGenerator::OnSerialise calls it by that name, 2 rows, 3 tracker moves (CX1 kit CX1_GFSER_2)`
- Body: `CPersistContext::TransferVector<CDefIndex> (0x0074DE50; Ego_r.pdb and FableWin.pdb) now defines its PDB name on the shared STLport vector instead of a row-local vector stand-in, its callees take their std::vector spellings (GFSerialiseVectorBinaryOut<CDefIndex> 0x004E89C5, GFSerialiseVectorBinaryIn<CDefIndex> 0x004E89F7, vector<CDefIndex>::clear 0x0074D5D0), and CTCCreatureGenerator::OnSerialise calls it by that name. Built at 773be97ada: 3 moves expected (split_fixable -> agree_pdb, split_unknown -> agree_pdb).`
