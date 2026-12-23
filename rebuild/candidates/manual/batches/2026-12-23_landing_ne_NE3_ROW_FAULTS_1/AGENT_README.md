# NE3_ROW_FAULTS_1: five rows whose text or exception type differed from retail

Built at 948e25d848 with `respell_batch.py prep / build --headers` (hand row edits: `logs/edits.patch`). The rows are the first part of `link_first/ROW_FAULTS.tsv`.

**Problem.** The function bytes of these rows were right, but a relocated field led to a wrong text or a wrong type record. The leaf compare masks such fields, so the rows graded as matching. The function bytes do not change in this kit.

| Row | Place | Before | Now, as in Fable.exe |
|---|---|---|---|
| 0x004804DE CTCInGameMenu::OpenInGameMenuPC | 0x004810EB | "PC_RING_PIC_DRAW_FROM_VIEWPORT" | "PC_RING_PIC_SAVE_VIEWPORT" (0x01236F1C) |
| 0x0047EEE4 CTCInGameMenu::ConstructSaveGameFileDescription | 0x0047EF11 | L"." | L".hs" (0x01236A74) |
| 0x0047EEE4, both labels (one load serves both) | 0x0047EFC2 | L":" | L": " (0x01236A50) |
| 0x009944A0 CBufferedFileDataOutputStream constructor | 0x009944AC | "CBufferedFileDataOutputStream" | CR LF (0x012397F8) |
| 0x0099A6A0 CDiskFileWin32::Open | 0x0099A72E, 0x0099A84B | struct CBBBFileException, struct CExceptionBase | class CBBBFileException, class CExceptionBase (throw info 0x01369380) |
| 0x00CB09A0 WaitDispatchingMessages | 0x00CB0B5D | L"AXWaitDispatchingMessages" | L"AMUnblock" (0x012BFA68) |

**Proof.** row_data.py (now gate step 4d) gives exit 0 for all five new objects. On the HEAD object of 0x0047EEE4 it gives the two differences of the list. `logs/pairs.log` compares every relocation of the five functions, HEAD object against new object: only the places of the table changed.

**0x004804DE.** The file named two components for the picture of a save game. In Fable.exe both places load the same text, 0x01236F1C.

**0x009944A0.** FileSize is read with `call [eax+1Ch]`, slot 7 of the file's class table. That slot is GetPosition, not GetLength as the row said: in the class table 0x0122D06C of CDiskFileWin32 slot 7 holds 0x0099ABD0, the landed row `?GetPosition@CDiskFileWin32@@UBEJXZ` (a name of Ego_r and FableWin), and slot 9 holds 0x00401670, `?GetLength@CDiskFileWin32@@UBEJXZ`. engine/CAFile.h has the same order.
The row keeps its landed name and its local class models. Ego_r and FableWin spell the constructor `??0CBufferedFileDataOutputStream@@QAE@AAVCAFile@@J@Z`, with a reference, but the landed row 0x009971E0 defines an empty stand-in constructor under that very name, so the two would clash in the link. Both are cured together when the bodies move into the unit of 0x00993B50 (lib_data_stream), a later kit.

**0x0099A6A0.** The local models of the strings, CAFile, CDiskFileWin32 and the exception are gone; the row uses engine/CDiskFileWin32.h, engine/CAFile.h and engine/CBBBFileException.h. The thrown values 1 and 2 are BAD_PARAMETERS and FILE_NOT_FOUND of the shared enum. New opt-in FABLE_RETAIL_CAFILE_DISKFILE_OPEN in engine/CAFile.h declares two functions of CAFile with their PDB names.

**Tests.** The old tests held a copy of the row with the same wrong text. The tests of 0x009944A0, 0x0099A6A0 and 0x00CB09A0 now include the row's source and run it with stand-ins for its callees. 54 wrong bodies were tried against them, the earlier faults among them, and none passes (logs/mutants.log; one of them never ends). The two menu rows would need several dozen stand-ins. The test of 0x0047EEE4 stays a model of the row, with the right texts; the test of 0x004804DE does not cover the picture and is unchanged. For these two the proof of the texts is row_data.py.

**Tracker.** No moves.

## Landing
- Queue subject: `land: five rows use retail's texts and exception class, among them the save picture of the in-game menu (NE3_ROW_FAULTS_1)`
- Body: `0x004804DE asks for PC_RING_PIC_SAVE_VIEWPORT, 0x0047EEE4 looks for the .hs file and writes a blank after its colons, 0x009944A0 ends lines with CR LF, 0x0099A6A0 throws the class CBBBFileException and 0x00CB09A0 registers AMUnblock. The function bytes are unchanged; three tests run the rows' own code.`
