# LOGBOOKCATEGORY_BINARYIN: binary load of vector<CHeroLogBook::CHeroLogBookEntry::ECategory>

## Names
- 006148a0 (right at HEAD). Right at HEAD (CPersistTraits<ECategory>::TransferBinaryIn). Its caller 00619620 is typed <long>.
- 00619620 ??$GFSerialiseVectorBinaryIn@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$allocator@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@@std@@@std@@@Z. FableWin.pdb. The vector resize it calls, 00619000, is landed under ECategory.
- 00619890 ??$TransferVector@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@@CPersistContext@@QAEXPBDAAV?$vector@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$allocator@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@@std@@@std@@@Z. Ego_r.pdb and FableWin.pdb; landed 00606300 binds it (LogBookCategory).

## Rows to edit (2; symbols and opt-ins: rows.tsv)
- 00619620 (draft, NOT compiled: /opt/fable_lane/sr/sheets/LOGBOOKCATEGORY_BINARYIN/src/00619620.cpp): the element is ECategory; std::vector and CPersistTraits names; new self.
- 00619890 (draft, NOT compiled: /opt/fable_lane/sr/sheets/LOGBOOKCATEGORY_BINARYIN/src/00619890.cpp): the nested enum, std::vector and the PDB helper names; new self.

## Settled: do not decide again
- The PDB symbol of 006148a0 returns the value (Ego/FableWin form); the retail function takes the reference: `ret 8`. Leave its self.

## Read or inferred
- Read: all three rows, the callees' selves, both PDB names.

STATUS: READY TO TRY (compile both callers)
