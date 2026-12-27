# C_PRIMTAB_5: particle components write whole class tables, 14 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

14 rows. 10 functions take another name; the others keep theirs and only call by better names. Shared headers: 4 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_PRIMTAB_5.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00B18760 | `void * CPSCAttractor_scalar_deleting_destructor(CPSCAttractor *, int, unsigned int)` | `void * NParticleEngine::CPSCAttractor::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B1AE40 | `CCharString global_Methods::GetName_Light(void)` | `CCharString NParticleEngine::CPSCLight::GetGUIName(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B1AE90 | `void * CPSCLight_scalar_deleting_destructor(CPSCLight *, int, unsigned int)` | `void * NParticleEngine::CPSCLight::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B1AF40 | `_CPSCSpline_GetComponentCost` | `void NParticleEngine::CPSCSpline::GetComponentCost(NParticleEngine::CParticleSystemCost &, NParticleEngine::CParticleSystem const &, float, float)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B1B030 | `bool NParticleEngine::CPSCSpline::GetUpdateParam(C3DVector *, long, float, long, CParti...` | `bool NParticleEngine::CPSCSpline::GetUpdateParam(C3DVector &, unsigned long, float, bool, NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long> cons...` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B1B470 | `CCharString NParticleEngine::CPSCSpline::GetGUIName(void)` | `CCharString NParticleEngine::CPSCSpline::GetGUIName(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B1B490 | `void * CPSCSpline_scalar_deleting_destructor(CPSCSpline *, int, unsigned int)` | `void * NParticleEngine::CPSCSpline::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B202C0 | `void C00b202c0::GetComponentCost(int, int, int, int)` | `void NParticleEngine::CPSCSplineBase::GetComponentCost(NParticleEngine::CParticleSystemCost &, NParticleEngine::CParticleSystem const &, float, float)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B215A0 | `bool NParticleEngine::CPSCSplineBase::Initialise(void *, unsigned long, NParticleEngine...` | `bool NParticleEngine::CPSCSplineBase::Initialise(CIEngine *, NParticleEngine::CParticleSystem &, NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned lon...` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B230C0 | `void * CPSCSplineBase_scalar_deleting_destructor(CPSCSplineBase *, int, unsigned int)` | `void * NParticleEngine::CPSCSplineBase::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00B0A060 | `NParticleEngine::CPSCSplineBase::~CPSCSplineBase(void)` | 0x00B1B490, 0x00B230C0 |
| 0x00B18780 | `NParticleEngine::CPSCAttractor::~CPSCAttractor(void)` | 0x00B18760 |
| 0x00B1AEB0 | `NParticleEngine::CPSCLight::~CPSCLight(void)` | 0x00B1AE90 |
| 0x00B206B0 | `void NParticleEngine::CPSCSplineBase::CSplineRandomOffsetData::OffsetSplinePositions(void)` | 0x00B215A0 |
| 0x00B20BA0 | `void NParticleEngine::CPSCSplineBase::CSplinePosParamData::Update(NParticleEngine::CParticleUpdateParameters<unsigned...` | 0x00B215A0 |
| 0x00B21940 | `void NParticleEngine::CPSCSplineBase::GetPointAtPos(NParticleEngine::CParticleUpdateParameters<unsigned long, unsigne...` | 0x00B1B030 |

**Not a plain rename.** The four classes were small local classes with one or two slots where Fable.exe has 32 or 33, and their deleting destructors were hand-written functions with a made-up name. A call through a missing slot would read the bytes behind the table. The kit has 14 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x0122F598 | `CEnginePrimitiveHandle` | 1 | 1 | 0 | 1 | 0 | 0x00B1A640 0x00B1AE90 |
| 0x012A04AC | `NParticleEngine::CPSCAttractor` | 32 | 1 | 0 | 32 | 0 | 0x00B18020 0x00B18760 |
| 0x012A0624 | `NParticleEngine::CPSCLight` | 33 | 1 | 1 | 33 | 0 | 0x00B1A640 0x00B1AE90 |
| 0x012A0934 | `NParticleEngine::CPSCSpline` | 32 | 1 | 0 | 32 | 0 | 0x00B1B350 0x00B1B490 |
| 0x012A0B14 | `NParticleEngine::CPSCSplineBase` | 32 | 1 | 0 | 32 | 0 | 0x00B21530 0x00B230C0 |

**Renamed homes.** 10 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x00B18760 | `?CPSCAttractor_scalar_deleting_destructor@@YIPAXPAUCPSCAttractor@@HI@Z` | `??_GCPSCAttractor@NParticleEngine@@UAEPAXI@Z` |
| 0x00B1AE90 | `?CPSCLight_scalar_deleting_destructor@@YIPAXPAUCPSCLight@@HI@Z` | `??_GCPSCLight@NParticleEngine@@UAEPAXI@Z` |
| 0x00B1B490 | `?CPSCSpline_scalar_deleting_destructor@@YIPAXPAUCPSCSpline@@HI@Z` | `??_GCPSCSpline@NParticleEngine@@UAEPAXI@Z` |
| 0x00B230C0 | `?CPSCSplineBase_scalar_deleting_destructor@@YIPAXPAUCPSCSplineBase@@HI@Z` | `??_GCPSCSplineBase@NParticleEngine@@UAEPAXI@Z` |
| 0x00B1AE40 | `?GetName_Light@global_Methods@@QAE?AVCCharString@@XZ` | `?GetGUIName@CPSCLight@NParticleEngine@@UBE?AVCCharString@@XZ` |
| 0x00B1B470 | `?GetGUIName@CPSCSpline@NParticleEngine@@QAE?AVCCharString@@XZ` | `?GetGUIName@CPSCSpline@NParticleEngine@@UBE?AVCCharString@@XZ` |
| 0x00B1AF40 | `_CPSCSpline_GetComponentCost` | `?GetComponentCost@CPSCSpline@NParticleEngine@@UAEXAAVCParticleSystemCost@2@ABVCParticleSystem@2@MM@Z` |
| 0x00B202C0 | `?GetComponentCost@C00b202c0@@QAEXHHHH@Z` | `?GetComponentCost@CPSCSplineBase@NParticleEngine@@UAEXAAVCParticleSystemCost@2@ABVCParticleSystem@2@MM@Z` |
| 0x00B1B030 | `?GetUpdateParam@CPSCSpline@NParticleEngine@@UAE_NPAVC3DVector@@JMJAAUCParticleUpdateParameters@@J@Z` | `?GetUpdateParam@CPSCSpline@NParticleEngine@@UAE_NAAVC3DVector@@KM_NABV?$CParticleUpdateParameters@KK@2@K@Z` |
| 0x00B215A0 | `?Initialise@CPSCSplineBase@NParticleEngine@@QAE_NPAXKPAUCParticleUpdateParameters@2@M@Z` | `?Initialise@CPSCSplineBase@NParticleEngine@@UAE_NPAVCIEngine@@AAVCParticleSystem@2@ABV?$CParticleUpdateParameters@KK@2@AAVCEnginePrimitiveHandle@@@Z` |

**Deleting destructors.** 4 homes of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x00B18760 0x00B1AE90 0x00B1B490 0x00B230C0. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x00B18020 | C3DVectorArray CBase CPSCAttractor CPSCBase | none |
| 0x00B18760 | CPSCAttractor | none |
| 0x00B1A640 | CPSCBase CPSCLight CRGBColour SAllocProxy | none |
| 0x00B1AE40 | global_Methods | none |
| 0x00B1AE90 | CPSCLight | none |
| 0x00B1B030 | CPSCBase CPSCSpline CPSCSplineBase | none |
| 0x00B1B350 | CPSCSpline CPSCSplineBase | none |
| 0x00B1B490 | CPSCSpline | none |
| 0x00B202C0 | C00b202c0 | none |
| 0x00B21530 | CBase CCardinalSpline CPSCBase CPSCSplineBase | none |
| 0x00B215A0 | CArray CBase CCardinalSpline CPSCBase CPSCSplineBase CSplinePosParamData CSplineRandomOffsetData | none |
| 0x00B230C0 | CPSCSplineBase | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CCardinalSpline.h | FABLE_RETAIL_CCARDINALSPLINE_TWOPOINT_CTOR | the constructor 0x00A56AA0 from two points, a tension and a flag; a declaration only | 0x00B21530 |
| engine/CPSCBase.h | FABLE_RETAIL_CPSCBASE_PEEKPARTICLESYSTEM | the accessor of the particle system, a name of both PDBs, inline in Fable.exe | 0x00B215A0 |
| engine/CPSCLight.h | FABLE_RETAIL_CPSCLIGHT_CTOR | the constructor, the destructor and the overrides of slots 2 to 6, 9, 13 to 16, 18 to 20, 25 and 32, with the names of both PDBs; declarations only, no layout change | 0x00B1A640 0x00B1AE40 |
| engine/CPSCSplineBase.h | FABLE_RETAIL_CPSCSPLINEBASE_INITIALISE_PARTS | `OffsetSplinePositions` (0x00B206B0) and the two small `Initialise` functions of the nested classes (FableWin.pdb 0x02F5CEF0 and 0x02F5E0E0), inline in Fable.exe | 0x00B215A0 |

**`const float` in an override.** The landed view of CPSCLight (`FABLE_RETAIL_CPSCLIGHT_PREPARE_PRIMITIVES_PASS28`) declares `PreparePrimitives(float, ...)`, the base class has `const float`. VC7.1 takes that as a new virtual function: the table got 34 slots, with the base function in slot 13. The new switch declares `const float`, as CPSCBase has it, and the table has 33 slots. The landed view is unchanged, because 0x00B19C60 uses it and writes no table.

**0x00B215A0 is slot 28 of 0x012A0934 and 0x012A0B14, `CPSCSplineBase::Initialise`.** The tables of the kit bind the name of both PDBs there. The row itself still had another spelling, from a local class with a wrong parameter list. It now stands on engine/CPSCSplineBase.h; the local classes are gone. Its comment also named 0x012A0B84 as a second table: that is the address of slot 28 in 0x012A0B14.

**Five functions of these tables get their names.** 0x00B1AE40 was `GetName_Light` of a local class and is slot 6 of 0x012A0624, `CPSCLight::GetGUIName`. 0x00B1B030, 0x00B1B470 and 0x00B1AF40 are slots 1, 6 and 20 of 0x012A0934, `GetUpdateParam`, `GetGUIName` and `GetComponentCost` of CPSCSpline. 0x00B202C0 is slot 20 of 0x012A0B14, `CPSCSplineBase::GetComponentCost`; its body is empty. 0x00B1B030, 0x00B1AF40 and 0x00B202C0 now stand on the shared headers.

**Tests.** - 0x00B1B470: the local class of the test declares the function virtual and const, as the row does now; it checks the same as before.
- 0x00B215A0: the function of the test has the parameter list of the row now; it checks the same as before.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00B18020, 0x00B1A640, 0x00B1B350, 0x00B21530.
- Slot names against the homes: all 260 slots of the 5 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x00B206B0: 0x00B21160.
Nothing of this kit. CCompositeSurfaceCache (0x00B2C400, 0x00B2EE00) also writes a short table; its constructor belongs into one unit with 0x00B2D9F0 and follows in another kit.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 14.
- Behaviour tests (`logs/kit_tests.log`): 14 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 14 rows pass, 0 stop.
- Call targets (step 4c): C_PRIMTAB_5: 29 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_PRIMTAB_5: 14 rows read, 2 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 14 row objects, 0 clashes; 10 new self names, 1 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_PRIMTAB_5 renamed homes 10 call sites 3 groups to look at 0
- Local classes (`local_models.py`): 14 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 156 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 4 homes, 0x00B18760, 0x00B1AE90, 0x00B1B490, 0x00B230C0, go from strong to pick-any: 4 deleting destructors.
- Full gate, all steps, on this stage: GATES_PASS on cd89c72632 (`logs/land_check.log`).

## Landing

- Queue subject: land: particle components write whole class tables, 14 rows
- Body: The constructors and deleting destructors of CPSCAttractor, CPSCLight, CPSCSpline and CPSCSplineBase stand on the shared headers, and the class tables they write have all slots of Fable.exe. The functions of these tables that had another name have the names of both PDBs.
