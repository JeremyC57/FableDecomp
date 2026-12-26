# C_CODACTOR_1: the constructors of CCoda3DSource and CCodaEnvironment get their class and their class table

Account C link-first kit, 2 rows, both edited: 0x00C3D970 and 0x00C3CEA0. @@JOINED@@

## What was wrong

- 0x00C3D970 was landed on the class `C3DAnimationUtil`, 0x00C3CEA0 on the stand-in `CVtable_012b5a84`. Each row had a class of its own in its file, and the class table that its object wrote was not the one in Fable.exe (0x012B5AB0 with 9 slots, 0x012B5A84 with 1 slot).
- The landed row CCodaContext::Create 0x00C3DFD0 calls both by their right names already, `??0CCoda3DSource@@QAE@XZ` and `??0CCodaEnvironment@@QAE@XZ`. So each address had two names.

Of all landed rows that hold one of the class tables between 0x012B5400 and 0x012B7B88, the GameCODA part of the audio code, these are the last two whose table differs from Fable.exe.

## What changes

- 0x00C3D970 becomes a thin row of CCodaContext::Create3DSource 0x00C3DB80, whose file emits the constructor (18 bytes) and the whole table.
- engine/CCoda3DSource.h: with the new opt-in FABLE_RETAIL_CCODA3DSOURCE_IMPLICIT_CTOR, off by default, the class declares no default constructor and the compiler makes it. Only 0x00C3DB80 sets it.
- 0x00C3CEA0 becomes a thin row of CCodaContext::CreateEnvironment 0x00C3DDE0, whose file emits the constructor (25 bytes) and the whole table. The constructor stands in the class body in engine/CodaEnvironment.h, as at HEAD: `CCodaEnvironment():m_pReverb(0){}`.

## Selection: both go from strong to pick-any

What Fable.exe shows:

- Each constructor has one reference, the address that CCodaContext::Create 0x00C3DFD0 passes on (0x00C3E109, 0x00C3E1F5). CCodaContext::Create3DSource has the first one expanded (0x00C3DC82), CCodaContext::CreateEnvironment the second (0x00C3DE51). No use from another source file was found.
- The other functions of the two classes stand together in their own files' places, 0x00C41060 to 0x00C41FB0 and 0x00C40750 to 0x00C40D10. The two constructors stand among the functions of CodaContext.cpp.
- The third class of the kind, CCoda2DSource, has its constructor 0x00C44580 with its own file's functions, and CCodaContext::Create2DSource 0x00C3DA60 calls it (0x00C3DADF).

So CodaContext.cpp saw the bodies of these two constructors and not of the third. That does not say how they were written: a constructor defined in CodaContext.cpp itself would look the same in Fable.exe.

What the GameCODA 2.10 library shows (it is another version than the one in Fable.exe: its CCoda3DSource has 16 virtual functions, Fable's 9):

- CODAApi.lib: both are pick-any functions of CodaContext.obj, with the same length and the same two references as in Fable.exe. The constructor of CCoda2DSource is a strong function of Coda2DSource.obj.
- CODAApiDbg.lib: the functions that are written in CodaContext.cpp stand in the plain code section, for example the constructor of CCodaContext. Both of ours are sections of their own beside it (COMDAT), so they were not written in that file.
- CODAApiDbg.lib, type records: the constructor of CCoda3DSource has the attribute 0x103, made by the compiler. That of CCodaEnvironment has 0x3, written; so it is written inline in the class.

This is proof from the library alone. @@OWNER@@

## Proof

- **Bytes.** 18, 25 and 335 bytes (0x00C3D970, 0x00C3CEA0, 0x00C3DB80 with the new opt-in), compared with the relocation fields masked, and the length: equal. Every call and data reference goes to the address it has in Fable.exe.
- **Tests.** Both tests are new and run the row's own code: the base constructor runs once and first, the table is the class's own afterwards, and nothing else is written except m_pReverb of the environment, which becomes 0.
