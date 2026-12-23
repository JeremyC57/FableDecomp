# B_HOTNAMES_1: the vertex shader inputs, the particle emitter vector, the definition getters of two classes, the memory file copy and other shared helpers take their real names, and their callers bind them

Account B link-first kit (B7), plans K3_HOT (38 rows: the urgent lines of K3_5, K3_10 and K3_13 and the calls that belong to them), O2_6B (15 rows), K3_14 (2 rows) and one caller of 0x0099A300 (0x006F9F90) and `CTCExplodingObject::OnDie` (0x00750E20). No common row or header. Built with `respell_batch.py prep / build --headers --pk-debt` (hand row edits; `logs/B_HOTNAMES_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at __BASE__, on one throwaway commit that held only the four new headers (never pushed, dropped after the build). Gated at __GATED__.

**Problem.** These functions stand at HEAD under names of generated or local models, some under a name that another function has too (`f`, `__destroy_aux` of a `CArrayHolder` pair, `resize` as `_Umove<EWeaponClass*>`). A link can then send a call to the wrong function.

| Group | Homes with a new name | Callees that these rows now call by their full names | Other rows |
|---|---|---|---|
| `std::vector<CVertexShaderInput::CStreamInfo>` (`CVertexShaderInput::DataStreams`) | `__uninitialized_copy` 0x00A5E7F0 and 0x00AB4450, `__destroy_aux` 0x00A5E900, `_M_insert_overflow` 0x00AB4540 | the copy constructor 0x00A5E0A0 of the element's vector, `__uninitialized_fill_n` 0x00AB4490 | 0x00A5D800, 0x00A5E9C0, 0x00A5EB70, 0x00AB3B40, 0x00AB4490, 0x00AB4640, 0x00B3CB30 |
| `N3DPrimitive::CVertexShaderInputStatic` and `CVertexShaderInputAnimated` (at HEAD global classes, or members of a namespace named after the row) | the constructors from flags 0x00A98680 and 0x00A98710 | `Initialise` 0x00A90560 and 0x00A90630, the class tables 0x0129DFB8 and 0x0129DFB0 | 0x00A98640, 0x00A986D0, 0x00A98760, 0x00A987B0 |
| `CVertexShaderInput` | the deleting destructor 0x00AB4690 | the constructor 0x00AB3B10, the destructor 0x00A5EB70 | 0x00AB3B10: its copy of the deleting destructor now calls `~CVertexShaderInput`, as the home 0x00AB4690 does (at HEAD `~CBaseClass`) |
| the vertex conversion of `C3DPrimitive2` | `ConvertAnimatedVertices` 0x00A90FC0, `ConvertStaticVertices` 0x00A91390, `CVertexStreamConverter`'s constructor 0x00AC44C0 (was `CFourierAnalysis`) | `CVertexStreamFormat::CalculateVertexSize` 0x00AB37B0, `CVertexStreamConverter::ConvertStream` 0x00AC4D70 | 0x00A910E0, 0x00A91180, 0x00A914B0, 0x00A92740, 0x00A931F0 |
| `std::vector<NParticleEngine::CParticleEmitterInfo>` | `__copy_backward` 0x00AF1B30 | | 0x00AF2010 |
| vectors of counted pointers | `resize(n)` 0x00A98600 (`C3DClothPrimitive`) and 0x00B840A0 (`CParticleSimulation`) | `resize(n, x)` 0x00A98540 and 0x00B83FC0 | |
| `std::vector<CGraphicFrame>` | the size constructor 0x00B2EC80 | | 0x00B2D330 |
| `std::map<unsigned long, CVertexGroupBlockOptimiser::CGroupInfo>` | `operator[]` 0x00ADBFF0 | `insert_unique` 0x00ADBA40 | |
| the map of script states | `_M_find` 0x00CD2B1C | | `GetScriptActiveStatus` 0x00CBF9CF |
| the opinion source definition | `CDefinitionManager::GetDef<COpinionSourceDef>` 0x007719C0 | | 0x007713C0 |
| the explosion definition | | `CDefClassBase::GetSubDef<CExplosionDef>` 0x00751190 (at HEAD a member of `CThingBaseDef` or `CThingDef`) | 0x00750BE0, 0x0080C3C0 |
| `std::vector<NGameText::CDataBankTextEntry>` | `__uninitialized_copy` 0x009CA4C0 | `reserve` 0x009CB1F0 and, for the group entries, 0x009CB2A0 (at HEAD `CArray::reserve`) | 0x009C82C0 |
| the symbol map's search by group | `__find_if` 0x009E6A70 | `CBasicString<char>::Compare` 0x00411570 | 0x009E7380 |
| the copy of `CMemoryFile` | `__copy` into a `CArray<unsigned char>` 0x009E9900 | `_M_insert_overflow` 0x00485B6C | 0x009E9760, 0x009E99C0, 0x00A5B650 |
| the shader resource pointer | `CCountedPointer<CShaderResource>::DeleteData` 0x0098BA10 | | 0x0098B860 (its copy: `CShaderResource` has the virtual destructor that the home deletes through) |
| `std::vector<std::pair<C3DBoundingBox, CWaterPatchMesh*>>` | `push_back` 0x00BF5FE0 | `_M_insert_overflow` 0x00BF5EE0 | 0x00BF44A0 |

**Names.** Both PDBs: 0x00AC44C0, 0x00ADBFF0, 0x00B840A0. One PDB, FableWin.pdb: 0x00A98600, 0x00A98680, 0x00A98710, 0x00B2EC80, 0x007719C0, 0x0098BA10. One PDB, Ego_d.pdb: 0x00AB4690. The STLport helpers have DESCRIPTIVE lines (one source, the element type of their callers): the PDB builds use another STL, so no PDB lists them. 0x00A90FC0 and 0x00A91390 have DESCRIPTIVE lines too: no PDB lists the two static helpers; the names stand in the landed callers 0x00A91180 and 0x00A92740.

**Headers.** No layout change of a landed class.
- engine/CVertexShaderInput.h: one add-only opt-in, off by default, `FABLE_RETAIL_CVERTEXSHADERINPUT_PEEKSTREAM`, declares the inline `PeekStream` (FableWin.pdb).
- engine/CAFile.h: one add-only opt-in, off by default, `FABLE_RETAIL_CAFILE_DEFAULT_CTOR_FORCEINLINE` (the user-declared default constructor of both PDBs, expanded in 0x009E99C0).
- engine/CDefPointer.h: one add-only opt-in, off by default, `FABLE_RETAIL_CDEFPOINTER_CEXPLOSIONDEF_RELEASE_SIZE_BODY`: `Release` and the destructor of `CDefPointer<const CExplosionDef>` in the size form of their homes 0x004D6AD8 and 0x004D9A7F. It is marked as scaffolding, the same device as the landed one for `CTargetingDef`.
- engine/CTCExplodingObject.h: one add-only opt-in, off by default, `FABLE_RETAIL_CTCEXPLODINGOBJECT_ONDIE`, declares `OnDie`, the override of slot 13 (both PDBs).
- New: engine/CVertexStreamConverter.h (an empty class; both PDBs), engine/N3DPrimitive_CVertexShaderInputStatic.h and engine/N3DPrimitive_CVertexShaderInputAnimated.h (RTTI class tables 0x0129DFB8 and 0x0129DFB0, base CVertexShaderInput, no member of their own), engine/NParticleEngine_CParticleEmitterInfo.h (12 bytes, Ego_r.pdb; the text is account C's, whose kit C_RES_1 uses it too).

**Class tables.** 0x00750BE0 declares `CTCExplodingObject`'s virtual functions (FableWin.pdb) on the shared `engine/CTCBase.h`: the table 0x01269674 has its 28 slots instead of 1, and every slot has the function retail stores there; slot 13, `OnDie` 0x00750E20, takes its PDB name with it. The row's copy of slot 0 (0x007512A0, 30 bytes, equal) is booked in `NOHOME_BOOK.tsv`. 0x00A98760 and 0x00A987B0 emit the table 0x0129D578 as `CVertexStreamFormat`, the class that its RTTI names; at HEAD it was `CVertexFormat` (`VT_GONE.tsv`). Every other table is right in every slot, or its result is word for word HEAD's. Slot 0 of 0x0129D578 is `CVertexStreamFormat`'s deleting destructor 0x00A5E670 (48 bytes); six rows store the table and so emit a copy of it, booked in `NOHOME_BOOK.tsv` with that address.

**Copies with a debt line** (`PK_DEBT.tsv`). 0x009E99C0 and 0x006F9F90 each gain a copy of `CAFile::~CAFile` (5 bytes, a jump to `~CBaseClassNonCopyable` 0x0099A300). Nothing refers to them. The landed 0x009E97B0 emits the same one: comdat_cmp IDENTICAL, bytes and relocation names. They count as different only because the binding table gives 0x0099A300 (a vftable store and a `ret`, `~CBaseClassNonCopyable`) the name `~CAFile` as well; retail expands the implicit `~CAFile` and has no body of its own for it.
0x006F9F90 (`NAnimationEvents::CManager::LoadBinary`) is one of the eleven landed rows that called the address by that name: it set `FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY`. Without that line it matches as before and calls the base's destructor. Account C and another kit of account B hold the other ten; the table line and these debt lines go when C_BASEDTOR lands.

**Home changes, strong -> pick-any (rule 3).** Homes: 0x00A5E7F0, 0x00A5E900, 0x00A5EB70, 0x00A98600, 0x00A98640, 0x00A98680, 0x00A986D0, 0x00A98710, 0x00AB4450, 0x00AB4690, 0x00AF1B30, 0x00B840A0, 0x007719C0, 0x009CA4C0, 0x0098BA10, 0x00BF5FE0 (16).

**Inline constructors.** 0x00A98680 and 0x00A98710, the constructors of the two vertex shader inputs from flags, are inline in the class now: 0x00A90FC0 and 0x00A91390 expand them, as retail does, and FableWin.pdb takes their out-of-line copies from engine_resource_manager.obj, while the class's own functions stand in lib_3d_primitive_2.obj. The default constructors 0x00A986B0 and 0x00A98740 are not in the kit and keep their names of HEAD: the PDBs give them the class's own object, where the five rows that expand them stand as well, which proves no inline body, and as strong definitions under the right name they would clash with the copies that those five rows emit. The right form is one source for all seven; the two names stay open.

**Generated destructors (rule of 2026-12-19, four conditions).** 0x00A5EB70, 0x00A98640 and 0x00A986D0 go from a written body to the compiler-generated destructor (`HOME_CHANGE.tsv`). The other eleven homes are template functions or deleting destructors.
1. The type records of Ego_r.pdb and of FableWin.pdb both flag `~CVertexShaderInput`, `~CVertexShaderInputStatic` and `~CVertexShaderInputAnimated` as compiler-generated, and their default constructors as written.
2. Retail stores no vftable of the class in any of the three bodies (at HEAD the written forms need `__declspec(novtable)` for that).
3. All three match, with the class from its shared header.
4. The names are the PDBs' and stay.

**Copies.** __OUTSIDE__
Copies that differ from their homes, each as at HEAD (size in bytes):
- 0x00A91180: not called 0x00485B18 (58), 0x00486189 (85)
- 0x00A914B0: not called 0x00A987B0 (30)
- 0x00A92740: not called 0x00A98760 (30), 0x00485B18 (58), 0x00486189 (85)
- 0x00A931F0: not called 0x00A98760 (30)
- 0x00B3CB30: called 0x00B3EA70 (247); not called 0x00A27350 (5), 0x00B3E920 (95)
- 0x009CB1F0: called 0x009CABC0 (35)
- 0x00A5B650: not called 0x0050D5B0 (53), 0x00485B18 (58)
- The two called ones are no names whose home this kit changes.

**Row specialization.** 0x00BF44A0 forces the two-value constructor of `std::pair<C3DBoundingBox, CWaterPatchMesh*>` inline (marked "Fidelity: scaffolding, not retail", with the forms that fail): retail expands it, the shared header's plain constructor is called (180 bytes against 208). HEAD forced the constructor of a made-up record `SBoxedWaterPatch` in the same place; that record and its strong `push_back` with a body of its own are gone.

**A strong stand-in that goes.** 0x009E6A70 defined `?Compare@@YIJPBD0@Z` itself; its new text calls the string class's `Compare` 0x00411570. Seven other rows (0x004AF610, 0x004B9250, 0x0076DF90, 0x00D91320, 0x00DCDF60, 0x00E3AC70, 0x00F058D0) each define that stand-in strong with the same 40 bytes, and 0x004636CF has a copy of its own, as at HEAD.

**Names that stay split.** 0x00A5E9C0: 0x00A5D8B0 binds it as `CArray<SStreamInput>::operator=`. 0x0098B860: 0x00B3B5D0. 0x00411570: 0x008330D0, 0x006D41F0 and 0x00787F29. All as at HEAD.

**EXPECTED_MOVES (__NM__).** __MOVES__

**Tests.** 54 unchanged. The test of 0x00BF5FE0 is new text on the shared vector and `engine/C3DBoundingBox.h`: it called the row by its placeholder name. It checks the same values as before (the copied record, the finish pointer, and the five arguments of the overflow call) and also the size of the pair and that nothing is written past the first element.

**Local classes.** `logs/LOCAL_MODELS.tsv` lists every class model that a row of the kit writes itself: __LOCALCOUNT__. New ones: 0x009CB1F0 names the element's text pointer target `CTextEntry` (engine/NGameText_CDataBank.h has the class with its members; this row only copies and releases the pointer), 0x009E6A70 has the predicate `CPred_HasGroupName` of both PDBs (no shared header; the caller 0x009E7380 has it at HEAD).

## Landing

- Queue subject: land: B_HOTNAMES_1, the vertex shader inputs, the particle emitter vector, two definition getters, the memory file copy and other shared helpers take their real names, 55 rows
- Body: 55 rows, add-only opt-ins in engine/CVertexShaderInput.h, engine/CAFile.h, engine/CTCExplodingObject.h and engine/CDefPointer.h, four new headers, one new test text, no catalog flag, two PK_DEBT lines. No order with other kits.
