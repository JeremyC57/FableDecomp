# C_NSOUND_3: the sound system, its events and its Ogg stream stand on shared classes

Account C kit (second builder machine). 66 changed rows, 14 shared headers (0 new), no new row. Built with `respell_batch.py prep / build` at BASESHA, gated at GATEDSHA. It stands on C_NSOUND_2: its texts of `CInstanceManager.h`, 0x00C4B270 and 0x00C4B300 are the base here.

**On top: what needs reading**

- **All names of libpk's own classes are descriptive.** libpk has no symbols in Ego_r.pdb, FableWin.pdb or Ego_d.pdb (a raw search of the three files for twenty class names of this kit finds none), and no RTTI. The names of the slots that implement `LHA::CSystem`, `LHA::CEngine` and `LHA::CMusicSystem` are those of the PDBs. Every new name has its line with its reason in `DESCRIPTIVE.tsv`.
- **Names of the game leave the sound library:** `CCreatureActionHeroJump_00c08a80`, `CActionSummonerLightning_00c14dd0`, `CAnimateThing_00c15b00`, `CTCHero_00c12270`, `CWeaponDrawState`, `CTCTavernGame` and `CTCInventory` were labels of functions with the same bytes. 0x00C10E50 and 0x00C10F40 still have such names; they are work of C_NSOUND_4.
- **Three names go beyond the prepared list, because the prepared ones did not say what the functions do.** Read in Fable.exe: 0x00C2D2D0 calls `FadeOutAll` with 0 and then the pass that ends the idle streams; 0x00C15AA0 hands on to it, 0x00C08A80 to 0x00C15AA0, and `~CSoundSystem` 0x00C09380 calls 0x00C08A80 first and 0x00C08AE0 right after it, which asks 0x00C15B00 every 100 ms until it says "finished".
  - 0x00C08A80 is `CSoundSystem::StopMusic` (was `FrameUpdate`), 0x00C08AE0 `CSoundSystem::WaitForMusic` (was `WaitForSprite`; the object at +0x60 is the music player with the class table 0x012B2A74), 0x00C15AA0 `CSoundPlayer::StopAll` (prepared as `UpdateInstances`).
