# C_BASEDTOR_2: eight deleting destructors call `~CBaseClassNonCopyable` by its name, and two rows get retail's names

Account C kit (builder CB3). 9 landed rows; no shared header and no compiler flag changes. Two rows change the function name they stand for (section 1b).
Built with `respell_batch.py prep / build` (`--model`, `--hand`) at fc2db92336, gated at 0930214330.

**Problem.** Eight rows are deleting destructors of classes that derive from `CBaseClassNonCopyable` and have no destructor work of their own, so retail calls the base destructor `??1CBaseClassNonCopyable@@MAE@XZ` at 0x0099A300 straight away. The rows called
it by eight different made-up names (`?Dtor@CParticleUpdateParamCallback@@QAEXXZ`, `?Destroy@CRandomAcceleration@@QAEXXZ` and so on). A link finds no function under such a name.

## 1. What changes, and why

### 1a. Called names

| Row | Class | Was called | Now |
|---|---|---|---|
| 0x00A46420 | C3DSkeletalMorphParameter | `?C3DSkeletalMorphParameter_Destruct@@YIXPAX@Z`; `?DestructMember_00a45d20@@YIXPAX@Z` | `~CBaseClassNonCopyable` 0x0099A300; `~CCountedPointer<C3DSkeletalMorphParameter::CShared>` 0x00A45D20 |
| 0x00AF2360 | CParticleUpdateParamCallback | `?Dtor@CParticleUpdateParamCallback@@QAEXXZ` | `~CBaseClassNonCopyable` |
| 0x00B0F3A0 | CRandomAcceleration | `?Destroy@CRandomAcceleration@@QAEXXZ` | the same |
| 0x00B4B6C0 | CEnginePrimitiveManager2DParticleGroup | `?Dtor@CEnginePrimitiveManager2DParticleGroup@@QAEXXZ` | the same |
| 0x00B8B600 | CEnginePrimitiveRenderUtil | `?Dtor@CEnginePrimitiveRenderUtil@@QAEXXZ` | the same |
| 0x00BB1DF0 | CParticleSimulationRenderData | `?Dtor@CParticleSimulationRenderData@@QAEXXZ` | the same |
| 0x00BB6CC0 | CEnginePrimitiveManagerWeatherMask | `?CEnginePrimitiveManagerWeatherMask_dtor@@YIXPAVCEnginePrimitiveManagerWeatherMask@@@Z` | the same |
| 0x00BBD480 | CEngineSubPrimitiveParticleGroup | `?Destroy@CEngineSubPrimitiveParticleGroup@@QAEXXZ` | the same |

In the seven rows other than 0x00A46420 the row's class derives from the shared `engine/CBaseClassNonCopyable.h`, the declaration of the made-up function goes, and the call is `CBaseClassNonCopyable::~CBaseClassNonCopyable()`. In 0x00BB6CC0 the function is
a free one and the base destructor is protected, so the class names it as a friend; its member `void* vftable` goes, because the base has the table pointer. No byte of any of the seven functions changes.

### 1b. Own names

| Row | Old name | New name | Name found in |
|---|---|---|---|
| 0x00A46420 | `?C3DSkeletalMorphParameter_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GC3DSkeletalMorphParameter@@UAEPAXI@Z` | Ego_r.pdb, FableWin.pdb |
| 0x00A45D20 | `??1?$CCountedPointer@VCUnprovenPointee_00a45d20@@@@QAE@XZ` | `??1?$CCountedPointer@VCShared@C3DSkeletalMorphParameter@@@@QAE@XZ` | FableWin.pdb |

- **0x00A46420** had a written function with the made-up calls. It is now an include row (Option S) of the class's constructor 0x00A44D80: the compiler puts the deleting destructor into that object beside the class table. The text of 0x00A44D80 does not change.
  With the include the row's object also holds the other functions of that unit: the constructor `??0C3DSkeletalMorphParameter@@QAE@ABV0@@Z`, the class table, and four members of `CCountedPointer<CShared>` (default constructor, assignment, `ReleaseData`,
  `ShareData`) beside its destructor. 0x00A44D80 has them at HEAD already.
- **0x00A45D20** had a stand-in for the class the pointer points to. The deleting destructor 0x00A46420 (slot 0 of the class table 0x0129D490) destroys the member at +0x0C with it, and that member is a `CCountedPointer<C3DSkeletalMorphParameter::CShared>` in
  Ego_r.pdb. The row takes the pointee class from the shared `engine/C3DSkeletalMorph.h` (existing switches `FABLE_RETAIL_CCHARSTRING`, `FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30`, `FABLE_RETAIL_C3DSKELETALMORPHPARAMETER_CSHARED`). It had to come into this kit:
  0x00A46420 calls 0x00A45D20 under the new name, and one address has one name.
