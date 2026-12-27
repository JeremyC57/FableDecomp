# C_SUBCOMP_1: the interface of the sub-component wrappers writes no class table, five functions of the wrappers get their names, 17 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **A class table goes away and no row takes it over.** `vtbetter.py` alone says for ten rows: `STOP GONE ??_7CPersistContext_TransferableVectorOfSubComponentsGenericType@@6B@ (UNREAD at HEAD) is not emitted any more and no VT_GONE.tsv line names the row that emits it`. No row can be named, because no such table was found in Fable.exe. Account A allowed it for exactly these ten rows and this one table (VT_ACCEPT.tsv; logs/vt_<address>.expected). Read per row in the objects:

| Row | Table that leaves | Tables that stay | Own function | Used copies |
|---|---|---|---|---|
| 0x00F26250 | the interface table, no other | 0x012FB41C: GATE2 OK | equal, 380 bytes | 5, all equal to their homes |
| 0x00F274D0 | the interface table, no other | 0x012FB570: GATE2 OK | equal, 380 bytes | 5, all equal to their homes |
| 0x00F27680 | the interface table, no other | 0x012FB570: GATE2 OK | equal, 26 bytes | 4, all equal to their homes |
| 0x00F27EA0 | the interface table, no other | 0x012FB598: GATE2 OK | equal, 364 bytes | 4, all equal to their homes |
| 0x00F28610 | the interface table, no other | 0x012FB5AC: GATE2 OK | equal, 364 bytes | 4, all equal to their homes |
| 0x00F334E0 | the interface table, no other | 0x01301C2C: GATE2 OK | equal, 380 bytes | 5, all equal to their homes |
| 0x00F33B90 | the interface table, no other | 0x01301C40: GATE2 OK | equal, 364 bytes | 4, all equal to their homes |
| 0x00F34330 | the interface table, no other | 0x01301C54, 0x01230BA0: GATE2 OK | equal, 400 bytes | 6, all equal to their homes |
| 0x00F349F0 | the interface table, no other | 0x01301C68: GATE2 OK | equal, 364 bytes | 4, all equal to their homes |
| 0x00F351F0 | the interface table, no other | 0x01301C7C: GATE2 OK | equal, 364 bytes | 4, all equal to their homes |

- **Evidence.** The table would be five slots that all hold `__purecall` (0x00BFEA08). Fable.exe was scanned for runs of five or more such slots whose start is used by code. Exactly five slots have only 0x0122DC6C `CImeUiFont_Base`, 0x01264B4C `CReactionFrequencyTraits`, 0x012A2B24 `CLandscapeTesselatorBase` (these three by their type descriptors) and 0x012B33DC `CDriver` of namespace LHA (reloc_bindings.tsv, witness 0x00C1E5A0).
- **The limit.** At HEAD something does refer to the table: each of the ten objects has a copy of the constructor of the interface that stores it, because VC7.1 writes the copy of an implicit constructor even where it is expanded. No code refers to that copy (read in the ten objects of the build, at HEAD and with the kit: only debug sections do), so a link would drop both. With the switch the copy stays, but without the store. That Fable.exe has no such table does not prove that the original source said novtable. The tables of this module have no type descriptors in front of them, so a missing descriptor is no evidence either.
- **0x00F2D6E0 keeps copies that differ from their homes, as at HEAD.** Used: `erase` of the CCharString vector (0x0043336A), `CPersistContext::TransferVector<float>` (0x00569FE0) and `CPersistContext::TransferVector<long>` (0x005815D6). Unused: `clear` of the CCharString vector (0x00485FE8) and the constructor of CScriptDef (0x00F28F90). Twelve used ones differed at HEAD.
- **Why the bodies in 0x00F2D6E0 stay visible.** Declared as specializations, the member templates crash the compiler (C1001). With the declaration-only switch of the header the function has 23,735 bytes instead of 23,755, because VC7.1 counts the bodies when it decides what to expand.

## 1. What changes

