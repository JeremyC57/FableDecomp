"""readme.py : lanes/CD2/readme_nengine1.md from the accepted README (lane 3, left as it is); every change stands here with an assert. BASESHA / GATEDSHA stay open for the build"""
S='SCRATCH/'; t=open(S+'lanes/CB3/sh2/README_C_NENGINE_1.md').read()
def r(a,b,n=1):
    global t
    assert t.count(a)==n,(t.count(a),a[:90]); t=t.replace(a,b)
def para(start,new):
    global t
    L=t.split('\n'); i=[k for k,l in enumerate(L) if l.startswith(start)]; assert len(i)==1,(len(i),start); L[i[0]:i[0]+1]=new.split('\n') if new else []; t='\n'.join(L)
r('# C_NENGINE_1: 105 rows','# C_NENGINE_1: 106 rows'); r('105 rows, 102 of them with new text, 98 new tests, 6 shared headers','106 rows, 103 of them with new text, 99 new tests, 6 shared headers')
r('(all 105 rows, trial objects)','(all 106 rows, trial objects)'); r('| in total | 65 | 4 |','| in total | 63 | 4 |'); r('| of these new | | 0 |','| of these new, or with other bytes than at HEAD | | 0 |')
r('No row outside the kit binds the old names (section 4).','No row outside the kit binds the old names. The rows 0x0065F96D and 0x0065FFCA still hold a copy of the destructor of `CCountedPointer<CVillageTaskHorn>` with the body written into it: 44 bytes, equal to 0x0065D5A0, booked there (NOHOME_BOOK.tsv).')
para('- **It lands after C_NCURE_6','- **C_NCURE_6 and C_NCURE_8 have landed.** Copies in 0x005F64DD, 0x005F4B30 and 0x0070B1C0 met homes that get their whole names here; with the texts of those two kits at HEAD step 6b finds 0 clashes.')
para('- **Fourteen rows join**','- **Fifteen rows join** because of names (section 2): three homes that rows of the kit call, eleven rows whose copies differed from homes that get their real names, or that call one by the old name, and 0x00594F78, which was written under the made-up name that 0x0065E935 loses.')
para('- **Selections: 16','- **Selections: 17 functions go from strong to pick-any,** all of them templates, members of class templates or deleting destructors: 0x0047B330 0x00594F78 0x005F8C0A 0x005F9F37 0x0065E935 0x0065FE9A 0x0065FF8E 0x00709030 0x00709090 0x007093C0 0x00709510 0x00709580 0x0075F130 0x0075FAA0 0x00B2EF70 0x00BEF9C0 0x00BEFBC0. HOME_CHANGE.tsv is not needed.\n- **New inline controls, each between `#ifdef _MSC_VER` and `#endif`:**\n  - 005f4c45: `optimize("y", off)` at the end of the file, so that the copy of push_back 0x005FA3A5 has the frame pointer of its home.\n  - 005fa10a: `optimize("y", off)` after the two helpers (below), for the function itself.\n  - 007066a0: `optimize("s", on)` at the end of the file, the mode of the template copies.\n  - 00706b50: `optimize` lines round the two lookups (size, frame pointer) and at the end of the file (size, for the template copies).\n  - CEngineTextureMorph: `optimize` inside the block of the new switch, for the body of the copy constructor 0x005BB9FA.\n  - 0065b854: no new pragma; the landed switch FABLE_RETAIL_CTHING_HASTC_FORCEINLINE makes `CThing::HasTC` a forceinline member in this file (next but one).')
para('- **An unused copy of `CThing::HasTC`','- **The unused copy of `CThing::HasTC` in 0x0065B854 equals its home now** (0x004118C0, 58 bytes; HEAD 12). 0x0065B854 calls `bitset<274>::test`, the home has it expanded. Two landed switches give both: HasTC is expanded in the function down to that call, and `test` gets its body behind the last include (stlport/fable_thing_bitset.h), so the copies of HasTC and of `test` 0x00410DE0 have their homes\' bytes. The own function is the same with and without.')
para('- **65 addresses move','- **61 addresses move in the name tracker,** announced in EXPECTED_MOVES.tsv and measured by the pre-check on the input; none goes down. Two of them are no rows of the kit but lose a second name through it: 0x0070B1C0 and 0x00A49C60 (section 4).')
r('Fable.exe in 105 of 105 rows','Fable.exe in 106 of 106 rows'); r('*Behaves as retail:* 98 rows','*Behaves as retail:* 99 rows'); r("HEAD's 105 files define 554","HEAD's 106 files define 554")
r('| 0x005EE0E7 | `CTCInventoryAbilities::SetAllAbilitiesAsAvailable` |','| 0x00594F78 | `CVirtualKeyboard`, deleting destructor | 28 | joined (section 2) | name (HEAD: a free function `CLandscapeBackgroundPatch_ScalarDeletingDestructor`); written by the compiler for the shared class |\n| 0x005EE0E7 | `CTCInventoryAbilities::SetAllAbilitiesAsAvailable` |')
r('**Names of HEAD that were wrong or made up,** among 50 that change:','**Names of HEAD that were wrong or made up,** among 51 that change:'); r('(0x0065E935), `IsListedNodeActive`','(0x0065E935 and 0x00594F78), `IsListedNodeActive`')
r('- **0x005F847F `std::__copy`** has','- **0x00594F78 is `CVirtualKeyboard`\'s deleting destructor** (Ego_d.pdb and FableWin.pdb; it calls ~CVirtualKeyboard 0x00851720). Its file defined a free function with the made-up name of 0x0065E935, which has no address any more.\n- **0x005F847F `std::__copy`** has')
r('| engine/CTCHeroAttachableAppearanceModifiers.h | `.._EDIT` | three members, declared | 42, 0 differ |\n| | `.._CMODIFIERENTRY_VISIBLE` | the explicit instantiations name `CModifierEntry` | |\n| | `.._ENTRY_CTOR` | constructor of `CModifierEntry` (FableWin.pdb), inline | |','| engine/CTCHeroAttachableAppearanceModifiers.h | `.._ENTRY_CTOR` | constructor of `CModifierEntry` (FableWin.pdb), inline; the switches `.._EDIT` and `.._CMODIFIERENTRY_VISIBLE` that the rows use too are at HEAD already | 52, 0 differ |')
for a,b in(('| 131, 0 differ |','| 149, 0 differ |'),('| 216, 0 differ |','| 231, 0 differ |'),('| 520, 0 differ |','| 575, 0 differ |'),('| 14, 0 differ |','| 15, 0 differ |')): r(a,b)
i=t.index('## 4. For the tables of account A'); j=t.index('- Homes that 0x0065B854 calls',i)
t=t[:i]+'''## 4. The tables

The kit takes these lines of rebuild/oracles/reloc_bindings.tsv away itself (TABLE_CHANGES.tsv); nothing is left for account A.

| Address | Name that goes | Name that stands there |
|---|---|---|
| 0x0065D507 | `??1?$CCountedPointer@VCVillageTaskPatrol@@@@QAE@XZ` | `?ReleaseData@?$CCountedPointer@VCVillageTaskPatrol@@@@QAEXXZ` |
| 0x0065D533 | `??1?$CCountedPointer@VCVillageTaskPickCrops@@@@QAE@XZ` | `?ReleaseData@?$CCountedPointer@VCVillageTaskPickCrops@@@@QAEXXZ` |
| 0x0065D5A0 | `??1?$CCountedPointer@VCVillageTaskHorn@@@@QAE@XZ` | `?ReleaseData@?$CCountedPointer@VCVillageTaskHorn@@@@QAEXXZ` |
| 0x0065DA6B | `??1?$CCountedPointer@VCVillageTaskBase@@@@QAE@XZ` | `?ReleaseData@?$CCountedPointer@VCVillageTaskBase@@@@QAEXXZ` |
| 0x006E54D0 | `??1?$vector@VCLipSyncPhoneme@@V?$allocator@VCLipSyncPhoneme@@@std@@@std@@QAE@XZ` | `??1CLipSyncFrameData@@QAE@XZ` |
| 0x00A49C60 | `??0CLipSyncFrameData@@QAE@ABV0@@Z` | `??0?$vector@VCLipSyncPhoneme@@V?$allocator@VCLipSyncPhoneme@@@std@@@std@@QAE@ABV01@@Z` |

Three of the names that go are right names of functions that no landed row has as its own. Landed rows hold copies of them, so NOHOME_BOOK.tsv books each at the address whose bytes and call targets the copies have; all twelve copies in rows outside the kit are equal there (orphan_check.py).

- The four destructors `??1?$CCountedPointer@..` are at 0x0065E1D6, 0x0065E219, 0x0065E2DB and 0x0065E684 (5 bytes each, a jump to `ReleaseData`).
- 0x00A49C60 is the copy constructor of `vector<CLipSyncPhoneme>`. That of CLipSyncFrameData is 0x00A4A870 (19 bytes), which calls it. 0x00A4A4F0 has the same bytes and belongs to `CArray<CLipSyncPhoneme>`.
- `~vector<CLipSyncPhoneme>` has the bytes of 0x006E54D0, 0x006E53D0 and 0x006E5430; which of them is its own body is not known.
'''+t[j:]
r('105 of 105 rows equal, all call targets proven','106 of 106 rows equal, all call targets proven')
para('- **Before the build, on trial objects:**','- **Before the build, on trial objects at BASESHA:** step 6b finds 0 clashes (logs/step6b.txt); 0 new local models; the 26 class tables of eight rows have the right function in every slot; 106 of 106 tests pass and none of the 99 new ones links without the object of its row; 998 rows read a changed header and none outside the kit gets another text; 570 call targets, 0 wrong, six of them in 0x0065B854 go to homes that still have a made-up name of their own (section 4); no used copy differs that was unused or absent at HEAD.')
para('- **Pairs of HEAD that the check','- **Pairs of HEAD in step 6b: eleven, on seven names** (logs/step6b.txt), with the same name, home, row and selections as at HEAD. They are the two lookups of the appearance modifiers: `GetSubDef<CAppearanceModifierDef>` pick-any in 0x00706370, 0x007066A0, 0x00706880 and 0x00706950 beside its strong home 0x0057FF92, and strong in 0x00706B50; `GetDef<CThingObjectDef>` strong in 0x00706B50 beside its pick-any home 0x0042B040. Another kit makes the lookup homes and their strong holders pick-any. The other five are in 0x0075E4C0: its four strong `Transfer` copies beside their pick-any homes, and the pick-any copy of `CKeyCamera::GetEvent` beside its strong home 0x0075C9B0. One copy outside the kit differs from a home that gets its name here: `CVectorMap<pair<long, long>, CEngineTextureDecal>::Insert` 0x00BEFBC0 in 0x00BECDE0, unused, the bytes of HEAD.')
r('- **Tests.** 98 rows have','- **Tests.** 99 rows have'); r('Each fills about 1 KB of the stack with 0x5B before the call','Each of the 98 from the first pass fills about 1 KB of the stack with 0x5B before the call, that of 0x00594F78 with 0x5A (not those of 0x0065E935, 0x0065E951 and 0x0065E96D, whose functions keep no value of their own on the stack),')
r('raw search of the three PDB files for all 105 symbols','raw search of the three PDB files for all 106 symbols')
r('- **Error control of the 98 tests,**','- **Error control of the 99 tests,**'); r('1,684 errors, 1,571 noticed','1,686 errors, 1,573 noticed')
r('land: 105 rows of the ability','land: 106 rows of the ability')
r('fills about 1 KB of the stack with 0x5B before the call, that of','fills about 1 KB of the stack with 0x5B before the call, that of')
open(S+'lanes/CD2/readme_nengine1.md','w').write(t); print(len(t)); import re; print([l[:140] for l in t.split('\n') if re.search(r'\b105\b|BINDINGS_FOR_A|\b98\b|C_NCURE',l)])
