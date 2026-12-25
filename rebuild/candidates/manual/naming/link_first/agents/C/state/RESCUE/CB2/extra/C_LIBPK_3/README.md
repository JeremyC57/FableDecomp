# C_LIBPK_3: the auto pointers, the wide string and the sound emitter of the sound library libpk

Account C link-first kit (researched and drafted by account B). Built with `respell_batch.py prep / build` of FullDecomp (hand row edits; `logs/C_LIBPK_3.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at BASEHASH. It needs no other open kit. Two new shared headers, one declaration more in a third. The compiler flags of five thin rows change (/EHsc, see below).

## 1. What changes

**Names closed: 8, 6 of them on the original list** (0x00C16950, 0x00C17740, 0x00C2F070, 0x00C2F190, 0x00C2F2B0, 0x00C37BD0). The two others are 0x00C37990 and 0x00C37C40.

**All names are descriptive.** libpk is in none of the three PDB name sets and has no RTTI; the GameCODA SDK (reverb objects only) names none of these. DESCRIPTIVE.tsv has the lines (20 new, one replaces a generated link-only name at 0x00C379F0).

**Rows (40).** 0x00C16950 0x00C49100 0x00C2D5E0 0x00C17740 0x00C2F070 0x00C2F190 0x00C2F2B0 0x00C2F7D0 0x00C2FA20 0x00C2FC70 0x00C37BD0 0x00C37C40 0x00C17400 0x00C37C90 0x00C3BAF0 0x00C379F0 0x00C37F10 0x00C37F20 0x00C37990 0x00C2BAB0 0x00C362F0 0x00C36260 0x00C36270 0x00C36690 0x00C366A0 0x00C2ED90 0x00C2EDC0 0x00C2EDF0 0x00C2EE20 0x00C2EE40 0x00C2EE60 0x00C2F030 0x00C2F150 0x00C2F270 and the unwind rows 0x01214425 0x01214660 0x01214687 0x01214699 0x012146A4 0x012146AC

| Group | Rows | Names and their basis |
|---|---|---|
| Wide string | 0x00C16950, callers 0x00C49100 0x00C2D5E0 | PKCWideString::operator=(const PKCWideString&): it calls Assign 0x00C16820 on the text of GetText 0x00C16800; the class name is the one of the landed assignment from text 0x00C16970 |
| Auto pointers | 0x00C17740 (caller 0x00C17400), 0x00C2F070 0x00C2F190 0x00C2F2B0 | PKCAutoDelete<CBankData>::GetChecked and PKCAutoDelete<T>::Release for SSampleHeader, SDriverRecord and CEventRecord. The trace string in each body names libpk\PKCAutoDelete.h (lines 32 and 42); T is the record of the list that the only caller fills |
| Record lists | 0x00C2F7D0 0x00C2FA20 0x00C2FC70 | CBankRecordList<T>::Transfer, the spelling of the landed libpk/CBankProcessor.h |
| Visitors of the lists | 0x00C2ED90 0x00C2EDC0 0x00C2EDF0, their constructors 0x00C2EE20 0x00C2EE40 0x00C2EE60 | Visit of the visitor that CBankRecordList<T>::Transfer hands to ForEach; it takes the list's record T and calls its Serialise. The visitor classes keep their descriptive names |
| Owned records | 0x00C2F030 0x00C2F150 0x00C2F270 | PKCAutoDelete<T>::~PKCAutoDelete() for the same three records, from libpk/PKCAutoDelete.h |
| Driver record | 0x00C3BAF0 | SDriverRecord::SDriverRecord(), called by 0x00C2FA20 |
| Emitter | 0x00C37C40 with the thin rows 0x00C37BD0 0x00C379F0 0x00C37F10 0x00C37F20; 0x00C37990 0x00C2BAB0 0x00C37C90 | CSoundEmitter::CreateEntriesForSource, the visitor CCreateEntryVisitor and CSoundEmitter::CreateEntry. The constructor 0x00C37C90 (table 0x012B5370) calls 0x00C37C40 on itself; that passes `this` to 0x00C37BD0, which keeps it at +4; 0x00C379F0 loads ecx from +4 and jumps to 0x00C37990 |
| Allocation | 0x00C362F0 with the thin rows 0x00C36260 0x00C36270 0x00C36690 0x00C366A0 | the sibling unit of CAllocateVisitor in the same form; all names stay |

**Units (OPTION_S.tsv, 8 thin rows of the kit).** Retail keeps `this` in edx across the call of the visitor's constructor, so the constructor's body stood in the caller's unit. Each unit's source defines its five functions once; the rows of the other four only include it. At HEAD 0x00C362F0 had a second body of the constructor 0x00C36270.

**The model of SDriverRecord in 0x00C3BAF0.** `local_models.py` counts it as the one new model. It is HEAD's model of the row under the record's real name. The record of libpk/CBankProcessor.h does not match here: retail clears one 16-bit word at +0x20, where the header has two byte members, and the header has `unused` for the string at +8.

**Three functions change their kind.**

| Row | From | To | Why |
|---|---|---|---|
| 0x00C17740 | strong | pick-any | an instance of a class template. Its other landed copy, in 0x00C17940, is equal |
| 0x00C37F20 | strong | pick-any | a deleting destructor, written by the compiler |
| 0x00C36690 | pick-any | strong | ~CAllocateVisitor() is written out and defined out of the class now, as ~CCreateEntryVisitor() 0x00C37F10 is. Both store 0x012B465C, the table of the abstract visitor, and are not that class's own destructor: Fable.exe has the same seven bytes four times (0x00C2CD20 0x00C2CD40 0x00C36690 0x00C37F10), and the abstract class has only one table. Its inline destructor would be one pick-any function, of which the linker keeps one copy. So each visitor class has its own. The bytes also fit an implicit destructor; no type record of either class exists that would show one |

HOME_CHANGE.tsv has no lines: it states only strong to pick-any for named rows that are neither template instances nor deleting destructors.

No landed object keeps a pick-any copy of 0x00C36690 beside the strong one: CAllocateVisitor stands only in libpk/CAllocateVisitor.h and in the five rows of its unit, all in the kit (searched in HEAD's sources). The unwind row 0x01214425 includes the text of 0x00C362F0 and follows by itself.

**Headers.**

| Header | Change | Users |
|---|---|---|
| libpk/PKCWideString.h | new | 0x00C16950 0x00C49100 0x00C2D5E0 |
| libpk/CSoundEmitter.h | new: CSoundEmitter, CCreateEntryVisitor and the source's item list | the emitter rows |
| libpk/CAllocateVisitor.h | declares the destructor 0x00C36690, which HEAD had as the implicit one | the rows of the unit 0x00C362F0, and CSoundEmitter.h |

This kit adds the two new headers; C_LIBPK_1 (CB4) uses them unchanged if it needs them.

**Flags.** 0x00C37BD0, 0x00C379F0, 0x00C37F10, 0x00C37F20 and 0x00C36260 get /EHsc (HEAD: the default /O2 /Oy /W3), because they include the unit's source and must be the same object; the unit's hosts have /EHsc at HEAD. The rows' own bytes stay retail's: 18, 8, 7, 30 and 8 bytes.

**What stays open.**
- 0x00C17400 keeps CScriptHost (table 0x012B25A8). The class has a second landed name, CStreamSoundBank; a change of this row alone would split CScriptHost::QueueEvent 0x00C0E9E0.
- 0x00C37C90 is the constructor of CSoundEmitter and keeps its landed name: its caller 0x00C2BB10 has a third class name for it, so the three texts must change together.

- 0x00C2EE80 calls 0x00C2F7D0, 0x00C2FA20 and 0x00C2FC70 by the names of three local structs (`CPKSubRecordA/B/C::Transfer`). It is CBankData::Transfer, as its caller 0x00C17940 names it; its other caller 0x00C17820 calls it `CMessageEventThingFilter::Test`. The three rows are as at HEAD here; C_LIBPK_4 takes them.

**Callers that keep the old names.** The kit's rows call the records' members 0x00C3B7A0 0x00C3B840 0x00C3B850 0x00C3B960 0x00C3B970 by the names in libpk/CBankProcessor.h. Four callers outside the kit still use stand-in names: 0x00C2EF90 and 0x00C30550 (call 0x00C3B840), 0x00C2EFC0 and 0x00C30640 (call 0x00C3B960); C_LIBPK_4 takes them. The rows of the five functions themselves keep their own spellings too, so these five names stay open. None of the five has more spellings than at HEAD.

## 2. Copies, tests, checks

**The 22 lines of selpick.** It reports landed objects that keep a definition of a changed function under another name. None is a fault:

- 17 are unwind rows that only include another row's text: the kit's own rows (they follow their parents), 0x00C16D90 (0x01211DC1) and 0x00C174A0 (0x01211E57 0x01211E62 0x01211E6D).
- 0x00C16D90 0x00C16F00 0x00C17640 keep second bodies of ~CBankDataOwner and GetChecked under names of their own, equal to 0x00C17910 and 0x00C17740.
- 0x00C174A0 keeps its second body of CAutoDeletePointer::GetChecked (192 bytes; the home 0x00C17740 has 186). On a null pointer it builds the empty error string through CString(const char*), where the home does it in place; nothing else differs. A directed test ran both in an emulator, with the pointer null and set and the report function null and set: the same calls with the same values in all 4 cases, and 3 of 3 deliberate mistakes found. The output is in `logs/GETCHECKED_00c174a0.txt`.

All four are as at HEAD and go with the CStreamSoundBank change. The other 88 lines (LOOK) are copies under the wrong old name of 0x00C37F20 (CLandscapeBackgroundPatch's deleting destructor), whose home is 0x00C3C810; nothing refers to them.

**Unwind rows.** 21 rows 0x0121xxxx include texts of the kit. Their unwind blocks have the same bytes and the same order as at HEAD; only names of callees change. Six of them are reached by the changed headers and are proven rows of this kit: 0x01214425 0x01214660 0x01214687 0x01214699 0x012146A4 0x012146AC. The last five take the new callee names of their parents. The other 15 stay outside; OPTION_S.tsv has a line for each by hand, so that the link check counts the objects as one unit.

**Models that stay in a row.** Every class model that `local_models.py` finds in the staged row sources. New against HEAD: SDriverRecord in 0x00C3BAF0. All others are at HEAD.

| Models | Rows |
|---|---|
| CEmitterCreateEntryVisitor | 0x00C2BAB0 |
| CDebugBreak, CInstance, CInstanceManager, CInterpolatedFloat, CString, SThemeRequest | 0x00C2D5E0 |
| CUnprovenTransferVisitorBase_00C2ED90, CUnprovenTransferVisitor_00C2ED90 | 0x00C2F7D0 0x00C2ED90 0x00C2EE20 |
| CUnprovenTransferVisitorBase_00C2EDC0, CUnprovenTransferVisitor_00C2EDC0 | 0x00C2FA20 0x00C2EDC0 0x00C2EE40 |
| CUnprovenTransferVisitorBase_00C2EDF0, CUnprovenTransferVisitor_00C2EDF0 | 0x00C2FC70 0x00C2EDF0 0x00C2EE60 |
| COwnerSet, CResourceWorld, IItemCollection | 0x00C362F0 |
| CRegisteredEntry_00c37990 | 0x00C37990 |
| CContainerRoot_00c37c90, CContainer_00c37c90, CNode_00c37c90, COpinionState_00c37c90, COwner_00c37c90, CPart_00c37c90, CRegistry_00c37c90, CWorldLink_00c37c90, CWorldPart_00c37c90, CWorld_00c37c90, SBounds_00c37c90 | 0x00C37C90 |
| SDriverRecord | 0x00C3BAF0 |
| SFourWords, SQueuedSoundEvent | 0x00C49100 |

**Tests.** 0x00C379F0 0x00C37F10 0x00C37F20 0x00C36260 0x00C36270 0x00C36690 0x00C366A0 get new tests: they build the visitor of the real header on a stand-in callee and go through its class table. Before, three of them only printed PASS and the others tested a copy of the text. The other tests stay. `logs/kit_tests.log`.

**Class tables.** 0x012B528C becomes `??_7CCreateEntryVisitor@@6B@`; VT_GONE.tsv names the old one. 17 rows write class tables. The check of gate step 6 (`vtgate2.py`, `vtbetter.py`) passed for each before the build.

**Call targets.** Every call and data reference of the 34 functions was compared with retail before the build: 225 references, no wrong target. 10 of them go to homes that still carry another spelling (0x00C16820, 0x00C16CE0, 0x00C194F0, 0x00C2D260, 0x00C2D520, 0x00C30840, 0x00C38330, 0x00C38840, 0x00C3B6B0); 12 use a name that gets its binding with this kit.

**Local models.** `local_models.py`: 1 new name, SDriverRecord in 0x00C3BAF0 (see above). OK.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`.

**Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: C_LIBPK_3, the auto pointers, the wide string and the sound emitter of libpk
- Body: 40 rows of the sound library libpk (six of them unwind rows) take shared headers and one name for each function. 8 names have one spelling now, 6 of them on the original lists. Two units (the emitter's visitor and the allocation visitor) hold their five functions once. Two new headers, one declaration more in a third; five thin rows get /EHsc.
