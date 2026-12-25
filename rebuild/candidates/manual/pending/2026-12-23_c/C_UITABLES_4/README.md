# C_UITABLES_4: the front end manager's class table is whole, and its functions share one source file

Account C link-first kit, 24 edited rows and one that comes along: the last class of the group UI in A's list of faulty class tables, NUISystem::CFrontEndManager. The profile functions come from account B's draft B_PROFILES_1 (researched by SR28, not built there): this kit is, for these rows, built from B's hand-over. It takes the draft's rows of the front end and adds Update.

- the table: 0x005953E2 (constructor), 0x0059A238 (Action, slot 8), 0x0059B5C2 (ProcessEvent, slot 1), 0x0059B641 (deleting destructor, slot 0)
- the unit: 0x005955AB (GetProfileNames), 0x00596CCE (RefreshAvailableProfiles), 0x00597006 (RefreshAvailableProfilesForDelete), 0x00599D5C (DoPressStart), 0x00599E3F (Update)
- callers whose copies were not the home's: 0x00596763 (GotoNextScreen), 0x00597BF2 (GotoPreviousScreen), 0x00598463 (RefreshAvailableSavedGamesForProfile), 0x00598A1C (BuildComponents)
- one more slot of the group UI: 0x0055B9D0 (NUISystem::CHoverable::ProcessEvent)
- copies of ~vector<CWideString> outside the front end (see "One home whose copies are compared now"): 0x0044C72B, 0x005AD571, 0x005B76D1, 0x005B8743, 0x005CE0E6 with its thin row 0x005CD6B7, 0x005D1F0C, 0x009AEF60, 0x009AF480
- one inline member of a shared class: 0x00401690 (CDiskFileWin32::GetPathname), used by the two rows before
- the last reader of an old name: 0x00689DF0 (CInputProcessInventory::ProcessInput)

## The class table

| Class | Table | Rows that write it | Slots in Fable.exe | Before | Now |
|---|---|---|---|---|---|
| NUISystem::CFrontEndManager | 0x012521A8 | 0x005953E2, 0x0059B641 | 9 | 1 (0x005953E2) | 9, all right |
| CDiskFileWin32 | 0x0122D06C | 0x009AEF60, 0x009AF480 | 16 | 4 | 16, all right |

The destructor row 0x005954AD writes the table too; it stands outside the kit and has it right already.

NUISystem::CFrontEndManager, 0x012521A8:

| Slot | Function in Fable.exe | Name |
|---|---|---|
| 0 | 0x0059B641 | `??_GCFrontEndManager@NUISystem@@UAEPAXI@Z` |
| 1 | 0x0059B5C2 | `?ProcessEvent@CFrontEndManager@NUISystem@@UAEXW4EEvent@2@@Z` |
| 2 | 0x0052D900 | `?IsObservingEvent@CObserver@NUISystem@@UAE_NW4EEvent@2@@Z` |
| 3 | 0x0052DA20 | `?ObserveEvent@CObserver@NUISystem@@UAEXW4EEvent@2@@Z` |
| 4 | 0x0052D940 | `?IgnoreEvent@CObserver@NUISystem@@UAEXW4EEvent@2@@Z` |
| 5 | 0x0052D9A0 | `?IgnoreAllEvents@CObserver@NUISystem@@UAEXXZ` |
| 6 | 0x0052D7B0 | `?ObserveAllEvents@CObserver@NUISystem@@UAEXXZ` |
| 7 | 0x0041C580 | `?SetPreventObserving@CObserver@NUISystem@@UAEX_N@Z` |
| 8 | 0x0059A238 | `?Action@CFrontEndManager@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z` |

CDiskFileWin32, 0x0122D06C:

| Slot | Function in Fable.exe | Name |
|---|---|---|
| 0 | 0x004016B0 | `??_GCDiskFileWin32@@UAEPAXI@Z` |
| 1 | 0x0099A6A0 | `?Open@CDiskFileWin32@@UAEXABVCWideString@@W4FileAccessType@@K@Z` |
| 2 | 0x0099A920 | `?Close@CDiskFileWin32@@UAEXXZ` |
| 3 | 0x0099A960 | `?Read@CDiskFileWin32@@UAEXPAXJPAVCASuspendableProcess@@@Z` |
| 4 | 0x0099AA90 | `?Write@CDiskFileWin32@@UAEXPBXJPAVCASuspendableProcess@@@Z` |
| 5 | 0x0099ABF0 | `?SetPosition@CDiskFileWin32@@UAEXJ@Z` |
| 6 | 0x0099AC90 | `?MovePosition@CDiskFileWin32@@UAEXJ@Z` |
| 7 | 0x0099ABD0 | `?GetPosition@CDiskFileWin32@@UBEJXZ` |
| 8 | 0x0099A560 | `?SetLength@CDiskFileWin32@@UAEXJ@Z` |
| 9 | 0x00401670 | `?GetLength@CDiskFileWin32@@UBEJXZ` |
| 10 | 0x00401680 | `?IsOpen@CDiskFileWin32@@UBE_NXZ` |
| 11 | 0x00401690 | `?GetPathname@CDiskFileWin32@@UBE?AVCWideString@@XZ` |
| 12 | 0x00401650 | `?IsIOFinished@CAFile@@UBE_NXZ` |
| 13 | 0x00401660 | `?GetAlignment@CAFile@@UBEJXZ` |
| 14 | 0x0099AE00 | `?Clone@CDiskFileWin32@@UBEPAVCAFile@@XZ` |
| 15 | 0x0099A5A0 | `?GetFileInformation@CDiskFileWin32@@UAE?AVCFileInformation@@XZ` |

Before, slot 0 (0x0059B641) was landed under a stand-in name of a local struct, slot 1 (0x0059B5C2) as `?Update@CFrontEndManager@@QAEXH@Z`, and slot 8 (0x0059A238) was not virtual and took a const reference. The names of slots 1 and 8 stand in Ego_r.pdb, FableWin.pdb and Ego_d.pdb; the deleting destructor is written by the compiler and named after the class of the table (RTTI).

0x0055B9D0 is slot 1 of CHoverable's CObserver table 0x0124BF90, which C_UITABLES_3 completes. The slot held the right function, but the landed row there had the stand-in name `?CHoverable_ProcessEvent@@YIXPAXHH@Z` and a local struct; it is written with engine/NUISystem_CClickable.h now and calls UpdateHovering, slot 145 of the first table, on UI_EVENT_MOUSE_MOVEMENT. Name in Ego_r.pdb and FableWin.pdb. Its test is a host model without that name and stays as it is.

- 0x0055B9D0: `?ProcessEvent@CHoverable@NUISystem@@UAEXW4EEvent@2@@Z`
- 0x0059B5C2: `?ProcessEvent@CFrontEndManager@NUISystem@@UAEXW4EEvent@2@@Z`
- 0x0059A238: `?Action@CFrontEndManager@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z`
- 0x0059B641: `??_GCFrontEndManager@NUISystem@@UAEPAXI@Z`, an Option S thin row of the constructor 0x005953E2, whose object writes the table

## The flag 0x013B8AB0

C_UITABLES_3 gave 0x013B8AB0 its PDB name, `?IsAnEditBoxActive@CEditBox@NUISystem@@2_NA` (Ego_r.pdb, FableWin.pdb), and left 0x00689DF0 in OPEN_CALLERS.tsv as the one row that still read `EditActive_013b8ab0`. That row has its own models of NUISystem::CManager, CKeyRedefiner and C2DVector, so it cannot include the whole header of CEditBox. The switch `FABLE_RETAIL_CEDITBOX_ISANEDITBOXACTIVE_ONLY` in engine/NUISystem_CEditBox.h gives it the static member and nothing else. Its 3,827 bytes stay equal. No row binds the old name after this kit.

## One unit for five functions

GetProfileNames 0x005955AB and its four callers stand in one object of the original game (ui_frontend_manager.obj in Ego_r.pdb and FableWin.pdb). The source of 0x00596CCE now holds the five in Fable.exe's order; 0x005955AB, 0x00597006, 0x00599D5C and 0x00599E3F are Option S thin rows of it.

Why: at HEAD 0x00596CCE, 0x00597006 and 0x00599E3F each carried a second copy of GetProfileNames from the switch FABLE_RETAIL_CFRONTENDMANAGER_GETPROFILENAMES_BODY of engine/CFrontEndManager.h (525 bytes; Fable.exe has 558), and their calls went to that copy. A declaration alone does not give the callers their bytes: VC7.1 has to see that the function keeps no address of its argument. The switch has no user any more; the header keeps it.

**Compiler flags (CATALOG_EDITS.tsv).** One object has one set of flags. /GS is added to four rows; 0x005955AB has it already.