- Spelling of 0x00A46420: `egor_pdb_names.tsv` and `fablewin_pdb_names.tsv` list the function as `??_GC3DSkeletalMorphParameter@@UAEPAXI@Z`, the compiler's name in the object. `fablewin_obj_functions.tsv` and Ego_d.pdb list the same function as
  `??_EC3DSkeletalMorphParameter@@UAEPAXI@Z`, the vector form's name, which the linker lets stand for `??_G` when no array form exists.
- The manifest called 0x00A45D20 `Release`; it is the destructor. `MANIFEST_RELABEL.tsv` and `LABELS.tsv` correct that.
- Both rows keep their bytes: same instructions, only names differ.
- **Selection change** (section kind of the function in the object): 0x00A46420 goes from strong (no duplicates) to pick-any, as every deleting destructor that the compiler makes. 0x00A45D20 was pick-any and stays so.

**Changed lines beside these edits.** 0x00B0F3A0 and 0x00BBD480 had a header comment about other addresses (0x005298C0, 0x00838A00, 0x004C73B0) and a vector deleting destructor; they are scalar ones, and the comment is written new. 0x00A46420 gets a header comment.
Eight rows had no `// Leaf:` line and get one. `logs/DIFF_KINDS.txt` has every changed line. The kit adds no switch and no helper function.

## 2. Evidence

- **Address of the call**: read from Fable.exe for each row; gate step 4c compares every called name with it (0 wrong).
- **Class**: slot 0 of the class table with the class's type descriptor holds the row's address, read from Fable.exe by gate step 6: 9 OK.
- **Copies under the new names** (gate step 6b, run before the gate): six landed objects hold a function of one of the two names, three of them outside the kit; all six are identical pick-any copies. No outside copy differs.
- **Behaviour tests**: `logs/kit_tests.log`: KIT_TESTS C_BASEDTOR_2 9 rows, 0 not PASS. The tests stay as they are; each is a model of its own.

## 3. Counts by list entry

- RS1 and the plans C1, C2: **0**. The wrong names were found in the work on C_BASEDTOR_1: 10 rows were taken for this kit, 8 of them are in it, and 0x00A45D20 joined.
- Made-up names that leave `reloc_bindings.tsv`: 9 (`TABLE_CHANGES.tsv`: 8 of the base destructor, 1 of 0x00A45D20). The two old own names go too (`RENAMED.tsv`).

## 4. Not checked, and left out

- **Seven rows keep a made-up name of their own** (0x00AF2360 0x00B0F3A0 0x00B4B6C0 0x00B8B600 0x00BB1DF0 0x00BB6CC0 0x00BBD480, names like `?ScalarDeletingDestructor@...`). `LEFT.tsv` has each with its reason. They are for a later own-names kit of account C.
- `LEFT.tsv` lists every landed row that was found with a wrong name for 0x0099A300 and is not finished by this kit, with the kit it goes to: the file classes in C_CAFILE_1, the scripted actions in C_BASEDTOR_3 (not built yet), single rows with their reason.
- **0x00BB1760 and 0x00BACE50** are out: two forms were tried and both fail; `LEFT.tsv` has what was measured. 0x009A0B00 belongs to another builder of account C.
- The operator delete that the seven rows call keeps the name it has (`FreeSelf` or `operator delete`).
- The order of functions in a linked image was not looked at.

## Search for reached copies without an address

The rows were searched with the gate's own comparison (`kit/debt_changed.py`: bytes and called names) before the gate: 9 rows, none found.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: eight deleting destructors call ~CBaseClassNonCopyable by name, 0x00A46420 and 0x00A45D20 get retail's names (C_BASEDTOR_2)`
- Body: `Eight deleting destructors called the base destructor 0x0099A300 by eight made-up names; they call ??1CBaseClassNonCopyable now, seven through the shared base class header, no byte changed. 0x00A46420 is an include row of the constructor 0x00A44D80 and has the name ??_GC3DSkeletalMorphParameter (Ego_r.pdb, FableWin.pdb); 0x00A45D20 is ~CCountedPointer<C3DSkeletalMorphParameter::CShared> (FableWin.pdb). Seven rows keep a made-up own name for a later kit, reasons in LEFT.tsv.`
