# C_SHOTTAB_1: the shot definition classes (NThingShot::CTCShotDefinition...) as one family

Account C link-first kit, @@NALL@@ rows, all edited, with 14 class tables. 53 rows are the factories, constructors, destructors and class tables of the family; 47 rows are the other functions of the same classes, which had local copies of the classes or wrong names.

## What was wrong

- The fourteen classes stood in the rows as local classes, some without their namespace, with a thing pointer where the PDBs have a reference (`CThing&`).
- The factories and the deleting destructors were free functions with made-up names (`CTCShotDefinitionThrow_Alloc`, `..._ScalarDeletingDestructor`).
- Eight constructors stood on classes outside NThingShot, so their class tables had second names.
- Ten other functions had wrong spellings, for example `?IsToDie@@YIHPAUCTCShotDefinitionBase@@@Z` for 0x007BED10.

## What changes

- **One class each.** Every row takes its class from the shared headers engine/NThingShot_CTCShotDefinition....h, with one new opt-in, FABLE_RETAIL_SHOT_DEFINITION_CLASSES, off by default. Three headers are new: ...TearInGround.h, ...ForcePushBall.h and ...FireballSpell.h.
- **Class tables.** All 14 tables are the classes' own, with 44 slots each, and every slot is the function that Fable.exe has there. Each is written by the file of its constructor.
- **Destructors.** Both PDBs mark the destructors of the derived classes as made by the compiler, but for DrainLife and FireballSpell. Where they do, the header declares none (the owner's rule on such functions, EXTRA_RULES.md). The rows of these destructors and of the deleting destructors include the constructor's file.
- **Other headers**, each with an opt-in that is off by default:

| header | opt-in | what it adds |
|---|---|---|
| engine/CTCNymph.h | FABLE_RETAIL_CTCNYMPH_SUMMONED_IMMUNE_TO_TRAP | static `MakeSummonedCreaturesImmuneToTrap(CTCTrapBase*)`, 0x0080F240, called by 0x007BDB66 |
| engine/CThingObject.h | FABLE_RETAIL_CTHINGOBJECT_WORLDUPDATE | `WorldUpdate`, 0x00704150 |
| stlport/fable_algorithm.h | FABLE_RETAIL_STLP_REMOVE_COPY_OUTOFLINE | `remove_copy` as a call, 0x00737AD0, for 0x007C21A0 |

- **Names closed by better members:** 0x007BE0F9 reads `CThingShotDef::PrimaryEffect`, 0x007BDB66 `CNymphDef::ShotTrapType`; both are the PDBs' names.
- **The descriptive list** (rebuild/oracles/descriptive_names.tsv) loses eight lines: these constructors have their PDB names now.
- **Tests.** Twelve tests are new. Eleven run the row's own code (0x00704150, 0x007BBB35, 0x007BBC47, 0x007BBDCA, 0x007BC8FC, 0x007BDAC7, 0x007BED10, 0x007BF3D0, 0x007C21A0, 0x007C2480, 0x007C25A0). That of 0x007BE696, a deleting destructor written by the compiler, is a model of it, because the unit needs the whole shot family to link; the landed test only printed PASS. The tests of eleven `GetClassTypeName` rows (0x004D548A, 0x004D54CA, 0x004D5519, 0x004D558D, 0x004DB18B, 0x004DC9C2, 0x004DCA52, 0x004DCA81, 0x004DCAA9, 0x004DCAD9, 0x004DCB01) change: the shared headers hold the body of `StatGetClassTypeName`, so it is in the row's object now, and the test supplies the text constructor of CCharString instead of that function. It checks the text, the default length, the number of calls and the return slot.

## Names

Every name stands in a PDB name list letter for letter; the row's file says in which. For 22 rows it is FableWin.pdb alone (rule of 2026-11-30, "One pdb, use the name but note that it is one"), and the line in the row's file says so. No name of this kit is descriptive.
- **Against the open draft C_SIG_3** (23 rows of this kit stand there too): the draft leaves 0x004DC991 with `CThing*`, as at HEAD; Ego_r.pdb and FableWin.pdb both have `??0CTCShotDefinitionProjectile@NThingShot@@QAE@AAVCThing@@@Z` in tc_register.obj, which is the name here. 0x007BF460, the constructor of the base class, changes the same way (`??0CTCShotDefinitionBase@NThingShot@@QAE@AAVCThing@@@Z`; HEAD has `CThing*`). The other names are the same or stand incomplete in the draft.

## Proof

- **Bytes.** All @@NALL@@ rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** @@TABLES@@
- **Copies that the rows use.** @@COPIES@@
- **Copies that nothing uses.** One function of another row comes out differently in four objects of this kit; the owner's rule of 2026-12-23 allows a differing copy that is not used. The four copies stand in DIFFCOPY_OK.txt:
  - `CThing::HasTC` 0x004118C0 in 0x007BDB66, 0x007BDCFC, 0x007BDE31 and 0x007BE0F9. Nothing in these objects calls it: the rows expand it, as Fable.exe does. In 0x007BDE31 it is as at HEAD. The home checks the range itself; the copy jumps to the checked bitset test, which does the same.
  - Home and copy did the same in every run of the emulator (logs/control). What was tried to make them equal:
  - Cures tried for 0x007BDB66 0x004118C0: FABLE_RETAIL_CTHING_HASTC_SPEED_OWNER_PASS27 (the row no longer equals Fable.exe: it calls HasTC where Fable.exe expands it), FABLE_RETAIL_CTHING_HASTC_FORCEINLINE (the row equals Fable.exe, the copy stays as it is).
  - Cures tried for 0x007BDCFC 0x004118C0: FABLE_RETAIL_CTHING_HASTC_SPEED_OWNER_PASS27 (the row no longer equals Fable.exe: it calls HasTC where Fable.exe expands it), FABLE_RETAIL_CTHING_HASTC_FORCEINLINE (the row equals Fable.exe, the copy stays as it is).
  - Cures tried for 0x007BDE31 0x004118C0: FABLE_RETAIL_CTHING_HASTC_SPEED_OWNER_PASS27 (the row no longer equals Fable.exe: it calls HasTC where Fable.exe expands it), FABLE_RETAIL_CTHING_HASTC_FORCEINLINE (the row equals Fable.exe, the copy stays as it is).
  - Cures tried for 0x007BE0F9 0x004118C0: FABLE_RETAIL_CTHING_HASTC_SPEED_OWNER_PASS27 (the row no longer equals Fable.exe: it calls HasTC where Fable.exe expands it), FABLE_RETAIL_CTHING_HASTC_FORCEINLINE (the row equals Fable.exe, the copy stays as it is).
- **Copies outside the kit (step 6b).** @@OUTSIDE@@
- **Selection change (step 7d).** @@SELG@@
- **0x004DC9D2.** The destructor of CTCShotDefinitionProjectile goes from strong to pick-any. Both PDBs mark it as made by the compiler, so it stands on the MAY list (home_change.py).
- **Step 7b (owner link).** @@STEP7B@@
- **Tests.** @@TESTS@@
- **Rows that include the headers (--headers).** @@INCL@@
- **Local models.** @@LOCALS@@

**Names closed.** @@MOVES@@

**NONAME lines** (calls to a name without a home, in the objects of the rows): @@NONAMEX@@

**Signature check** (pdb_sig_check.py): @@SIGS@@

**LEFT.tsv.** @@LEFTX@@

**Not checked.** The game was not run.

## Open work

- 0x004EE23F, 0x007C89F0, 0x007C0E80 and 0x00838EC0 still have shot classes of their own (up to about 250 local classes in one file). They need a kit of their own.
- 0x007BDCFC keeps its landed local class for the thing component CTCMultiArrow: the shared header lacks `GetPerArrowDamageMultiplier`.

## Landing

- Queue subject: land: the shot definition classes as one family, with their 14 class tables, @@NALL@@ rows
- Body: @@NALL@@ rows. The fourteen CTCShotDefinition classes of NThingShot have one shared class each. Their factories, constructors, destructors and members have their PDB names, and all 14 class tables equal Fable.exe slot for slot.
