# C_SHOTTAB_1: the shot definition classes (NThingShot::CTCShotDefinition...) as one family

Account C link-first kit, 100 rows, all edited, with 14 class tables. 53 rows are the factories, constructors, destructors and class tables of the family; 47 rows are the other functions of the same classes, which had local copies of the classes or wrong names.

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

Every name stands in a PDB name list letter for letter; every name was searched in the raw bytes of the three PDB files. 80 names stand in Ego_r.pdb, FableWin.pdb and Ego_d.pdb, 20 in FableWin.pdb and Ego_d.pdb. The row's file names at least two of the files that have the name (65 heads name Ego_r.pdb and FableWin.pdb only). No name of this kit is descriptive.
- **Against the open draft C_SIG_3** (23 rows of this kit stand there too): the draft leaves 0x004DC991 with `CThing*`, as at HEAD; Ego_r.pdb and FableWin.pdb both have `??0CTCShotDefinitionProjectile@NThingShot@@QAE@AAVCThing@@@Z` in tc_register.obj, which is the name here. 0x007BF460, the constructor of the base class, changes the same way (`??0CTCShotDefinitionBase@NThingShot@@QAE@AAVCThing@@@Z`; HEAD has `CThing*`). The other names are the same or stand incomplete in the draft.

## Proof

- **Bytes.** All 100 rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** 40 objects of the kit hold class tables. Every slot and every length agrees with Fable.exe (vtgate2.py, vtown.py), and slot 0 of each table was read apart (slot0.py). Each table that leaves a row has its line in VT_GONE.tsv.
- **Copies that the rows use.** usedcopies.py: 0 used copies differ from their home; 4 unused ones do (next point). In 0x007BF2B0 a copy of the destructor of `vector<CIntelligentPointer<const CThing> >` (home 0x004DF88A, no row of this kit) differed too; two switches of stlport/fable_containers.h (FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL, FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE_FASTCALL) and the size setting as the last line of the file make it equal to its home.
- **Copies that nothing uses.** One function of another row comes out differently in four objects of this kit; the owner's rule of 2026-12-23 allows a differing copy that is not used. The four copies stand in DIFFCOPY_OK.txt:
  - `CThing::HasTC` 0x004118C0 in 0x007BDB66, 0x007BDCFC, 0x007BDE31 and 0x007BE0F9. Nothing in these objects calls it: the rows expand it, as Fable.exe does. In 0x007BDE31 it is as at HEAD. The home checks the range itself; the copy jumps to the checked bitset test, which does the same.
  - Home and copy did the same in every run of the emulator (logs/control). What was tried to make them equal:
  - Cures tried for 0x007BDB66 0x004118C0: FABLE_RETAIL_CTHING_HASTC_SPEED_OWNER_PASS27 (the row no longer equals Fable.exe: it calls HasTC where Fable.exe expands it), FABLE_RETAIL_CTHING_HASTC_FORCEINLINE (the row equals Fable.exe, the copy stays as it is).
  - Cures tried for 0x007BDCFC 0x004118C0: FABLE_RETAIL_CTHING_HASTC_SPEED_OWNER_PASS27 (the row no longer equals Fable.exe: it calls HasTC where Fable.exe expands it), FABLE_RETAIL_CTHING_HASTC_FORCEINLINE (the row equals Fable.exe, the copy stays as it is).
  - Cures tried for 0x007BDE31 0x004118C0: FABLE_RETAIL_CTHING_HASTC_SPEED_OWNER_PASS27 (the row no longer equals Fable.exe: it calls HasTC where Fable.exe expands it), FABLE_RETAIL_CTHING_HASTC_FORCEINLINE (the row equals Fable.exe, the copy stays as it is).
  - Cures tried for 0x007BE0F9 0x004118C0: FABLE_RETAIL_CTHING_HASTC_SPEED_OWNER_PASS27 (the row no longer equals Fable.exe: it calls HasTC where Fable.exe expands it), FABLE_RETAIL_CTHING_HASTC_FORCEINLINE (the row equals Fable.exe, the copy stays as it is).
- **Copies outside the kit (step 6b).** 0 clashes, 0 copies that differ.
- **Selection change (step 7d).** 16 homes, 0x004D8DBC, 0x004D8DF8, 0x004D8E34, 0x004D8E70, 0x004DB1A6, 0x004DC9D2, 0x004DCB20, 0x004DEA77, 0x004DEAB3, 0x004DEAEF, 0x004DEB2B, 0x004DEB67, 0x00771030, 0x007BE696, 0x007BE9EC, 0x007C2CF0, go from strong to pick-any. 15 of them are deleting destructors (0x004D8DBC 0x004D8DF8 0x004D8E34 0x004D8E70 0x004DB1A6 0x004DCB20 0x004DEA77 0x004DEAB3 0x004DEAEF 0x004DEB2B 0x004DEB67 0x00771030 0x007BE696 0x007BE9EC 0x007C2CF0), which VC7.1 always makes pick-any. 1 stand in HOME_CHANGE.tsv and on the MAY list of home_change.py (0x004DC9D2). No other home changes.
- **0x004DC9D2.** The destructor of CTCShotDefinitionProjectile goes from strong to pick-any. Both PDBs mark it as made by the compiler, so it stands on the MAY list (home_change.py).
- **Call targets (step 4c).** 418 references, 0 bad. Three calls go to a function whose own row still has another spelling (0x00788388 from 0x007BDB66, 0x007923C0 and 0x007449E0 from 0x007BE0F9); the addresses are right.
- **Things (ROWDATA).** 100 rows read, 43 things compared, 0 rows differ.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** 100 rows have a test and pass it with the text of the kit (kit_tests.log).
- **Rows that include the headers (--headers).** 1065 landed rows outside the kit include one of the 11 changed headers. In none of them does the text after the preprocessor change (hdreq.py, the comparison of gate step 4b).
- **Local models.** local_models.py: 100 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv has 61 addresses that got a name: 58 end as agree_pdb, 3 end as agree_std.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): it reports one name with another PDB signature, that of the callee 0x00738D70, `vector<CIntelligentPointer<const CThing> >::erase`, which the kit names as HEAD does: the PDB builds have another standard library, whose `erase` works on iterator classes.

**LEFT.tsv.** No line: all 100 rows proved.

**Not checked.** The game was not run.

## Open work

- 0x004EE23F, 0x007C89F0, 0x007C0E80 and 0x00838EC0 still have shot classes of their own (up to about 250 local classes in one file). They need a kit of their own.
- The copy of `CThing::HasTC` in four rows (see above).
- 0x007BDCFC keeps its landed local class for the thing component CTCMultiArrow: the shared header lacks `GetPerArrowDamageMultiplier`.

**Gate.** The full gate passed on FullDecomp-C df24c55c5f; stage sha 073e1ff83844d60ad85b857180e07a4b249db24c.

## Landing

- Queue subject: land: the shot definition classes as one family, with their 14 class tables, 100 rows
- Body: 100 rows. The fourteen CTCShotDefinition classes of NThingShot have one shared class each. Their factories, constructors, destructors and members have their PDB names, and all 14 class tables equal Fable.exe slot for slot.
