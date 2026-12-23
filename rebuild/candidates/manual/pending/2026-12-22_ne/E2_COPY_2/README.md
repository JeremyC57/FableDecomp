# E2_COPY_2: 25 rows no longer hold a differing copy of another landed function

Account A kit (editor ED2). Edits from the research list RS4, group COPY (`name_risk/research/RS4`), and for 0x0097DCB0 also from RS3 POINTERS. 25 rows; no header, flag, table line, test or function name changes. Home changes: none.
Built with `respell_batch.py prep / build --model` at 3e2f06e4dc.

## 1. What changes, and why

**Problem.** Each row's object held its own body for a function that is landed elsewhere, with other bytes than the landed row. For 19 rows (1a and 1b) RS4 calls the copy "differs": mostly `CCountedPointer<T>::DeleteData`, where the row only knows the name of T, so `delete` freed the memory without T's destructor. The copy in 1c and the one in 0x0084DC10 were "not decided"; the other four of 1d behave the same and only had other bytes.

### 1a. The function the row calls is only declared now (12 rows)

The differing copy (DeleteData, or a particle function) was brought in by a copy of the function that the row calls. That function's landed row exists, so it is declared (LF21: the binding comes from the row's own function), and its helpers leave with it. All switches are landed.

| Row | Only declared now | Landed row, read at the row's own reference in Fable.exe | Differing copy that leaves |
|---|---|---|---|
| 0x00413C50 | `CCountedPointer<CConsole>::Reset` | 0x00413520 | DeleteData, landed 0x004132F0 |
| 0x004350D0 | `CCountedPointer<CDisplayViewManager>::Reset` | 0x00436CC0 | DeleteData, 0x00436BA0 |
| 0x004A6550 | `Reset` for CAtmosProcess, CScriptInfoManager, CQuestManager, CMusicManager | 0x004AB300, 0x004AB370, 0x004A9A10, 0x004AE650 | DeleteData, 0x004A9B50, 0x004A9B70, 0x004A8220, 0x004AE510 |
| 0x004B4590 | `CCountedPointer<CGameScriptThingManager>::Reset` | 0x004BB9D0 | DeleteData, 0x004BB990 |
| 0x004FF080 | `CCountedPointer<CMap>::Reset` | 0x0050FAA0 | DeleteData, 0x0050C210 |
| 0x00664490 | `CCountedPointer<CCreatureActionBase>::Reset` | 0x00668D90 | DeleteData, 0x00668610 |
| 0x006FAA90 | `CCountedPointer<NAnimationEvents::CManager>::Reset` | 0x006FD460 | DeleteData, 0x006FD400 |
| 0x00717710 | constructor of `CCountedPointer<CTCCreatureModeManager::CModeBase>` | 0x00718A00 | DeleteData, 0x007180B0 |
| 0x00786700 | `CCountedPointer<CSkeletalMorphResourceManager>::Reset`; `DeleteData<C3DSkeletalMorphParameter>` | 0x004A9A80; 0x00786A30 | DeleteData, 0x00786A30 (and 0x004A8260, which leaves with Reset) |
| 0x007A1B20 | `CParticleUpdateParameters<unsigned long, unsigned long>::Update` | 0x0076C750 | the same function |
| 0x007A9B10 | constructor of `CCountedPointer<NCameraModes::CScriptModuleBase>` | 0x005ED270 | DeleteData, 0x005ECF50 |
| 0x00969AE0 | `CCountedPointer<CCreatureActionBase>::Reset` | 0x00668D90 | DeleteData, 0x00668610 |

### 1b. DeleteData itself is only declared, read through one holder (7 rows)

Declaring the holder changes another function in these rows, so main ruled that the copy itself may be declared (2026-12-23). `FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY`.

| Row | T | Holder, landed row | The holder's landed row names DeleteData's row | Holder's copy compared with its landed row | Does the row use the holder |
|---|---|---|---|---|---|
| 0x0072A090 | NCameraModes::CScriptModuleBase | constructor, 0x005ED270 | +26 -> 0x005ECF50 | IDENTICAL | yes |
| 0x0097DCB0 | CCreatureActionBase | Reset, 0x00668D90 | +50 -> 0x00668610 | IDENTICAL | yes |
| 0x00697C60 | NCameraModes::CScriptModuleBase | Reset, 0x0069C3D0 | +50 -> 0x005ECF50 | IDENTICAL | no |
| 0x008320C0 | CAIBrain | Reset, 0x00834E40 | +50 -> 0x00834A10 | IDENTICAL | no |
| 0x005424B0, 0x00550010, 0x00550020 | CFontBank | Reset, 0x0041947A | +29 -> 0x00419028 (copy: +50) | same source text, other flags | no |

