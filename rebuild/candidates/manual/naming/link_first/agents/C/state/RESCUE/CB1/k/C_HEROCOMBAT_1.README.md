# C_HEROCOMBAT_1: hero stats and combat abilities as one family, with 11 class tables

Account C link-first kit, @@NALL@@ rows: 51 edited, two new (0x00453687, 0x004536A4) and one that joins without a change (0x00458B81 includes the file of 0x00458AA7).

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
| engine/CCombatAbilityBlockingData.h | FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA_ASSIGN | the assignment 0x00461BB7, declared for its four callers |
| engine/CCombatAbilityBlockingData.h | FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA_IMPLICIT_COPY | the copy constructor is not declared |
| stlport/fable_containers.h | FABLE_RETAIL_STLP_VECTOR_RANGE_CTOR_OUTOFLINE | the constructor of `vector` from a range, declared only (0x00453659) |

  stlport/fable_containers.h is also in the waiting kit C_COPYHOMES_1. That kit changes three other places of the file, so the two edits do not meet.
- **Class tables.** All eleven are right in every slot: 0x01232484 and 0x01232498 (4 slots), 0x01232E04 0x01232E6C 0x01232ED4 0x01232F3C 0x01232FA4 0x01234CF4 0x01234D5C 0x01234DC4 0x01235274 (25 slots).
- **New rows.** 0x00453687 `CHeroAbilityStatWeight::~CHeroAbilityStatWeight` and 0x004536A4 `CHeroAbilityStatPackage::~CHeroAbilityStatPackage`, 5 bytes each: a jump to the destructor of the class's one map. Nothing refers to them in Fable.exe. They stand on both sides of the two constructors 0x0045368C and 0x00453698. Both are thin rows of 0x00458AA7, whose object holds them.
- **The made-up class name `CCombatAbilityBlockingData_Retail`** is gone from src, include and tests. No code outside the kit called it.
- **Tests.** Two tests are new (the new rows): they fill the map and check that every node and the header are freed once. Three tests (0x00453E2D, 0x00461BB7, 0x00739760) change only the names of their model classes. All others are as at HEAD.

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

Every name stands in a PDB name list letter for letter, or is STLport's; the row's file says in which. Where it is FableWin.pdb alone, the line in the file says "one PDB" (rule of 2026-11-30, "One pdb, use the name but note that it is one"). Four names are descriptive and stand in DESCRIPTIVE.tsv: the constructors of the two trees and of their bases (0x00451739, 0x0045177A, 0x00450EBB, 0x00450F08). The PDB builds use another STL, so no PDB lists STLport's tree. The map constructors that call them have their names in FableWin.pdb.

## Proof

- **Bytes.** All @@NALL@@ rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** @@TABLES@@
- **Copies that the rows use.** @@COPIES@@
- **Copies outside the kit (step 6b).** @@OUTSIDE@@
- **Selection change (step 7d).** @@SELG@@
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

- 0x004665B6 (CHeroCombatDef::Transfer) and 0x00463BFF (CMeleeCombatAbilityDef::Transfer) keep their local classes: account A works on them.
- About thirty rows that only read these classes (0x006D6370 to 0x006D7E70, 0x00789CC0, 0x008E7040 and others) have local copies of them. They store no class table of these classes.

## Landing

- Queue subject: land: hero stats and combat abilities as one family, with their 11 class tables, @@NALL@@ rows
- Body: @@NALL@@ rows, two of them new. CHeroCombatDef, CMeleeCombatAbilityDef, CMeleeCombatKnockdownEffects, CPlayerInventoryDef and the block ability classes come from shared headers, the functions made by the compiler are left to it, and all 11 class tables equal Fable.exe slot for slot.
