# C_HEROCOMBAT_1: hero stats and combat abilities as one family, with 11 class tables

Account C link-first kit, 57 rows: 53 edited, two new (0x00453687, 0x004536A4) and two that join without a change (0x00458B81 includes the file of 0x00458AA7, 0x006768D0 that of 0x006768F0). The build got these two on its --model list: their own text and names stay, but the file behind them changes, so the objects can only be proved with their unchanged names (leafeq.py), not by a rename.

## What was wrong

- The rows had local classes for CHeroCombatDef, CMeleeCombatAbilityDef, CMeleeCombatKnockdownEffects, CPlayerInventoryDef, CCombatAbilityBlockingData and the four block definitions. Eleven class tables were short or had wrong slots.
- Functions had made-up names: `CStringOwner_0045368c`, `map_T_0045326d`, `ListNode_Init_C`, `CCombatAbilityBlockingData_Retail`. The destructor 0x00453E51 had the name of an AI state group.
- 0x00458AA7 and 0x00458C19 called the map constructors 0x0045326D and 0x0045324F by the names of the stat classes around the maps. Fable.exe has these two constructors at 0x0045368C and 0x00453698, and nothing calls them there.

## What changes

- **Shared classes.** Two headers are new: engine/CMeleeCombatKnockdownEffects.h (0x5C bytes) and engine/CPlayerInventoryDef.h (0x70 bytes). These headers get opt-ins, all off by default:

| header | opt-in | what it adds |
|---|---|---|
| engine/CHeroCombatDef.h | FABLE_RETAIL_CHEROCOMBATDEF_IMPLICIT_CTOR | the default and the copy constructor are not declared |
| engine/CHeroCombatDef.h | FABLE_RETAIL_CHEROCOMBATDEF_IMPLICIT_ASSIGN | the assignment is not declared |
| engine/CMeleeCombatAbilityDef.h | FABLE_RETAIL_CMELEECOMBATABILITYDEF_ASSIGN_DECL | the assignment 0x00462451, declared for its caller 0x0046244C |
| engine/CCombatAbilityBlockDefBase.h | FABLE_RETAIL_CCOMBATABILITYBLOCKDEFBASE_CTOR | the constructor 0x00453E2D |
| engine/CCombatAbilityBlockingData.h | FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA_ASSIGN | the assignment 0x00461BB7, declared for its four callers (calls at 0x00461BAD, 0x00461D22, 0x00461D41 and 0x00463BF0) |
| engine/CCombatAbilityBlockingData.h | FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA_IMPLICIT_COPY | the copy constructor is not declared |
| stlport/fable_containers.h | FABLE_RETAIL_STLP_VECTOR_RANGE_CTOR_OUTOFLINE | the constructor of `vector` from a range, declared only (0x00453659) |

  stlport/fable_containers.h is also in the draft kit C_COPYHOMES_1, which has not landed. That kit changes three other places of the file, so the two edits do not meet.
- **Class tables.** All eleven are right in every slot: 0x01232484 and 0x01232498 (4 slots), 0x01232E04 0x01232E6C 0x01232ED4 0x01232F3C 0x01232FA4 0x01234CF4 0x01234D5C 0x01234DC4 0x01235274 (25 slots).
- **New rows.** 0x00453687 `CHeroAbilityStatWeight::~CHeroAbilityStatWeight` and 0x004536A4 `CHeroAbilityStatPackage::~CHeroAbilityStatPackage`, 5 bytes each: a jump to the destructor of the class's one map. Nothing refers to them in Fable.exe. They stand on both sides of the two constructors 0x0045368C and 0x00453698. Both are thin rows of 0x00458AA7, whose object holds them.
- **The made-up class name `CCombatAbilityBlockingData_Retail`** is gone from src, include and tests. No code outside the kit called it.
- **Tests.** Two tests are new (the new rows): they fill the map and check that every node and the header are freed once. Three tests (0x00453E2D, 0x00461BB7, 0x00739760) change only the names of their model classes. The tests of three `Copy` rows (0x0046244C, 0x004625F8, 0x00462E28) are written again: 0x0046244C is a member of its class now, and the objects of the other two hold the assignment of the class, written by the compiler, which their tests had supplied. These two check now that the base class and each vector are assigned in order and that the other members are copied. All others are as at HEAD.

