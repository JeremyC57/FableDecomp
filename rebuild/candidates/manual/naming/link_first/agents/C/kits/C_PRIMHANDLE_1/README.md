# C_PRIMHANDLE_1: the engine primitive handle's constructor and destructor stand in one file and turn pick-any

5 rows, from account C. No shared header changes. The kit is the first part of C_PRIMHOMES_1 (from account B's hand-over); the other rows of that kit follow later. Every text was compared with today's landed text and measured again.

## What was wrong

- 0x0041BE50, the default constructor of CEnginePrimitiveHandle, and 0x0041C4A0, its destructor, were strong functions of classes written in the two rows. In Fable.exe both are inline functions of the class; nothing calls the two addresses, and the linker kept one copy. As strong functions they stop every kit whose rows get the whole class (step 6b of C_UITABLES_2 stopped at CIconText).
- 0x005BB9E4 stood under the same constructor name as 0x0041BE50, also strong. One name had two addresses.
- 0x005BB32E stood under a constructor with a long argument. No PDB has one.

## What changes

| Address | Name now | At HEAD | Bytes |
|---|---|---|---|
| 0x0041BE50 | `??0CEnginePrimitiveHandle@@QAE@XZ` | the same, strong | 25 |
| 0x0041C4A0 | `??1CEnginePrimitiveHandle@@UAE@XZ` | the same, strong | 93 |
| 0x0041C500 | `??_GCEnginePrimitiveHandle@@UAEPAXI@Z` | the same | 114 |
| 0x005BB9E4 | `??$__default_constructed@VCEnginePrimitiveHandle@@@std@@YI?AVCEnginePrimitiveHandle@@PAV1@@Z` | `??0CEnginePrimitiveHandle@@QAE@XZ` | 22 |
| 0x005BB32E | `??$__default_constructed_aux@VCEnginePrimitiveHandle@@@std@@YI?AVCEnginePrimitiveHandle@@PAV1@ABU__false_type@0@@Z` | `??0CEnginePrimitiveHandle@@QAE@J@Z` | 24 |

- **The unit is 0x0041BE50.** It builds one handle from engine/CEnginePrimitiveHandle.h, with switches that the header has already. The compiler then writes the constructor, Clear, the destructor and the deleting destructor, each equal to its place in Fable.exe. The small function that builds the handle stands in an anonymous namespace and is marked as scaffolding.
- **0x0041C4A0 and 0x0041C500 become Option S thin rows** of 0x0041BE50: their file only includes that file. Their local classes are gone.
- **0x005BB9E4 and 0x005BB32E** are instantiated from stlport/fable_map.h, which has both templates already.

**Names of the two STLport functions.** No PDB has them: Ego_r.pdb, Ego_d.pdb and FableWin.pdb were searched as raw files, and none holds the text `__default_constructed` (nor `_M_create_node`, so their STL is not STLport). The evidence:
- The function: both take the result's address in ecx, call CBaseClass() 0x0099A2D0, store the class table 0x0122F598 of CEnginePrimitiveHandle, clear +4 and return the address. That is `return T();` in the `__fastcall` form. 0x005BB32E ends in `ret 4` and does not read the argument: the `const __false_type&` tag of the `_aux` form. 0x005BB9E4 has the bytes of a size-shaped constructor, but the linker keeps one function per name, and the constructor is 0x0041BE50.
- The spelling: the landed pairs of the same templates, 0x00A60860 with 0x00A606C0 (`UCEntry@CChecksumCacheFile`) and 0x0082F5C0 (`VCThingPosAndOrientation@CScriptedMapBrush`). There the address of the result lies on the stack, here in ecx; VC7.1 writes both forms from the same template text, and each row is equal to Fable.exe.
- The place: both lie among the functions of CTCInventoryClothing, near map<long, CEnginePrimitiveHandle>::operator[] 0x005BBFD6, which has the same three steps inline (0x005BBFFA to 0x005BC012).

**CompilerFlags.** 0x005BB9E4 and 0x005BB32E get `/O2 /Oy /W3 /Gr` (CATALOG_EDITS.tsv: old value none), the flags of 0x00A606C0. Measured:

| Flags | 0x005BB32E | 0x005BB9E4 |
|---|---|---|
| /O2 /Oy /W3 /Gr | equal, 24 bytes | equal, 22 bytes |
| /O2 /Oy /W3 /Gr /Os | equal, 24 bytes | equal, 22 bytes |
| /O2 /Oy /W3 (none in the catalog) | differs, 26 bytes | differs, 26 bytes |

`/Gr` is needed because the templates are `__fastcall` in Fable.exe and the header does not write a convention. `/Os` is not needed: the size form comes from `#pragma optimize("s", on)`, which both rows had at HEAD, so it stays out. For the build the new value stood in a local commit on the base that held only the two CompilerFlags lines of rebuild/build_candidates.ps1. The commit was never pushed and was dropped after the build; pre-check and gate ran on the plain base with CATALOG_EDITS.tsv. The catalog's Module of the two rows becomes `std`.

## The two homes turn from strong to pick-any (step 7d)

The home(s) 0x0041BE50 and 0x0041C4A0 go from strong to pick-any. Both are on A's MAY list (2d932040ab, kit name there C_PRIMHOMES_1) and in HOME_CHANGE.tsv. Evidence: Fable.exe has the constructor inline in 57 rows and the destructor in 54 (inline_places.py, list in agents/C/state/PRIMHOMES_MAY/PLACES.txt), and holds no reference to either address. FableWin.pdb takes them from subtitle_renderer.obj and global_console.obj, two users of the class.

0x005BB9E4 and 0x005BB32E turn pick-any too; they are template functions, so the language does it.

**Outside copies.** Step 6b compared every landed object outside the kit that defines one of the two names: 78 hold the constructor and 133 the destructor. All 211 copies are pick-any and identical to the new homes, relocations included. None is strong, none differs. (Account C counted 72 and 124 on 24 December, on an older tree.)

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All 5 are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Class table.** 0x0122F598 has one slot, 0x0041C500. All 5 objects write it, and the slot is right in each (the copy of the deleting destructor equals Fable.exe, 114 bytes). At HEAD the copy differed in the objects of 0x0041BE50, 0x0041C4A0 and 0x005BB9E4.
- **Copies.** No pick-any copy in the five objects differs from its home in Fable.exe, used or unused (pk_all.py, logs/usedcopies.log).
- **Tests.** 5 of 5 pass (logs/kit_tests.log). The tests of 0x0041BE50, 0x0041C4A0, 0x005BB32E and 0x005BB9E4 check the shared functions instead of local classes. The test of 0x0041C500 is written new on the shared class: a shared, a last and an empty handle under `delete`, the order of notice and deletion, one free for each, and no free for a plain destructor call.
- **Local models.** 0 new. The local copies of CEnginePrimitiveHandle, CIVCountedPointer and the primitive's base class in all five rows are gone.

**Names closed.** 0x005BB32E and 0x005BB9E4 go to agree_std (EXPECTED_MOVES.tsv, 2 moves).

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): 0 names with another PDB signature.

**LEFT.tsv.** Empty.

**Open work.** 0x00542330 and 0x00543B30 (CIconText) needed this kit; they follow in the next UI table kit.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C f9622cd302; stage sha 0b6791a440ddcf2ca2ab23efc64a6fcff5e927bf.

## Landing

- Queue subject: land: the engine primitive handle's constructor and destructor stand in one file and turn pick-any
- Body: The constructor 0x0041BE50, the destructor 0x0041C4A0 and the deleting destructor 0x0041C500 of CEnginePrimitiveHandle come from the shared header now, and the first two are inline functions as in Fable.exe. Two functions that stood under constructor names are STLport's __default_constructed and __default_constructed_aux for the handle; both get /Gr. Every own function still equals Fable.exe.
