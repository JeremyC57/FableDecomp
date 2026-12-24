# C_DEL3_1: twelve constructors with their whole class table, twelve deleting destructors and six destructors under their class's name

Account C kit (builder CB3), from the draft DEL_3 of A's editor ED1, cut again on today's text. 30 rows: 12 constructors change their text, 18 rows become thin rows of them. No shared header and no compiler flag changes. Built with `respell_batch.py prep / build` (`--model`, `--hand`) at BASESHA, gated at GATEDSHA.JOINED

**1. The homes 0x0066C2F0 0x006CA760 0x007B2720 0x009005EC 0x0090190F 0x00903456 go from strong to pick-any** (`HOME_CHANGE.tsv`): the destructors of six classes. The original compiler wrote them, so they are pick-any functions there too. All outside objects are identical: no landed object outside the kit holds a function under one of the six names. The conditions of `EXTRA_RULES.md` (2026-12-19) hold for each: the type records of Ego_r.pdb and of FableWin.pdb both flag the destructor as compiler-generated; the bytes store no class table of the class itself; the implicit form gives the bytes and the calls of Fable.exe; the name is a PDB name.

**2. 0x007FEC60 (`CTCUserActionPointBase`) keeps a declared destructor, although both PDBs flag it as compiler-generated.** Its landed function 0x004DDF6F stands in a file compiled for size and has 47 bytes. With the implicit form the constructor's object makes a copy with 51 bytes (first difference at +0x11: `add esp,4` for `pop ecx`), and the deleting destructor would use that copy. With the declaration it calls 0x004DDF6F, as 0x007FEFA0 does in Fable.exe.

**3. Three constructors get a size switch between two pragma lines: 0x0090059C 0x009018B8 0x00903177** (`#pragma optimize("s", on)` before the code, `#pragma optimize("", on)` at the end), and 0x00457A83 gets the first line only. Their deleting destructors end in `pop ecx` in Fable.exe, so these files were compiled for size. VC7.1 compiles template members with the setting at the end of the file; the last line keeps the copies of `CIntelligentPointer`'s deleting destructors as they are at HEAD.

**4. 0x007DDF90 also loses a hand-written vector class.** It called `vector<C3DVector>::resize` (0x0075C040) by the name `?resize@CVector3D@@QAEXIABVC3DVector@@@Z`; now it uses the shared `std::vector` and calls it by its landed name. Same bytes.

**5. Names in one PDB only:** 0x0066C2F0, 0x006CA760, 0x007B2720, 0x009005EC.

## 1. Problem and change

**Problem.** The twelve constructors had class models with one or no virtual function and with members that have no destructor. The class table in their objects was short, and the deleting destructor beside it called the base class's destructor: an object destroyed through it would keep its own members. The landed deleting destructors stood in files of their own as free functions with made-up names, and six destructors were named after their address.

**Constructors (12).** Each class lists all virtual functions as FableWin.pdb's class record has them. Eleven no longer declare a destructor: the class gets the members that have one (`CIntelligentPointer`, `CDefPointer`, `CCharString`, vectors, lists), and the compiler makes the class's own. These copies equal the landed destructors in bytes and call targets: 0x00457AE4, 0x0066C2F0, 0x006866F0, 0x006CA760, 0x00785D80, 0x0079A4D0, 0x007B2720, 0x007DE440, 0x009005EC, 0x0090190F, 0x00903456. The twelfth is 0x007FEC60, see 2 above. No constructor changes a byte.

**Thin rows (18).** The source of each is one `#include` of the constructor's source; the function is the copy that the compiler writes there.