- **`CSoundSystemSetup` has the member names and types of `LHA::CInitialiseOptions`** (FableWin.pdb and Ego_r.pdb, 48 bytes): `GameTurnFreq` +0x10, `FileManager` +0x14, `RolloffCurve` +0x18, `DefaultMinDist` +0x1C, `DefaultMaxDist` +0x20, `DebugInterface` +0x28. Evidence in the constructor 0x00C094A0: +0x14 goes to the constructor of the forwarding file manager (0x00C095B6), +0x18 to `SetRolloffCurve` (0x00C09584), +0x1C and +0x20 to `SetDefaultRange` (0x00C0958D). The class itself keeps its name: the constructor and 0x00C096E0 have it in their own names. Taking the PDB's name there is open work.
- **`libpk/CSoundSystemOwner.h` includes nothing new and sets no switch.** The file manager is declared by name only; 0x00C09380 and 0x00C094A0, the sources that need the class, include its header themselves, and so do 0x00C08D40 and 0x00C0E600, which call `Open`. `CSBAgents`, `CSBDefaultAgents` and `CProcessor_00c09110` go out: they were stand-ins for `CForwardingFileManager` 0x00C1B950, `PKCDefaultFileManager` 0x00C1AC40 and `PKCFileManager`. No other source or test names one of these three out of this header.
- **`CBankDataOwner` goes out of `libpk/PKCAutoFile.h`.** Its only user was 0x00C17640, which had the bodies; it takes `PKCAutoDelete<CBankData>` of `libpk/PKCAutoDelete.h` now, the class whose file name stands in the trace text of 0x00C17740.
- **`HasBankSegments` 0x00C16C10 answers a `long`.** Its home said `bool`, its caller 0x00C16F00 `long`. Fable.exe decides it: the caller tests the whole word (0x00C16FE7, `test eax, eax`); with a `bool` answer it would test `al`. The home is equal to Fable.exe with `long` too, so it takes the caller's type.
- **0x00C17740 turns from strong to pick-any.** It is a member of the class template `PKCAutoDelete` now; its trace text names `libpk\PKCAutoDelete.h` line 32, and its callers 0x00C17400 and 0x00C17940 call it as a member of the template. A member of a class template needs no line in `HOME_CHANGE.tsv`.
- **`CSoundEvent::IsActive` 0x00C20840 is `const` in every branch of `CSoundEventGroup.h`.** Its landed home has the name with `const`, and so had the other branch of the header. One address, one spelling.
- **`CPhysicalPlayer::Play` 0x00C271F0 takes a `SSamplePlaybackPosition*`.** Its home said `SEventLevel*`, a second name of the same eight bytes (the fraction to start at, the loops that remain); its only caller 0x00C20A20 passes the playback position of the event, which `libpk/CVirtualPlayer.h` describes. Home and caller have one name now. The home stands on the shared classes of the event, the manager, the stream buffer and the audio format; the members of the player are in `libpk/CSoundEventGroup.h` behind a switch.
- **`CSampleHeader::GetFormat` 0x00C356F0 takes a `CAudioFormat*` and the length.** Its home said `SAudioFormatDesc*` and `void* data`. Fable.exe stores the second argument into the first word of the format (0x00C356F4, 0x00C356F8), and the only caller, 0x00C267E0, passes the size of the sample. Two casts of that caller go.
- **0x00C12300 is `CSoundEventManager::GetEventStatistics`** (was `CPanel::GetItemStatistics`). Fable.exe has no call of it and no pointer to it. The object is the event manager: 0x00C11CB0 and 0x00C12720 walk the same pool at +0x5C, and the word at +0x370 is the allocated size of the sample pool. It reads that word through the inline accessor `GetAllocatedSize`, which FableWin.pdb and Ego_d.pdb have in the engine's twin of the pool; a plain read of the member gives other bytes.
- **One cast stays in 0x00C15D50:** `(unsigned char)` on the answer of `GetCurrentInfo` 0x00C2D420. The two functions of Fable.exe do not fit one type: the caller tests `al` (0x00C15D98), the home answers with `mov eax, 1` (0x00C2D47D) and `xor eax, eax`. Tried: with `bool`, `char` or `unsigned char` as the type the home gets `mov al, 1`; with `int` and without the cast, or with `(bool)`, the caller gets `test eax, eax`. The answer is 1 or 0, so the cast loses nothing. `HasBankSegments` below is the simple case: there caller and home agree on a whole word.
- **`CSampleRef::GetSample` 0x00C25C60 is `const` behind both switches of `CSampleRef.h`,** as its landed home is; before, one of the two switches declared a second name for it.
- **`CStreamBuffer::AddUsers` 0x00C26410 and `RemoveUsers` 0x00C26480 take the event manager.** Their homes said `CPanel*`, an older name of the same class, while `libpk/CStreamBuffer.h` had the manager. The homes and their callers 0x00C20950, 0x00C209C0, 0x00C20A20, 0x00C20B50 and 0x00C20CE0 have one name now. In the same way `GetPhysicalPlayer` 0x00C10C90 answers a `CPhysicalPlayer*` and `LoadData` 0x00C1EA60 is a member of `CSample`, as the shared headers have them; 0x00C21780 is the only caller of both.
- **Rows that the order did not have:** 0x00C10C90, 0x00C1EA60, 0x00C209C0, 0x00C20A20, 0x00C20B50, 0x00C20CE0, 0x00C26410, 0x00C26480, 0x00C16C10, 0x00C271F0 and 0x00C356F0 for the names above, 0x00C08D40 and 0x00C0E600 because they open files through `CSoundSystem::Loader`, which has its real class now. Of the order's rows, 0x00C2D5E0 is finished in C_NSOUND_2 and not in this kit; 0x01213B22, its unwind row, goes with it. 0x01211E45 needs no edit, it runs along with its host.
- **`PKCTRRedblackMap::Insert` 0x00C1B720 is a thin row of `OpenFile` 0x00C1A510.** `OpenFile` gets the bytes of Fable.exe only when the compiler sees the body of `Insert`, so HEAD had the body twice, both strong. It stands once now, in the source of `OpenFile`, and the row of `Insert` includes that file, as the six rows of the bank loader 0x00C17640 do.
- **0x00C0A6B0 and 0x00C88870, two deleting destructors, are thin rows of their constructors** 0x00C094A0 and 0x00C88780, which store the class tables: 0x012B1E24 and 0x012BF1C4 have the right name in every slot now.
- **Three rows get a compiler flag: 0x00C0A6B0, 0x00C1B720 and 0x00C88870 `/EHsc`,** the flag of the sources that they include (`CATALOG_EDITS.tsv`).
- **0x00C10DD0:** the prepared text called itself, because the member function hides the free `SetRolloffCurve` 0x00C1BD80; the call is `::SetRolloffCurve`. The object at +0x64 of the system is the atmosphere system, and slot 0 is `UpdateMaps`. The forced inline helper of HEAD is not needed any more.
- **223 landed rows run along, because `CSoundSystemOwner.h`, `CSoundEventGroup.h` and `PKCAutoFile.h` change without a switch and because rows include sources of this kit.** Their code does not change. 25 of them get a new comment line and 31 a new test, where the old text named a class or function that goes; the others keep their files. Six of these tests (0x00C088D0, 0x00C08B80, 0x00C08C50, 0x00C09110, 0x00C09270, 0x00C2CAD0) do not link at HEAD: they define the library's lock under its older name `g_lock_0143bb14`. They have the name `g_soundSystemLock` now and pass. The 24 new tests of unwind rows are the tests of their parents, run on the row's own object.
- **Names that stay and had no line get one in `DESCRIPTIVE.tsv`:** `CSoundSystem::Update` 0x00C091F0, `CSoundEventManager::UpdateItems` 0x00C11CB0, `TraceEvents` 0x00C12720 and `Update` 0x00C12880, `PKCDefaultFileManager::OpenFile` 0x00C1A510, `CStreamBuffer::FinishLoading` 0x00C26090 and `CStreamLoadHandler::Process` 0x00C267E0. They are descriptive: none of them is a slot of an `LHA` class.
- **0x00C11330 `EventStop` stands on the shared classes now.** Its three stand-ins, one of them named after the game's inventory, are gone. It looks the event up with `CSoundEventSet::FindInChildThenSelf` 0x00C21E20, the name that 0x00C11520 uses. The home of 0x00C21E20 still has a stand-in class, as at HEAD; C_NR407_6 has the edit of it.
- **55 rows read shared headers that they did not read before,** each equal with them. 4 classes in 4 rows stay local although a shared header has the name; section 3 has the reason for each.
- **Clean portable C++.** No assembler, no `volatile`.
- **Used copies that differ from their home:** 0 new.

