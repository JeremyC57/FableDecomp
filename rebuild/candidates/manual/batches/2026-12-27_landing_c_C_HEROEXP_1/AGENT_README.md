# C_HEROEXP_1: the hero's experience, ranged attacks and stats, taken from the shared headers

Account C link-first kit, 72 rows, all edited. Three names change; the other rows had the right name on local copies of the classes.

## What was wrong

- 64 of the 72 rows declared their classes in the file: 412 local classes in all, many with invented member names.
- **0x007475C0** had the name `CTCHearabilityManager::GetSoundRadiusWithModifiers`. No PDB file has a class CTCHearabilityManager.
- **0x006D73D0** was public (`QBEJJ`). It is private in all three PDB files.
- **0x006D8B50** took a `CRetailVector<long>`, a stand-in for `std::vector<long>`.

## What changes

- **Shared classes.** Every row reads its classes from the shared headers. The one local class that stays is the predicate of 0x006D73D0, which stands in the anonymous namespace of its file in Fable.exe too. Before a local copy went, its members were compared with Ego_r.pdb: the order is the same, and the offsets differ only by the smaller STLport containers and the smaller base class. Members with invented names have the PDB's names now, among them CHeroCombatDef 0x9C `RangedWeaponReloadSpeedWeighting`, 0xE4 `TargetingPressureFractionThresholdForToggle`, 0x128 `ProjectileWeaponFirstPersonModeMaxFOVValues` and 0x136 `ProjectileTargetingUseAnalogueZoom`, CWeaponDef 0xBC `ReloadSpeedRange`, CTCHeroStats 0x48 `TotalMoneyEarned` and 0x7C `RenownTotal`.
- **Three headers get opt-ins**, all off by default, without a change of the layout:

| header | opt-in | what it adds |
|---|---|---|
| engine/CTCHeroExperience.h | FABLE_RETAIL_CTCHEROEXPERIENCE_CLASSTYPENAME | static `StatGetClassTypeName`, with its body |
| engine/CTCHeroExperience.h | ..._ALLOC | static `Alloc` 0x004D2F79 |
| engine/CTCHeroExperience.h | ..._SETABLETOGAIN | `SetAsAbleToGainExperience`, with its body |
| engine/CTCHeroExperience.h | ..._STRIKEWITHHITPARAMS | `AddSuccessfulStrikeWithHitParams` 0x006D8D00 |
| engine/CTCHeroExperience.h | ..._OUT_OF_LINE_MEMBERS | eight members that are functions of their own in Fable.exe, with the access of the PDBs |
| engine/CTCHeroExperience.h | ..._FALLBACKMULTIPLIER, ..._INLINE | the fallback multiplier and the index of it; `_INLINE` gives the bodies that Fable.exe expands |
| engine/CTCHeroRangedAttacks.h | FABLE_RETAIL_CTCHERORANGEDATTACKS_CLASSTYPENAME | the body of `StatGetClassTypeName` |
| engine/CTCHeroRangedAttacks.h | ..._STATE_INLINE | the bodies of `IsLoadingRangedWeapon` and `IsInProcessOfFiringRangedWeapon` |
| engine/CTCHeroRangedAttacks.h | ..._IMPLICIT_DTOR | the destructor is not declared |
| engine/CTCHeroStats.h | FABLE_RETAIL_CTCHEROSTATS_EXTRAMAX | `GetExtraMaxHealth` and `GetExtraMaxStamina`, with their bodies |

- **The callers of the names that change.** Fable.exe calls 0x006D73D0 from five functions: 0x006D7DE0 (call at 0x006D7E04), 0x006D7E10 (0x006D7E37), 0x006D7F20 (0x006D8067 and 0x006D8071), 0x006D80E0 (0x006D814B) and 0x006D86D0 (0x006D8700). All five are in the kit and use the private spelling (`ABEJJ`); no caller with `QBEJJ` is left. 0x007475C0 has one caller, 0x007479B0 (call at 0x00747A90), which called it `CTCStealth::GetHearabilityModifier`; it is in the kit too. No landed row calls 0x006D8B50.
- **Six functions are one source unit.** The file of 0x006D6F60 defines GetStatExperience 0x006D6510, SpendExperience for a category 0x006D6590, GetTrainableStatMaxLevel 0x006D6770, GetCategoryTrainableStatIsIn 0x006D6850, SpendExperience for a stat 0x006D6F60 and GetTrainableStatPossibleLevelUpAmount 0x006D6FA0, in the order of Fable.exe. Fable.exe has each of the six as a function of its own and expands the first four in the last two. The other five rows are thin: they include that file. Both PDBs have all six in tc_hero_experience.obj; Ego_r.pdb lists them as numbers 9 (0x006D6590), 17, 19, 23, 28 and 29, so there 0x006D6590 stands before 0x006D6510. All six homes stay strong (NODUPLICATES), as at HEAD. Before, 0x006D6F60 had a strong definition of 0x006D6590 of its own, and 0x006D6F60 and 0x006D6FA0 had pick-any copies of the other three, whose homes are strong.
- **0x007479B0** calls the slots 79 and 80 of the thing's class table. They are `GetMaxWalkingSpeed` and `GetMaxJoggingSpeed`; the landed file called them walk and run speed.

## Names

