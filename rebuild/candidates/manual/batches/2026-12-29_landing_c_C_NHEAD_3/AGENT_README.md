# C_NHEAD_3: the handle pool, the sound resources and the stream reader of the sound library get their classes

Account C kit, made on C's second machine. 88 rows, 88 tests that run the rows' own objects, one new shared header, 25 shared headers with new text. No own function changes a byte. Five rows get another compiler setting. Built with VC7.1 RTM (cl 13.10.3077) at 232616bbcf, gated at bf7ddb14c0.

**On top: what needs reading**

- **The headers.** 24 of the 25 change only behind switches that are off by default. The other one, candidates/landscape_background_lod_compiled.h, also changes outside a new switch: the free stand-in `AllocateLandscapeBackgroundTreeNode` is gone, and in the branch `FABLE_RETAIL_LANDSCAPE_BACKGROUND_LOD_ENGINE_CLASSES`, which exists already, `CEngineLandscapeMap` gets its RTTI base. Its only reader is 0x00BDC180 of this kit.
- **libpk/PKCHandleBasedMemoryPool.h has the switch `FABLE_RETAIL_PKC_POOL_ENGINE_TWIN`.** With it the area header is the nested class `PKCHandleBasedMemoryPool::CHeader` and the members have the names and the access of the engine's own pool in Ego_r.pdb and FableWin.pdb, and `Allocate` returns `int` as its home 0x00C28C20 does. Without it the text is the one of before, letter for letter. All rows of this kit that include the header take the switch, and so do 0x00C22100 0x01212B26 0x00C28380 0x00C28540 0x00C28560, which joined for that reason: they call `Allocate` or name copies after `CHeader`. Rows of the kit that meet the header only inside another one, as the grid cursor visitors do, keep the old text; nothing of the pool stands in their objects.
- **LATER_ROWS: libpk/PKCHandleBasedMemoryPool.h.** 1,048 rows outside the kit still read the header without the switch. A trial of this change without a switch compiled 478 rows both ways (logs/off3.log): apart from the five rows above, all 473 objects are the same with either text. One later step can give them the switch and take the old branch away.
- **What this does to rows outside the kit:** nothing. 2,915 rows see one of the headers; the text that the compiler sees is the same for all of them, sources and tests (logs/off5.log).
- **Who calls what is renamed in the pool:** 19 old names of 17 functions go. The HEAD objects of 26 rows name one of them, all 26 are in the kit, and none of the objects of the kit still does; no caller stands outside the kit (logs/pool2.txt, logs/callers.out). No object holds both spellings of `CHeader`.
- **Five rows get the compiler setting of their neighbours** (CATALOG_EDITS.tsv: `Compiler` rtm-vs2003 and `/O2 /Oy /W3 /EHsc /Gr /MD`). The first four are thin rows of 0x00C28870 now, which has this setting at HEAD: in Ego_r.pdb the five functions stand in one object, and Fable.exe has them in the same order. The fifth uses the real `<vector>` of the same toolset. With the setting each of the five is EQUAL to Fable.exe; the same text without it:

| Row | Wrong without the setting (logs/nocomp_pk.txt, logs/nocomp.tsv) |
|---|---|
| 0x00C27EF0 | own bytes the same; the strong copy of `PartialDefragment` 0x00C28870 in the object has 508 bytes for 522, `push_back` 0x00C29B30 19 for 77, `~vector` 0x00C29AF0 28 for 42 |
| 0x00C28050 | own bytes the same; the strong copy of `PartialDefragment` 0x00C28870 in the object has 508 bytes for 522, `push_back` 0x00C29B30 19 for 77, `~vector` 0x00C29AF0 28 for 42 |
| 0x00C28080 | own bytes the same; the strong copy of `PartialDefragment` 0x00C28870 in the object has 508 bytes for 522, `push_back` 0x00C29B30 19 for 77, `~vector` 0x00C29AF0 28 for 42 |
| 0x00C286F0 | own bytes the same; the strong copy of `PartialDefragment` 0x00C28870 in the object has 508 bytes for 522, `push_back` 0x00C29B30 19 for 77, `~vector` 0x00C29AF0 28 for 42 |
| 0x00C28A80 | its own bytes: 97 for 91, the first other one at 0x00C28AC4; the copy of `push_back` 0x00C29C30 has 19 bytes for 98 |