## Two copies in the files of CCreatureDef

The new row 0x00453687 and the row 0x0045368C are the homes of the destructor and the constructor of CHeroAbilityStatWeight. The files of CCreatureDef's constructor 0x006765A0 and destructor 0x006768F0 had unused copies of them that differ from the homes. So these two rows join the kit, and the thin row 0x006768D0 (the file of 0x006768F0) with them.

- **The destructor, cured in both files.** The copy had 66 bytes, the home is a jump of 5 bytes. A helper directly before the row's own function (marked as scaffolding, as BuildCreatureStats in 0x006765A0 at HEAD) uses the destructor first in a region that is compiled for size, and the region ends before the own function starts. The copy is the same as the home now (comdat_cmp.py: IDENTICAL). The helper cannot stand behind the own function: the compiler writes the copy at its first use.
- **What else changes.** One function in each object: the destructor of the map<EHeroTrainableStatType, float> inside the class, 66 bytes before, a jump of 5 bytes to the destructor of the tree 0x004517A4 now. It has no home row, Fable.exe has no separate function for it that we know, and nothing refers to the copy. It is IDENTICAL to the copy in the object of 0x00458AA7. The tree destructor that it jumps to is in the objects too, and is IDENTICAL to its home 0x004517A4, as at HEAD. The own functions (381, 352 and 30 bytes) equal Fable.exe and the class tables are as at HEAD.
- **The constructor in 0x006765A0, not cured.** The copy (54 bytes) builds the map in line, the home (12 bytes) calls the map constructor 0x0045326D. The owner's rule of 2026-12-23 on unused copies (EXTRA_RULES.md, points a to e) holds: (a) nothing in the object refers to it; (b) it stands there at HEAD, with the same bytes; (c) home and copy did the same in 60 runs of the emulator, and all 4 planted mistakes were found (DIFFCOPY_OK.txt, logs/control); (d) the home stands first in the link order, line 2184 (its file, that of 0x00458AA7, line 2526) against 14486; (e) removing it fails, see the next line. As a row of the kit it is booked with one line in T3_ADD.tsv ("pick-any debt (copy)"), the way of step 6b for an unreferenced copy whose home links first:
- Cures tried for 0x006765A0 0x0045368C: a helper before the constructor of CCreatureDef that builds one stat weight first, 16 variants. In a region compiled for size the row equals Fable.exe, but the copy (25 bytes) still expands the constructor of the map, which the home calls. With inline_depth(2) for size it is the same. With inline_depth 0 or 1 around the helper, for size and for speed, and with the depth put back in five ways, the copy calls a constructor of the map (with an allocator as argument, not 0x0045326D), and the row no longer equals Fable.exe. The reason: the own function 0x006765A0 takes in the same compiled constructor, so the two always have one form, and Fable.exe has the constructor of the map expanded there. inline_depth(0) and inline_depth() without a helper change nothing. Helpers behind the constructor of CCreatureDef (5 variants) change nothing either: the compiler writes the copy at its first use.

## Functions that the compiler made

The class records of Ego_r.pdb and FableWin.pdb mark these functions compiler-generated. They are not declared, VC7.1 makes the whole body, and every one equals Fable.exe. They were strong and are pick-any now; each stands on the MAY list (home_change.py).

| address | function | record in Ego_r.pdb / FableWin.pdb |
|---|---|---|
| 0x00458AA7 | default constructor of CHeroCombatDef | 0x14E2C / 0x152C7 |
| 0x00461F7C | assignment of CHeroCombatDef | the same |
| 0x00458C19 | default constructor of CMeleeCombatAbilityDef | 0x14FD4 / 0x1548E |
| 0x00462451 | assignment of CMeleeCombatAbilityDef | the same |
| 0x004625FD | assignment of CMeleeCombatKnockdownEffects | 0x1509F / 0x15566 |
| 0x00462E2D | assignment of CPlayerInventoryDef | 0x153CF / 0x15AD2 |
| 0x00461BB7 | assignment of CCombatAbilityBlockingData | 0x47C87 / 0x50356 |
| 0x00739760 | copy constructor of CCombatAbilityBlockingData | the same |
| 0x0045368C | default constructor of CHeroAbilityStatWeight | 0x20DB8 / 0x22CE4 |
| 0x00453698 | default constructor of CHeroAbilityStatPackage | 0x20D94 / 0x22CC1 |
| 0x00453E51 | destructor of CCombatAbilityBlockDefBase | 0x3F01F / 0x44551 |

