# C_PARAMDESC_1: the class of 0x00B15950 loses a destructor it does not have, and 0x006E1AD0 gets retail's name

Account C kit (builder CB3). 2 landed rows; no shared header and no compiler flag changes. 0x006E1AD0 changes the function name it stands for.
Built with `respell_batch.py prep / build` (`--model`, `--hand`) at 605d3a0ba5, gated at 8d8ccc1ca9. For the build the census entry of 0x006E1AD0 was made new in a private copy of the cache, because the shared cache had none for its present text.

## 1. What changes, and why

The class is `NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long>`. Its class table 0x0125FEE4 has one slot, the deleting destructor 0x006E1AD0.

| Row | Edit | Why |
|---|---|---|
| 0x00B15950, the default constructor | the line `virtual ~CParticleUpdateParamDesc();` goes, a comment stands in its place | the destructor is the compiler's own. With the declaration the object's copy of the deleting destructor called `??1?$CParticleUpdateParamDesc@KK@...`, a destructor of its own that was only declared; retail's calls `~CBaseClass` 0x0099A2E0 itself |
| 0x006E1AD0, the deleting destructor | the row was a written function `?ScalarDeletingDestructor@CParticleUpdateParamDesc@@QAEPAXI@Z` of a local class. It is an include row (Option S) of 0x00B15950 now and stands for `??_G?$CParticleUpdateParamDesc@KK@NParticleEngine@@UAEPAXI@Z` | the compiler puts the deleting destructor beside the class table, and it has no text of its own |

**Effect, measured on the objects before and after** (every section except debug data):

- 0x00B15950: the constructor keeps its bytes and names. Its copy of the deleting destructor names `??1CBaseClass@@UAE@XZ` at the first call, the bytes stay; the copy equals Fable.exe at 0x006E1AD0 now.
- 0x006E1AD0: the same 30 bytes and the same two called addresses (`~CBaseClass` 0x0099A2E0, `operator delete` 0x00BFE9BC). With the include its object also holds the constructor and the class table of 0x00B15950.
- **Selection change** (section kind of the function in the object): 0x006E1AD0 goes from strong (no duplicates) to pick-any, as every deleting destructor that the compiler makes. 0x00B15950 stays as it is.
- No helper function, switch or shared header comes or goes. `logs/DIFF_KINDS.txt` has every changed line.

## 2. Evidence

- **Destructor made by the compiler**: the type records of Ego_r.pdb and FableWin.pdb both mark `~CParticleUpdateParamDesc` as virtual and compiler-generated. In retail 0x006E1AD0 does not store the class table before it calls `~CBaseClass`, as a written destructor would.
- **Name**: `??_G?$CParticleUpdateParamDesc@KK@NParticleEngine@@UAEPAXI@Z` stands in FableWin.pdb (0x01D6D870). Ego_r.pdb lists the function as the class's scalar deleting destructor (`egor_obj_functions.tsv`), Ego_d.pdb as `??_E?$CParticleUpdateParamDesc@KK@NParticleEngine@@UAEPAXI@Z`.
- **Address**: slot 0 of the class table 0x0125FEE4, whose type descriptor is `.?AV?$CParticleUpdateParamDesc@KK@NParticleEngine@@`. `nohome_copies.tsv` has booked the name at 0x006E1AD0 since kit LF23_TINST_B1R; the row and the booking agree now.
- **Class table**: gate step 6, run before the gate: 2 OK.
- **Behaviour tests**: `logs/kit_tests.log`: KIT_TESTS C_PARAMDESC_1 2 rows, 0 not PASS. The test of 0x006E1AD0 only prints its line, as at HEAD; the bytes and the two called names are the proof for this row.

## 3. Counts by list entry

- RS1 and the plans C1, C2: **0**. The row was left over from C_PREDBASE_2's search and waited for C_PSC_1.

## 4. Not checked, and left out

- `engine/CPSCBase.h` still declares `virtual ~CParticleUpdateParamDesc();` in one form of the class. It is not changed here.
- The order of functions in a linked image was not looked at.

## Outside copies

At HEAD 20 landed objects hold a copy of `??_G?$CParticleUpdateParamDesc@KK@...`. 19 equal Fable.exe at 0x006E1AD0, called names included; the 20th, in 0x00B15950, named another destructor and is cured in this kit. Gate step 6b, run before the gate with
0x006E1AD0 as the home, compared the 19 outside the kit with it: 19 identical pick-any copies, none differs.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: 0x006E1AD0 is the deleting destructor of CParticleUpdateParamDesc under retail's name (C_PARAMDESC_1)`
- Body: `The local class in 0x00B15950 declared a destructor that retail's class leaves to the compiler (both PDBs mark it so). Without it the constructor's object makes the deleting destructor of 0x006E1AD0 exactly, and that row becomes an include row with the name ??_G of FableWin.pdb. 19 other landed objects hold the same copy, all equal. No byte of either function changes.`