- **`AcquireSound` 0x00C2A3D0 takes an `unsigned int`.** The order said `unsigned long`. With it the function has 107 bytes of Fable.exe's 113: Fable.exe makes a second `unsigned long` of the number for the call of the list. The constructor 0x00C37770 has the same type. What is handed over is the word of a `CDriver*` (0x00C13140 makes a pointer of it again); the landed functions around it all carry it as a number, and so does this kit.
- **0x00C2D0C0 is not in the kit.** The name `CEmitterDelay(long, long)` proved wrong: the second word is a `float` (0x00C2D10E divides by it). It needs its neighbours in one kit; the line is handed back.
- **30 rows joined those of the order,** because they hold or call what changes: the five named above, the class `CSoundResource` (0x00C37770 0x00C377E0 0x00C377F0 0x00C37840), the visitors of the grid cursor (0x00C36CB0 0x00C36CC0 0x00C36D80 0x00C36DA0 0x00C36FB0 0x00C37000 0x00C37400 0x00C37410 0x00C37430 0x00C37440 0x01214558 0x0121456A), the constructor of the pool with its unwind function (0x00C28AE0 0x012134E3), the decoder thread's loop with its four (0x00C47F10 0x01215910 0x01215918 0x01215920 0x0121592B) and the copy constructor of the string that it calls, with its unwind function (0x00C16900 0x01211D52).
- **0x00C37840 is also in C_NMIX_21.** This kit goes first. It uses the shared `CPKVoiceParams`, so the calls of 0x00C20390 and 0x00C20440 have their homes' names already; the class table of `CSoundEventManager` is left to C_NMIX_21. Until then 0x00C2A460 calls 0x00C37840 by an old wrong name, as at HEAD.
- **45 lines of DESCRIPTIVE.tsv.** libpk has no PDB and no RTTI. Three names are the SDK's (`ProcessXtc`, `SetSWOutputConfig()`, `CSalXTC::Process`), 17 are the engine pool's in both PDBs, 25 say what the function does. One of the 25 is for 0x00C20340 `CSoundPosition::GetDistance`, which is no row of the kit: its one caller 0x00C34440 binds the landed name now.
- **41 addresses move in the name tracker** (EXPECTED_MOVES.tsv).
- **The deleting destructor 0x00C2AAB0, `??_GCSoundResource@@QAEPAXI@Z`, is pick-any now and was a single definition at HEAD.** The compiler makes it so by itself; it needs no line in HOME_CHANGE.tsv and none on the MAY list.
- **0x00C44CE0 has two named variables, `registry` and `sound`, that matter for the bytes.** With one expression the function has 75 bytes, with `sound` alone 71 bytes of which 29 differ; with both it is Fable.exe's 71. HEAD's text had two made-up inline functions there instead.
- **0x00C628A0 is `CPKDecompressedStream::GetLength`.** Its only caller, 0x00C47F10, called it `GetUnitSize`. The function hands on slot 1 of the decoder, and that is a length in frames: 0x00C88620 returns `ov_pcm_total`, 0x00C73EB0 the sample rate times 3600. The caller is a row of this kit, so home and caller have one name; it takes `CPKDecompressedStream` and `C16BitSamplePtr` from the new header, and its own class, the request record `SDecoderMessage` and its parts from libpk/CASyncDecoder.h; the record's destructor 0x00C48740 has that name. One cast stands there until C_NSOUND_2 changes that header: `SBufferedReaderSegment` and `PKCBufferedReaderParams` are two names of one record. The row and its four unwind functions get a test on their own object; at HEAD they had a model. Seven callees (0x00C168A0 0x00C47EB0 0x00C47EC0 0x00C47ED0 0x00C47EE0 0x00C47EF0 0x00C48860) and the copy of 0x00C48770 in the object have a stand-in name in their own rows until C_NSOUND_2; the calls go to the right addresses. All seven disagree with this caller at HEAD already. C_NSOUND_2 changes the same row and goes on top of this text.
- **0x00C16900 is `PKCWideString::PKCWideString(const PKCWideString&)`,** the class of its landed destructor 0x00C167C0. 0x00C47F10 calls it by this name now, so the home has it in the same kit, and its unwind function 0x01211D52 too. The cast in it and the names of its callees 0x00C16800 and 0x00C16820 stand as at HEAD and go with C_NSOUND_2, which renames these two homes and takes this row again. HEAD's 0x00C48770 still calls 0x00C16900 by a stand-in name (`??4CIntelligentPointer_00c48770`); that row is in C_NSOUND_2. libpk/PKCWideString.h does not change here.
- **Two classes for one record, two names for one slot:** 0x00C62790 hands its `C16BitSamplePtr` (the name stands in Fable.exe, 0x012B9374) to the decoder with a cast to `SAudioBuffer`, the descriptive name that libpk/IAudioStream.h gives the same two words. Open work: one name for both, with all decoders. And `GetChannels` 0x00C628F0 calls slot 5 of the decoder, which libpk/IAudioStream.h names `GetState`. It is the number of channels: 0x00C88770 returns 2 for a valid Ogg stream, 0x00C73EE0 always 2, and 0x00C47F10 asks for at least 1. `GetState` is the wrong one of the two names.
- **LATER_ROWS: libpk/IAudioStream.h, `GetState` to `GetChannels`** (logs/audio_rows.tsv, logs/audio.log). It is not done here, because other prepared kits hold rows of it (C_NSOUND_2, C_NSOUND_3, C_NMIX_17).
  - 25 rows read the header and see another text, the first and four unwind rows of them in this kit: 0x00C47F10 0x00C62920 0x00C73AF0 0x00C73E60 0x00C73E70 0x00C73EA0 0x00C73EB0 0x00C73EC0 0x00C73ED0 0x00C73EE0 0x00C73EF0 0x00C73F10 0x00C73F80 0x00C88890 0x01215910 0x01215918 0x01215920 0x0121592B 0x01216442 0x01216762 0x0121676D 0x0121677B 0x01216786 0x01216794 0x0121679F; the tests of the last six and of 0x00C73AF0 too.
  - 9 rows have local copies of the classes with this name: 0x00C885C0 0x00C88620 0x00C88640 0x00C886B0 0x00C88740 0x00C88770 0x00C88780 0x00C88870 0x00C888F0; 4 unwind rows take their text in: 0x01216840 0x01216848 0x0121685D 0x01216865.
  - The home 0x00C888E0 (null stream) has a stand-in name at HEAD; C_NMIX_17 calls it `CNullAudioStream::GetState`.
  - 8 rows of this kit read it through libpk/CPKDecompressedStream.h: 0x00C62780 0x00C62790 0x00C628A0 0x00C628C0 0x00C628D0 0x00C628F0 0x00C62A30 0x01216430.
  - In the same step: 0x00C626A0 and 0x00C62750 have a local class of the decoder that calls slot 1 `GetUnitSize`; it is `GetLength`.