## 1. What changes, and why

**Problem.** The functions of the sound system, its events and its readers stood under stand-in classes, many with labels of the game. A link would not have joined callers and functions, and the class tables 0x012B1E24 and 0x012BF1C4 had made-up names in their slots.

**Change.** Section "On top". No function changes a byte.

## 2. Evidence

- All 289 rows, the 66 changed and the 223 that run along, are equal to Fable.exe on the built objects, every relocation target included (`logs/retail.tsv`, `logs/exe.txt`).
- `CAudioFormat()`, the default constructor behind a switch, is expanded in 0x00C267E0: 0 to the three words at +0x00, +0x04 and +0x08 (0x00C268BF, 0x00C268C3, 0x00C268C7), 1 to the channels (0x00C268CB), 0 to the codec (0x00C268D2), 44100 to the rate (0x00C268D7).
- Unwind rows of renamed parents: 28; all of them are in the kit or join it. 23 unwind rows get the present name of their parent into their first line, and 0x012133C0 gets it into its `Leaf` line.
- Gate step 6: STEP6. Checks before the gate, with the kit applied at PREBASE: STEPS
- Behaviour tests, `logs/kit_tests.log`: TESTLINE. 63 tests are new and link the object of their row; none of them links without it. The other 3 rows keep their landed tests, which pass. Each of these tests was run against copies of its program with one place of the function changed: up to eight displacements, constants or conditions spread over the function (those on the stack too), every store taken out once (those on the stack and those into the chain of exception frames), and every number of a `test` or `and`. 919 of 952 errors are caught, at least one in every row; section 3 has the other 33, each with its reason. In all of these tests the stack below the call is filled with 0x5A. In 29 rows with an exception frame every callee throws once in turn, and in 25 of them every destructor of the lock or of a text does so too; the test counts that everything that lived is destroyed once.
- Readers of the 14 headers: 1,516 rows outside the kit, listed from the include lines. For 223 of them the text after the preprocessor differs, most through `CSoundSystemOwner.h`, which changes without a switch; 90 rows include a source of this kit. Together these are 223 rows, 133 of them unwind rows; they join the kit; 25 of them get a new comment line, the sources of the others stay as they are. Each was compiled with the texts before and after: 142 objects are the same, in 79 only names change. In 0x01211D70 and 0x01211D89 one more thing changes: `ReadBankStandIn`, a helper of 0x00C16C10 that is in no row, tests a `long` in place of a `bool`; the function and its unwind pieces are the same.

## 3. Not checked, and open work

- Classes that rows keep for themselves although a shared header has the name. The shared description lacks the members that the row uses:

| Row | Class | Shared header | Why the class stays |
|---|---|---|---|
| 0x00C1A510 | PKCDefaultFileManager | libpk/PKCDefaultFileManager.h | The shared layout has the words from +4 to +0x83 as one block without names; this function uses the lock at +4, the map at +0x20 and the next key at +0x80. |
| 0x00C1AC40 | PKCDefaultFileManager | libpk/PKCDefaultFileManager.h | The same block without names; this constructor builds the lock +4, the allocator +0x1C, the map +0x20, the queue +0x44, the semaphore +0x78 and the thread +0x7C in it. |
| 0x00C4B270 | PKCBufferedReader | libpk/PKCBufferedReader.h | The shared layout has the words before +0x48 as one block without names and no class table; this destructor stores the table 0x012B8458, frees the blocks at +4 and +0x1C and destroys the queue at +0x34. |
| 0x00C4B300 | PKCBufferedReader | libpk/PKCBufferedReader.h | The same block without names, no class table; this constructor stores the table and fills every word from +4 to +0x6C. |


- The deliberate errors that no test catches, with the reason:

| Row | Place | Instruction and error | Why no test can see it |
|---|---|---|---|
| 0x00C08AE0 | +0x3 | `and esp, 0xfffffff8`, constant | the function rounds the stack pointer down to eight bytes; it is a multiple of four already, so bit 0 of the mask changes nothing |
| 0x00C08AE0 | +0x3 | `and esp, 0xfffffff8`, number changed | the function rounds the stack pointer down to eight bytes; it is a multiple of four already, so bit 0 of the mask changes nothing |
| 0x00C09380 | +0x0 | `push -1`, constant | the state is written again (+0x27) before the first call |
| 0x00C094A0 | +0x0 | `push -1`, constant | the state is written again (+0x3B) before the first call |
| 0x00C094A0 | +0x2F | `mov dword ptr [esp + 0x24], ebp`, store gone | the state is written again at +0x3B, before the first call |
| 0x00C12140 | +0xDD | `lea ecx, [ecx]`, displacement | a filler in front of the loop; ecx is loaded again before it is used |
| 0x00C15B00 | +0x3C | `mov dword ptr [esp + 0x10], 0xffffffff`, store gone | counts only when the destructor of the lock, 0x00C0FFE0, throws; it writes a trace line after a long hold, leaves the lock and throws nothing |
| 0x00C15D50 | +0x51 | `mov dword ptr [esp + 0x1c], 0xffffffff`, store gone | counts only when the destructor of the lock, 0x00C0FFE0, throws; it writes a trace line after a long hold, leaves the lock and throws nothing |
| 0x00C15D50 | +0xB8 | `mov dword ptr [esp + 0x1c], 0xffffffff`, store gone | counts only when the destructor of the lock, 0x00C0FFE0, throws; it writes a trace line after a long hold, leaves the lock and throws nothing |
| 0x00C16C10 | +0x22 | `mov dword ptr [esp + 0xc], 0`, displacement | the wrong store hits the word with the answer, which is written again at +0x71 or +0x78 before it is read; the word that keeps its old value is written again at +0x3F |
| 0x00C16C10 | +0x22 | `mov dword ptr [esp + 0xc], 0`, store gone | the word is written again at +0x3F; the only call between them, the constructor of the first text, leaves nothing to clean up when it throws |
| 0x00C16C10 | +0x80 | `mov dword ptr [esp + 0x1c], 0`, store gone | counts only when the destructor of the text, 0x00C0BA40, throws; it frees the characters and throws nothing |
| 0x00C16C10 | +0x91 | `mov dword ptr [esp + 8], ebx`, store gone | counts only when the destructor of the text, 0x00C0BA40, throws; it frees the characters and throws nothing |
| 0x00C17740 | +0x6 | `push -1`, constant | the state is written again (+0x36) before the first call |
| 0x00C17740 | +0x9F | `lea ecx, [esp + 7]`, displacement | the object behind this address is empty: 0x00C16750 calls DebugBreak and never uses it |
| 0x00C1AC40 | +0x0 | `push -1`, constant | the state is written again (+0x23) before the first call |
| 0x00C20A20 | +0x27 | `mov dword ptr [esp + 0x1c], 0`, store gone | the word is `desc.Mode`: the constructor of the record clears it, the next statement writes it before anything reads it |
| 0x00C267E0 | +0x19C | `mov dword ptr [esp + 0x64], edi`, store gone | the next instruction jumps past the only place that still reads the word |
| 0x00C312C0 | +0xD3 | `lea ecx, [esp + 0x1c]`, displacement | the object behind this address is empty: 0x00C16750 calls DebugBreak and never uses it |
| 0x00C35510 | +0x0 | `push -1`, constant | the state is written again (+0x35) before the first call |
| 0x00C355E0 | +0xE0 | `lea ecx, [esp + 0x1c]`, displacement | the object behind this address is empty: 0x00C16750 calls DebugBreak and never uses it |
| 0x00C355E0 | +0x25 | `mov dword ptr [esp + 0x10], esi`, store gone | the slot holds this value already: the function makes it with `push ecx`, and ecx is `this` |
| 0x00C4B270 | +0x0 | `push -1`, constant | the state is written again (+0x26) before the first call |
| 0x00C4B300 | +0x1C9 | `lea ecx, [esp + 0x28]`, displacement | the object behind this address is empty: 0x00C16750 calls DebugBreak and never uses it |
| 0x00C4B300 | +0x25A | `lea ecx, [esp + 0x28]`, displacement | the object behind this address is empty: 0x00C16750 calls DebugBreak and never uses it |
| 0x00C4B300 | +0x1C | `mov dword ptr [esp + 0x10], esi`, store gone | the slot holds this value already: the function makes it with `push ecx`, and ecx is `this` |
| 0x00C885C0 | +0x0 | `push -1`, constant | the state is written again (+0x28) before the first call |
| 0x00C885C0 | +0x19 | `mov dword ptr [esp + 4], esi`, store gone | the slot holds this value already: the function makes it with `push ecx`, and ecx is `this` |
| 0x00C88780 | +0x0 | `push -1`, constant | the state is written again (+0x2E) before the first call |
| 0x00C88780 | +0x93 | `cmp dword ptr [ebp], 0`, displacement | it decides only how far the walk over the comments goes; the walk stores nothing |
| 0x00C88780 | +0xA8 | `jne 0xa0`, turned round | it decides only how far the walk over the comments goes; the walk stores nothing |
| 0x00C88780 | +0x1B | `mov dword ptr [esp + 0xc], esi`, store gone | the slot holds this value already: the function makes it with `push ecx`, and ecx is `this` |
| 0x00C88780 | +0x6D | `mov dword ptr [esi + 0x78], 1`, store gone | the word holds 1 already, from +0x5B |

