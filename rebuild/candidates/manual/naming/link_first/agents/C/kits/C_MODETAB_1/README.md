# C_MODETAB_1: 33 class tables of the creature modes get their whole list of functions

Account C link-first kit, from A's list of wrong and short class tables (group MODE). No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

43 rows. 5 functions take another name; the others keep theirs and only call by better names. Shared headers: 3 edited, 5 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in KIT.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x0073FBD0 | `bool CModeCarryingGenericBox::IsAllowingPlayerSpecialMovementMoves(void)` | `bool NCreatureMode::CModeCarryingGenericBox::IsAllowingPlayerSpecialMovementMoves(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00741480 | `bool CModeDrained::IsAllowingPlayerSpecialMovementMoves(void)` | `bool NCreatureMode::CModeDrained::IsAllowingPlayerSpecialMovementMoves(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008D6860 | `void CModeJackOfBladesDeath::OnActivate(void)` | `void NCreatureMode::CModeJackOfBladesDeath::OnActivate(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008D6890 | `void CClass_008d6890::vfunc_6(void)` | `void NCreatureMode::CModeJackOfBladesDeath::OnDeactivate(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008D6A80 | `void CModeHitByEpicSpell::OnActivate(void)` | `void NCreatureMode::CModeHitByEpicSpell::OnActivate(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00861E00 | `CModeStandBase::CModeStandBase(CThing &)` | 0x008BD7F0 |
| 0x01238C6C | `const CIntelligentPointer<CThing>::`vftable'` | 0x00868220 |
| 0x0129AAF4 | `char const CCharString::NullChar` | 0x00868220, 0x008BD7F0 |

**Not a plain rename.** The constructors below wrote class tables that were too short: the local class, or the switches of the shared headers, left out functions that Fable.exe has in the table. A call through a missing slot would read the bytes behind the table. All rows that hold one of these 33 tables are in this kit.

**Tables, slots before and after.** The length was read in Fable.exe: 12 slots each, up to the next word that is no code address.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|
| 0x012675F0 | CModeStandHappy | 12 | 4 | 12 | 0 | 0x0073EC70 |
| 0x01267630 | CModeStandBored | 12 | 4 | 12 | 0 | 0x0073ED50 |
| 0x01267670 | CModeScripted | 12 | 2,3 | 12 | 0 | 0x0073EE30 0x008A1A10 |
| 0x012676A4 | CModeScared | 12 | 3 | 12 | 0 | 0x0073EF00 |
| 0x012676E0 | CModeOutraged | 12 | 3 | 12 | 0 | 0x0073EFD0 |
| 0x01267720 | CModeSad | 12 | 3 | 12 | 0 | 0x0073F0A0 |
| 0x0126778C | CModeCreeping | 12 | 3 | 12 | 0 | 0x0073F240 |
| 0x0126780C | CModeHeckling | 12 | 3 | 12 | 0 | 0x0073F3E0 |
| 0x0126784C | CModeHeroImitation | 12 | 3 | 12 | 0 | 0x0073F4B0 |
| 0x01267890 | CModeCurious | 12 | 3 | 12 | 0 | 0x0073F580 |
| 0x012678CC | CModeBully | 12 | 3 | 12 | 0 | 0x0073F650 |
| 0x01267944 | CModeHandsBound | 12 | 3 | 12 | 0 | 0x0073F7F0 |
| 0x01267984 | CModeJackOfBladesVulnerable | 12 | 3 | 12 | 0 | 0x0073F8C0 |
| 0x012679D4 | CModeVulnerable | 12 | 3 | 12 | 0 | 0x0073F990 |
| 0x01267A54 | CModeCarryingGenericBox | 12 | 3 | 12 | 0 | 0x0073FB30 |
| 0x01267BBC | CModeSitFloor | 12 | 1,3 | 12 | 0 | 0x0073FF70 0x008AC3C0 0x0093B1D0 |
| 0x01267DA8 | CModeJackOfBladesDeath | 12 | 3 | 12 | 0 | 0x00740570 |
| 0x01267E38 | CModeUnderground | 12 | 5 | 12 | 0 | 0x00740750 |
| 0x01267E78 | CModeKnockedDown | 12 | 12, slot 4 wrong | 12 | 0 | 0x008664F0 |
| 0x01267EBC | CModeForcePushed | 12 | 3 | 12 | 0 | 0x007408F0 |
| 0x01267F48 | CModeWading | 12 | 4 | 12 | 0 | 0x00740A90 |
| 0x01267F90 | CModeBattleCharge | 12 | 3 | 12 | 0 | 0x00740B60 |
| 0x01267FD4 | CModeAssassinRush | 12 | 3 | 12 | 0 | 0x00740C30 |
| 0x01268018 | CModeDrinkingFromTankard | 12 | 3 | 12 | 0 | 0x00740D00 |
| 0x012680A8 | CModeHoldJug | 12 | 3 | 12 | 0 | 0x00740EA0 |
| 0x012680E8 | CModeServeCustomer | 12 | 3 | 12 | 0 | 0x00740F70 |
| 0x0126812C | CModeFillJug | 12 | 3 | 12 | 0 | 0x00741040 |
| 0x012681A8 | CModeArmsOffTable | 12 | 3 | 12 | 0 | 0x007411E0 |
| 0x01268234 | CModeDrained | 12 | 1,3 | 12 | 0 | 0x007413C0 0x00868220 |
| 0x012682B0 | CModeCaged | 12 | 3 | 12 | 0 | 0x00741590 |
| 0x01268328 | CModeChargeForcePush | 12 | 1,5 | 12 | 0 | 0x00741730 0x008BD7F0 |
| 0x01268368 | CModeGuildmasterConcentrate | 12 | 3 | 12 | 0 | 0x00741800 |
| 0x01268498 | CModeHitByEpicSpell | 12 | 3 | 12 | 0 | 0x00741C40 |

Slot 0 of each table is the class's deleting destructor. Its row is landed under a stand-in name (`..._CompositeScalarDeletingDestructor`), so the name of the slot has no home yet; the address and the body are right. The rows take their names in the kits for all deleting destructors. They are:

| Row | Name |
|---|---|
| 0x0073ED20 | `??_GCModeStandHappy@NCreatureMode@@UAEPAXI@Z` |
| 0x0073EE00 | `??_GCModeStandBored@NCreatureMode@@UAEPAXI@Z` |
| 0x0073EED0 | `??_GCModeScripted@NCreatureMode@@UAEPAXI@Z` |
| 0x0073EFA0 | `??_GCModeScared@NCreatureMode@@UAEPAXI@Z` |
| 0x0073F070 | `??_GCModeOutraged@NCreatureMode@@UAEPAXI@Z` |
| 0x0073F140 | `??_GCModeSad@NCreatureMode@@UAEPAXI@Z` |
| 0x0073F2E0 | `??_GCModeCreeping@NCreatureMode@@UAEPAXI@Z` |
| 0x0073F480 | `??_GCModeHeckling@NCreatureMode@@UAEPAXI@Z` |
| 0x0073F550 | `??_GCModeHeroImitation@NCreatureMode@@UAEPAXI@Z` |
| 0x0073F620 | `??_GCModeCurious@NCreatureMode@@UAEPAXI@Z` |
| 0x0073F6F0 | `??_GCModeBully@NCreatureMode@@UAEPAXI@Z` |
| 0x0073F890 | `??_GCModeHandsBound@NCreatureMode@@UAEPAXI@Z` |
| 0x0073F960 | `??_GCModeJackOfBladesVulnerable@NCreatureMode@@UAEPAXI@Z` |
| 0x0073FA30 | `??_GCModeVulnerable@NCreatureMode@@UAEPAXI@Z` |
| 0x0073FBE0 | `??_GCModeCarryingGenericBox@NCreatureMode@@UAEPAXI@Z` |
| 0x00740010 | `??_GCModeSitFloor@NCreatureMode@@UAEPAXI@Z` |
| 0x00740610 | `??_GCModeJackOfBladesDeath@NCreatureMode@@UAEPAXI@Z` |
| 0x007407F0 | `??_GCModeUnderground@NCreatureMode@@UAEPAXI@Z` |
| 0x007408C0 | `??_GCModeKnockedDown@NCreatureMode@@UAEPAXI@Z` |
| 0x00740990 | `??_GCModeForcePushed@NCreatureMode@@UAEPAXI@Z` |
| 0x00740B30 | `??_GCModeWading@NCreatureMode@@UAEPAXI@Z` |
| 0x00740C00 | `??_GCModeBattleCharge@NCreatureMode@@UAEPAXI@Z` |
| 0x00740CD0 | `??_GCModeAssassinRush@NCreatureMode@@UAEPAXI@Z` |
| 0x00740DA0 | `??_GCModeDrinkingFromTankard@NCreatureMode@@UAEPAXI@Z` |
| 0x00740F40 | `??_GCModeHoldJug@NCreatureMode@@UAEPAXI@Z` |
| 0x00741010 | `??_GCModeServeCustomer@NCreatureMode@@UAEPAXI@Z` |
| 0x007410E0 | `??_GCModeFillJug@NCreatureMode@@UAEPAXI@Z` |
| 0x00741280 | `??_GCModeArmsOffTable@NCreatureMode@@UAEPAXI@Z` |
| 0x00741490 | `??_GCModeDrained@NCreatureMode@@UAEPAXI@Z` |
| 0x00741630 | `??_GCModeCaged@NCreatureMode@@UAEPAXI@Z` |
| 0x007417D0 | `??_GCModeChargeForcePush@NCreatureMode@@UAEPAXI@Z` |
| 0x007418A0 | `??_GCModeGuildmasterConcentrate@NCreatureMode@@UAEPAXI@Z` |
| 0x00741CE0 | `??_GCModeHitByEpicSpell@NCreatureMode@@UAEPAXI@Z` |

**How.** The virtual functions of the mode base class stand behind switches of engine/CTCCreatureModeManager.h (FABLE_RETAIL_CMODEBASE_VIRTUALS) and engine/CModeStandBase.h (_ACTIVATE, _DEACTIVATE, _PASS22_VTABLE), which the rows now set, and each mode class declares the functions that it overrides. Names and order are those of Ego_r.pdb and FableWin.pdb, checked against the slots.

**Local classes replaced by shared headers.** 0x0073FF70 and 0x008AC3C0 take engine/NCreatureMode_CModeSitFloor.h, 0x007413C0 and 0x00868220 engine/NCreatureMode_CModeDrained.h. 0x00868220 uses the shared CThing and CTCCreatureModeManager too; the row wrote its own CThing before. 0x0093B1D0 keeps its local classes, because the order of its stack slots depends on them; the mode classes and the filter classes in it have the whole list of functions now. Its tables of CAnimFilterBase, CAnimFilterOfGroup and CAnimFilterAnyGroup had 2 slots in place of 3 and are whole now too.

**New headers** (one class each, used by more than one row): engine/NCreatureMode_CModeJackOfBladesDeath.h, _CModeHitByEpicSpell.h, _CModeCarryingGenericBox.h, _CModeChargeForcePush.h, _CModeScripted.h.

**Edited headers** (switches off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/NCreatureMode_CModeSitFloor.h | FABLE_RETAIL_NCREATUREMODE_CMODESITFLOOR_CTORS | the constructor with one argument, Filter with its type, no written destructor | 0x0073FF70 0x008AC3C0 |
| engine/NCreatureMode_CModeDrained.h | FABLE_RETAIL_NCREATUREMODE_CMODEDRAINED_CTORS | the constructor with one argument, no written destructor | 0x007413C0 0x00868220 |
| engine/NCreatureMode_CModeKnockedDown.h | FABLE_RETAIL_CMODEKNOCKEDDOWN_GETANIMFILTER | declares GetAnimFilter (slot 4) | 0x008664F0 |

**The deleting destructor of CAnimFilterBase** (0x0041CCE4, 29 bytes) is a size-optimised function in Fable.exe. The rows of this kit made a copy of 31 bytes, and their table 0x0122FFCC used it. They set FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27 of engine/CAnimFilterBase.h now, as the landed rows do that already have the right copy; 0x0093B1D0 has the same pragma on its local class. The copies are equal to 0x0041CCE4 now. In 0x0093B1D0 the class CModeSitFloor also loses its written destructor: Fable.exe has it inline in the deleting destructor 0x00740010, as an implicit one is. Its base class CModeSitBase has a written one there (0x008D71D0), and the row declares it now. The row's copy of CCountedPointer<CModeSitFloor>(CModeSitFloor*) is equal to its home 0x008AB380 now too; it was 67 bytes instead of 78, and the row uses it.

**Names.** Five functions stand in these tables under a wrong or stand-in name and take the name of their slot, which stands in all three PDBs (for the last two as public symbols folded with the other `return false` functions): 0x008D6860 and 0x008D6890 (CModeJackOfBladesDeath::OnActivate, OnDeactivate; the second was `vfunc_6`), 0x008D6A80 (CModeHitByEpicSpell::OnActivate), 0x0073FBD0 and 0x00741480 (IsAllowingPlayerSpecialMovementMoves of CModeCarryingGenericBox and CModeDrained).

**Three bookings in nohome_copies.tsv.** The deleting destructors of CModeDrained (0x00741490), CModeSitFloor (0x00740010) and CModeChargeForcePush (0x007417D0) are landed under a stand-in name. 0x00868220, 0x008AC3C0, 0x008BD7F0 and 0x0093B1D0 now make them under their real name and reach them through slot 0. Each copy was compared with Fable.exe: the same instructions, the same three or four calls. NOHOME_BOOK.tsv books them at their address until those rows take the name.

**Table names that change in a row** (the rows named them otherwise before; the address is the same):

| Row | Table | Name before | Name now |
|---|---|---|---|
| 0x00868220 | 0x01238C6C | `??_7CIntelligentPointerThing@@6B@` | `??_7?$CIntelligentPointer@VCThing@@@@6B@` |

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x0073EC70, 0x0073ED50, 0x0073EE30, 0x0073EF00, 0x0073EFD0, 0x0073F0A0, 0x0073F240, 0x0073F3E0, 0x0073F4B0, 0x0073F580, 0x0073F650, 0x0073F7F0, 0x0073F8C0, 0x0073F990, 0x0073FB30, 0x0073FF70, 0x00740570, 0x00740750, 0x007408F0, 0x00740A90, 0x00740B60, 0x00740C30, 0x00740D00, 0x00740EA0, 0x00740F70, 0x00741040, 0x007411E0, 0x007413C0, 0x00741590, 0x00741730, 0x00741800, 0x00741C40, 0x008664F0, 0x00868220, 0x008A1A10, 0x008AC3C0, 0x008BD7F0, 0x0093B1D0.
- No used copy in the kit's objects differs from its home.

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x00861E00: 16 rows; 0x01238C6C: 46 rows; 0x0129AAF4: 38 rows.
- The class tables of the other mode classes follow in a second kit.
- 0x0093B1D0 still writes its classes locally.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal in all 43.
- Behaviour tests (`logs/kit_tests.log`): 43 of 43 pass.
- Headers: 38 landed rows include one of the three edited headers. Preprocessed text differs for five of them, all rows of this kit; for the others it is the same.
- Class tables (gate step 6, run ahead on the built objects): all 43 rows pass, 0 stop. No table that the rows held at HEAD is lost.
- Call targets: 507 references, 0 wrong. Three callees have a home under another name: 0x00867F60 (from 0x008664F0), 0x008AB9D0 and 0x008ABAA0 (from 0x0093B1D0). Row data: 43 rows, 0 differ.
- Names against the PDB signatures (`pdb_sig_check.py`): 46 names, 0 with another signature.
- Local classes (`local_models.py`): 43 row sources, 0 new models, OK.
- Copies of other functions that a row uses: none differs from its home any more. One unused copy in 0x0093B1D0 differs, CThing::HasTC (home 0x004118C0), as at HEAD.
- Step 6b, run ahead of the gate: 43 row objects, 0 clashes, 0 outside copies that differ. The one pair that clashes at HEAD, 0x0093B1D0 with 0x008D71D0 (the destructor of CModeSitBase), is cured.
- Pre-check with LAND_PRE=1 and step 7b (`logs/precheck.log`): passed. Full gate: passed on 51cc4f4c7d (`logs/land_check.log`), stage sha 9fa5afb917.

## Landing

- Queue subject: land: 33 creature-mode class tables have their whole list of functions
- Body: The constructors of these modes wrote class tables with one to five functions where Fable.exe has twelve. One more table had twelve, one of them wrong. The shared mode headers now declare the whole list, and every row that holds one of the tables uses them. Five functions take the name of their slot. No function changes.