- **LATER_ROWS: libpk/CResourceLists.h, `CResourceWorld::m_44`.** The pair at +0x44 is the near and the far distance of a place: the constructor 0x00C364A0 writes 1.0f and its float argument, 0x00C361F0 hands it to `ResetDistances`, which takes the far one, and 0x00C36210 to `ApplyFalloff`. libpk/CAmbientEvent.h models the same record as `CAmbientZone` and has the name `DistanceRange` for it. 0x00C36210 uses `m_distanceRange`, behind the new switch `FABLE_RETAIL_CRESOURCEWORLD_DISTANCE_RANGE`. Two rows still say `m_44`: 0x00C364A0 and 0x00C361F0. The later step moves them, takes the switch away and makes one class of the two.

The three tests of the owner, in one line each: *matches retail:* the own functions have the bytes of Fable.exe. *Behaves as retail:* 88 tests run the rows' own objects. *Clean portable C++:* 185 of the 199 classes that the rows defined themselves at HEAD are gone, 14 stay, none is new (swarm/localdefs.py on both texts, logs/locals_head.txt and logs/locals_new.txt; a class counts once per row); no new asm, no volatile, calling conventions are guarded.

**Used copies that differ from their home**

| | HEAD | now |
|---|---|---|
| used | 2 | 0 |
| unused | 0 | 0 |

New ones: none. HEAD's two are `GrowFreeArea` 0x00C286F0 in 0x00C28870 and 0x012134D1. The 202 copies in the objects of this kit are equal to their homes, 162 of them used.

**Pairs of HEAD that the check before the build let through: 1.** 0x00B812F0 holds a strong copy of `CEngineClothSimulationMeshBase::CalculateFadeOut` 0x00B806E0, as at HEAD. One early check of this builder's own build line (clash_t.py) lets through only pairs that HEAD has with the same name, home, row and selections (the user's answer of 2026-12-28 for it: "Let old ones through"); the full gate is unchanged and knows no such list. Step 6b on the built objects: 0 clashes, this pair as old debt.

## 1. The rows

