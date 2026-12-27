# C_CODACTOR_1: the constructors of CCoda3DSource and CCodaEnvironment get their class and their class table

Account C link-first kit, 4 rows, all edited.

- The two constructors 0x00C3D970 and 0x00C3CEA0 are what the kit is about.
- 0x00C3DB80, CCodaContext::Create3DSource, sets one new opt-in. Its bytes do not change.
- 0x01215000, the unwind code of 0x00C3DB80, includes its file. Only a comment changes: it says when the code runs.

## What was wrong

- 0x00C3D970 was landed on the class `C3DAnimationUtil`, 0x00C3CEA0 on the stand-in `CVtable_012b5a84`. Each row had a class of its own in its file, and the class table that its object wrote was not the one in Fable.exe (0x012B5AB0 with 9 slots, 0x012B5A84 with 1 slot).
- The landed row CCodaContext::Create 0x00C3DFD0 calls both by their right names already, `??0CCoda3DSource@@QAE@XZ` and `??0CCodaEnvironment@@QAE@XZ`. So each address had two names.

Of all landed rows that hold one of the class tables between 0x012B5400 and 0x012B7B88, the GameCODA part of the audio code, these are the last two whose table differs from Fable.exe.

## What changes

- 0x00C3D970 becomes a thin row of CCodaContext::Create3DSource 0x00C3DB80, whose file emits the constructor (18 bytes) and the whole table.
- engine/CCoda3DSource.h: with the new opt-in FABLE_RETAIL_CCODA3DSOURCE_IMPLICIT_CTOR, off by default, the class declares no default constructor and the compiler makes it. Only 0x00C3DB80 sets it.
- 0x00C3CEA0 becomes a thin row of CCodaContext::CreateEnvironment 0x00C3DDE0, whose file emits the constructor (25 bytes) and the whole table. The constructor stands in the class body in engine/CodaEnvironment.h, as at HEAD: `CCodaEnvironment():m_pReverb(0){}`.

## Selection: both go from strong to pick-any

EXTRA_RULES.md, section "2026-12-26 the GameCODA library's records decide the form of a function (owner)", allows this for these two addresses when four points hold. The library is GameCODA 2.10, CODAApi.lib and CODAApiDbg.lib.

**1. The record.**

- 0x00C3D970: the type records in CODAApiDbg.lib give both constructors of CCoda3DSource the attribute 0x103. The bit 0x100 says that the compiler made them. So the class declares no default constructor here.
- 0x00C3CEA0: the constructors of CCodaEnvironment have 0x3, without that bit, so this one was written. Both libraries hold it as a pick-any COMDAT (selection 2) in CodaContext.obj. In the debug library the functions of the same .cpp file stand in the plain code section, for example the constructor of CCodaContext. So it was written in the class body.
- For comparison: the constructor of CCoda2DSource has 0x3 and is strong, in Coda2DSource.obj.

**2. The bytes.** Both functions of CODAApi.lib equal Fable.exe over their whole length, relocation fields masked (logs/control/libbytes.txt, with the program beside it):

| Function | Length | Bytes that differ | First field | Second field |
|---|---|---|---|---|
| 0x00C3D970 | 18 | 0 | `??0CCodaSource@@QAE@XZ`, in Fable.exe 0x00C42D60 | `??_7CCoda3DSource@@6B@`, in Fable.exe 0x012B5AB0 |
| 0x00C3CEA0 | 25 | 0 | `??0CCodaObject@@QAE@XZ`, in Fable.exe 0x00C4CF20 | `??_7CCodaEnvironment@@6B@`, in Fable.exe 0x012B5A84 |

**3. Fable.exe agrees.**

