# C_DEL3_1: eight constructors with their whole class table, seven deleting destructors and three destructors under their class's name

Account C kit (builder CB3), from the draft DEL_3 of A's editor ED1, cut again on today's text. 18 rows: 8 constructors change their text, 10 rows become thin rows of them. Twelve rows of the draft are left out, see section 4. No shared header and no compiler flag changes. Built with `respell_batch.py prep / build` (`--model`, `--hand`) at e239b8405b, gated at d0d1178c03. No row is joined: `OWNERS.tsv` has the 18 rows only.

**1. The homes 0x0066C2F0 0x006CA760 0x007B2720 go from strong to pick-any** (`HOME_CHANGE.tsv`): the destructors of three classes. The original compiler wrote them, so they are pick-any functions there too. All outside objects are identical: no landed object outside the kit holds a function under one of the three names. The conditions of `EXTRA_RULES.md` (2026-12-19) hold for each: the type records of Ego_r.pdb and of FableWin.pdb both flag the destructor as compiler-generated; the bytes store no class table of the class itself; the implicit form gives the bytes and the calls of Fable.exe; the name is a PDB name.

**2. 0x007FEC60 (`CTCUserActionPointBase`) keeps a declared destructor, although both PDBs flag it as compiler-generated.** Its landed function 0x004DDF6F stands in a file compiled for size and has 47 bytes. With the implicit form the constructor's object makes a copy with 51 bytes (first difference at +0x11: `add esp,4` for `pop ecx`), and the deleting destructor would use that copy. With the declaration it calls 0x004DDF6F, as 0x007FEFA0 does in Fable.exe.

**3. 0x00457A83 gets `#pragma optimize("s", on)`.** Its deleting destructor ends in `pop ecx` in Fable.exe, so this file was compiled for size.

**4. 0x007DDF90 also loses a hand-written vector class.** It called `vector<C3DVector>::resize` (0x0075C040) by the name `?resize@CVector3D@@QAEXIABVC3DVector@@@Z`; now it uses the shared `std::vector` and calls it by its landed name. Same bytes.

**5. Names in one PDB only:** 0x0066C2F0, 0x006CA760, 0x007B2720.

## 1. Problem and change

**Problem.** The eight constructors had class models with one or no virtual function and with members that have no destructor. The class table in their objects was short, and the deleting destructor beside it called the base class's destructor: an object destroyed through it would keep its own members. The landed deleting destructors stood in files of their own as free functions with made-up names, and three destructors were named after their address.

**Constructors (8).** Each class lists all virtual functions as FableWin.pdb's class record has them. Six no longer declare a destructor: the class gets the members that have one (`CIntelligentPointer`, `CDefPointer`, `CCharString`, vectors, lists), and the compiler makes the class's own. These copies equal the landed destructors in bytes and call targets: 0x00457AE4, 0x0066C2F0, 0x006CA760, 0x00785D80, 0x0079A4D0, 0x007B2720. 0x007DDF90 declares its destructor: the home 0x007DE440 is a strong function and stays one, so the constructor's object must not hold a copy of it; Fable.exe calls it from the deleting destructor. The eighth is 0x007FEC60, see 2 above. No constructor changes a byte.

**Thin rows (10).** The source of each is one `#include` of the constructor's source; the function is the copy that the compiler writes there.