- 32 more local definitions have no shared header (counted by the lane's tool over the 66 sources): `CAudioDevice`, `CMapNodeAllocator`, `CMarkedBufferOwner_00c43810`, `CMarkedBuffer_00c43810`, `CPlayerList`, `CRequestQueue`, `CSampleHeader`, `CSoundEventEntry`, `CThreadOwner_00c35510`, `CWaveEntryMap`, `CWorkerThread_00c355e0`, `PKCReadSource`, `PKCTRRedblackMap`, `PKCTRRedblackMapNode`, `PKCThreadManager`, `SCodaSampleDesc`, `SFileRequest`, `SOpenFile_00c1a370`, `SThreadParams_00c355e0`, `SWaveEntry`. The red-black map of the file manager stands in five sources with one text; a shared header for it is open work.
- `CWorkerThread_00c355e0`, the constructor 0x00C355E0, is the class `PKCThreadManager` of 0x00C35510 and 0x00C354A0; its caller 0x00C48640 is a row of C_NSOUND_2.
- 0x00C271F0 puts the player into the list at +0x228 of the event set through 0x00C21E90, as a member of the stand-in `CPlayerList`, the name that HEAD's call has. C_NSOUND_4 gives that function its name.
- 0x00C14DD0 calls 0x00C2A890 as a member of `CNavigatorSwitch`, as it is landed; the object is a `CResourceRegistry`.
- 0x00C1C030 and 0x00C1C0B0 keep the class `CAudioDevice`; C_NSOUND_4 makes them members of `CAudioResources`. 0x00C35D50 gets its name there too.
- 0x00C26280 `Covers`, which 0x00C22080 calls, gets its name at home in C_NHEAD_1.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

NONAMELINE

## Copies that differ from their landed function at HEAD already

NEQOLD

## Landing
- Queue subject: `land: the sound system, its events and its Ogg stream stand on shared classes (C_NSOUND_3)`
- Body: `The functions of the sound system, its event manager, its buffered reader and its Ogg stream had stand-in classes, many named after parts of the game. They take the shared descriptions; two class tables get the right function names. The names of libpk are descriptive. 66 rows and 14 headers change. No function changes a byte.`
