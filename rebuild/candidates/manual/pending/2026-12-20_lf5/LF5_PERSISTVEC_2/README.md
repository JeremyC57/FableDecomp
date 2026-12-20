# LF5_PERSISTVEC_2: Five more CPersistContext transferable-vector vftable slots define their PDB template spellings instead of the shared Resize / TransferIn / TransferOut stand-ins

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF5_PERSISTVEC_2.tsv`, `logs/edits.patch`). Built at 09835f3a6f. Gated at 09835f3a6f: `KIT_LF5_PERSISTVEC_2_GATES_PASS` (`logs/land_check.log`).

**Rows (5).** 0x0049B860 `?Resize@?$CPersistContext_TransferableVector@VCCharString@@@@EAEXJ@Z` (was `?Resize@CPersistContext_TransferableVector@@UAEXK@Z`), 0x005C0E41 `?TransferOut@?$CPersistContext_TransferableVector@VCItem@NInventory@@@@EAEXAAVCPersistContext@@AAVCCharString@@J@Z` (was `?TransferOut@CPersistContext_TransferableVector@@UAEXPAVCPersistContext@@PAVCCharString@@J@Z`), 0x005C20D8 `?TransferIn@?$CPersistContext_TransferableVector@VCItem@NInventory@@@@EAEXAAVCPersistContext@@AAVCStringParser@@J@Z` (was `?TransferIn@CPersistContext_TransferableVector@@UAEXPAVCPersistContext@@PAVCStringParser@@J@Z`), 0x00614000 `?TransferOut@?$CPersistContext_TransferableVector@VCUIMiniMapMarker@CTCInventoryMap@@@@EAEXAAVCPersistContext@@AAVCCharString@@J@Z` (was `?TransferOut@?$CPersistTraits@UCUIMiniMapMarker@@@@QAEXPAVCPersistContext@@PAVCCharString@@PAUCUIMiniMapMarker@@@Z`), 0x006D4AA0 `?Resize@?$CPersistContext_TransferableVector@U?$pair@VCCharString@@J@std@@@@EAEXJ@Z` (was `?Resize@CPersistContext_TransferableVector@@UAEXK@Z`).

**Headers.** Guarded add-only opt-ins: engine/CPersistTraits.h FABLE_RETAIL_CPERSISTTRAITS_PAIR_CCHARSTRING_LONG (the explicit CPersistTraits<std::pair<CCharString,long> > with DefaultVal("", 0), FableWin ??0 of that traits class; reader / writer declared only) and engine/NInventory_CTCInventoryBase.h FABLE_RETAIL_NINVENTORY_CITEM_DEFAULT_CTOR (FableWin ??0CItem@NInventory@@QAE@XZ, inline). No layout change. Independent of LF5_PERSISTVEC_1. Explicit instantiations from shared headers: not a rule 3 home change.

**Rows.** CPersistContext_TransferableVector<T> overrides (engine/CPersistContext_TransferableVector.h), template member definitions plus explicit instantiations, T from the retail vftable the address sits in: Resize (slot 1) for T = CCharString 0x0049B860 and std::pair<CCharString, long> 0x006D4AA0 (resize from a CPersistTraits<T> local's DefaultVal; STLport erase 0x0043336A / 0x006D44F0 out of line, _M_fill_insert declared); TransferOut (slot 2) for NInventory::CItem 0x005C0E41 and CTCInventoryMap::CUIMiniMapMarker 0x00614000; TransferIn (slot 3) for NInventory::CItem 0x005C20D8. All five RELOCATION_MATCH.
**Callees.** Each callee binding resolves: the traits reader / writer rows 0x005C0E81 / 0x005C2118 / 0x00614080 and the STLport rows already define the PDB spellings (HAND_ADD, 1 line: 0x00614080).
**Held (kits/HELD_PERSISTVEC_3).** 0x0057F754 / 0x00580159 (CHeroMarriageInfo), 0x006D3810 / 0x006D4180 (pair<CCharString,long>), 0x0074CDA0 / 0x0074CDD0 (CDefIndex), 0x006C9DE0 / 0x007B5310 (Resize) are RELOCATION_MATCH too, but their callee rows (traits 0x0057F78F, 0x00580194, 0x006D3880, 0x006D41F0, 0x00A3E0D0, 0x00A3E180; vector erase 0x006C7FE0, 0x007B48E0) still define made-up spellings on local models. Landing those rows first would leave unresolved externals, so the callees must be respelt onto engine/CPersistTraits.h / std::vector in the same kit.
**Ownership.** link_first ownership; only codex and in-flight addresses are refused. LF5 (merged LF1 / LF3 collision queue).

**Link items cleared (5).** all five are group-1 collisions (C_strong, C_shared_spelling_head) on the shared stand-ins ?Resize@ / ?TransferOut@ / ?TransferIn@CPersistContext_TransferableVector@@...; each defines its own PDB spelling, the one its vftable slot names. The stand-ins keep their held definers.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (6).** 0049b860 standin -> agree_pdb; 005c0e41 standin -> agree_pdb; 005c20d8 standin -> agree_pdb; 00614000 standin -> agree_pdb; 00614080 split_fixable -> agree_pdb; 006d4aa0 standin -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: Five more CPersistContext transferable-vector vftable slots define their PDB template spellings instead of the shared Resize / TransferIn / TransferOut stand-ins, 5 rows, 6 tracker moves (LF3 kit LF5_PERSISTVEC_2)`
- Body: `Five CPersistContext transferable-vector vftable slots (two Resize, two TransferOut, one TransferIn) take their PDB template spellings as explicit instantiations from the shared headers. Built at 09835f3a6f: 6 tracker moves expected (EXPECTED_MOVES.tsv).`
