SW='with switches that exist already, or those of item 1'
SOURCE='reader R3 and the parts of R2 that need a header (sheets R3 and R2)'
HEADERS='Nine shared headers change, all add-only and off by default, and two are new (table below).'
TITLE='NROWS landed rows take their PDB names through add-only header edits'
PROBLEM='Three homes and their callers had stand-in or wrong names: `CDataInputStream::ReadWithChunking`, the free function `CallWithSelf` and `CDisplayViewManager::SetView` with a made-up view type. Two card games had a base class of their own, so their class tables were not those of Fable.exe.'
ITEMS=['''**The headers.** Each edit adds declarations below a new switch. No text that exists changes, and no unit outside the kit sets a new switch.

| Header | New switches | Rows |
|---|---|---|
| engine/CDisplayViewManager.h | `FABLE_RETAIL_CDISPLAYVIEWMANAGER_SETVIEW` | 0x00640050 0x00487CF0 0x00633D80 0x00633F10 0x00633FF0 |
| engine/CPlayer.h | `FABLE_RETAIL_CPLAYER_SETCONTROLLEDCREATURE`, `FABLE_RETAIL_CPLAYER_INITCHARACTERAS` | 0x00487CF0 0x0048A070 |
| engine/CDataOutputStream.h | `FABLE_RETAIL_CDATAOUTPUTSTREAM_WRITEMATRIX3X4`, `FABLE_RETAIL_CDATAOUTPUTSTREAM_COPYFROM` | 0x00AB9CB0 0x00AB9EA0 0x00996970 0x009D4AB0 |
| engine/CTCTavernGameCardBase.h | `FABLE_RETAIL_CTCTAVERNGAMECARDBASE_CTOR` | 0x007D5AD0 0x007D5F10 0x007D7520 0x007D79A0 |
| engine/CTCTavernGameCardPairs.h | `FABLE_RETAIL_CTCTAVERNGAMECARDPAIRS_CTOR` | 0x007D7520 0x007D79A0 |
| engine/CDefinitionManager.h | `FABLE_RETAIL_CDEFINITIONMANAGER_CLASSINFO_PUBLIC` | 0x009B77B0 0x009B91F0 0x009B9490 |
| engine/NTCScriptedControl_CActionTalkBase.h | `FABLE_RETAIL_CACTIONTALKBASE_GLOBALUSECAMERATAGS` | 0x0088E500 |
| engine/CDateAndTime.h | `FABLE_RETAIL_CDATEANDTIME_FIELDS_CTOR` | 0x00995770 |
| engine/CTCTavernGameCardSorting.h (new file) | none | 0x007D5AD0 0x007D5F10 |
| engine/CTCCameraPointGeneralCase.h | `FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_CTOR` | 0x0075CC60 0x0075F290 |
| engine/CTCCameraPointScripted.h (new file) | none | 0x0075CC60 0x0075F290 |''',
'**0x009964E0 is `CDataInputStream::CopyTo(CDataOutputStream&, unsigned long)`** (Ego_r.pdb 0x00AFE620, FableWin.pdb 0x030824F0). The name at HEAD was `ReadWithChunking`. The buffer is a `std::vector<unsigned char>` now. Its callers 0x00996BE0, 0x009CD330, 0x00ADFDC0 and 0x00AE3C30 have the right name already; 0x00996970 is in the kit.',
'''**Three more readers of the stream had the same made-up class `CDataInputStreamReader` in their names.** They are members of `CDataInputStream` and use the class and the inline `Read` of engine/CDataInputStream.h now:

| Row | Name now | Ego_r.pdb | FableWin.pdb |
|---|---|---|---|
| 0x00994C80 | `CCharString ReadNullTerminatedString()`, public virtual | 0x00AFCD20 | 0x03081CA0 |
| 0x009950F0 | `C3DVector Read3DVector()`, public | 0x00AFD0E0 | 0x03082280 |
| 0x00995770 | `CDateAndTime ReadDateAndTime()`, public | 0x00AFD6B0 | 0x03082430 |

The landed callers have the right names already, 0x00A60D40 for the first and the third. The row 0x00456903, which had called the second by a stand-in name, came with the kit C_R3PLAIN_1. 0x00A2F2D0 names it as a member of the derived `CMemoryDataInputStream`; the kit C_USENAMES_2 corrects that.''',
'''**0x005DBDA0 is `CAnimComponentCombatFlourishTargetOffset::TransferBinaryIn`**, public virtual (Ego_r.pdb 0x0063B690), in place of a member of a helper class `.._Methods`. It and 0x00800B90 call `CDataInputStream::Read2DVector` 0x00995030 by the name of its home.''',
'**0x00996970 is `CDataOutputStream::CopyFrom(CDataInputStream&, unsigned long)`** (Ego_r.pdb 0x00AFEAC0, FableWin.pdb 0x03083640). At HEAD it was a free function `CallWithSelf`. The only caller 0x009D4AB0 is in the kit.',
'**0x00640050 `CDisplayViewManager::SetView` takes a `NDisplayView::CViewBase*`** (Ego_r.pdb 0x006793F0, FableWin.pdb 0x0220EF40). All four callers are in the kit.',
'**0x00487CF0 `SetControlledCreature` and 0x0048A070 `InitCharacterAs`** use the shared class `CPlayer`. The callers of 0x0048A070, 0x00449B20 and 0x00449D90, have the right name already.',
'**The constructors 0x007D5AD0 and 0x007D7520 use the shared classes of the card games.** Their tables 0x0126F5B4 and 0x0126F6FC now name the function that Fable.exe holds in each slot. COPYLINE',
'**Three deleting destructors**, 0x007D5F10, 0x007D79A0 and 0x008F2AC0, become thin rows of the units that store the class table: 0x007D5AD0, 0x007D7520 and 0x008F1CD0. TESTNOTE',
'**0x009B77B0, 0x009B91F0 and 0x009B9490** are three STLport algorithms over the vector of `CDefinitionManager::DefClassInfo`. The nested class `CDefClassInfo` is protected in the shared header, so the switch makes it public for a unit that instantiates an algorithm on it. The layout does not change, and no function name holds the access of a class.',
'**One flag had two names.** 0x01380C30 is `NTCScriptedControl::CActionTalkBase::GlobalUseCameraTags`, private and static (Ego_d.pdb). 0x0088E500 called it `g_movieSeqCameraFixed`, 0x00712E40 `g_UseConversationCameraTags`. 0x0088E500 sets it through `SetGlobalUseCameraTags(bool)` (FableWin.pdb 0x02A8AA80), which Fable.exe has inline.',
'**0x0075CC60, the constructor of `CTCCameraPointScripted`, uses the class of the new header.** Its table 0x01269C84 now names the function that Fable.exe holds in each of the 36 slots. **0x0075F290 is its deleting destructor** `??_GCTCCameraPointScripted`; at HEAD it was a free function `CTCCameraPointScripted_scalar_deleting_destructor`. It becomes a thin row of the constructor\'s unit. Its test stays as it was: it checks a model of its own.',
'**0x00AB9CB0 and 0x00AB9EA0** use the shared retail classes of the mesh chunks and name the base function 0x00AA78C0 `CChunkedFileSuperChunk::WriteToFile` and `WriteMatrix3x4` 0x00994070 (Ego_r.pdb 0x00AFC190, FableWin.pdb 0x030832D0).']
DIRECTION='No old name is in a PDB where the new one is not.'
SIGS='Of the own names, only those of the three STLport algorithms stand in no PDB, and no PDB has a function of their name and class.'
OPEN='Nothing in the rows of this kit.'
SUBJECT='NROWS rows take their PDB names through add-only header switches'
BODY='The two stream copy functions, SetView of the display view manager and two functions of CPlayer take the names of the PDBs together with their callers. Two card games use the shared base class, so their class tables name the functions of Fable.exe. The scripted camera point does so too. Nine shared headers get declarations below new switches and two headers are new; nothing else in them changes.'
HEADERS+=' The size checks of engine/NTCScriptedControl_CActionTalkBase.h keep their old numbers (`FABLE_STATIC_ASSERT_AT`), so no other source sees another text.'
