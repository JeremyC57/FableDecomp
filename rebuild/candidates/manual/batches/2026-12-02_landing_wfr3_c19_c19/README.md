# wfr3 landing (2026-12-02): closure pool C19, 1 binder row, 3 naming moves

Hand-back: `pending/2026-12-01_wfr3_handback/C19/` (30 units: 1 ported, 2 header_lane, 27 held; VERDICTS one reason each). Ruling C19-R1 is in COORDINATOR_RULING.md there and in `naming/briefs/BRIEF_NF_BATCH.md`.

## Row

0x00581404 `GFSerialiseVectorBinaryIn<CHeroMarriageInfo>` (u5): the row-local CMemoryDataInputStreamReader adapter, allocator-less vector and local CPersistTraits template are gone. It is the landed 0x00475DFA recipe: the shared FABLE_RETAIL_GFSERIALISEVECTORBINARYIN body of engine/CPersistTraits.h over engine/CMemoryDataInputStream.h, stlport/fable_containers.h (FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL) and engine/CHeroMarriageInfo.h, plus one explicit instantiation; size-TU pragmas after the includes (F519-3). Its self and both callees take their PDB spellings (Ego_r / FableWin).

Gates: lander 1 landed; tracker exactly the 3 expected moves; pk 0 NEQ; witness 1 of 1, control 2 of 2. Purity genuine. No header edit.

## Moves

split_fixable -> agree_pdb: 0x0057F9E9 `CPersistTraits<CHeroMarriageInfo>::TransferBinaryIn`, 0x00581284 `vector<CHeroMarriageInfo>::resize`, 0x00581404. agree_pdb is now 32,994. T3 nf374 line 2844 closed.

## Ruling C19-R1: yes

T3 nf300 line 476 lists the CPersistTraits family as "all-or-nothing". That guards edits to the shared template shape; a binder port on the existing shared body with no header edit, closing its member fully and opening no split, may land alone. Line 476 stays open for the other 14 members.
