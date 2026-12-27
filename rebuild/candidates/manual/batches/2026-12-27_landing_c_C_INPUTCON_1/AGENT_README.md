# C_INPUTCON_1: input and console classes with their whole class tables (8 tables)

Account C kit (second builder machine): input and console from the list of wrong class tables. 17 rows, 5 changed headers of `engine/`, no new header. Built with `respell_batch.py prep / build` at 44c94007f6, gated at 301c18398e.

**On top: what needs reading**

- **Two real faults are cured, both in a deleting destructor that comes with a class table.** The copies are pick-any, so a link could take them for the real functions.
  - 0x00A0D290's object: the deleting destructor of `CAInputProcess` only ended the base class. Fable.exe's 0x00A0D410 calls `Cleanup` and takes the process out of its manager first. With the short copy the manager would keep a pointer to a deleted process.
  - 0x00A0D4A0's object: the deleting destructor of `CInputProcessManager` only ended the base class. Fable.exe's 0x00A0D950 calls `RemoveAllInputProcesses` first.
- **Two homes go from strong to pick-any: 0x00414F30 and 0x00A5FDA0.** Both get a new name.
  - 0x00414F30, `CConsoleCommandBase`'s constructor for one parameter. Its body stands in the class: Fable.exe expands it in 0x006BBC30 (0x006BBCED to 0x006BBD03, and again at 0x006BBDA5) and calls it from 0x009ED190. FableWin.pdb has it in `global_console.obj`, which only registers commands, as number 460 beside its sister 457; the class's own functions stand in `lib_console2.obj`. Ego_r.pdb has no copy of it. The landed 0x006BBC30 emits a pick-any copy, so a strong home would clash.
  - 0x00A5FDA0, STLport's `__copy` for `CCountedPointer<CJoystick>`, a template function.
- **Eight thin rows (`OPTION_S.tsv`), six of them new.** 0x00A0D410 and 0x00A673B0 were thin rows before; their text, name and flags stay, their object changes with the parent.
- **`/Gr` for 0x00A5FFD0 and its thin row 0x00A5FDA0 (`CATALOG_EDITS.tsv`).** For STLport's `__destroy_aux` Fable.exe loads edx at 0x00A60018 and ecx at 0x00A60022, pushes only the tag, and calls 0x009F6750, which reads the two registers (0x009F6752, 0x009F6754). STLport gives this function no calling convention.
- **0x00414F30 has one small file-local helper** that builds a derived command, as the landed 0x00414F90, 0x00414FC0 and 0x009EFFF0 have. Without it the file would not emit the constructor.
- **0x009ED190 defines `CConsoleCommandParameters`' constructor for one type as `inline`,** because Fable.exe expands it there. The object has a pick-any copy beside the strong home 0x009EBB30, as at HEAD.

## 1. What changes, and why

**Problem.** These rows had local classes that listed only one or two of the virtual functions, or invented one. The compiler then writes a class table that is too short or too long, and a link may take it for the right one.

**Change.** The rows use the shared headers, or they are thin rows of a file that has the whole class.

| Table | Class | Rows | Slots |
|---|---|---|---|
| 0x0122E5C8 | `CConsoleVariable` | 0x009ED190 | 5 |
| 0x0122E638 | `CConsoleCommandBase` | 0x00414F30, 0x009ED190 | 6 |
| 0x0129C3E4 | `CGenericVar` | 0x009EA150, 0x009EA6C0, 0x009EFDF0 | 6 |
| 0x0129C4E0 | `CConsoleCommand<CConsole>` | 0x00414F30, 0x009ED190 | 6 |
| 0x0129CA10 | `CAInputProcess` | 0x00A0D290, 0x00A0D2D0, 0x00A0D3D0, 0x00A0D410 | 9 |
| 0x0129CA38 | `CInputProcessManager` | 0x00A0D4A0, 0x00A0D810, 0x00A0D950 | 1 |
| 0x0129D620 | `CInputManagerDX` | 0x00A5FFD0, 0x00A5FDA0 | 3 |
| 0x0129DBC4 | `CMouse` | 0x00A66F20, 0x00A673B0 | 18 |