| Row | Name at HEAD | Name now | PDB | `??_E` in | Included row |
|---|---|---|---|---|---|
| 0x00457AC8 | `?CSpecialAbilitiesTurncoatSpellDef_scalar_deleting_destructor@@YIPAXPAVCSpecialAbilitiesTurncoatSpellDef@@HI@Z` | `??_GCSpecialAbilitiesTurncoatSpellDef@@UAEPAXI@Z` | FableWin | Ego_r | 0x00457A83 |
| 0x0066C2D0 | `?CTCSoundPlayer_scalar_deleting_destructor@@YIPAXPAVCTCSoundPlayer@@HI@Z` | `??_GCTCSoundPlayer@@UAEPAXI@Z` | Ego_r | FableWin | 0x0066AC80 |
| 0x0066C2F0 | `??1CAggregate_0066c2f0@@QAE@XZ` | `??1CTCSoundPlayer@@UAE@XZ` | FableWin | - | 0x0066AC80 |
| 0x006CA740 | `?CTCHero_scalar_deleting_destructor@@YIPAXPAVCTCHero@@HI@Z` | `??_GCTCHero@@UAEPAXI@Z` | Ego_d | Ego_r, FableWin | 0x006C9FE0 |
| 0x006CA760 | `??1CTCTargetedCountedComponent_006ca760@@UAE@XZ` | `??1CTCHero@@UAE@XZ` | FableWin | - | 0x006C9FE0 |
| 0x00785D60 | `?CTCVolumeContainmentTracker_scalar_deleting_destructor@@YIPAXPAVCTCVolumeContainmentTracker@@HI@Z` | `??_GCTCVolumeContainmentTracker@@UAEPAXI@Z` | Ego_d | Ego_r, FableWin | 0x00785110 |
| 0x007B2700 | `?CTCFishing_scalar_deleting_destructor@@YIPAXPAVCTCFishing@@HI@Z` | `??_GCTCFishing@@UAEPAXI@Z` | Ego_r | FableWin | 0x007B0800 |
| 0x007B2720 | `??1CTCNamedTargetBase_007b2720@@UAE@XZ` | `??1CTCFishing@@UAE@XZ` | FableWin | - | 0x007B0800 |
| 0x007DE420 | `?CTCCreatureFlyInCircles_scalar_deleting_destructor@@YIPAXPAUCTCCreatureFlyInCircles@@HI@Z` | `??_GCTCCreatureFlyInCircles@@UAEPAXI@Z` | Ego_d | Ego_r, FableWin | 0x007DDF90 |
| 0x007FEFA0 | `?CTCUserActionPointBase_scalar_deleting_destructor@@YIPAXPAUCTCUserActionPointBase@@HI@Z` | `??_GCTCUserActionPointBase@@UAEPAXI@Z` | Ego_r | FableWin | 0x007FEC60 |

**Effect, measured on the objects before and after** (every section except debug data):

- The eight constructors keep their bytes. Seven keep every name in them too; 0x007DDF90 names the class tables of its two pointers `CIntelligentPointer<CThing>` and `CIntelligentPointer<const CThingCreatureBase>` now, where it had made-up class names.
- The copy of the class's deleting destructor changes in all eight objects from 28, 40 or 48 bytes to those of Fable.exe, and calls the class's own destructor. The object of 0x00457A83 has 28 bytes there now, the size form.
- The class tables: the slots that named functions of a base class name the class's own functions now (4 to 11 slots per table). Three also get their length right: 0x00457A83 (104 to 100 bytes), 0x007DDF90 (116 to 112), 0x007FEC60 (112 to 116).
- The members that have a destructor bring their functions along: `CDefPointer`, `CIntelligentPointer`, and `std::vector<float>` and `std::vector<C3DVector>` of the shared STLport header. The local stand-ins for them leave. In 0x00798E70 the file's own helper `CCustomerVector::uninitialized_fill_n` is written differently by the compiler, with the same length of 65 bytes; it belongs to no address of Fable.exe.
- The 10 thin rows: the made-up function leaves, and the object is that of the constructor. It holds the row's function with the same bytes under its new name.

**Records.** `RENAME.tsv`, `SELF_SYMBOLS.tsv`: the new names. In Fable.exe each of the seven deleting destructors stands in its class table only, and each of the three destructors has one direct caller, the deleting destructor of its class. All of them are in this kit, so no other caller changes. `CATALOG_EDITS.tsv` (0x006CA760, 0x007B2720) and `ORACLE_EDITS.tsv` (these two and 0x0066C2F0): the class in the catalog and in the candidate list, where made-up classes stood.

**Comments.** Every thin row has a `// Leaf:` comment with its new name.

## 2. Evidence

**Class of each address.** Read in Fable.exe: the class table that the constructor stores, the class name in front of that table (RTTI), slot 0 of the table, the function that slot 0 calls, and the member offsets that this function uses before it goes to the base class's destructor (0x00686830 `~CTCBase`, 0x00430300 `~CParentDefClassBase`).