For the five rows with "no", nothing in the object refers to the holder except debug data. For CFontBank the offsets differ (main's ruling (a)): the copy and the landed row each name DeleteData exactly once, and the instructions around it do the same:

| Copy | Fable.exe 0x0041947A |
|---|---|
| +45 `mov ecx, [esi]` | +1e `mov ecx, [esi]` |
| +47 `mov [eax], 1` | +20 `mov [eax], 1` |
| **+4d `mov [eax+4], DeleteData`** | **+26 `mov [eax+4], 0x00419028`** |
| +54 `mov [eax+8], ecx` | +2d `mov [eax+8], ecx` |
| +57 `mov [esi+4], eax` | +30 jump over `xor eax, eax`, then `mov [esi+4], eax` |

0x0097DCB0 also loses the made-up first virtual function `v00` of its local `CIntelligentPointer<const CThing>`: its class table (0x01237F1C) had two slots and has one now, 0x0048A4F0, as in Fable.exe.

### 1c. A stand-in body leaves (1 row)

0x009130D0 defined `GetRandomFlightPos` (landed 0x00912700) strongly; the definition is deleted. The landed rows of the two local functions that call it (0x00912840 +243, 0x00912BA0 +53 and +42c) go to 0x00912700 in Fable.exe. Its other two local bodies, 0x00912840 and 0x00912BA0, stay as at HEAD.

### 1d. The copy gets the landed body (5 rows)

The local body now has the landed row's text; the copy is `comdat_cmp` IDENTICAL to the landed row's (at HEAD: DIFFERENT). It stays a second strong definition, as at HEAD.

| Row | Function | Landed row |
|---|---|---|
| 0x004C7E90 | `CThing::HasScriptThing` | 0x004C7E70 |
| 0x0084DC10 | `NCameraModes::CBase::IsCameraOcclusionFromTo` (0.0001f becomes `DELTA_NOTIONAL_ZERO`) | 0x0084D2F0 |
| 0x008AF6E0 | `CombatDialogueManager::IsSpeechGroupAllowed` | 0x008AF1E0 |
| 0x00951430, 0x00952890 | `CAIStateGroup_JackDragon::IsStillRunnable` | 0x0094FDF0 |

## 2. Evidence

- **Own function.** All 25 equal to HEAD's object and to retail (LEAFEQ.tsv; strict leaf 26 of 26, one of them a row that includes a kit row; `logs/strict_leaf.log`).
- **References.** `logs/copies.log` has every reference to a name that is newly undefined, read in Fable.exe. Every reference in an own function goes to the landed row.
- **How to read that log.** It is a strict check for rows of kind 1a, and prints BAD where the row is another kind. Each BAD line has its reason here:
  - 0x004C7E90, 0x0084DC10, 0x008AF6E0, 0x00951430, 0x00952890: kind 1d, exactly the named copy changes (0x0084DC10 also loses the constant 0.0001f).
  - 0x005424B0, 0x00550010, 0x00550020: the two offsets differ, see 1b.
  - 0x0097DCB0: the class table changes, see 1b. With the table edit alone as the start, the row reads OK.
  - 0x004A6550, 0x00786700: helper copies in the object that have no landed row also name the declared function; these references cannot be read. The own function's references read OK.
  - 0x007A1B20: two sort entries for the removed helpers leave the linker directives (`.drectve`). Nothing else changes.
- Apart from this the rest of every object is unchanged.

## 3. Checks

- Behaviour tests: 25 rows, 0 not PASS (`logs/kit_tests.log`). No test was changed.
- Pre-check: KIT_E2_COPY_2_PRECHECK_PASS, 0 moves.
- New-self scan: 0 clashes. Call targets: 1038 references, 0 bad, 12 stand-in. Pick-any copies (gate step 5): 0 gained that differ, 0 gained without a home. Orphaned names: 0.
- Class tables: 13 objects; 5 read OK, 8 have the same verdict as HEAD's object, 0 refused.

## 4. Not done, and left open

- The full gate, a whole link and `ship.sh` dry were not run by me.
- The census cache had no entry for today's text of 0x00550010 and 0x00550020 (changed by B_PRIMHANDLE_3). I made the two entries with `census/drv.py` in a folder of my own; the shared cache is unchanged.
- 0x00855260 was built and taken out: its copy behaves the same at HEAD, and the cured `??_G` stops gate step 5 (name not booked).
- 0x008E72D0 was built and taken out: all slots of its four tables are right with the RS3 edit, but two `??_G` copies still differ in bytes, which step 6 refuses. It goes into a later kit.
- 0x00786700 keeps a differing `??_G` of CSkeletalMorphResourceManager (landed 0x004AE3B0); only the object's own copy of that class table names it.
- 0x00550010 and 0x00550020 keep their own strong body of 0x0054F6E0, as at HEAD (RS4: not decided).

## Landing
- Queue subject: `land: 25 rows no longer hold a differing copy of another landed function (E2_COPY_2)`
- Body: `Name-risk work, list RS4 group COPY. Most copies were CCountedPointer<T>::DeleteData that freed T without its destructor, brought in by a copy of Reset or of the constructor. 20 rows now only declare the function whose landed row Fable.exe calls; 5 rows give their local body the landed text. Own functions are unchanged; one class table loses a slot that Fable.exe does not have.`