- Each constructor is expanded in a function of another class: the first in CCodaContext::Create3DSource (0x00C3DC82), the second in CCodaContext::CreateEnvironment (0x00C3DE51).
- Each address stands once in the code, where CCodaContext::Create 0x00C3DFD0 passes it on for an array (0x00C3E109, 0x00C3E1F5).
- The other functions of the two classes stand together elsewhere, 0x00C41060 to 0x00C41FB0 and 0x00C40750 to 0x00C40D10. The two constructors stand among the functions of CodaContext.cpp. The constructor of CCoda2DSource, the strong one, stands with its own file's functions (0x00C44580) and is called, not expanded (0x00C3DADF).
- The order of the functions: CodaContext.obj in CODAApi.lib has 88 functions. 41 of them are named rows in Fable.exe, and 37 of the 41 stand there in the order of the library's object (logs/control/order.txt, with the program beside it). Both constructors are among the 37: 0x00C3CEA0 between `??0CCodaListener` 0x00C3CE50 and `??1CCodaEnvironment` 0x00C3CEC0, 0x00C3D970 directly behind `??_ECCoda3DSource` 0x00C3D910 and before `?Is3D@CCoda3DSource` 0x00C3D990. The four that stand elsewhere are `??_H` 0x004038C0, which the linker took from another object, `~CCodaContext` 0x00C3CB30, its deleting destructor 0x00C3CBB0, and `??_ECCodaEnvironment` 0x00C3D0F0.
- Nothing found in Fable.exe speaks against the form. But Fable.exe alone does not prove it either: a constructor written in CodaContext.cpp would be expanded there too, and the order is no proof by itself.
- The library is another version. What differs is the number of virtual functions: the class table of CCoda3DSource has 16 slots there and 9 in Fable.exe, that of CCodaEnvironment 11 and 1. Neither constructor depends on it. The place of m_pReverb, +0x7C, is the same, as it is part of the equal bytes. (The debug library's records give both classes four bytes more, 480 and 132 against 476 and 128, and m_pReverb at +0x80.)

**4. The row's own bytes** equal Fable.exe (section "Proof"), and both addresses stand on the MAY list (home_change.py).

The owner's words on these two addresses, 2026-12-26: "They may follow the form if retail did it that way". The library's records, the bytes and the order together are the reason to say that retail did.

A ruling of 2026-12-18 in EXTRA_RULES.md made 0x00C3D970 a thin row of 0x00C3DFD0. It is a thin row of 0x00C3DB80 now, as account A agreed on 2026-12-26: the file of 0x00C3DB80 emits the constructor, that of 0x00C3DFD0 only calls it.

## Proof

- **Bytes.** 18, 25 and 335 bytes (0x00C3D970, 0x00C3CEA0, 0x00C3DB80 with the new opt-in), compared with the relocation fields masked, and the length: equal. Every call and data reference goes to the address it has in Fable.exe.
- **Tests.** Both tests are new and run the row's own code: the base constructor runs once and first, the table is the class's own afterwards, and nothing else is written except m_pReverb of the environment, which becomes 0. 4 rows have a test and pass it with the text of the kit (kit_tests.log).
- **Tables.** 4 objects of the kit hold class tables. Every slot and every length agrees with Fable.exe (vtgate2.py, vtown.py), and slot 0 of each table was read apart (slot0.py). Each table that leaves a row has its line in VT_GONE.tsv.
- **Copies that the rows use.** usedcopies.py: 0 used copies and 0 unused copies differ from their home.
- **Copies outside the kit (step 6b).** 0 clashes, 0 copies that differ.
- **Selection change (step 7d).** 2 homes, 0x00C3CEA0, 0x00C3D970, go from strong to pick-any. 2 stand in HOME_CHANGE.tsv and on the MAY list of home_change.py (0x00C3CEA0 0x00C3D970). No other home changes.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Rows that include the header (--headers).** 44 landed rows outside the kit include the changed header. In none of them does the text after the preprocessor change (hdreq.py, the comparison of gate step 4b).
- **Local models.** local_models.py: 4 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names.** Both names are the library's (basis `one-source:gamecoda-sdk`, DESCRIPTIVE.tsv); no PDB has GameCODA classes. The binding `??0CIcicleData@@QAE@XZ` of 0x00C42D60 ends: only 0x00C3D970 used it, and the row of 0x00C42D60 is `??0CCodaSource@@QAE@XZ`. Both class tables keep one name each.

**Names closed.** EXPECTED_MOVES.tsv has 6 addresses that got a name: 5 end as agree_descriptive, 1 end as agree_std.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): 0 names have another signature in a PDB.

**LEFT.tsv.** No line: all 4 rows proved.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C abf14eedd6; stage sha 97e2ab0a93a5f2b9eae2fb097e57767907138f8b.

## Landing

- Queue subject: land: the constructors of CCoda3DSource and CCodaEnvironment get their class and their class table, 4 rows
- Body: 4 rows. Both constructors of the GameCODA library stood on wrong classes and wrote class tables that Fable.exe does not have there. They are thin rows of the functions that create such an object now, and both go from strong to pick-any on the library's records (EXTRA_RULES 2026-12-26). The names are the library's.
