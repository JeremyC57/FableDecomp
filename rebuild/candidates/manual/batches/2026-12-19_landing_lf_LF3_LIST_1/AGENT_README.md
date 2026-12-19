# LF3_LIST_1: Five STLport list destructors define the spellings their landed callers bind instead of the shared SortTreeRecursively stand-in

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF3_LIST_1.tsv`, `logs/edits.patch`). Built at 5c4aff3939. Gated at 5c4aff3939: `KIT_LF3_LIST_1_GATES_PASS` (`logs/land_check.log`).

**Rows (5).** 0x0090B7D0 `??1?$list@PAUDatagrammPacket@LHNetworkLib@@V?$allocator@PAUDatagrammPacket@LHNetworkLib@@@std@@@std@@QAE@XZ` (was `?SortTreeRecursively_00436900@@YIXPAUTreeList@@@Z`), 0x00936910 `??1?$list@PAVCThingDeadCreature@@V?$allocator@PAVCThingDeadCreature@@@std@@@std@@QAE@XZ` (was `?SortTreeRecursively_00436900@@YIXPAUTreeList@@@Z`), 0x009C6730 `??1?$list@VCPendingWrite@CFileInstaller@@V?$allocator@VCPendingWrite@CFileInstaller@@@std@@@std@@QAE@XZ` (was `?SortTreeRecursively_00436900@@YIXPAUTreeList@@@Z`), 0x009C67D0 `??1?$list@PAVCActiveRead@CFileInstaller@@V?$allocator@PAVCActiveRead@CFileInstaller@@@std@@@std@@QAE@XZ` (was `?SortTreeRecursively_00436900@@YIXPAUTreeList@@@Z`), 0x00A16CB0 `??1?$list@U?$pair@JPBVCNavigatorBase@@@std@@V?$allocator@U?$pair@JPBVCNavigatorBase@@@std@@@2@@std@@QAE@XZ` (was `?SortTreeRecursively_00436900@@YIXPAUTreeList@@@Z`).

**Headers.** No header change (stlport/fable_containers.h opt-ins FABLE_RETAIL_STLP_LIST + FABLE_RETAIL_STLP_LIST_DTOR_IN_LIST; engine/CFileInstaller.h for the nested element types).

**Rows.** Each is the explicit instantiation `template std::list<T, std::allocator<T> >::~list();` on the shared header, clear inlined (node loop with free 0x00BFEA14) then the header node freed; all five RELOCATION_MATCH. Elements: LHNetworkLib::DatagrammPacket*, CThingDeadCreature*, CFileInstaller::CPendingWrite (by value, trivial dtor), CFileInstaller::CActiveRead*, std::pair<long, const CNavigatorBase*>.
**Names.** All five spellings are in FableWin.pdb only (one PDB set, used as proven per main's ruling); no descriptive line.
**Ownership.** Private hport/reserved copy refuses only Codex and in-flight addresses (link_first ownership, main 2026-12-19).

**Link items cleared (5).** 0x0090B7D0, 0x00936910, 0x009C6730, 0x009C67D0 and 0x00A16CB0 stop defining the shared stand-in `?SortTreeRecursively_00436900@@YIXPAUTreeList@@@Z` (55 rows, a strong duplicate, group 1) and define the list destructor spellings their landed callers 0x0090AA40 / 0x00936C70 / 0x009C6DE0 / 0x00A175A0 bind.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (5).** 0090b7d0 split_fixable -> agree_pdb; 00936910 split_fixable -> agree_pdb; 009c6730 split_fixable -> agree_pdb; 009c67d0 split_fixable -> agree_pdb; 00a16cb0 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: Five STLport list destructors define the spellings their landed callers bind instead of the shared SortTreeRecursively stand-in, 5 rows, 5 tracker moves (LF3 kit LF3_LIST_1)`
- Body: `Link-first group 1: five byte-identical STLport list destructors (0x0090B7D0, 0x00936910, 0x009C6730, 0x009C67D0, 0x00A16CB0) defined the shared ?SortTreeRecursively_00436900@@YIXPAUTreeList@@@Z; they now define the std::list<T>::~list spellings (FableWin.pdb) their landed callers bind. Built at 5c4aff3939: 5 tracker moves expected (EXPECTED_MOVES.tsv).`