| Row | Name at HEAD | Name now | PDB | `??_E` in | Included row |
|---|---|---|---|---|---|
| 0x00457AC8 | `?CSpecialAbilitiesTurncoatSpellDef_scalar_deleting_destructor@@YIPAXPAVCSpecialAbilitiesTurncoatSpellDef@@HI@Z` | `??_GCSpecialAbilitiesTurncoatSpellDef@@UAEPAXI@Z` | FableWin | Ego_r | 0x00457A83 |
| 0x0066C2D0 | `?CTCSoundPlayer_scalar_deleting_destructor@@YIPAXPAVCTCSoundPlayer@@HI@Z` | `??_GCTCSoundPlayer@@UAEPAXI@Z` | Ego_r | FableWin | 0x0066AC80 |
| 0x0066C2F0 | `??1CAggregate_0066c2f0@@QAE@XZ` | `??1CTCSoundPlayer@@UAE@XZ` | FableWin | - | 0x0066AC80 |
| 0x006866D0 | `?CTCCreatureOpinionOfHero_scalar_deleting_destructor@@YIPAXPAVCTCCreatureOpinionOfHero@@HI@Z` | `??_GCTCCreatureOpinionOfHero@@UAEPAXI@Z` | Ego_r | FableWin | 0x00684420 |
| 0x006CA740 | `?CTCHero_scalar_deleting_destructor@@YIPAXPAVCTCHero@@HI@Z` | `??_GCTCHero@@UAEPAXI@Z` | Ego_d | Ego_r, FableWin | 0x006C9FE0 |
| 0x006CA760 | `??1CTCTargetedCountedComponent_006ca760@@UAE@XZ` | `??1CTCHero@@UAE@XZ` | FableWin | - | 0x006C9FE0 |
| 0x00785D60 | `?CTCVolumeContainmentTracker_scalar_deleting_destructor@@YIPAXPAVCTCVolumeContainmentTracker@@HI@Z` | `??_GCTCVolumeContainmentTracker@@UAEPAXI@Z` | Ego_d | Ego_r, FableWin | 0x00785110 |
| 0x0079A4B0 | `?CTCShopKeeper_scalar_deleting_destructor@@YIPAXPAVCTCShopKeeper@@HI@Z` | `??_GCTCShopKeeper@@UAEPAXI@Z` | Ego_d | Ego_r, FableWin | 0x00798E70 |
| 0x007B2700 | `?CTCFishing_scalar_deleting_destructor@@YIPAXPAVCTCFishing@@HI@Z` | `??_GCTCFishing@@UAEPAXI@Z` | Ego_r | FableWin | 0x007B0800 |
| 0x007B2720 | `??1CTCNamedTargetBase_007b2720@@UAE@XZ` | `??1CTCFishing@@UAE@XZ` | FableWin | - | 0x007B0800 |
| 0x007DE420 | `?CTCCreatureFlyInCircles_scalar_deleting_destructor@@YIPAXPAUCTCCreatureFlyInCircles@@HI@Z` | `??_GCTCCreatureFlyInCircles@@UAEPAXI@Z` | Ego_d | Ego_r, FableWin | 0x007DDF90 |
| 0x007FEFA0 | `?CTCUserActionPointBase_scalar_deleting_destructor@@YIPAXPAUCTCUserActionPointBase@@HI@Z` | `??_GCTCUserActionPointBase@@UAEPAXI@Z` | Ego_r | FableWin | 0x007FEC60 |
| 0x009005D0 | `?CAIStateGroup_NymphFloatAround_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_NymphFloatAround@@UAEPAXI@Z` | Ego_r | FableWin | 0x0090059C |
| 0x009005EC | `??1CAggregate_009005ec@@QAE@XZ` | `??1CAIStateGroup_NymphFloatAround@@UAE@XZ` | FableWin | - | 0x0090059C |
| 0x009018F3 | `?CAIStateGroup_Thunder_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_Thunder@@UAEPAXI@Z` | Ego_r | FableWin | 0x009018B8 |
| 0x0090190F | `??1CAggregate_0090190f@@QAE@XZ` | `??1CAIStateGroup_Thunder@@UAE@XZ` | Ego_r, FableWin | - | 0x009018B8 |
| 0x0090343A | `?CAIStateGroup_ScorpionKing_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_ScorpionKing@@UAEPAXI@Z` | Ego_r | FableWin | 0x00903177 |
| 0x00903456 | `??1CAggregate_00903456@@QAE@XZ` | `??1CAIStateGroup_ScorpionKing@@UAE@XZ` | Ego_r, FableWin | - | 0x00903177 |

**Effect, measured on the objects before and after** (every section except debug data): EFFECT

**Records.** `RENAME.tsv`, `SELF_SYMBOLS.tsv`: the new names. In Fable.exe each of the twelve deleting destructors stands in its class table only, and each of the six destructors has one direct caller, the deleting destructor of its class. All of them are in this kit, so no other caller changes.

**Comments.** Every thin row has a `// Leaf:` comment with its new name.

## 2. Evidence

**Class of each address.** Read in Fable.exe: the class table that the constructor stores, the class name in front of that table (RTTI), slot 0 of the table, the function that slot 0 calls, and the member offsets that this function uses before it goes to the base class's destructor (0x00686830 `~CTCBase`, 0x008FD288 `~CAIStateGroupBase`, 0x00430300 `~CParentDefClassBase`).