- **0x00458AA7.** Its 14 zeros go into the seven members of type CFloatRange, a class with a constructor of its own. The float at +0x74, RangedAccuracyShakeFractionOfRadius, is not written. The seven members are:

  | offset | member |
  |---|---|
  | +0x3C | RangedAccuracySecondsForMaximumWithSkill |
  | +0x44 | RangedAccuracyPercentFractionWithBuildup |
  | +0x4C | RangedAccuracyPercentWithStats |
  | +0x60 | RangedAccuracyShakeyCursor |
  | +0xA8 | MeleeDamageMultiplierWithStats |
  | +0xBC | HitDamageMultiplierWithStats |
  | +0xF0 | MeleeStrikeAnimationSpeedFractionWithStats |

  A constructor written by hand would hardly leave out one float among them; the compiler's form does so of itself.
- **CPlayerInventoryDef.** Both PDBs mark its default constructor 0x00459AF3 as written. So it stays declared in the new header and strong; only the assignment, the copy constructor and the destructor are the compiler's.
- **CCombatAbilityBlockingData.** Each PDB has three complete records of this name (Ego_r.pdb 0x1CF87 0x3F004 0x47C87, FableWin.pdb 0x1DC53 0x44536 0x50356). They have the same name, base, members, offsets and special functions: one class, recorded three times. The table gives the last.
- **0x00462E2D.** Its only reference is the jump of `Copy` 0x00462E28. A search for the address as a word also finds 0x0053BCAF; that is the distance inside a call, not a reference.

## Names

Every name stands in a PDB name list letter for letter, or is STLport's. Every name was searched in the raw bytes of the three PDB files: 39 of the 53 edited rows stand in Ego_r.pdb, FableWin.pdb and Ego_d.pdb, 10 in FableWin.pdb and Ego_d.pdb, as do the two new rows. The heads of the rows do not name every file: 18 name Ego_r.pdb and FableWin.pdb only, and those of 0x00461BB7, 0x00461B98, 0x00461D0D, 0x00461D2C and 0x00463BDB name none. Four names are descriptive and stand in DESCRIPTIVE.tsv: the constructors of the two trees and of their bases (0x00451739, 0x0045177A, 0x00450EBB, 0x00450F08). The PDB builds use another STL, so no PDB lists STLport's tree. The map constructors that call them have their names in FableWin.pdb and Ego_d.pdb.
- **Against the open drafts** (C_R4NAMES_08, C_BLOCKDEF_1, C_DEFTAB_2/_3/_4/_7, C_MAPCTOR_2, C_R2PLAIN_4 have 32 of the rows too): every row has the same name there. C_R4NAMES_08 writes only the short form `??4CHeroCombatDef` for 0x00461F7C.

## Proof