| constructor | class table it stores (RTTI name) | slot 0 | which calls | offsets the destructor uses |
|---|---|---|---|---|
| 0x00457A83 | 0x0123453C `.?AVCSpecialAbilitiesTurncoatSpellDef@@` | 0x00457AC8 | 0x00457AE4 | +0x6c +0x60 +0x54 +0x48 +0x3c then 0x430300 |
| 0x0066AC80 | 0x0125B1C4 `.?AVCTCSoundPlayer@@` | 0x0066C2D0 | 0x0066C2F0 | +0x18 +0x14 +0xc then 0x686830 |
| 0x006C9FE0 | 0x0125EB54 `.?AVCTCHero@@` | 0x006CA740 | 0x006CA760 | +0x30 +0x1d +0x18 +0x18 then 0x686830 |
| 0x00785110 | 0x0126B66C `.?AVCTCVolumeContainmentTracker@@` | 0x00785D60 | 0x00785D80 | +0x1c +0x1c +0xc then 0x686830 |
| 0x00798E70 | 0x0126C154 `.?AVCTCShopKeeper@@` | 0x0079A4B0 | 0x0079A4D0 | +0x1c +0x20 +0x1c +0x14 +0xc then 0x686830 |
| 0x007B0800 | 0x0126D5CC `.?AVCTCFishing@@` | 0x007B2700 | 0x007B2720 | +0x60 +0x60 +0x44 +0xc then 0x686830 |
| 0x007DDF90 | 0x0126FB04 `.?AVCTCCreatureFlyInCircles@@` | 0x007DE420 | 0x007DE440 | +0x4c +0x44 +0x3b then 0x686830 |
| 0x007FEC60 | 0x0127216C `.?AVCTCUserActionPointBase@@` | 0x007FEFA0 | 0x004DDF6F | +0x2c +0x18 +0xc then 0x686830 |

**Members of the three named classes at these offsets** (class text in the constructor's file; the offsets are those of the class records in Ego_r.pdb):

| destructor | members that it destroys, last first |
|---|---|
| 0x0066C2F0 ~CTCSoundPlayer | ExtraTag +0x18, VoiceName +0x14, PAttachedEmitter +0x0c |
| 0x006CA760 ~CTCHero | PTeleportParticle +0x30, LastWeaponEquipped +0x1d, PHeroTitleSubDef +0x18 |
| 0x007B2720 ~CTCFishing | PDef +0x60, Text +0x44, PFish +0x0c |


**Copies of the deleting destructors.** A class table names each of the seven, and the one of CTCShopKeeper in the object of 0x00798E70, so they count as used. The search over all landed objects found each in one object only, that of its constructor, and it equals Fable.exe there, the called destructor included.

- Checks before the gate, with the kit applied at ea227d9aea: pre-check PASS; step 4: 18 of 18 rows; step 4c: 76 references, 0 BAD; step 4d: 18 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Class tables, gate step 6: 18 OK. Behaviour tests, `logs/kit_tests.log`: 18 rows, 0 not PASS.

## 3. Counts by list entry

- The kit takes 18 of the 30 rows of ED1's DEL_3. The seven deleting destructors stand in `name_risk/research/editors/ROWS_TABLES_B.tsv` or in list RS2.

## 4. Not checked, and left out

- Left out, 0x00684420 (constructor of CTCCreatureOpinionOfHero) and 0x006866D0 (its deleting destructor). The object of the constructor holds an unused copy of `COpinionSet::COpinionSet` (home 0x004538EB, compiled for size) with other bytes, at HEAD too; the thin row would take it over, and the build tool refuses that. With the real `std::list` members two more such copies appear (0x0042AB58, 0x00450D90). A size region at the end of the file cures these two, but then the deleting destructor of `CIntelligentPointer<CThing>` (0x004A9710) differs. Named open work.
- Left out, ten more rows: 0x0079A4B0 (CTCShopKeeper) and the families of 0x0090059C (0x009005D0, 0x009005EC), 0x009018B8 (0x009018F3, 0x0090190F) and 0x00903177 (0x0090343A, 0x00903456). The objects of these four constructors hold copies of the deleting destructors of `CIntelligentPointer<CThing>` (home 0x004A9710, `add esp,4`) and of `CIntelligentPointer<CThingCreatureBase>` (home 0x004D6915, `pop ecx`). VC7.1 compiles both with one setting, the one at the end of the file, so one of the two differs from its home; it stands at HEAD like that. A thin row would take this used copy over, and the build tool refuses that. Tried without effect: explicit instantiation of the constructor, and a first use of the class, inside a size region. Named open work.
- The order of functions in a linked image was not looked at.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)
None left. The tool compares with the names at HEAD and prints 6 lines; in all of them the called function gets exactly this name in this kit.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 1 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 1 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 0.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??_G?$CIntelligentPointer@VCThingCreatureBase@@@@UAEPAXI@Z` | 0x004D6915 | 1: 0x00798E70 | 0x00798E70 |

## Landing
- Queue subject: `land: eight constructors with their whole class table, seven deleting destructors and three named destructors (C_DEL3_1)`
- Body: `The deleting destructors in the objects of these constructors called the base class's destructor. The classes have their real members and virtual functions now, so they call the class's own, as Fable.exe does; 10 rows with made-up names include the constructor and take the PDB names. No function changes a byte.`
