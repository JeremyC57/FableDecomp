# C_MODETAB_3: The mode for carrying a weapon gets its whole class table, and one text becomes the variable CCharString::NullChar

Account C link-first kit, from A's list of wrong and short class tables (modes). No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

9 rows. 6 functions take another name; the others keep theirs and only call by better names. Shared headers: 0 edited, 1 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in KIT.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x0073A0A0 | `CModeCarryingWeaponStand * CModeCarryingWeaponStand_Alloc(CThing *)` | `CTCCreatureModeManager::CModeBase * NCreatureMode::CModeCarryingWeaponStand::Alloc(CThing &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0073E5F0 | `void * CModeCarryingStandBase::ScalarDeletingDestructor(unsigned int)` | `void * NCreatureMode::CModeCarryingStandBase::`scalar deleting dtor'(unsigned int)` | FableWin.pdb, Ego_d.pdb |
| 0x0073FF40 | `void * CModeSitChair_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeSitChair::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008D7C20 | `CModeCarryingWeaponStand::CModeCarryingWeaponStand(CThing *)` | `NCreatureMode::CModeCarryingWeaponStand::CModeCarryingWeaponStand(CThing &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008E35F0 | `bool CModeCarryingWeaponStand::IsAllowingPlayerSpecialMovementMoves(void)` | `bool NCreatureMode::CModeCarryingWeaponStand::IsAllowingPlayerSpecialMovementMoves(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008E3610 | `void * CModeCarryingWeaponStand_CompositeScalarDeletingDestructor(void *, int, unsigned...` | `void * NCreatureMode::CModeCarryingWeaponStand::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00739DB0 | `CAnimFilterOfGroup::~CAnimFilterOfGroup(void)` | 0x008E3610 |
| 0x00739DD0 | `CAnimFilterOf2Groups::~CAnimFilterOf2Groups(void)` | 0x0073FF40 |
| 0x0073D860 | `CModeStandBase::~CModeStandBase(void)` | 0x0073E5F0 |
| 0x00861E00 | `CModeStandBase::CModeStandBase(CThing &)` | 0x008D7C20 |
| 0x012856E4 | `const NCreatureMode::CModeCarryingWeaponStand::`vftable'` | 0x008D7C20 |
| 0x0129AAF4 | `char const CCharString::NullChar` | 0x008D7C20 |

**Not a plain rename.** 0x008D7C20, the constructor of NCreatureMode::CModeCarryingWeaponStand, wrote a class table with one function. Fable.exe has 13. The rows had their own copies of the class; they use the new shared header now.

**Tables, slots before and after.** The length was read in Fable.exe, up to the next word that is no code address.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Slots now | Rows |
|---|---|---|---|---|---|
| 0x012856E4 | NCreatureMode::CModeCarryingWeaponStand | 13 | 1 | 13 | 0x008D7C20 0x008E3610 0x0073E5F0 |
| 0x01267400 | NCreatureMode::CModeCarryingStandBase (its base) | 13 | no table | 13 | 0x008D7C20 0x008E3610 0x0073E5F0 |
| 0x01267568 | CAnimFilterOfGroup | 3 | 1 in 0x008D7C20, 3 in 0x00740420 and 0x00743FE0 | 3 | 0x008D7C20 0x008E3610 0x0073E5F0 0x00740420 0x00743FE0 0x008E37C0 |
| 0x0122FFCC | CAnimFilterBase | 3 | 3 in 0x00740420 0x00743FE0 0x008E37C0, with a copy of the deleting destructor that differs from Fable.exe | 3, the copy equal | all rows but 0x0073A0A0 and 0x008E35F0 |
| 0x01267B74 | NCreatureMode::CModeSitChair | 12 | no table | 12 | 0x0073FF40 |
| 0x01267578 | CAnimFilterOf2Groups | 3 | no table | 3 | 0x0073FF40 |
| 0x01267D10 0x01268774 0x01285860 | the modes of the destructors 0x00740420 0x00743FE0 0x008E37C0 | 12 | 12 | 12 | one each |

Slot 12 of 0x01267400 is `_purecall`: the base declares GetHoldingAnimIndex and does not define it.

**One text constant becomes a named variable (TEXT_SITE.tsv, the owner's decision of 2026-12-25).** The constructor uses two addresses that both hold an empty text: 0x0122D70E at +0x11 (the argument `""`) and 0x0129AAF4 at +0x4C. At HEAD the object names one symbol for both, the compiler's empty string `??_C@_00CNPNBAHC@?$AA@`. 0x0129AAF4 is the variable `?NullChar@CCharString@@1DB`: Ego_r.pdb, FableWin.pdb and Ego_d.pdb all have it, and landed rows already bind it. The inline CCharString::GetCRC of the shared header reads it when the string has no data. At +0x11 the text stays.

How the line is proven (`leafeq --text-site`): at +0x4C HEAD's object has one reference to the empty text and the new object one reference to the variable; the variable has one address in the binding list of HEAD, and Fable.exe holds this address there; the PDB name lists have the name; the text stays at +0x11, where Fable.exe holds the other address. All other bytes and references of the function are compared as always. The kit has no row-wide pair for this text: such a pair would rename the text at +0x11 too, and the comparison then fails.

**Renamed homes.** All names are in the PDBs. For the deleting destructor 0x008E3610 that is Ego_r.pdb and FableWin.pdb, for 0x0073E5F0 FableWin.pdb and Ego_d.pdb, and for 0x0073FF40 only Ego_d.pdb.

| Row | Name before | Name now |
|---|---|---|
| 0x0073FF40 | `?CModeSitChair_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCModeSitChair@NCreatureMode@@UAEPAXI@Z` |
| 0x0073A0A0 | `?CModeCarryingWeaponStand_Alloc@@YIPAUCModeCarryingWeaponStand@@PAVCThing@@@Z` | `?Alloc@CModeCarryingWeaponStand@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z` |
| 0x0073E5F0 | `?ScalarDeletingDestructor@CModeCarryingStandBase@@QAEPAXI@Z` | `??_GCModeCarryingStandBase@NCreatureMode@@UAEPAXI@Z` |
| 0x008D7C20 | `??0CModeCarryingWeaponStand@@QAE@PAVCThing@@@Z` | `??0CModeCarryingWeaponStand@NCreatureMode@@QAE@AAVCThing@@@Z` |
| 0x008E35F0 | `?IsAllowingPlayerSpecialMovementMoves@CModeCarryingWeaponStand@@QAE_NXZ` | `?IsAllowingPlayerSpecialMovementMoves@CModeCarryingWeaponStand@NCreatureMode@@UBE_NXZ` |
| 0x008E3610 | `?CModeCarryingWeaponStand_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCModeCarryingWeaponStand@NCreatureMode@@UAEPAXI@Z` |

The table symbol of 0x012856E4 gets its namespace: `??_7CModeCarryingWeaponStand@@6B@` is now `??_7CModeCarryingWeaponStand@NCreatureMode@@6B@`.

0x0073E5F0 is slot 0 of the table 0x01267400. 0x008D7C20 has the constructor of that base class expanded in place, so its object makes the function, and the row is a thin row of that file. Its test prints PASS and checks nothing, as at HEAD. 0x008E3610 is a thin row of the same file.

**Four rows become thin rows.** At HEAD 0x00743FE0, 0x00740420 and 0x008E37C0 (implicit destructors) wrote the constructor of their class a second time, only so that the compiler makes the destructor; 0x0073FF40 (the deleting destructor of NCreatureMode::CModeSitChair) was a free function with a made-up name. Each is now a thin row of the file of its constructor (0x00743BE0, 0x00740340, 0x008D81F0 and 0x0073FEA0), whose object has the function already. The names of the three destructors do not change; they are pick-any at HEAD and stay so.

**New header:** engine/NCreatureMode_CModeCarryingWeaponStand.h, with CModeCarryingWeaponStand and its base CModeCarryingStandBase. It is used by 0x0073A0A0, 0x0073E5F0, 0x008D7C20, 0x008E35F0 and 0x008E3610. No shared header that exists at HEAD is edited.

**Two made-up names go.** The constructor 0x008D7C20 had a line in descriptive_names.tsv; it has its PDB name now, so DESCRIPTIVE.tsv deletes the line. 0x008E3610 was the last landed user of the callee name `DestructMember_00739db0`; the line leaves the shared list with the row's old text.

**Tests.** No test changes.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00740420, 0x00743FE0, 0x008D7C20, 0x008E37C0.
- No used copy in the kit's objects differs from its home.

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x00739DB0: 17 rows; 0x00739DD0: 0x0073FE70, 0x00938180, 0x00938250; 0x00861E00: 0x00740160, 0x00740250, 0x008BD7F0, 0x008C3700, 0x008D7D60, 0x008D82B0; 0x0129AAF4: 38 rows.
- nohome_copies.tsv has a line (269, from C_MODETAB_2) for `??_GCModeSitChair@NCreatureMode@@UAEPAXI@Z` at 0x0073FF40. With this kit the function has its home, so the line is no longer needed.
- 0x0073D980, the constructor of NCreatureMode::CModeCarryingStandBase, is not landed. It stores the table 0x01267400 and nothing calls it.
- The functions of the base class in 0x01267400 (0x008D88A0, 0x008D8960, 0x0073D9A0) and CModeCarryingPlateStand follow in a later kit.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal in all nine.
- Behaviour tests (`logs/kit_tests.log`): 9 of 9 pass. No test changes.
- Class tables (gate step 6, run ahead on the built objects): all 9 rows pass, 0 stop. In slot 0 every deleting destructor has its real name.
- Call targets: 37 references, 0 wrong. Row data: 9 rows, 0 differ.
- All 9 stage files were compiled again on the head 08013bc6a4 and each copy was read against Fable.exe: 26 used copies equal, 0 used copies different, 0 new copies different.
- Callers: every call of the renamed homes in Fable.exe was looked up. No landed row outside the kit calls one by an old name.
- Names against the PDB signatures (`pdb_sig_check.py`): 14 names, 0 with another signature. Each name was also compared with the function record of its PDB: 0 differences.
- Local classes (`local_models.py`): OK, 0 new models.
- Step 6b, run ahead of the gate: 9 row objects, 0 clashes, 0 outside copies that differ. No home goes from strong to pick-any.
- The TEXT_SITE.tsv line of 0x008D7C20 passes `leafeq --text-site`.
- Pre-check with LAND_PRE=1 and the owner link of step 7b: passed (`logs/precheck.log`). Full gate: passed on 22ced5db79 (`logs/land_check.log`), stage sha 00b61a67bf.

## Landing

- Queue subject: land: the carrying-weapon mode has its whole class table, and CCharString::NullChar its name
- Body: The constructor of NCreatureMode::CModeCarryingWeaponStand wrote a class table with one of its 13 functions. The class and its base have a shared header now, and the five rows that belong to them use it. Three destructors and one deleting destructor of other modes no longer write a class of their own: they include the file of the constructor that makes them. One place in the constructor that named the empty text constant names the variable CCharString::NullChar, which Fable.exe has there (three PDBs). No function changes.
