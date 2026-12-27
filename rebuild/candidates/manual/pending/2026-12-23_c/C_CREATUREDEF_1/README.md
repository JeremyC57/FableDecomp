# C_CREATUREDEF_1: the destructor of the hero's stat weights in the files of CCreatureDef

Account C link-first kit, 3 rows: 0x006765A0 (the constructor of CCreatureDef) and 0x006768F0 (its destructor) get one helper each; 0x006768D0 (the deleting destructor) includes the file of 0x006768F0 and joins without a change of its own. The build got it on its --model list: its text and name stay, but the file behind it changes, so the object is proved with its unchanged name (leafeq.py). No name and no header changes.

This is the first of two steps. **C_HEROCOMBAT_1 follows it** (54 rows). There 0x00453687 and 0x0045368C, the destructor and the constructor of CHeroAbilityStatWeight, get their real names, and the copies of them in the two files here are read against those homes. At HEAD 0x00453687 is no row, and 0x0045368C has a made-up name, so this kit touches no home.

## What was wrong

CCreatureDef has a CHeroAbilityStatWeight in it, a class of one map. Its destructor is written by the compiler, in each file where it is used. In Fable.exe it stands at 0x00453687, 5 bytes: a jump to the destructor of the map's tree, 0x004517A4. The files of 0x006765A0 and 0x006768F0 had an unused copy of 66 bytes, which takes the destructor of the tree in line.

## What changes

- **The helper DestroyStatWeight.** It stands directly before the row's own function and is marked as scaffolding, as the helper BuildCreatureStats in 0x006765A0 at HEAD. It uses the destructor first, in a region that is compiled for size, and the region ends before the own function starts. The copy is the jump of 5 bytes now. The helper cannot stand behind the own function: the compiler writes the copy at its first use. Its name is in an anonymous namespace, so nothing outside the file can meet it.
- **What else changes.** One function in each object: the destructor of the map<EHeroTrainableStatType, float> inside the class, 66 bytes before, a jump of 5 bytes to the destructor of the tree now. It has no home row, Fable.exe has no separate function for it that we know, and nothing refers to the copy but the destructor of the class. The tree destructor that it jumps to is in the objects too, and is IDENTICAL to its home 0x004517A4, as at HEAD.
- **Not changed: the constructor of CHeroAbilityStatWeight in 0x006765A0.** The copy (54 bytes, nothing refers to it) builds the map in line, the home 0x0045368C (12 bytes) calls the map constructor 0x0045326D. It is as at HEAD. C_HEROCOMBAT_1 has the proof and the list of cures tried.

## Proof

- **Bytes.** All 3 rows equal Fable.exe over their whole length (381, 352 and 30 bytes), and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** 3 objects of the kit hold class tables. Every slot and every length agrees with Fable.exe (vtgate2.py, vtown.py), and slot 0 of each table was read apart (slot0.py).
- **Copies that the rows use.** usedcopies.py: 13 used and 6 unused copies equal their homes, 0 used copies differ. One unused copy differs, as at HEAD: the constructor of CHeroAbilityStatWeight in 0x006765A0, see above. The check reads it against 0x0045326D, the address that reloc_bindings.tsv has for this name at HEAD (from the landed row 0x00458AA7).
- **Copies outside the kit (step 6b).** 0 clashes, 0 copies that differ.
- **Selection change (step 7d).** No home changes its selection.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** 3 rows have a test and pass it with the text of the kit (kit_tests.log).
- **Rows that include the headers (--headers).** No header changes, so no such row.
- **Call targets (step 4c).** calltgt.py on the built objects: 37 functions compared, 0 lines, none new and none as at HEAD.
- **Things (ROWDATA).** 3 rows read, 0 things to compare, 0 differ.
- **Local models.** local_models.py: 2 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv is empty.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): 0 names of the kit have another signature in the PDBs.

**LEFT.tsv.** No line: the build proved all 3 rows that have a HEAD object.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C c6c8d4fc65; stage sha cf0ed443ccef725aed7668a9b96d410edb210d4c.

## Landing

- Queue subject: land: the stat weights' destructor in the files of CCreatureDef has the form of Fable.exe, 3 rows
- Body: 3 rows. The unused copies of CHeroAbilityStatWeight's destructor in the files of CCreatureDef's constructor and destructor are the jump of 5 bytes that Fable.exe has at 0x00453687. First of two steps; C_HEROCOMBAT_1 follows.