17 rows. 5 functions take another name; the others keep theirs and only call by better names. No shared header is edited.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_SUBCOMP_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00F26400 | `long CPersistContext_TransferableVector<CArenaCreatureDef>::Size(void)` | `long CPersistContext_TransferableVectorOfSubComponents<CArenaCreatureDef>::Size(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00F33470 | `long CPersistContext_TransferableVector<CDefString>::Size(void)` | `long CPersistContext_TransferableVector<CDefString>::Size(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00F334A0 | `void CPersistContext_TransferableVector<CDefString>::TransferOut(CPersistContext &, CCh...` | `void CPersistContext_TransferableVector<CDefString>::TransferOut(CPersistContext &, CCharString &, long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00F334C0 | `EWeaponClass * _Umove_EWeaponClass(VecBase *, void *, EWeaponClass *)` | `void CPersistContext_TransferableVector<CDefString>::Resize(long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00F344F0 | `long CPersistContext_TransferableVector<CFeatDef>::Size(void)` | `long CPersistContext_TransferableVectorOfSubComponents<CFeatDef>::Size(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x004658DF | `void std::vector<CDefString>::resize(unsigned int, CDefString const &)` | 0x00F334C0 |
| 0x007E3930 | `void CPersistTraits<CDefString>::TransferOut(CPersistContext &, CCharString &, CDefString const &)` | 0x00F334A0 |

**Not a plain rename.** Each function is right in its own row, but the object around it was not. Ten objects held a class table that is in no place of Fable.exe, and five functions had a name that does not fit the slot of the class table they stand in (for example `?_Umove_EWeaponClass@@...` for `Resize` of the CDefString wrapper). No slot was missing in a table that Fable.exe has. The kit has 17 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x01230BA0 | `CDefPointeeBase` | 10 | 10 | 0 | 10 | 0 | 0x00F2D6E0 0x00F34330 0x00F344F0 |
| 0x012FB41C | `CPersistContext_TransferableVectorOfSubComponents<CArenaCreatureDef>` | 5 | 5 | 0 | 5 | 0 | 0x00F26250 0x00F26400 |
| 0x01301C54 | `CPersistContext_TransferableVectorOfSubComponents<CFeatDef>` | 5 | 5 | 0 | 5 | 0 | 0x00F2D6E0 0x00F34330 0x00F344F0 |

**Renamed homes.** 5 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x00F33470 | `?Size@?$CPersistContext_TransferableVector@VCDefString@@@@UAEJXZ` | `?Size@?$CPersistContext_TransferableVector@VCDefString@@@@EAEJXZ` |
| 0x00F334A0 | `?TransferOut@?$CPersistContext_TransferableVector@VCDefString@@@@UAEXAAVCPersistContext@@AAVCCharString@@J@Z` | `?TransferOut@?$CPersistContext_TransferableVector@VCDefString@@@@EAEXAAVCPersistContext@@AAVCCharString@@J@Z` |
| 0x00F334C0 | `?_Umove_EWeaponClass@@YIPAUEWeaponClass@@PAUVecBase@@PAXPAU1@@Z` | `?Resize@?$CPersistContext_TransferableVector@VCDefString@@@@EAEXJ@Z` |
| 0x00F344F0 | `?Size@?$CPersistContext_TransferableVector@VCFeatDef@@@@EAEJXZ` | `?Size@?$CPersistContext_TransferableVectorOfSubComponents@VCFeatDef@@@@EAEJXZ` |
| 0x00F26400 | `?Size@?$CPersistContext_TransferableVector@VCArenaCreatureDef@@@@EAEJXZ` | `?Size@?$CPersistContext_TransferableVectorOfSubComponents@VCArenaCreatureDef@@@@EAEJXZ` |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x007E3930 | CCharString CDefString CDefStringTable | none |
| 0x00F26250 | CArenaCreatureDef CCharString CDataInputStream CDataOutputStream CMemoryDataInputStream CPersistContext CPersistContext_TransferableVectorOfSubComponents CPersistContext_TransferableVectorOfSubComponentsGenericType _STLP_alloc_proxy _Vector_base allocator vector | none |
| 0x00F26400 | CArenaCreatureDef CPersistContext_TransferableVector CPersistContext_TransferableVectorGenericType allocator vector | none |
| 0x00F33470 | CDefString CPersistContext_TransferableVector CPersistContext_TransferableVectorGenericType vector | none |
| 0x00F334A0 | CDefString CPersistContext_TransferableVector CPersistContext_TransferableVectorGenericType vector | none |
| 0x00F334C0 | Alloc EWeaponClass VecBase | none |
| 0x00F34330 | CDataInputStream CDataOutputStream CDefString CFeatDef CMemoryDataInputStream CPersistContext CPersistContext_TransferableVectorOfSubComponents CPersistContext_TransferableVectorOfSubComponentsGenericType _STLP_alloc_proxy _Vector_base allocator vector | none |
| 0x00F344F0 | CFeatDef CPersistContext_TransferableVector CPersistContext_TransferableVectorGenericType allocator vector | none |

**No class table for the interface.** `FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERABLEVECTOROFSUBCOMPONENTSGENERICTYPE_NOVTABLE` (landed with C_DEFTAB_6) is set in 0x00F26250, 0x00F274D0, 0x00F27680, 0x00F27EA0, 0x00F28610, 0x00F334E0, 0x00F33B90, 0x00F34330, 0x00F349F0 and 0x00F351F0. The evidence is under "On top".

**Five names.** The class table 0x01301C1C is the one of `CPersistContext_TransferableVector<CDefString>`: slot 0 is 0x00F33470 (`Size`), slot 1 is 0x00F334C0 (`Resize`), slot 2 is 0x00F334A0 (`TransferOut`). The tables 0x01301C54 and 0x012FB41C are those of `CPersistContext_TransferableVectorOfSubComponents` for CFeatDef and CArenaCreatureDef: slot 0 is 0x00F344F0 and 0x00F26400 (`Size`). All five names are in Ego_r.pdb and in FableWin.pdb, spelled the same in both, with private access. The lines of 0x00F26400 and 0x00F344F0 in descriptive_names.tsv, which called the old names a guess, go (DESCRIPTIVE.tsv). The five rows had models of their own. 0x00F344F0 and 0x00F26400 include the file that writes their table now (0x00F34330 and 0x00F26250). 0x00F33470, 0x00F334A0 and 0x00F334C0 keep files of their own, each with the member on engine/CPersistContext_TransferableVector.h, in the form of the landed 0x0049B060, 0x0049B0B0 and 0x0049B860. 0x00F334C0 calls `resize` of the vector (0x004658DF) with the new element as `CDefString const &`. The PDBs have this function with the element by value; Fable.exe passes an address (0x00F334C0: `lea eax,[esp]; push eax`), so the shared vector header with the reference fits.

**Shared headers.** 0x00F26250 and 0x00F34330 have the same form as 0x00F334E0 now: engine/CPersistContext.h with the classes engine/CArenaCreatureDef.h and engine/CFeatDef.h. `resize(size, value)` of the vectors is declared only, as in the other rows, also in 0x00F334E0, which had a copy of `erase` with other bytes than 0x00F337A0. The leaf lines of the two rows give the full name.

**CScriptDef::Transfer.** 0x00F2D6E0 had twelve used copies with other bytes than their homes; three are left. The bodies of the sub-component transfers stay visible (see "On top"); what they call is declared: `resize` of three vectors, `resize(size, value)`, `Resize` of the wrapper of CFeatDef and `erase` of the CDefString vector. The comment in the source names the homes.

**The writer of a CDefString.** `TransferOut` (0x00F334A0) ends in a jump to `CPersistTraits<CDefString>::TransferOut` (0x007E3930). VC7.1 writes that jump only when it sees the body of the callee; at HEAD the row had a stand-in for it with a name of its own. It has the real body now. So 0x007E3930 takes the form of its landed neighbour `TransferIn` (0x007E3820): an inline explicit specialization on the shared headers, written out by an explicit instantiation. The function turns from strong to pick-any with that. The gate counts it as a member of a class template; strictly it is an explicit specialization with a written body, and it is pick-any because the text says `inline`, as in 0x007E3820. The body stands in the two row files, not in a header. Its name and its 149 bytes are as at HEAD. Its old text had models of its own for CCharString, CDefStringTable and CDefString.

**Tests.** The test of 0x00F2D6E0 gets seven more linker lines, because the row object only refers to seven functions now that it held as copies before. Six of them must not be called: if one is, the test ends with an error, as for the other names in that list. The seventh, `erase` of the CDefString vector, is called by the reset arm and has a stand-in that checks its two arguments. What the test checks is the same. The other tests are as at HEAD.

**Comments.** The five renamed rows have new head comments, and 0x007E3930, 0x00F26250, 0x00F2D6E0 and 0x00F34330 have changed or additional ones; the comments of the other rows stay.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00F26250, 0x00F274D0, 0x00F27680, 0x00F27EA0, 0x00F28610, 0x00F334E0, 0x00F33B90, 0x00F34330, 0x00F349F0, 0x00F351F0.
- Slot names against the homes: all 160 slots of the 16 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- Used copies that differ from their home, the same as at HEAD (open work):
  - 0x00F2D6E0: `?erase@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEPAVCCharString@@PAV3@0@Z` (home 0x0043336A, 104 bytes)
  - 0x00F2D6E0: `??$TransferVector@M@CPersistContext@@QAEXPBDAAV?$vector@MV?$allocator@M@std@@@std@@@Z` (home 0x00569FE0, 188 bytes)
  - 0x00F2D6E0: `??$TransferVector@J@CPersistContext@@QAEXPBDAAV?$vector@JV?$allocator@J@std@@@std@@@Z` (home 0x005815D6, 188 bytes)
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `?clear@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEXXZ` (home 0x00485FE8) in 0x00F2D6E0
  - `??0CScriptDef@@QAE@XZ` (home 0x00F28F90) in 0x00F2D6E0

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x004658DF: 0x00465852.
- Whether the original source marked the interface as novtable is not proven.
- 0x00F2D6E0 keeps three used and two unused copies that differ from their homes, as at HEAD; they are named under "On top".
- The comments of 0x00F26250 and 0x00F34330 still tell the history of the first form.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 17.
- Behaviour tests (`logs/kit_tests.log`): 17 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 7 rows pass; 10 more have one stop line each, and A accepted these 10 lines (VT_ACCEPT.tsv).
- Call targets (step 4c): C_SUBCOMP_1: 2442 references, 0 BAD, 0 BAD VALUE, 3 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_SUBCOMP_1: 17 rows read, 992 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 17 row objects, 0 clashes; 7 new self names, 3 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_SUBCOMP_1 renamed homes 6 call sites 1 groups to look at 0
- Local classes (`local_models.py`): 17 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 1333 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 2 homes, 0x007E3930, 0x00F334C0, go from strong to pick-any: 2 template functions and members of class templates (0x007E3930, 0x00F334C0).
- Full gate, all steps, on this stage: GATES_PASS on cfd95fbdfe (`logs/land_check.log`).

## Landing

- Queue subject: land: Ten rows no longer write a class table that Fable.exe does not have; five functions of the persist wrappers get the names of the PDBs; CScriptDef::Transfer has three used copies with wrong bytes instead of twelve (17 rows)
- Body: `CPersistContext_TransferableVectorOfSubComponentsGenericType` is a pure interface. The objects of ten rows wrote a class table for it that Fable.exe does not have. 0x00F33470, 0x00F334A0, 0x00F334C0, 0x00F344F0 and 0x00F26400 are functions of the wrappers and were landed under names that the class tables contradict. 0x00F26250 and 0x00F34330 had local models of the persist, stream and vector classes and use the shared headers now. 0x00F2D6E0 (`CScriptDef::Transfer`) loses nine used copies that had other bytes than their homes. 0x007E3930 moves to the shared headers, because 0x00F334A0 needs its body.
