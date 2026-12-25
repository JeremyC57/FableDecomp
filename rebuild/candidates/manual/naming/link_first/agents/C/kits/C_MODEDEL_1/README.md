# C_MODEDEL_1: the deleting destructors of 34 creature modes take their name

Account C link-first kit, asked for by A. No function changes: every row's own bytes are Fable.exe's before and after. No shared header is edited.

## 1. What changes

35 rows. 34 functions take another name; the others keep theirs and only call by better names. No shared header is edited.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in KIT.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x0073ED20 | `void * CModeStandHappy_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeStandHappy::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0073EE00 | `void * CModeStandBored_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeStandBored::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0073EED0 | `void * CModeScripted_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeScripted::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0073EFA0 | `void * CModeScared_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeScared::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0073F070 | `void * CModeOutraged_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeOutraged::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0073F140 | `void * CModeSad_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeSad::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0073F2E0 | `void * CModeCreeping_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeCreeping::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0073F480 | `void * CModeHeckling_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeHeckling::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0073F550 | `void * CModeHeroImitation_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeHeroImitation::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0073F620 | `void * CModeCurious_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeCurious::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0073F6F0 | `void * CModeBully_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeBully::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0073F890 | `void * CModeHandsBound_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeHandsBound::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0073F960 | `void * CModeJackOfBladesVulnerable_CompositeScalarDeletingDestructor(void *, int, unsig...` | `void * NCreatureMode::CModeJackOfBladesVulnerable::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0073FA30 | `void * CModeVulnerable_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeVulnerable::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0073FBE0 | `void * CModeCarryingGenericBox_CompositeScalarDeletingDestructor(void *, int, unsigned ...` | `void * NCreatureMode::CModeCarryingGenericBox::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00740010 | `void * CModeSitFloor_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeSitFloor::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007400E0 | `void * CModeSitBench_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeSitBench::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00740610 | `void * CModeJackOfBladesDeath_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeJackOfBladesDeath::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007407F0 | `void * CModeUnderground_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeUnderground::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007408C0 | `void * CModeKnockedDown_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeKnockedDown::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00740990 | `void * CModeForcePushed_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeForcePushed::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00740B30 | `void * CModeWading_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeWading::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00740C00 | `void * CModeBattleCharge_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeBattleCharge::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00740CD0 | `void * CModeAssassinRush_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeAssassinRush::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00740DA0 | `void * CModeDrinkingFromTankard_CompositeScalarDeletingDestructor(void *, int, unsigned...` | `void * NCreatureMode::CModeDrinkingFromTankard::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00740F40 | `void * CModeHoldJug_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeHoldJug::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00741010 | `void * CModeServeCustomer_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeServeCustomer::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007410E0 | `void * CModeFillJug_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeFillJug::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00741280 | `void * CModeArmsOffTable_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeArmsOffTable::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00741490 | `void * CModeDrained_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeDrained::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00741630 | `void * CModeCaged_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeCaged::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007417D0 | `void * CModeChargeForcePush_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeChargeForcePush::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007418A0 | `void * CModeGuildmasterConcentrate_CompositeScalarDeletingDestructor(void *, int, unsig...` | `void * NCreatureMode::CModeGuildmasterConcentrate::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00741CE0 | `void * CModeHitByEpicSpell_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeHitByEpicSpell::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00739DB0 | `CAnimFilterOfGroup::~CAnimFilterOfGroup(void)` | 34 rows |
| 0x00739E20 | `CTCCreatureModeManager::CModeBase::~CModeBase(void)` | 0x007408C0, 0x00740990 |

**What was wrong.** Slot 0 of a class table is the class's deleting destructor, `??_G<class>@NCreatureMode@@UAEPAXI@Z`. C_MODETAB_1 made the tables of 33 modes whole, but the rows of these functions still stood under a free function with a made-up name (`CModeStandHappy_CompositeScalarDeletingDestructor` and the like), so slot 0 named a function without a home. This kit gives the home its name for those 33 tables and that of CModeSitBench (0x01267BFC), which was right before.

**One more row, 0x00740040** (constructor of CModeSitBench), sets the switch FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27. Its file wrote a 31-byte copy of `??_GCAnimFilterBase@@UAEPAXI@Z` in the general form, and the thin row 0x007400E0 would have brought that copy in too. The home 0x0041CCE4 has 29 bytes in the size form; now both rows write these. The row keeps its name and its bytes.

**Not a plain rename: the other 34 rows become thin rows.** The compiler writes a deleting destructor by itself, beside the class table, in the file of the constructor. Each row is now one `#include` of that file and has no code of its own; the function is the copy that the compiler makes there. Each copy was compared with Fable.exe: same bytes, same callees.

