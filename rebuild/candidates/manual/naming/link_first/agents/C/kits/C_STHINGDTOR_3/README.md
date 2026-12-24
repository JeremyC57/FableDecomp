# C_STHINGDTOR_3: 13 rows with their own model of `CScriptThing` get retail's deleting destructor

Account C kit (builder CB3), from the list of reader R5 for home 0x004AB170 (24 December): the rows where the switch of C_STHINGDTOR_1 and _2 does not reach, because they describe `CScriptThing` in their own text. 13 landed rows. No shared header, no test, no compiler flag and no name changes.
Built with `respell_batch.py prep / build` (`--model`) at e5d8e6e9fc; at 6a870dba9a none of the files that the build reads had changed, so its objects were taken. Gated at ecdbe3bc83.

**No row is a plain one-line edit except two.** By what changes:

| Rows | What changes in the source |
|---|---|
| 0x00E83A20 0x00EB75F0 | one line: the empty body of `~CScriptThing` |
| 0x00D34470 0x00EA76E0 0x00EAE910 | the row's own struct for the pointer member goes, `CCountedPointer<CScriptThing>` from `engine/CCountedPointer.h` takes its place, and the empty body |
| 0x00DC8890 | the same; its two pointer members `PImp_Data` and `PImp_Info` become the one member `PImp`, and the constructor clears that one |
| 0x00D1F610 0x00DC8030 0x00DDE940 0x00E0D6A0 0x00E6F040 0x00ED41D0 0x00ED45A0 | the same, and the destructor, which released the pointer by hand, becomes virtual with an empty body; the compiler writes the release |
| 0x00E0D6A0 | also: five placeholder virtuals `v01` to `v05` and `GetPos` are replaced by the whole list of slots 1 to 78 from `engine/CScriptThingSlots.h`, and the `// Leaf:` line gets the full name of the function |

## 1. What changes, and why

**The deleting destructor.** Fable.exe has one `??_GCScriptThing@@UAEPAXI@Z`, at 0x004AB170, 87 bytes long, with `~CScriptThing` written out in it: release of the counted pointer, then the call of `~CBaseClass`. The copies in these 13 objects had another form. The class table of `CScriptThing` in the same object refers to the copy, so it is used: a link that takes it gets a function that Fable.exe does not have.

**The pointer member.** Ego_r.pdb has `PImp`, a `CCountedPointer<CScriptThing>`, at +4. Ten rows had it as a struct of their own or as two raw pointers. The shared template gives the same layout and the release that retail's bytes have.

**0x00E0D6A0.** With the placeholder names, slots 1 to 5 of the class table in this object named functions that do not exist. With the shared list each slot has the landed name.

No class model is new in any row; the ones that were there become smaller.

**Effect, measured on the objects before and after** (every section except debug data; `logs/STHING_COPIES.tsv` has one line per row, made by `logs/copyform.py`):
- `??_GCScriptThing@@UAEPAXI@Z` changes in all 13 objects and is now the 87 bytes of 0x004AB170. In 0x00D34470 0x00DC8890 0x00E83A20 0x00EA76E0 0x00EAE910 0x00EB75F0 it was a 30-byte form that called `~CScriptThing`; those six objects get their own 66-byte copy of the destructor. In the other seven it had 87 bytes too, but the instructions stood in another order: the class table was stored after the first read of the counted pointer, in Fable.exe before it. `~CScriptThing` (66 bytes) changes in the same way.
- `??1?$CCountedPointer@VCScriptThing@@@@QAE@XZ` (53 bytes) comes with the shared template in the 11 rows that take it; its constructor (16 bytes) takes the place of the one of the row's own struct in 0x00D34470 0x00EA76E0 0x00EAE910 and is new in 0x00DC8890.
- 0x00DC8890: the constructor of its `CScriptThing` keeps its 26 bytes in size and changes inside: it clears the one member through the template.
- 0x00E0D6A0: the class table grows from 7 slots to the 79 of Fable.exe.
- No own function changes a byte. No other landed row includes one of the 13, so no thin row is compiled again.

## 2. Evidence

- **Form of the function**: read from Fable.exe at 0x004AB170 (87 bytes); the landed row and the copies in this kit equal it.
- **Checks before the gate**, with the kit applied at 0c642cb3ab: pre-check PASS; step 4: 13 of 13 rows; step 4c: 311 references, 0 BAD, 1 stand-in names as at HEAD; step 4d: 13 rows, 0 differ; step 6b: exit code 0, 0 clashes, 1 strong copies as at HEAD; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- **Class tables**: gate step 6: 13 OK.
- **Behaviour tests**: `logs/kit_tests.log`: 13 rows, 0 not PASS.

## 3. Counts by list entry

- Full scan of used copies (reader R5, 24 December): home 0x004AB170: **13** of 328 used copies that differ from Fable.exe. With C_STHINGDTOR_1 and _2: 254 of 328.

## 4. Not checked, and left out

- 0x00704A80, from the same list, is not in the kit: its `PImp` has no destructor and the row needs the shared `CCountedPointer` first.
- The other copies of these objects that differ from their landed function are not part of this kit (section below).
- The order of functions in a linked image was not looked at.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 3 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 3 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 0.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??1CIsThingAlive@NScript@@UAE@XZ` | 0x00E241B0 | 1: 0x00D1F610 | 0x00D1F610 |
| `??_GCIsThingAlive@NScript@@UAEPAXI@Z` | 0x00CDF160 | 1: 0x00D1F610 | 0x00D1F610 |
| `??_GCV_MazeResearchScript@NScript@@UAEPAXI@Z` | 0x00EA86C0 | 1: 0x00EA76E0 | 0x00EA76E0 |

## Landing
- Queue subject: `land: 13 rows with their own CScriptThing make retail's deleting destructor of it (C_STHINGDTOR_3)`
- Body: `Fable.exe has one deleting destructor of CScriptThing, with the destructor written out; the copies in these 13 rows had another form. The rows take the counted pointer from its shared header and leave the release to the compiler; their copies equal 0x004AB170. No own function changes a byte.`