- **0x00A673A0 gets its real name,** `CMouse::SetHasInputFocus`. With it the table 0x0129DBC4 is right in the landed 0x00A66F80 too, which does not change.
- **Files that hold more than one function,** as Fable.exe's code shows: `CAInputProcess`' constructor, `RemoveFromInterface` and destructor (0x00A0D3D0); `CInputProcessManager`'s constructor and destructor (0x00A0D4A0); `CGenericVar`'s constructor with 0x009EA6C0. A caller there expands a function of the same file.
- **Changed headers, each by switches that are off by default:** `CLinkedList.h`, `CAInputProcess.h` (the list position as a member with its own constructor), `CGenericVar.h` (default constructor, `InitAsType`), `CConsoleCommandBase.h`, `CConsoleVariable.h` (the constructors that 0x009ED190 uses). Every added member is in the class records of Ego_r.pdb and FableWin.pdb. In `CLinkedList.h` and `CConsoleVariable.h` one existing size check has its line number pinned, so that nothing changes for readers.
- **Names.** 0x00414F30: FableWin.pdb and Ego_d.pdb, and the class record of Ego_r.pdb. 0x00A673A0: all three PDBs. 0x00A5FDA0: in no PDB, because the PDB builds use another STL; spelt as in the landed 0x00A2B340 and 0x00A95C00, with a DESCRIPTIVE line. No landed row outside the kit uses one of the old names.

**Records.** `LABELS.tsv`, `MANIFEST_RELABEL.tsv`, `ORACLE_EDITS.tsv`: the name of 0x00A5FDA0. `VT_GONE.tsv`: tables of two invented classes that the rows no longer write. `EXPECTED_MOVES.tsv` has one line corrected by hand: 0x00A5FDA0 goes to `agree_descriptive`, not to `agree_std`, because of its DESCRIPTIVE line.

## 2. Evidence

- Slots and lengths were read from Fable.exe by the builder's table check and by gate step 6 on the finished objects: 15 OK, 2 BETTER.
- Copies: C's reader found no copy that differs from its home in any object, used or unused.
- Header readers with the switches off: 399 rows can reach one of the five headers. Their text and that of their tests after the preprocessor is the same before and after, values of `__LINE__` included. They were not compiled.
- Checks before the gate, with the kit applied at 44c94007f6: pre-check PASS; step 4: 19 of 19 rows; step 4c: 217 references, 0 BAD, 6 calls whose name is not that of the home (0x009ED190 calls `ConsoleConsoleListContainingString` 0x009EB590, `SendMessageToUser` 0x009EB260 and the list's `clear` 0x009EE7B0; 0x00A0D2D0, 0x00A0D3D0 and 0x00A0D410 call `RemoveInputProcess` 0x00A0D780; the landed rows of these four homes still have an invented class or argument in their name); step 4d: 17 rows, 0 differ; step 6b: exit code 0, 0 clashes, 1 strong copy as at HEAD; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Behaviour tests, `logs/kit_tests.log`: 17 rows, 0 not PASS. Each of the 17 rows has a new test that links the row's own object.
  - 0x009ED190: the test reads the 14 commands and the variable that the function registers, each with its name, handler and parameter types, once with an empty and once with a filled map.
  - Two tests show the cured faults with HEAD's objects: 0x00A0D290 (the process stays in its manager's list) and 0x00A0D4A0 (the input processes are not removed). HEAD's object calls names that exist nowhere, so for this run they were left open in the link; the lines of the test that fail come before the first call of one of them.
  - 17 deliberate errors, each in a copy of a row: all 17 tests failed. 0x00A673B0 (made by the compiler) and 0x009EFDF0 (its body stands in the shared header) have none.
  - The callees are stand-ins, so the tests say nothing about them.

## 3. Not checked

- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

1 in 1 row. The bytes of the copy equal Fable.exe. The column "Fable.exe calls" has the name of HEAD; this kit gives the home 0x00A5FDA0 the name that the copy calls.

| Row | Copy | It calls | Fable.exe calls | At HEAD already |
|---|---|---|---|---|
| 0x00A5FDA0 | `??1CInputManagerDX@@UAE@XZ` | `??$__copy@PAV?$CCountedPointer@VCJoystick@@@@PAV1@H@std@@YIPAV?$CCountedPointer@VCJoystick@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z` | 0x00A5FDA0 `?Move_CountedPointer_00a5fda0@@YIPAUCCountedPointer@@PAU1@00USIteratorTag@@1@Z` | **no** |

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: input and console classes with their whole class tables (C_INPUTCON_1)`
- Body: `17 rows of the input and console classes had local classes, and the class tables in their objects were short, long or had an invented function. They use the shared headers now. Two functions get their real names, and one STLport template function gets its STLport name. No row's own function changes a byte.`