- **The pool** (0x00C27EA0 to 0x00C28C20, 0x012134D1 0x012134E3; 27 rows, with 0x00C28380 0x00C28540 0x00C28560) and its caller 0x00C22100 with 0x01212B26. All use the shared class. The names, the access and the nested header class are those of `CHandleBasedMemoryPool` in Ego_r.pdb and FableWin.pdb; result types follow the bytes (`int` for `bool`, and the merged area where the engine's functions return nothing). The word at +0x2C is `MaxBlocksToTryOnPartialDefrag` (0x00C28870 stops at it), +0x28 `EnableFullDefragIfPartialFails` (0x00C28C20), +0x30 the flags that `Initialise` 0x00C28240 stores.
- **The sounds of the atmosphere system** (0x00C2A3D0 0x00C2A600 0x00C2AAB0 0x00C37770 to 0x00C37930, 0x00C44B80 0x00C44CE0, 0x01213540). `CSoundResource` has all its members (libpk/CAmbientSoundList.h). 0x00C2AAB0, its deleting destructor, comes out of the `delete` in 0x00C2A600 and is a thin row of it. The two functions of `CAmbientEmitter` use the shared classes; the sounds are the endless drivers of the definition's driver group.
- **Distances** (0x00C1BDA0 0x00C34440 0x00C36210 0x00C458A0). `CFloatPair::GetAttenuation` and the functions that work with it.
- **The visitors of the grid cursor.** The base is `CResourceWorldVisitor`, as in the rows around it; its table 0x012B4160 had a second name here (VT_GONE.tsv).
- **The software mixer** (0x00C3E800 0x00C3F110 0x00C3F280 0x00C3F710 0x00C547D0). Members of `CSalPlatform` and `CSalXTC`. Two of the three functions of the output configuration are not in the SDK; it has only `SetSWOutputConfig()`.
- **The string** (0x00C16900 0x01211D52): see on top.
- **The stream reader** (0x00C62780 to 0x00C62A30, 0x01216430). libpk/CPKDecompressedStream.h is new: the class of the landed constructor 0x00C62920 over `IAudioStream`. 0x00C47F10 with its unwind functions reads it too.
- **The landscape and local detail** (0x00B599C0 0x00B59A30 0x00BDC180 0x00BDD930 0x00BDDA80 0x00BDDD70 0x00BF6F80), **the time of the cloth and mesh rows** (0x00B812F0 0x00BD7110) and **the wife's clothes** (0x00985F40 0x0121E260 0x01229480): names and access of both PDBs. 0x00985F40 reads the table through FableWin.pdb's `GetWifeAppearanceDialogueStem`.
- Old class names stay only in file names and in the `#include` lines of thin rows.

**Seen in Fable.exe and kept:** `Defragment` 0x00C28400 does not take an area that already stands at its place as the neighbour of what follows it. The test shows it.

## 2. Local classes that stay

14, all of them in the rows at HEAD: three in other rows, see the table, and 11 in 0x00C47F10: the five reply queues, the five replies and `CCodaFrame`. Queues and replies stand in no shared header (logs/locals_new.txt). For the others the shared headers are used; ten small switches with one or two declarations each were missing (`GetLocalDetailCacheMap`, `OldCameraPos`, `ModifyFadeDistanceForVideoOptions`, `ClipSphere` with the clip flags, `PeekMinZ` and `PeekMaxZ`, the patch's `operator new`, `FindSimulation`, `PrepareForRendering`, `GetPositionBuffer`, the cloth simulation's `Render`), with the names of the PDBs.

| Row | Class | Shared header | Result of the try |
|---|---|---|---|
| 0x00B812F0 | `CEngineSimulationManager` | engine/CEngineSimulationManager.h, FABLE_RETAIL_CENGINESIMULATIONMANAGER and _MEMBERS | `SimFadeBegin`, `Zoom` and `SimRadius` are private there and no reader is declared. The row takes the header's generated layout under the class's name |
| 0x00C37840 | `CSoundEventManager` | libpk/CSoundEventManager.h, FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE | 'Play' : is not a member of 'CSoundEventManager'. C_NSOUND_3 changes this header; C_NMIX_21 makes the change |
| 0x00C47F10 | `CCodaFrame` | libpk/CCodaFrameStreamer.h, FABLE_RETAIL_CCODAFRAMESTREAMER_PASS23 | does not compile beside libpk/IAudioStream.h: one wants `PKCMailbox` as a template, the other as a class. C_NSOUND_2 settles it |
| 0x00C36CC0 | `C00c361e0` | - | names one call, 0x00C361E0, whose home has this name |

## 3. Evidence

- **Against Fable.exe alone, on the built objects** (logs/retail.tsv, logs/exe.txt): 88 of 88 rows EQUAL, all bytes, the target of every relocation, exception tables and strings. The table of own names in the tree does not mark 0x01214558 and 0x0121456A as unwind functions; the kit brings the two right lines (SELF_SYMBOLS.tsv), and the comparison read them.
- **Class tables:** all 88 objects as in Fable.exe, read with the names that this kit binds. No selection of a symbol changes (261 symbols in both objects); 0x00C2AAB0 see on top.
- **Calls:** 299 functions compared. One name is new and differs from its home: `std::vector<CHeader*>::_Ucopy` 0x00C29480, called by a copy in six rows; its home has a stand-in name until C_NTEXT_5. The bytes are equal.
- **Tests:** all 88 link the row's own object, none links without it.
- **Errors put into the objects:** 925 in 88 rows, one at a time, in the own function: each conditional jump turned round, each store at a one-byte offset moved by 4, in short functions also one bit of the other offsets and numbers, and where a function only stores a class table, another table. The tests notice 888. The others change nothing that can be seen:
  - padding between loops (`lea ecx,[ecx]`): 0x00B599C0 0x00BDD930 0x00C27FD0 0x00C28C20 (2) 0x00C3F280 0x00C44CE0;
  - the first state number of an exception frame: 0x00C28870 0x012134D1 0x00C2A3D0 0x01213540 0x00C36FB0 0x01214558 0x00C37000 0x0121456A 0x00C22100 0x01212B26 0x00C16900 0x01211D52;
  - true as 5 and not 1: 0x00C28870 0x012134D1 0x00C3F710;
  - 0x00C27FD0 (4), 0x00C28870 and 0x012134D1: the search starts at a lower list than it must and finds the same area, or the limit is one that no size reaches;
  - 0x00C28610: a zero that the next instruction but one writes over, as in Fable.exe;
  - 0x00C3E800: 16 bytes more are cleared, which the next lines clear again;
  - 0x00C16900 and 0x01211D52, 24 errors, 15 noticed (logs/ctl_00c16900.log; here each store was also taken out once and the offset in the unwind function changed): the store of `this` at 0x00C1691B writes what `push ecx` has left in that place already, and with the wrong offset it hits the saved esi, which the caller in the test does not use. The state 0x00C16928, the frame that 0x00C16939 puts back and the unwind function matter only when a callee throws: the test of 0x01211D52 notices these three, the one of 0x00C16900 does not.
- **The four unwind functions of 0x00C47F10:** one error put into each (logs/rtU.log); each of the five tests notices all four.
- **A test of 0x012134E3 alone is not possible:** nothing in the constructor throws, so Fable.exe never runs this unwind function. Its test runs the constructor.
- **Clashes of strong definitions:** 0 (step 6b on the built objects). 0x00C36FB0 and 0x00C37000 keep, as at HEAD, a copy of the constructor of their visitor beside the rows 0x00C36D80 and 0x00C36DA0.
- **Callers outside the kit:** every landed caller of a renamed function has the new name, except 0x00C2A460 (for 0x00C37840) and 0x00C48770 (for 0x00C16900), both with the old wrong name of HEAD (see on top).

## 4. Not checked

- The controls (errors put into the objects) and the trials of section 2 ran on trial objects made with the same compiler and flags, not again on the built ones.
- 0x00B812F0 still names the simulation manager `g_pEngineSimulationManager` and the camera `g_pEngineCamera`; the PDB names are `NEngineInternal::GPSimulationManager` and `NEngineInternal::GPCamera`. Other landed rows have the same old name, and one address must keep one name; not in the order of this kit.
- `PostFraction(CVector3*)` and `GetMaxRadius` of `CGridCursor` keep their landed descriptive names.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- For account A: the builder wrote the line `00c29af0 agree_descriptive agree_std` into EXPECTED_MOVES.tsv. It was taken out by hand, exactly this line: 0x00C29AF0 has a line in descriptive_names.tsv and stays `agree_descriptive`.
- Queue subject: `land: the handle pool, sound resources and stream reader of the sound library get their classes (C_NHEAD_3)`
- Body: `The pool of libpk has the names and access of the engine's pool in both PDBs. CSoundResource, CPKDecompressedStream and CFloatPair replace stand-ins. No own function changes a byte.`
- Access: - **On the built objects:** access letters of every name in the objects against the PDBs (access_def.py): objects 88 of 88 missing none | names with another letter 0. The used copies are the same as above.