| constructor | class table it stores (RTTI name) | slot 0 | which calls | offsets the destructor uses |
|---|---|---|---|---|
| 0x00457A83 | 0x0123453C `.?AVCSpecialAbilitiesTurncoatSpellDef@@` | 0x00457AC8 | 0x00457AE4 | +0x6c +0x60 +0x54 +0x48 +0x3c then 0x430300 |
| 0x0066AC80 | 0x0125B1C4 `.?AVCTCSoundPlayer@@` | 0x0066C2D0 | 0x0066C2F0 | +0x18 +0x14 +0xc then 0x686830 |
| 0x00684420 | 0x0125BC3C `.?AVCTCCreatureOpinionOfHero@@` | 0x006866D0 | 0x006866F0 | +0x344 +0x338 +0x338 +0x54 +0x48 +0x3c +0x30 +0x24 +0x20 +0x20 +0x1c +0x1c then 0x686830 |
| 0x006C9FE0 | 0x0125EB54 `.?AVCTCHero@@` | 0x006CA740 | 0x006CA760 | +0x30 +0x1d +0x18 +0x18 then 0x686830 |
| 0x00785110 | 0x0126B66C `.?AVCTCVolumeContainmentTracker@@` | 0x00785D60 | 0x00785D80 | +0x1c +0x1c +0xc then 0x686830 |
| 0x00798E70 | 0x0126C154 `.?AVCTCShopKeeper@@` | 0x0079A4B0 | 0x0079A4D0 | +0x1c +0x20 +0x1c +0x14 +0xc then 0x686830 |
| 0x007B0800 | 0x0126D5CC `.?AVCTCFishing@@` | 0x007B2700 | 0x007B2720 | +0x60 +0x60 +0x44 +0xc then 0x686830 |
| 0x007DDF90 | 0x0126FB04 `.?AVCTCCreatureFlyInCircles@@` | 0x007DE420 | 0x007DE440 | +0x4c +0x44 +0x3b then 0x686830 |
| 0x007FEC60 | 0x0127216C `.?AVCTCUserActionPointBase@@` | 0x007FEFA0 | 0x004DDF6F | +0x2c +0x18 +0xc then 0x686830 |
| 0x0090059C | 0x0128C134 `.?AVCAIStateGroup_NymphFloatAround@@` | 0x009005D0 | 0x009005EC | +0x1c +0x14 then 0x8fd288 |
| 0x009018B8 | 0x0128CE2C `.?AVCAIStateGroup_Thunder@@` | 0x009018F3 | 0x0090190F | +0x1d +0x14 then 0x8fd288 |
| 0x00903177 | 0x0128D5B0 `.?AVCAIStateGroup_ScorpionKing@@` | 0x0090343A | 0x00903456 | +0x30 +0x1c +0x14 then 0x8fd288 |

**Members of the six named classes at these offsets** (class text in the constructor's file; the offsets are those of the class records in Ego_r.pdb, except PEnemy of the scorpion king: +0x34 there, because the vector before it has 16 bytes in that build and 12 in retail):

| destructor | members that it destroys, last first |
|---|---|
| 0x0066C2F0 ~CTCSoundPlayer | ExtraTag +0x18, VoiceName +0x14, PAttachedEmitter +0x0c |
| 0x006CA760 ~CTCHero | PTeleportParticle +0x30, LastWeaponEquipped +0x1d, PHeroTitleSubDef +0x18 |
| 0x007B2720 ~CTCFishing | PDef +0x60, Text +0x44, PFish +0x0c |
| 0x009005EC ~CAIStateGroup_NymphFloatAround | LimboEffect +0x1c, PEnemy +0x14 |
| 0x0090190F ~CAIStateGroup_Thunder | PTargetThing +0x1d, PArenaCentre +0x14 |
| 0x00903456 ~CAIStateGroup_ScorpionKing | PEnemy +0x30, TrapThings +0x1c, PArenaCentre +0x14 |


**Copies of the deleting destructors.** A class table names each of the twelve, so they count as used. The search over all landed objects found each in one object only, that of its constructor, and it equals Fable.exe there, the called destructor included.

- Checks before the gate, with the kit applied at PREBASE: STEPS
- Class tables, gate step 6: STEP6. Behaviour tests, `logs/kit_tests.log`: TESTLINE.

## 3. Counts by list entry

- The kit takes all 30 rows of ED1's DEL_3. The twelve deleting destructors stand in `name_risk/research/editors/ROWS_TABLES_B.tsv` or in list RS2.

## 4. Not checked, and left out

- Copies that differ and that nothing uses in the object of 0x00684420, both at HEAD too: `COpinionSet::COpinionSet` (0x004538EB) and the `_List_base<COpinionTransientOffset>` constructor (0x00450D90). Both are expanded in the constructor, as in Fable.exe.
- The order of functions in a linked image was not looked at.

## Landing
- Queue subject: `land: twelve constructors with their whole class table, their deleting destructors and six named destructors (C_DEL3_1)`
- Body: `The deleting destructors in the objects of these constructors called the base class's destructor. The classes have their real members and virtual functions now, so they call the class's own, as Fable.exe does; 18 rows with made-up names include the constructor and take the PDB names. No function changes a byte.`