| Row | Flags at HEAD | Flags now |
|---|---|---|
| 0x00596CCE 0x00597006 0x00599D5C 0x00599E3F | none (the default /O2 /Oy /W3) | /O2 /Oy /W3 /GS |

The bytes of Fable.exe that prove /GS for the object: 0x005955AB loads the security cookie 0x0139C8A8 into eax at 0x005955C2 and calls __security_check_cookie 0x00BFE9F9 at 0x005957CA. The four callers have no buffer on the stack, so VC7.1 writes no check into them with the flag, and Fable.exe has none there. For the build the flag lines stood in a local commit that was never pushed and is dropped; pre-check and gate run on the plain branch, and CATALOG_EDITS.tsv carries the lines.

## Bodies of template members in two rows

The homes of the members of vector<CWideString> and vector<CCharString> are speed code (`_M_insert_overflow`, `push_back`, the destructor), these two units are size code, and a template member takes the setting that holds at the end of its unit. So the shared bodies gave other bytes than the homes. 0x00596CCE and 0x00598A1C write the members out as specializations, with the homes' setting. The five conditions for this form:

1. Each is `inline`, so the copy is pick-any.
2. The bodies are those of stlport/fable_containers.h with the same callees. In 0x00598A1C the loop over the elements stands in the inline helper DestroyNames, because the range form of _Destroy is called there at its home 0x00414E00.
3. Every copy that has a home is equal to it, byte for byte with the relocation targets: in 0x00596CCE 0x00412130, 0x00412330, 0x00412450, 0x004128A0, 0x0040E290, 0x0040DD60; in 0x00598A1C 0x00414EA0, 0x00433040, 0x00433530, 0x0044BFF0, 0x0043336A, 0x00412130.
4. They are marked "Fidelity: scaffolding, not retail". Forms that failed. For 0x00596CCE: declarations alone, 838, 540 and 228 bytes against 824, 546 and 227 in Fable.exe for the first three callers, and `#pragma optimize("", on)` at the end of the unit, 822 and 544 bytes (both measured by account B). For 0x00598A1C: the switches that only declare the members, 4,921 bytes against 4,928; erase and _M_insert_overflow declared, the right length but another stack frame; the shared bodies in speed code, erase 104 bytes and _M_insert_overflow 280 against 74 and 316.
5. This section names them. All homes are landed.

## Copies

At HEAD these rows used 54 copies that differ from their homes. After the kit no pick-any copy with a home differs in any of the 15 objects of the front end, used or unused. The other cures are switches that the shared headers have already:

- map<FRONTEND_SCREEN, CComponent*>::operator[] (home 0x0059B5D7) in 0x00596763, 0x00596CCE, 0x00597006, 0x00597BF2, 0x00598463, 0x00598A1C and 0x00599E3F: FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE and FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22, and `#pragma optimize("y", on)` at the end of the file.
- 0x00598463: FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE (0x00535900, 0x00412130), FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26 (0x0059AE54), FABLE_RETAIL_CSUBTITLERENDERER_WIDESTRING_EQ_DECL_PASS28 (0x0040F0A0).
- The `#pragma optimize` lines of 0x00596763, 0x00596CCE, 0x00597BF2 and 0x00598A1C stand after the includes now, so that the small iterator operators 0x0041C7A0, 0x0041C7C0, 0x0041C820 and 0x0041C830 keep the setting of their homes.

## One home whose copies are compared now

At HEAD 0x00599D5C defined ~vector<CWideString> strongly, with the bytes of its home 0x00412130. As a thin row of 0x00596CCE it holds a pick-any copy, equal to the home. So step 6b compares the copies in all other landed objects with it for the first time. Nine differed. None differs now:

- **0x0044C72B, 0x005AD571, 0x005B76D1, 0x005B8743, 0x005CE0E6 (and 0x005CD6B7, a thin row of it), 0x005D1F0C** used a copy in size code. The new header stlport/fable_vector_cwidestring_dtor.h declares the destructor without a body, the calls go to 0x00412130, and the object holds no copy. The form is one of the used-copy cures of A (a declaration in place of the differing copy, R4b); six files need the same line, so it stands in one header and is marked "Fidelity: scaffolding, not retail". Each source gets that include; 0x0044C72B, 0x005CE0E6 and 0x005D1F0C also get switches that the shared headers have already (next point). The own functions stay equal to Fable.exe.
- **More copies of the same three rows.** `operator==` of the wide string (home 0x0040F0A0) gets its name in the kit through 0x0059A238, and 0x005CE0E6, 0x005CD6B7 and 0x005D1F0C used a copy in size code of it. FABLE_RETAIL_CSUBTITLERENDERER_WIDESTRING_EQ_DECL_PASS28 declares it, FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE declares push_back (0x004128A0, and with it 0x00412330 goes). Both switches stand in 0x005CE0E6 and 0x005D1F0C, the second one also in 0x0044C72B. The three own functions stay equal (0x005CE0E6 15,910, 0x005D1F0C 17,873 and 0x0044C72B 8,995 bytes) and the copies are gone. No used copy with a name that the kit gives differs from its home in any object of the kit.
- **Open work, as at HEAD.** These used copies still differ from their homes; the kit changes none of them: in 0x005AD571 0x0040F020, 0x004292C0, 0x0042AA96, 0x0042D4D3, 0x0042D5B1 and 0x004365B0; in 0x005B76D1 and 0x005B8743 0x0040F020, 0x00412330, 0x004128A0, 0x005128B0, 0x00535900, 0x005359D0, 0x00535AD0, 0x0059400C, 0x005947B6, 0x005BAEC4, 0x005BB4E6, 0x005BBC4E, 0x005BC080, 0x005BC0A3 and 0x005BC0FB; in 0x005CE0E6, 0x005CD6B7 and 0x005D1F0C 0x0040F020 and 0x004365B0. 0x0044C72B has none left. Cures tried: push_back declared only in 0x005B76D1 and 0x005B8743, their own functions are no longer equal (first difference at offset 7); the two LowerBound switches of engine/CVectorMap.h for 0x0040F020 and 0x004365B0, they set the unit back to speed code and the copies of 0x0041C88F, 0x0041C8C5, 0x0047CE87 and 0x0047CEBD differ instead.
- **0x009AEF60 and 0x009AF480** had their own CCharString, CWideString, allocator and vector classes. They take fable_string.h and stlport/fable_containers.h now. That also cures a used copy, `_M_insert_overflow` (home 0x00412330), which had 225 bytes of a body of its own against 280 in Fable.exe. No copy with a home differs in either object now, and both own functions stay equal (625 and 605 bytes).

Both rows also had a class CDiskFileWin32 of their own and wrote its table 0x0122D06C with 4 of the 16 slots. The class comes from engine/CDiskFileWin32.h now and the table is whole. The own class gave GetPathname a non-virtual name (`QBE`); both PDBs have it virtual (`UBE`, 0x00401690). A new switch of the header has the body in the class, because Fable.exe has the call on the local object expanded in both functions (0x009AF0DD to 0x009AF0E6, 0x009AF5FD to 0x009AF606). 0x00401690 takes the same switch and the form that its landed neighbours GetLength 0x00401670 and IsOpen 0x00401680 have. 26 other landed rows of A's list still hold the table short and wait for C_DISKFILE_2: 0x00401F30, 0x0040D350, 0x00446BE0, 0x004FE030, 0x00501D30, 0x006F9BE0, 0x0071B840, 0x0071C360, 0x00885F50, 0x009A7720, 0x009CBC50, 0x009CC9F0, 0x009CDF50, 0x009D4CE0, 0x009E9330, 0x009E94A0, 0x009EC890, 0x009F5C80, 0x009F5E10, 0x00A382E0, 0x00A39010, 0x00A5B260, 0x00A60AA0, 0x00AE8680, 0x00AEAC90, 0x00B2C8E0.

## Headers

- engine/CFrontEndManager.h: `FABLE_RETAIL_CFRONTENDMANAGER_ACTION`, two declared methods
- engine/CDiskFileWin32.h: `FABLE_RETAIL_CDISKFILEWIN32_GETPATHNAME_INLINE`, GetPathname with its body in the class
- engine/CUserProfileManager.h: `FABLE_RETAIL_CUSERPROFILEMANAGER_PROFILEACTIONS`, two declared methods
- engine/NUISystem_CEditBox.h: `FABLE_RETAIL_CEDITBOX_ISANEDITBOXACTIVE_ONLY`, the static flag alone (see above)
- new: stlport/fable_vector_cwidestring_dtor.h, included by the six files above and by nothing else

