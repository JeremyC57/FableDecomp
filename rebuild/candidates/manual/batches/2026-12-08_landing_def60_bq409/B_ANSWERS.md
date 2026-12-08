# Answers to account B's binding questions (RULING_QUESTION_00409730.md, "Other points for the landing") -- agent DEF60, run bq409

## (a) `??0?$CArray@D@@QAE@I@Z` bound to 0x00410F30

**The binding is wrong, and so are both selves: 0x00410F30 and 0x00411910 are swapped.**
- 0x00410F30 is `std::vector<char>::vector(size_type)`.
- 0x00411910 is `CArray<char>::CArray(unsigned int)`.

**There is no 19-byte `CArray<char>(n)` wrapper in retail.**
- The 19-byte copy in B's object came from `FABLE_RETAIL_STLP_VECTOR_N_OUTOFLINE`: the size constructor inlined, `vector(n)` declared only.
- Retail's `CArray<char>(n)` is a 77-byte body with `vector(n)` expanded into it, as the landed `CArray<unsigned char>(n)` 0x00514E20 is.

Evidence (runs/bq409/evidence/):
1. **Retail has exactly four identical 77-byte 1-byte-fill size-constructor bodies** (RETAIL_IDENTICAL_77B_BODIES.txt): 0x00410F30, 0x00411910,
   0x005136B0 and 0x00514E20.
   - They form two pairs, a `vector<T>(n)` and a `CArray<T>(n)` for T = char and for T = unsigned char.
   - The pairs are unfolded: two COMDATs with two names each, as the landed 0x005136B0 / 0x00514E20 already are.
   - The FableWin.pdb name set has all four names: `??0?$CArray@D@@QAE@I@Z` 0x0188ADB0, `??0?$vector@DV...@QAE@I@Z` 0x0188E700, `??0?$CArray@E@@QAE@I@Z`
     and `??0?$vector@EV...@QAE@I@Z`.
   - No PDB name set has any `vector<signed char>` symbol, so 0x00410F30's landed self was a pure stand-in.
2. **Retail callers (RETAIL_CALLERS_00410F30_00411910.txt, E8/E9 scan; no absolute references):**
   - 0x00410F30 is called only from CWorld::LoadQuestsFromFile (0x004A0DCF) and CWorldMap::LoadFromFile (0x00507DDE).
   - 0x00411910 is called only from VerifySignature (0x004098E7), CQuestManager::LoadGameState (0x004B63F7), ReadPresizedString (0x009963F7),
     OpenRetailBank (0x009A8ABE), CConsole::RunScript (0x009EC8E1) and CEngineWorldMap::LoadWaterData (0x00B41FD0).
   - Every one of these call sites sits inside a larger body; none is a `ret 4` stub.
3. **FableWin (debug build, nothing inlined; FABLEWIN_CALLERS_CArrayD_vectorD.txt)** splits the callers exactly the same way.
   - The twins of the two 0x00410F30 callers call `vector<char>(n)` 0x0188E700:
     - LoadQuestsFromFile 0x01B42098;
     - LoadFromFile 0x01C79A1F.
   - The twins of all six 0x00411910 callers call `CArray<char>(n)` 0x0188ADB0:
     - VerifySignature 0x01884954;
     - LoadGameState 0x01C4B631;
     - ReadPresizedString 0x03081BB4;
     - OpenRetailBank 0x02FD0C25;
     - RunScript 0x030AC8E3;
     - LoadWaterData 0x02D5FE6E.
4. **PDB order** gives no tie-break.
   - Ego_r's live module streams do not list either size constructor.
   - FableWin is incrementally linked.
   - The call-site split in point 3 is the discriminator.

The fix is run bq409:
- **Selves.** 0x00410F30 becomes `??0?$vector@DV?$allocator@D@std@@@std@@QAE@I@Z`. 0x00411910 becomes `??0?$CArray@D@@QAE@I@Z`, the engine/CArray.h explicit
  instantiation with `FABLE_RETAIL_STLP_FILL_CHAR`; without it the generic fill loop keeps `vector(n)` out of line, the 19-byte shape.
- **Table.** Both table lines are swapped, and the made-up `??0CByteArray@N_00411910@@QAE@K@Z` line is deleted.
- **Callers.** All 8 retail callers are made to call the right spelling. The CArray callers use the existing `FABLE_RETAIL_CARRAY_SIZE_CTOR_OUTOFLINE` opt-in.
  LoadFromFile's buffer becomes `std::vector<char>`, as FableWin and the Xbox PDB type it.

**Your row 0x00409730 is in the run.**
- Its `FABLE_RETAIL_STLP_VECTOR_N_OUTOFLINE` is replaced by `FABLE_RETAIL_CARRAY_SIZE_CTOR_OUTOFLINE`.
- The row stays RELOCATION_MATCH PASS, strict and non-strict, and its 19-byte pick-any copy is gone.
- Without this change the swap would break it: its leaf would call `vector<char>(n)`, which then binds to 0x00410F30.
- That is ruling R60-1 in RULINGS_NEEDED.tsv: land it with bq409, or B re-lands the one-line change.

## (b) `??1CAFile@@UAE@XZ` reaching 0x0099A300

**It is an ICF fold.** The fold_list.tsv line is in FOLD_LIST_ADDS.tsv. Evidence is in runs/bq409/evidence/fold/ and CAFILE_DTOR_TYPES.txt.
- **Retail.** Retail ~CDiskFileWin32 0x00401630 ends `jmp 0x0099A300` (0x00401649); that is the call to its base destructor, ~CAFile.
- **Type records.** Both Ego_r and FableWin mark ~CAFile `public virtual compiler-generated`.
- **Compile.** Compiled with ~CBaseClass / ~CBaseClassNonCopyable in the TU (as the landed 0x0099A300 row), the implicit ~CAFile is `c7 01
  <dir32 ??_7CBaseClass@@6B@> c3`. That has the same bytes and relocation as ~CBaseClassNonCopyable, and is a reloc-masked match of 0x0099A300.
- **PDB names.**
  - Kept = Ego_r + FableWin: Ego_r has only ??1CBaseClassNonCopyable@@MAE@XZ (7 bytes), with no ~CAFile symbol.
  - Folded = FableWin only (0x018713E0).
- **Header note.** engine/CAFile.h's `FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY` declares a user destructor that both PDBs call compiler-generated. A
  user-declared destructor changes nothing in the class's layout or vtable here, but the R1 ruling ("default constructors follow retail's
  PDBs") suggests the implicit form. Not changed (FLAGS.tsv F60-2).
- **Caveat (FLAGS.tsv F60-1).** The four identical 77-byte bodies in (a) are not folded, while this 7-byte body is. Whatever kept the size
  constructors apart, the ~CAFile fold is directly shown by ~CDiskFileWin32's jump.
