# C_STRINGS_4: 23 rows; 22 copy a string under the constructor's own name, and twenty of them get their own names

Account C link-first kit. Account B listed twenty rows that call CCharString's copy constructor (0x0099EC30) under private names. One is in C_STRINGS_2; the other nineteen are here, with three neighbours that belong to them: 0x00511F30, 0x00CBA4A0 and 0x00CBA4E0. The 23rd row, 0x00472896, joins for the copy of a new name in its object (section Copies). Every row's own function keeps its bytes.

**Problem.** The rows copied a string through `CopyCtor`, `Cons`, `copy`, `CopyFrom` or an `operator=` that is none. Eleven of them were called `_Cons_val`, a function of another C++ library, over element types that were wrong too: several spoke of a wide string, but 0x0099EC30 is the constructor of the narrow one.

**Fix.** All call CCharString::CCharString(const CCharString&).

**Eleven are std::_Construct of one element type.** They are explicit instantiations of the shared stlport/fable_containers.h template now.

| Row | Element | Evidence |
|---|---|---|
| 0x004B82D0 | pair<CCharString,unsigned long> | FableWin.pdb 0x01C759E0; list CQuestManager::PendingQuestsToDeactivate |
| 0x00511F10 | pair<const CCharString,long> | map CWorldMap::LoadedScriptedMapBrushes in the PDB |
| 0x00511F30 | pair<const CCharString,C2DVector> | map CRegion::MiniMapRegionExitTextOffsets in the PDB; stands directly behind 0x00511F10 |
| 0x00518B60 | CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc | FableWin.pdb 0x01CE9500 (world_map.obj): string, then an array of long |
| 0x005E0F40 | pair<const CCharString,CIVCountedPointer<CAnimComponentBase> > | FableWin.pdb 0x01FADB10 (animation_set.obj) |
| 0x006F0560 | pair<const CCharString, creator function of a combat sequence> | FableWin.pdb 0x0243E4E0 |
| 0x006FB1A0 | pair<CCharString,float> | same shape as 0x00A537D0; one name has one address, so this is the pair without const |
| 0x0086AAF0 | CRandomAppearanceMorph::CMorphSet::CMorphSetSkeletalMorph | FableWin.pdb 0x028AC320 |
| 0x00A2A330 | CMeshDataBank::CLipSyncEntry | FableWin.pdb 0x03161930 |
| 0x00A537D0 | pair<const CCharString,float> | FableWin.pdb, lib_3d_animation_2.obj |
| 0x00A6ED60 | pair<CCharString,C3DDummyObject> | FableWin.pdb 0x0310A6C0, directly behind the one of C3DHelperPoint (0x0310A600), as here 0x00A6ED60 behind 0x00A6ED30 |

Each of these element types rests on one PDB, FableWin.pdb. It spells the second parameter `const T&`; the shared header, like the landed 0x004AA030, gives `T`. So the exact names are best evidence and not in a PDB. They get no line in DESCRIPTIVE.tsv, because they are plain standard library templates (tracker state agree_std).

**Nine others.**

| Row | Is | Evidence |
|---|---|---|
| 0x0047B630 | __uninitialized_fill_n of CHeroLogBook::CQuestObjectiveDesc | its one caller, 0x0047C030 |
| 0x006951A0 | pair<const long,CCharString>(const pair<long,CCharString>&) | its one caller, 0x00694890 |
| 0x006E68A0 | __uninitialized_copy of CScriptConversation::CConversationLine | its caller 0x006E6A30 |
| 0x007AC8F0 | __uninitialized_copy of CCharString | shape and element; no reference in Fable.exe |
| 0x008CFE00 | CGameScriptThing::GetDataString() const | slot 3 of its class table 0x012852CC; Ego_r.pdb, FableWin.pdb |
| 0x009CB910 | CBankCreatorException(const CCharString&) | FableWin.pdb; stands between two landed functions of the class; its old name, C3DAnimationBlendState::AddCombinationBlend, was wrong |
| 0x00CBC940 | vector<pair<CCharString,CCountedPointer<CEntityScriptBindingBase> > >::_M_insert_overflow | it destroys the elements with the landed 0x00CBB200 of the same pair |
| 0x00CBA4A0 | __uninitialized_copy of the same pair | called only by 0x00CBC940 |
| 0x00CBA4E0 | __uninitialized_fill_n of the same pair | called only by 0x00CBC940 |

0x009CB910 uses engine/CBankCreatorException.h, which gets the constructor with its body behind `FABLE_RETAIL_CBANKCREATOREXCEPTION_TEXT_CTOR`, off by default. An unnamed namespace holds one function that uses it, so that the compiler writes it out.

**Two rows keep their names.** In 0x00AA7C70 (CChunkedFileSaver::SaveChunkedFile) and 0x0099AC90 (CDiskFileWin32::MovePosition) only the call changes. They already have their PDB names, both in Ego_r.pdb and FableWin.pdb.

**Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All 23 are equal. This is a stronger check than the plan's `source_a` column, which only says that the relocations could be mapped.

**Counts.** No entry of plan C3 is closed; the kit answers account B's list.

**Tests.** The behaviour tests of all 23 rows pass. Those of the eleven std::_Construct rows are new and link the row's own object: one element is copied, the string once through its constructor, and a null place is left alone. Those of 0x0047B630 and 0x009CB910 follow the new names.

**Copies.** No copy in the kit's objects differs from a landed home, and no landed row outside the kit holds a differing copy of a new name. Two landed rows held one of the new names and were compared with comdat_cmp.py:

- 0x009CE5E0 (CBankFile::AddEntryMultipleFiles), not in the kit: its copy of CBankCreatorException(const CCharString&) is identical to 0x009CB910. The home was a strong definition beside it; it is pick-any now (next paragraph).
- 0x00472896 (GFSerialiseMapBinaryIn for map<long,CCharString>): its copy of 0x006951A0, pair<const long,CCharString>(const pair<long,CCharString>&), had 32 bytes for 29, because the unit turned the frame-pointer omission off. Nothing in the object uses it. It is cured here: the line `#pragma optimize("y", off)` goes, `("s", on)` stays. Measured:

| Form of 0x00472896 | Own function | Copy of 0x006951A0 |
|---|---|---|
| as landed, both lines | 233 bytes | 32 bytes, differs |
| only `("s", on)`: taken | 233 bytes, identical to the landed one | 29 bytes, identical to the home |
| only `("y", off)` | 235 bytes, lost | 32 bytes |
| neither, or both reset at the end of the file | 253 bytes, lost | 29 bytes |

One more function of that object changes, map<long,CCharString>::insert, from 21 bytes to 20. Nothing in the object uses it, and no home is known. Fable.exe has no such function for this map in either form: the 21-byte form occurs nowhere, the 20-byte form ten times with other call targets, and the three callers of insert_unique 0x0047297F (0x00472896, 0x00694890, 0x00696830) all call it directly.

**Selection changes (step 7d).** 18 of the 23 rows turn from NODUPLICATES to ANY. 17 are instances of a function template or a template constructor: 0x0047B630, 0x004B82D0, 0x00511F10, 0x00511F30, 0x00518B60, 0x005E0F40, 0x006951A0, 0x006E68A0, 0x006F0560, 0x006FB1A0, 0x007AC8F0, 0x0086AAF0, 0x00A2A330, 0x00A537D0, 0x00A6ED60, 0x00CBA4A0 and 0x00CBA4E0. The 18th is 0x009CB910, an inline constructor of a shared header (HOME_CHANGE.tsv, MAY list of home_change.py). Fable.exe has it inline at 0x009CE630 in CBankFile::AddEntryMultipleFiles 0x009CE5E0: the calls to 0x0099E4B0 on +0 and to 0x0099EC30 on +4, then at 0x009CE63F the push of the class's ThrowInfo 0x013693B4 and the throw. Two object files supply it: lib_bank_file.obj in Ego_d.pdb (ghidra_out/egod_carved_functions.tsv) and lib_text_bank.obj in FableWin.pdb (ghidra_out/fablewin_obj_functions.tsv). The Ego_d.pdb entry has no parameters; it is this constructor by its length: 113 bytes, as FableWin.pdb has it at 0x02F72920, while the two-string constructor has 117 there.

**Files of the kit.** LEFT.tsv has two lines, and nothing is left behind: the old own names of 0x006E68A0 and 0x009CB910 stand as text in one other row each, in another instance of the same library template (0x006FBAE0) and in a comment (0x0097B780). RESIDUAL_OK.tsv answers them.

**Checks.** Behaviour tests on the staged kit: 23 PASS (logs/kit_tests.log). Call targets: logs/calltargets.log. Steps 5 and 6b on all rows before the gate: logs/step5_6b.log. Pre-check: logs/precheck.log. Full gate: logs/land_check.log.

**Not checked.** The game was not run.

**Names this kit helps to close.** 0x0099EC30 (CCharString(const CCharString&)): the nineteen callers of account A's list that are here.

## Landing

- Queue subject: land: 22 rows copy a string under the constructor's own name, twenty of them get their own names, one unit's copy becomes its home's
- Body: eleven rows are std::_Construct of one element type each, nine others get the name of their class or library function. The function of every row keeps its bytes. engine/CBankCreatorException.h gets one inline constructor as an opt-in, off by default.
- Link order: `rebuild/oracles/link_order_first.tsv` got the pair 006951a0 / 00472896 while this kit was being built. It is no longer needed once the kit lands, because the copy in 0x00472896 is identical to its home then. The kit does not edit the link order files.