| Row | Class | Class table | Constructor's file |
|---|---|---|---|
| 0x0073ED20 | CModeStandHappy | 0x012675F0 | 0x0073EC70 |
| 0x0073EE00 | CModeStandBored | 0x01267630 | 0x0073ED50 |
| 0x0073EED0 | CModeScripted | 0x01267670 | 0x0073EE30 |
| 0x0073EFA0 | CModeScared | 0x012676A4 | 0x0073EF00 |
| 0x0073F070 | CModeOutraged | 0x012676E0 | 0x0073EFD0 |
| 0x0073F140 | CModeSad | 0x01267720 | 0x0073F0A0 |
| 0x0073F2E0 | CModeCreeping | 0x0126778C | 0x0073F240 |
| 0x0073F480 | CModeHeckling | 0x0126780C | 0x0073F3E0 |
| 0x0073F550 | CModeHeroImitation | 0x0126784C | 0x0073F4B0 |
| 0x0073F620 | CModeCurious | 0x01267890 | 0x0073F580 |
| 0x0073F6F0 | CModeBully | 0x012678CC | 0x0073F650 |
| 0x0073F890 | CModeHandsBound | 0x01267944 | 0x0073F7F0 |
| 0x0073F960 | CModeJackOfBladesVulnerable | 0x01267984 | 0x0073F8C0 |
| 0x0073FA30 | CModeVulnerable | 0x012679D4 | 0x0073F990 |
| 0x0073FBE0 | CModeCarryingGenericBox | 0x01267A54 | 0x0073FB30 |
| 0x00740010 | CModeSitFloor | 0x01267BBC | 0x0073FF70 |
| 0x007400E0 | CModeSitBench | 0x01267BFC | 0x00740040 |
| 0x00740610 | CModeJackOfBladesDeath | 0x01267DA8 | 0x00740570 |
| 0x007407F0 | CModeUnderground | 0x01267E38 | 0x00740750 |
| 0x007408C0 | CModeKnockedDown | 0x01267E78 | 0x00740820 |
| 0x00740990 | CModeForcePushed | 0x01267EBC | 0x007408F0 |
| 0x00740B30 | CModeWading | 0x01267F48 | 0x00740A90 |
| 0x00740C00 | CModeBattleCharge | 0x01267F90 | 0x00740B60 |
| 0x00740CD0 | CModeAssassinRush | 0x01267FD4 | 0x00740C30 |
| 0x00740DA0 | CModeDrinkingFromTankard | 0x01268018 | 0x00740D00 |
| 0x00740F40 | CModeHoldJug | 0x012680A8 | 0x00740EA0 |
| 0x00741010 | CModeServeCustomer | 0x012680E8 | 0x00740F70 |
| 0x007410E0 | CModeFillJug | 0x0126812C | 0x00741040 |
| 0x00741280 | CModeArmsOffTable | 0x012681A8 | 0x007411E0 |
| 0x00741490 | CModeDrained | 0x01268234 | 0x007413C0 |
| 0x00741630 | CModeCaged | 0x012682B0 | 0x00741590 |
| 0x007417D0 | CModeChargeForcePush | 0x01268328 | 0x00741730 |
| 0x007418A0 | CModeGuildmasterConcentrate | 0x01268368 | 0x00741800 |
| 0x00741CE0 | CModeHitByEpicSpell | 0x01268498 | 0x00741C40 |

In Fable.exe the only reference to each of these functions is slot 0 of its class table. Nothing calls one of them directly, so no caller outside the kit changes.

**Made-up callees that go away.** The old texts called the destructor of their CAnimFilterOfGroup member as `DestructMember_00739db0` or `DestructSecondMember`, and the base class's destructor in three rows as `CModeForcePushed_Destruct`, `CModeKnockedDown_Destruct` and `CModeSitFloor_Destruct`. The compiler's own copies call `??1CAnimFilterOfGroup@@UAE@XZ` (0x00739DB0) and the destructors of the base classes by their landed names.

**0x007408C0** (CModeKnockedDown): a draft of ED2 (`MODES_1`) had left this row under its old name and booked the copy. The constructor 0x00740820 stores the table 0x01267E78 and makes the function; it is equal to Fable.exe.

**Three lines in `rebuild/oracles/nohome_copies.tsv` are not needed any more:** 0x00741490, 0x00740010, 0x007417D0 (booked by C_MODETAB_1, because the rows had no home name then). A kit can only add lines to that list. They do no harm, because each names the address that is now the home; they can be deleted by hand after the landing.

**Tests.** No test changes. The tests of these rows hold the function's steps in their own file and check the order of the destructors and the flag. They pass.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00740040.
- No used copy in the kit's objects differs from its home.

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x00739DB0: 16 rows; 0x00739E20: 0x0073EB70, 0x0073EBC0, 0x0073FE70, 0x00740140, 0x00868100.
- The deleting destructors of the other mode classes follow with C_MODETAB_2, among them 0x00740A60 (CModeBerserk). After that kit only 0x008E3610 (CModeCarryingWeaponStand) still calls `DestructMember_00739db0`; it follows with its class.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal in all 35.
- Behaviour tests (`logs/kit_tests.log`): 35 of 35 pass; no test changes.
- Class tables (gate step 6, run ahead on the built objects): all 35 rows pass, 0 stop. 0x00740040 had a wrong table at HEAD and has it right now.
- Call targets: 113 references, 0 wrong. Row data: 35 rows, 0 differ.
- Copies of other functions: 0 that differ from their home (one at HEAD, in 0x00740040, cured here).
- Names against the PDB signatures (`pdb_sig_check.py`): 37 names, 0 with another signature.
- Local classes (`local_models.py`): OK, 0 new models.
- Step 6b, run ahead of the gate: 35 row objects, 0 clashes, 0 outside copies that differ, no home changes from strong to pick-any.
- All 35 stage files were compiled again on the newer head 32113fe79a and each copy was read against Fable.exe: 0 different, 0 names without a home.
- Pre-check with LAND_PRE=1 and step 7b (`logs/precheck.log`): passed. Full gate: passed on 41abb84c80 (`logs/land_check.log`), stage sha 56a00de9ee.

## Landing

- Queue subject: land: the deleting destructors of 34 creature modes have their real names
- Body: Slot 0 of these class tables named a function without a home, because the rows of the deleting destructors stood under made-up names. The rows are now the compiler's own copies in the files of the constructors, under the names of the PDBs. No function changes.