Every name was searched in the raw bytes of the three PDB files. 69 names stand in Ego_r.pdb, FableWin.pdb and Ego_d.pdb; one of them, 0x00789D90, stands in an anonymous namespace. The compiler gives such a name a number from the path of the file, so its spelling differs from tree to tree. The build got this row on its --model list: the name stays, the text changes, and leafeq.py proves the object against HEAD's. Three stand in FableWin.pdb and Ego_d.pdb (0x004D2F96, 0x004D4A30, 0x0078AFC0). No name of this kit is descriptive. The head of each row names every file that has its name.
- **0x007475C0 is `CTCStealth::GetAudibilityMultiplier`.** The PDB files give the spelling. The address rests on the form and the caller: it reads the parent thing at +4 as a CTCBase does and multiplies the two factors for hearing, its only caller is CTCStealth::UpdateHearability 0x007479B0 (call at 0x00747A90), and CTCStealth::GetVisibilityMultiplier 0x00747660 follows it.

## Tests

- Twelve tests are written again and run the row's own code: 0x0047812D and 0x004F9145 (the assignment is in the row's object now; the test supplies and records what it calls), 0x006D7DE0, 0x006D7E10, 0x007475C0, 0x007479B0 and the six of the unit, 0x006D6510, 0x006D6590, 0x006D6770, 0x006D6850, 0x006D6F60 and 0x006D6FA0 (before, these ten checked a copy of the function in the test). 0x006D6FA0 is tested on eight paths: one level, exact cost, none, with the free points, at the limit, on the limit, above it, and a track without a level.
- All other tests are as at HEAD. Many of them check a model of the function, not the row's code.

## Proof

- **Bytes.** All 72 rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** No object of the kit holds a class table, and no function of the kit stores one.
- **Copies that the rows use.** usedcopies.py: 0 used copies differ from their home. One unused copy differs, the same as in the HEAD object (comdat_cmp.py: IDENTICAL): 0x005812AE `CTCHaste::SetActionSpeedMultiplier` in 0x0078B410. Only the debug section .debug$F refers to it.
- **Copies outside the kit (step 6b).** 0 clashes, 0 copies that differ.
- **Selection change (step 7d).** One home goes from strong to pick-any: 0x00478132, the assignment of CHeroStatsDef. The records of the class in Ego_r.pdb (0x17BCA) and FableWin.pdb (0x18536) mark it compiler-generated, so it is not declared and VC7.1 writes the whole body; the 507 bytes equal Fable.exe. It stands in HOME_CHANGE.tsv and needs its line on the MAY list of home_change.py. Its one caller is the jump of `Copy` 0x0047812D (at 0x0047812D itself), whose object has the only other copy, IDENTICAL to the home. The other 71 homes keep their selection.
- **Step 7b (owner link).** No unresolved name and no double definition is gained. The objects of the kit have 4 double definitions together, those of HEAD 9 (Open work names them).
- **Tests.** 72 rows have a test and pass it with the text of the kit (kit_tests.log).
- **Rows that include the headers (--headers).** 339 landed rows outside the kit include one of the 3 changed headers. In none of them does the text after the preprocessor change (hdreq.py, the comparison of gate step 4b).
- **Called functions with another name at home (calltgt.py).** None: 236 functions compared.
- **Local models.** local_models.py: 72 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv has 3 addresses that got a name: 3 end as agree_pdb.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): no name with another PDB signature.

**LEFT.tsv.** No line: the build proved all 72 rows that have a HEAD object.

**Not checked.** The game was not run.

## Open work

- 0x0064A060 `NPlayerGui::CDrawStatUpdates::Update` belongs to the family, but its header engine/CPlayerGui.h is open in another kit. A draft on the shared headers exists and equals Fable.exe.
- 0x006D7F20 passes the scoreboard activity as a number (2, `OSA_MULTIPLIER` in the PDBs): the shared header has the enumerators only together with the network part.
- 0x0078B410 has a copy of 0x005812AE `CTCHaste::SetActionSpeedMultiplier` that differs from its home and is not used, as at HEAD.
- The switches FABLE_RETAIL_CTCHEROEXPERIENCE_CATEGORY_BODY and FABLE_RETAIL_CTCHEROEXPERIENCE_GETSTATEXPERIENCE_BODY of engine/CTCHeroExperience.h have no user after this kit. They stay in the header.
- Copies of functions with a strong home stay as at HEAD (a linker would report them twice): 0x006D7DE0 in 0x006D7E10, 0x006D7F20, 0x006D80E0 and 0x006D86D0, where Fable.exe expands it; 0x006D6520 in 0x006D65E0 and 0x006D6620; 0x006D6770 in 0x006D68D0, 0x006D6CB0 and 0x006D8980, which are not in this kit (all three copies equal the 57 bytes of the home; they come from the header's FABLE_RETAIL_CTCHEROEXPERIENCE_BLOCK_THRESHOLDS); and 0x006D6660 and 0x006D66E0 in 0x006D83B0, which is not in this kit. The cure is the same for all: the header only declares these functions, and the rows that need the bodies expanded share one source unit.

**Gate.** The full gate passed on FullDecomp-C 7a5ea4c06d; stage sha 1bc41f1046b603a78163dfcc65540de10e0aaca7.

## Landing

- Queue subject: land: the hero's experience, ranged attacks and stats use the shared classes, 72 rows
- Body: 72 rows. 411 local classes are gone. 0x007475C0 has its PDB name CTCStealth::GetAudibilityMultiplier, and the private lookup of the fallback multiplier has the access of the PDBs in all five callers.
