# NE3_ROW_FAULTS_2: the rest of the rows whose texts, exception types, constants or class table differed from retail

Built at aa04e88a36 with `respell_batch.py prep / build --headers` (hand row edits: `logs/edits.patch`). Second part of `link_first/ROW_FAULTS.tsv`, with 0x005DA680 and 0x004FAC70.

**Effect on the game: none known.** The exception types would matter to a `catch` of CGenericException, CChunkedFileException or CExceptionBase, and no landed row has one. The two constants stand for length codes that are invalid in both spellings. The two texts are messages for developers. The tables of 0x00558540 are not used by the linked exe (LINK_TABLES_NOW.tsv).

| Row | Before | Now, as in Fable.exe |
|---|---|---|
| 0x009BFB30 CDisplayManager::ResetDevice | struct CD3DFailure | class CGenericException : CExceptionBase (throw info 0x013692F8) |
| 0x009C0E50 CDisplayManager::Init | struct CCreateDeviceFailed | the same |
| 0x00A44740, 0x00A447D0 CSuspendableProcessMicrothread, constructor and Restart | struct CFibreException | the same |
| 0x009E90C0 CMemoryFile::SetPosition, 0x00A5B020 CCachedFile::SetPosition, 0x00A5B370 CCachedFile::Read | CBBBFileException without a base | class CBBBFileException : CExceptionBase (0x01369380) |
| 0x00AA79C0 CChunkedFileLoader::LoadChunkedFile | struct CChunkedFileException | class CChunkedFileException : CExceptionBase (0x01369548) |
| 0x00C064D0 inflate_table | lext[29], lext[30] = 201, 196 | 76, 66, as in inftrees.c of zlib 1.2.1 |
| 0x00C0E0F0 CString::Right | "Null object pointer" | "m_pchData != NULL" and a line feed (0x012B1EC0) |
| 0x00C48860 the mailbox's take | "MESSAGE TEXT" | "the queue is out of step with the mailbox handler" (0x012B3020) |
| 0x00558540 CKeyRedefiner constructor | tables with one slot, made-up bases | tables for the bases of the type information, 151 and 8 slots |

**Proof.** The function bytes do not change. rowdata.py (gate step 4d) gives exit 0 for all rows; `logs/pairs.log` compares every relocation of the functions, HEAD object against new object, with the address retail has there.

**0x00558540** stands on engine/NUISystem_CKeyRedefiner.h. The type information of Fable.exe has CUIInterface at +0, CObserver at +4 and CActionParam at +0x18; the row called them CComponentRoot, CGuiControl and CHoverable. The new opt-in FABLE_RETAIL_CKEYREDEFINER_OVERRIDES declares the eight functions in which the class tables differ from CClickable's, all with the names of their landed rows. All 151 slots of the table 0x0124ADBC now agree with retail.

**0x0055AD30** NUISystem::CClickable::OnRightUnclicked and **0x0055AF30** NUISystem::CClickable::OnDeactivate stood under stand-in names in slots 149 and 141 of that table. Both use engine/NUISystem_CClickable.h now and have their PDB names (Ego_r 0x005D4180 and 0x005D4370, FableWin 0x022B9CA0 and 0x022BA360). They are reached only through class tables, so no caller changes. 0x0055AF30 now calls CHoverable::OnDeactivate 0x0055BDE0 by its landed name.

**0x004FAC70** is `CGenericException::CGenericException(const char*)` (Ego_r 0x004CE660, FableWin 0x01C7D290). Only two calls in Fable.exe reach it, 0x00A44794 and 0x00A44818, in the two rows of the micro thread. In Ego_r it follows C2DBoxI::ContainsPoint and Overlapping, as in retail (0x004FAB10, 0x004FAB40). The row includes the shared header and makes the object emit its inline constructor. The label CFourierAnalysis came from a function with the same bytes.

**0x005DA680** CTCWeapon::IncrementNumThingsKilled uses the shared classes, has its PDB name and no `__declspec(dllexport)` any more, so it no longer asks for an export of the exe.

**CChunkedFileException** is new in engine/CChunkedFileLoader.h (opt-in). FableWin has only the constructor with a text; retail's three throw sites show no text, so the class has an empty default constructor, like CWaveFileException.

**Tests.** The tests of eleven rows now include the row's source and run it. 88 wrong bodies were tried against them, the earlier faults among them, and none passes (logs/mutants.log). The test of 0x00AA79C0 links the row's object and also checks the thrown class now. The tests of 0x009BFB30, 0x009C0E50 and 0x00558540 stay models of the row, and that of 0x004FAC70 checks the constructor of the shared header.

**Tracker.** Nine moves: 0x0055AD30 and 0x0055AF30 standin to agree_pdb, 0x0055BDE0 split_fixable to agree_pdb, 0x00C102B0 standin to agree_unverified (see below), 0x005DA680 split_fixable to agree_pdb, 0x004FAC70 split_unknown to agree_pdb, the throw records 0x013692F8 and 0x01369380 split_unknown to agree_unverified, 0x01369548 agree_descriptive to agree_unverified. A throw record has no name of its own in a PDB; its class names stand in Fable.exe. The descriptive line of 0x01369548 named a struct without base and goes.

**0x00C102B0** is not in this kit, and its move is no progress. It is another function, in libpk's address range, landed under the same stand-in name `?OnRightUnclicked@CClickable@@QAEXXZ` that 0x0055AD30 had. The tracker counted it as a stand-in only because two addresses shared the name. The name is still wrong there and needs a repair of its own (row and the funclets 0x01211343, 0x0121134B).

**0x00C064D0** changes only two constants. Its line in logs/HAND.tsv maps `lext` to itself, so that the builder takes the row; every check ran on it.

## Landing
- Queue subject: `land: sixteen rows use retail's exception classes, texts, constants and names (NE3_ROW_FAULTS_2)`
- Body: `The display manager, the micro thread, the memory and cached files and the chunked file loader throw retail's exception classes; inflate_table has zlib 1.2.1's constants; the key redefiner's constructor stands on the shared class; 0x005DA680 is no export any more; 0x004FAC70 and two functions of CClickable get their PDB names.`