The switches are off by default; a row without the switch sees the same text as before.

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All 25 are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Tables.** vtgate2.py and vtown.py read the table of each object against Fable.exe, slot by slot. slot0.py read the name of slot 0's home: it is the deleting destructor.
- **Copies outside the kit (step 6b).** 24 objects read, 0 clashes. 31 landed objects outside the kit hold a copy of a name that the kit gives or changes, all 31 equal to the home; 0 outside copies differ. 11 pairs stand in the list as they are at HEAD: pick-any copies of 0x00428B10 (CCountedPointer<CComponent>::DeleteData), 0x0042B1A6, 0x0057FF92 and 0x005935C4 (CDefClassBase::GetSubDef for three classes) in 0x005AD571, 0x005B76D1, 0x005B8743, 0x005CE0E6 and 0x005D1F0C, whose homes are strong, and ConvertMap (0x005CD6B7) in 0x005D1F0C. The kit changes neither side of them.
- **Selection change (step 7d).** 1 home, 0x00401690, goes from strong to pick-any (CDiskFileWin32::GetPathname, on the MAY list of home_change.py and in HOME_CHANGE.tsv). It is an inline member of the class: in Ego_r.pdb and FableWin.pdb it stands in main.obj, the object of a user, together with IsOpen (and GetLength in FableWin.pdb), while the class's ordinary functions stand in lib_disk_file_win32.obj. Two more signs: Fable.exe has it expanded in 0x009AEF60 and 0x009AF480, and 0x00401690 stands among the class's other inline members (0x00401630 to 0x004016B0). Besides it, the deleting destructor 0x0059B641 becomes pick-any, because it gets its real name `??_G...` and the compiler writes it beside the table; a deleting destructor needs no line in HOME_CHANGE.tsv. The other 22 rows are unchanged.
- **Tests.** 25 rows, all pass (kit_tests.py). No test is changed. The tests are host models of the functions, as at HEAD: none of them includes the row's source.
- **Rows that include the headers or a changed source (--headers).** 2,936 rows can reach the four edited headers and the new one; their preprocessed text is the same as at HEAD (step 4b: 0 rows outside the kit differ). Among the 2,914 includers of the changed files that the build compiled again, only one row that was not in the kit gave another object: 0x005CD6B7, a thin row of 0x005CE0E6. It has joined the kit.
- **Local models.** 0 new (local_models.py). The local string, vector and CDiskFileWin32 classes of 0x009AEF60 and 0x009AF480 and the local CFrontEndManager of the rows go away.

**Names closed.** EXPECTED_MOVES.tsv has 10 moves. Seven names go to agree_pdb: 0x0055B9D0, 0x005954AD, 0x005955AB, 0x0059A238, 0x0059B5C2, 0x0059B641 and the flag 0x013B8AB0; 0x0040F0A0 (`operator==` of the wide string) goes to agree_std. 0x00486055 and 0x0059B32A go from split_unknown to split_fixable: their callers in the kit bind the STLport name now, while the two rows themselves still have stand-in names (`?map@map_T_...`); that is a name fix for a later kit.

**NONAME lines** (calls to a name without a home, in the objects of the rows): two, both as at HEAD: 0x005B76D1 and 0x005B8743 hold a copy of 0x005BB066 (`_Rb_tree` constructor of map<EClothingSuitPart, bool>), which calls the constructor of `_Rb_tree_base`; its home 0x005BAC2E is landed as `Allocate_24Bytes`. Open work for a name kit.

**Signature check** (pdb_sig_check.py): no name differs from a PDB signature. access.py finds no name whose access, static or virtual letter differs from a PDB (1,537 names, the called ones included).

**LEFT.tsv.** Empty.

**Left out of B_PROFILES_1:** 0x0084B010 (constructor of CEventExpressionPerformedTo) and 0x008954A0 (EntityFollowThing) belong to a name kit.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C 067b0d8a45; stage sha 28376ca7879ee80887ee49e3e32cf10c61631992.

## Landing

- Queue subject: land: the front end manager's table is whole and its profile functions share one source
- Body: 25 rows. CFrontEndManager's table has its nine slots under their PDB names. GetProfileNames and its four callers stand in one file with /GS, as the object of Fable.exe has them. The copies of string-vector and map functions in these rows equal their homes now. Copies of the wide-string vector destructor in nine more rows are gone or equal the home. Four shared headers get an opt-in, one small header is new; four rows get /GS (CATALOG_EDITS.tsv).
