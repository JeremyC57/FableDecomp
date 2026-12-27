# C_FILEFONT_1: cached file, font and movie player classes with their whole class tables (5 tables)

Account C kit (second builder machine): files and fonts from the list of wrong class tables. 13 rows, 1 changed header of `engine/`, no new header. Built with `respell_batch.py prep / build` at 70f2076585, gated at bc115f6703.

**On top: what needs reading**

- **One real fault is cured, in the object of 0x00A5B760, the copy constructor of `CCachedFile`.** The row's local classes brought a wrong copy of the class's deleting destructor: it ended only the base class. The home 0x00826420 was right all the time: it calls `~CCachedFile` 0x00826380, which closes the file, releases the inner file and frees the name and the buffer. The copy is pick-any, so a link could take it for the home.
- **Three homes go from strong to pick-any: 0x00A5B760 and 0x009A4140 (`HOME_CHANGE.tsv`), and 0x009BE1B0, a deleting destructor.**
  - 0x00A5B760 is written in the class. FableWin.pdb has it in `lib_cached_file.obj` directly behind `Clone`, its first user, and before `Copy`. Ego_r.pdb has no such function, because `Clone` expands it there. Fable.exe's `Clone` 0x00A5B710 expands it too.
  - 0x009A4140, `CFontBank::CFontBank()`, is written by the compiler: the class records of Ego_r.pdb and FableWin.pdb mark it so. Fable.exe expands it in 0x009A3C20 (0x009A3C35 to 0x009A3C43) and 0x00AB8E10 (0x00AB8E2C to 0x00AB8E3C). A scan of Fable.exe finds no call of 0x009A4140 and no pointer to it.
  - 0x009BE1B0 is `CXMVPlayer`'s deleting destructor. It was a function written by hand; now it comes with the class table.
- **Seven thin rows (`OPTION_S.tsv`), all of them new.** Three stand on files that this kit does not change: 0x009A0B30 on 0x009A1090, 0x00A0A920 on 0x00A0AFE0, 0x00A5B760 on 0x00A5B710. The others stand on files of the kit: 0x009A4140, 0x009BDB40, 0x009BE1B0, 0x00AB9990.

## 1. What changes, and why

**Problem.** These rows had local classes that listed only one or two of the virtual functions, or invented one. The compiler then writes a class table that is too short or has a wrong function, and a link may take it for the right one.

**Change.** The rows use the shared headers, or they are thin rows of a file that has the whole class.

| Table | Class | Rows whose object had it wrong | Slots |
|---|---|---|---|
| 0x012724D4 | `CCachedFile` | 0x00A5B590, 0x00A5B760 | 16 |
| 0x0129AB38 | `CFontBank` | 0x009A0B30, 0x009A3C20, 0x009A4140, 0x00AB7A70, 0x00AB8E10 | 6 |
| 0x0129B3BC | `CXMVPlayer` | 0x009BDB00 | 3 |
| 0x0129C998 | `CSystemFont` | 0x00A0A920 | 2 |
| 0x0129EAD4 | `CStaticFontBank` | 0x00AB7A70 | 6 |

- **`~CFontBank` stands in the class** (`FABLE_RETAIL_CFONTBANK_DTOR_INLINE`, a switch that is there already) in 0x009A3C20 and 0x00AB8E10. The deleting destructor 0x009A0B30 expands it, as in Fable.exe. Before, their copies called it; that did the same work.
- **0x00AB8E10 takes `CBankFile` and `CFontDataBank` from their shared headers;** its own copies of these classes are gone. `TargaHeader` stays in the file, because no header has it.
- **`CXMVPlayer`'s constructor and destructor stand in one file** (0x009BDB00), with the deleting destructor that comes with the class table.
- **Changed header, by one switch that is off by default:** `CXMVPlayer.h` gets the whole class, 0x78 bytes. Bases, members and functions are in the class records of Ego_r.pdb and FableWin.pdb.
- **Names.** All are PDB names. 0x009A4140 and 0x00A5B760 stand in FableWin.pdb and Ego_d.pdb, the others in all three. Two are new: 0x00AB7A50 `CStaticFontBank::GetFontMaxHeight` (it was a free function) and 0x009BE1B0, the deleting destructor. No landed row outside the kit uses one of the old names.
- **0x00A0A920 is a thin row of the render manager's constructor 0x00A0AFE0,** the file that builds the font. A waiting name kit had the same row on 0x00A0A8F0; it was given to this kit.

**Records.** `VT_GONE.tsv`: 0x00A0A920 no longer writes the tables of `CBaseClass` and `CInitBaseClass`; 0x0099A430 and 0x0099A310 write them.

## 2. Evidence

- Slots and lengths were read from Fable.exe by the builder's table check and by gate step 6 on the finished objects: 12 OK, 1 BETTER.
- Copies: `stagecheck.sh`, which reads every copy in an object against its home in Fable.exe, found none that differs, used or unused; `usedcopies.py` found none either. 0x009A3C20 and 0x009A1090 (the file of 0x009A0B30) have functions of an unnamed namespace, which these tools cannot match by name: for these objects the number is a lower bound.
- Header readers with the switch off: 8 rows can reach `CXMVPlayer.h`. Their text and that of their tests after the preprocessor is the same before and after, values of `__LINE__` included. They were not compiled.
- Checks before the gate, with the kit applied at 70f2076585: pre-check PASS; step 4: 14 of 14 rows; step 4c: 117 references, 0 BAD; step 4d: 13 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Behaviour tests, `logs/kit_tests.log`: 13 rows, 0 not PASS. Each of the 13 rows has a new test. The old tests ran a copy of the code or nothing at all.
  - Ten tests link the row's own object. 0x009A0B30, 0x009A3C20 and 0x009A4140 include their source instead, because their files need functions or variables of an anonymous namespace.
  - 0x00A5B760's test shows the cured fault with HEAD's object: the deleting destructor ends only the base class. HEAD's object calls a name that it does not define, so for this run it was left open in the link; the lines that fail come before its first call.
  - 0x009A3C20 and 0x00AB8E10 read a whole made-up entry: name, sizes, two banks of glyphs (one of them packed in 0x009A3C20) and, in 0x00AB8E10, the image.
  - 8 deliberate errors, each in a copy of a row: all 8 tests failed. 0x009A0B30, 0x009A3C20, 0x009A4140, 0x00A0A920 and 0x00A5B760 have none.
  - The callees are stand-ins, so the tests say nothing about them.

## 3. Not checked

- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: cached file, font and movie player classes with their whole class tables (C_FILEFONT_1)`
- Body: `13 rows of the cached file, font and movie player classes had local classes, and the class tables in their objects were short or had a wrong function. They use the shared headers now. The object of CCachedFile's copy constructor no longer brings a deleting destructor that leaves the file open. No row's own function changes a byte.`
