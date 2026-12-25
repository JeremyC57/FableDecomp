# Step 6 calls a class table ambiguous because of chance bytes in the code (proposal to A)

`vtgate2.py` `_retail_vft` looks for the four bytes of a class's locator address anywhere in Fable.exe and takes every place as a class table. A class table stands on a multiple of four and outside .text. `vtgate2.patch` asks for both.

`coltest.py` (needs `FABLE_EXE`) tries the rule on all 2,534 classes of Fable.exe that have a main locator: classes with one table 2,524 before, 2,528 after; with several 5 before, 1 after; with none 5 before and after. The four that change: `NCreatureMode::CModeSitChair` (0x01267B74 stays, eight places in .text go), `NCameraModes::CZTargetNew::CZTargetNewInit`, `CEnginePrimitiveRenderUtil`, `CAIStateGroup_SeekEnemy`. No class loses its table.

Found by builder CB2: the thin row 0x0073FF40 stopped in C_MODETAB_2, although its table is right.