- **Bytes.** All 57 rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** 29 objects of the kit hold class tables. Every slot and every length agrees with Fable.exe (vtgate2.py, vtown.py), and slot 0 of each table was read apart (slot0.py).
- **Copies that the rows use.** usedcopies.py: 0 used copies differ from their home. Two unused copies differ, both the same as in the HEAD objects (comdat_cmp.py: IDENTICAL): the constructor 0x0045368C in 0x006765A0 (above) and the assignment of CHeroAbilityStatWeight 0x0046230E in 0x00461F7C.
- **Called functions with another name at home (calltgt.py).** One function: 12 rows (0x00739760 as at HEAD; new are 0x00453E2D, 0x00453E51, 0x00453E6A, 0x00453E84, 0x00453E9E, 0x00453EB8, 0x004549CE, 0x00454A00, 0x00454A32, 0x00454A64 and 0x00454A96) have a copy of `_M_erase` of set<EWeaponClass>. Its home 0x00450930 still has the stand-in name `CFoo::BuildTreeArray`. The copy is the same function: the 45 bytes are equal, and its two references are too, the call to itself and `free` 0x00BFEA14. The landed row 0x004512DA calls this address by the right name.
- **Copies outside the kit (step 6b).** 0 clashes and 0 copies outside the kit that differ. 44 homes are new to the check; 73 copies in other files are identical to them, one is the booked line of T3_ADD.tsv (0x0045368C in 0x006765A0, above).
- **Selection change (step 7d).** 24 homes go from strong to pick-any. 6 are functions of STLport templates (0x00450EBB 0x00450F08 0x00451739 0x0045177A 0x0045324F 0x0045326D), 7 are deleting destructors (0x004549CE 0x00454A00 0x00454A32 0x00454A64 0x00454A96 0x00458D23 0x00459B57), which VC7.1 always makes pick-any, and 11 stand in HOME_CHANGE.tsv and on the MAY list of home_change.py: the functions of the table above (0x00458AA7 0x00461F7C 0x00458C19 0x00462451 0x004625FD 0x00462E2D 0x00461BB7 0x00739760 0x0045368C 0x00453698 0x00453E51). No other home changes. The two new rows have no HEAD object to compare with.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** 57 rows have a test and pass it with the text of the kit (kit_tests.log).
- **Rows that include the headers (--headers).** 33931 landed rows outside the kit include one of the 5 changed headers. In none of them does the text after the preprocessor change (hdreq.py, the comparison of gate step 4b).
- **Local models.** local_models.py: 55 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv has 28 addresses that got a name: 24 end as agree_pdb, 4 end as agree_descriptive.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): no name with another PDB signature.

**LEFT.tsv.** No line: the build proved all 55 rows that have a HEAD object; the two new rows have none and are compared with Fable.exe only.

**Not checked.** The game was not run.

## Open work

- **vector<bool>(n, value, allocator) 0x00451583.** 20 landed rows outside the kit hold a copy that their code uses and that differs from the home, and two more hold one that nothing uses (0x00681E60, 0x00A50510). All were so before this kit. The rows with a used copy: 0x006860F0 0x00A8B990 0x00AD8ED0 0x00AD9980 0x00B3BE10 0x00B3C5D0 0x00F3B970 0x00F3BA70 0x00F3BDD0 0x00F3CF50 0x00F3D200 0x00F3D320 0x00F3D830 0x00F3D980 0x00F3E120 0x00F3EA50 0x00F3F3A0 0x00F3F5A0 0x00F3F820 0x00F3F890. 0x00459AF3 calls this function and has to show its body to the compiler. It keeps it as a written specialization, not inline, as the landed file had it, so it does not take the place of a copy anywhere; its copy equals the home now, which it did not before. The thin row 0x00459B57 includes this file; it defines FABLE_PLAYER_INVENTORY_UNIT_INLINE_FILL before the include, which makes the constructor an inline, not expanded copy in its object, equal to the home, so that no second strong definition appears.
- 0x004665B6 (CHeroCombatDef::Transfer) and 0x00463BFF (CMeleeCombatAbilityDef::Transfer) keep their local classes: account A works on them.
- About thirty rows that only read these classes (0x006D6370 to 0x006D7E70, 0x00789CC0, 0x008E7040 and others) have local copies of them. They store no class table of these classes.
- 0x00450930, `_M_erase` of set<EWeaponClass>, still has the stand-in name `CFoo::BuildTreeArray` and a local class. The row is not in this kit.

**Gate.** The full gate passed on FullDecomp-C bc115f6703; stage sha 5de3ea3b487743c8d73d16b9d7a2dcbd7bd5324e.

## Landing

- Queue subject: land: hero stats and combat abilities as one family, with their 11 class tables, 57 rows
- Body: 57 rows, two of them new. CHeroCombatDef, CMeleeCombatAbilityDef, CMeleeCombatKnockdownEffects, CPlayerInventoryDef and the block ability classes come from shared headers, the functions made by the compiler are left to it, and all 11 class tables equal Fable.exe slot for slot.
