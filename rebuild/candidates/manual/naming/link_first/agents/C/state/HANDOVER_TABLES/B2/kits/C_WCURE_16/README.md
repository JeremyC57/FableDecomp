# C_WCURE_16: 78 script rows get the homes' own bodies in their copies of the shared functions

Account C kit, made on C's second machine. 78 rows (58 entity Mains, 16 functions of the "all things alive" predicate, one Init, one constructor, two level-script functions; 0x00E6EA30 to 0x00EF71E0 stand in the range of register_scripts.obj), 78 new tests, six shared headers with twelve new switches, all off by default. No own function changes a byte. Built with VC7.1 RTM (cl 13.10.3077) at 323910b3de, gated at 0224a37fa7.

**Used copies that differ from their home**

| | HEAD | now |
|---|---|---|
| in total | 150 in 78 rows | 26 in 15 rows |
| of these new | | 0 |
| unused copies that differ | 45 | 12, new 0 |

**On top: what is open or odd**

- **Inline controls, row by row** (each new region stands between `#ifdef _MSC_VER` and `#endif`):
  - `inline_depth` at the end of the predicate's block, 48 rows, because Fable.exe calls `~CIsThingAlive` 0x00E241B0 there and VC7.1 expands it in a small file: 0x00E6FC40 0x00E70460 0x00E70BC0 0x00E740C0 0x00E7BB30 0x00E8BEF0 0x00E95E80 0x00E998F0 0x00EA0090 0x00EA0B10 0x00EA8F40 0x00EAAFE0 0x00EABB30 0x00EAC5B0 0x00EACF00 0x00EADBB0 0x00EB7B00 0x00EB8900 0x00EBE620 0x00EBFD10 0x00EC0BA0 0x00EC1EF0 0x00EC42F0 0x00EC5DE0 0x00EC68A0 0x00EC8300 0x00EC9D30 0x00ECB0E0 0x00ECD530 0x00ECD9E0 0x00ECE7F0 0x00EE06B0 0x00EE0A20 0x00EE3B20 0x00EE3EE0 0x00EE3FC0 0x00EED8B0 0x00EF12F0 0x00EF1690 0x00EF1E10 0x00EF2290 0x00EF25E0 0x00EF2BA0 0x00EF3200 0x00EF34A0 0x00EF3840 0x00EF3AA0 0x00EF45B0.
  - `inline_depth` round one terminate check in 0x00EB8900 (the `StartScriptingEntity` wait), because Fable.exe calls the handle's destructor 0x007E74D0 there: 3,044 bytes without it, 2,964 with it.
  - `inline_depth` round the declaration of `seh_hero` in 0x00EF4B40, because Fable.exe calls the handle's constructor 0x007E72A0 there: 1,241 bytes without it, 1,268 with it.
  - `inline_depth` in the shared header CPersonalScript_EmptyScript.h, in `CMeanBandit::Main` 0x00EF4320, for the same call as in the 48 rows; next point.
  - The regions round the movie's declaration in 0x00EBE620 and round the thread's constructor in 0x00EC4A00, and the `auto_inline` region in 0x00E801A0, stood there at HEAD.
- **0x00EF4320 (`CMeanBandit::Main`) has an inline control in the shared header,** accepted by the coordinator with the table of the tries. `#pragma inline_depth(0)` stands at the end of the predicate's block, and the predicate is a named object there; HEAD has the statement `SetPredicate(CIsThingAlive(Me));`. 45 other forms were measured, and 41 of them once more with the terminate check behind the endless loop as FableWin.exe has it (TRIES_00ef4320.tsv, section 2): none has both Main (420 bytes) and the used copy of the deleting destructor of `CIsThingAlive` (45 bytes) right. The test runs Main with the predicate; the pragma stands under `_MSC_VER`; the source carries the `Inline-budget` line.
- **0x00EF4320 is the one row where the loop form was tried on HEAD's statement and gives other bytes:** 431 with the unit's `for` macro and the check behind the loop, 476 without the macro, for the 420 of Fable.exe.
- **52 rows keep an inline control or a helper that only uses a shared class:** 51 have an `inline_depth(0)` region (50 in the row's file, 0x00EF4320 in the header), 50 have a helper that only makes or destroys a predicate, a handle or a thing (all but 0x00EC4A00 and 0x00EF4B40). What was tried on each of them stands in logs/TRIES_loops_rows.tsv, for 0x00EF4320 in logs/TRIES_00ef4320.tsv.
- **All 78 rows are equal to Fable.exe with every target named.** The three callees of 0x00E801A0 that had other names at their homes, `CFishCompOrganiser::Initialize` 0x00E81D10, `AbortActiveConversation` 0x00E80CD0 and `SpeakConversationLine` 0x00E80CF0, have their PDB names since C_NMIX_17 landed.
- **Slot 0 of the class table of `CScriptGameResourceObjectMovieBase` stays wrong as at HEAD in 12 rows,** because their copy of its deleting destructor differs from 0x006E7BD0: 0x00E6FC40 0x00E801A0 0x00EA8F40 0x00EAAFE0 0x00EABB30 0x00EAC5B0 0x00EACF00 0x00EADBB0 0x00EB8900 0x00ECE7F0 0x00EE8390 0x00EEA020.
- **Two rows did not take the prepared text.** 0x00EB2140 left the kit and keeps HEAD's text: to write its class table beside an inline Main it needed its own constructor and Alloc as pick-any copies, and both have strong homes (0x00EB2000, 0x00EB1F80). 0x00E801A0 had the same fault with its constructor (home 0x00E7EF70); it keeps HEAD's text, takes the switch that cures `~CSpawnedFuncBase`, and has its two enums from the shared headers. Both come right when those three homes become pick-any; FableWin.pdb has the Main of 0x00E801A0 on lines 689-825 of v_fishingcompetition.hpp.
- **26 used copies stay as at HEAD, all old** (section 3): `~CScriptGameResourceObjectMovieBase` 0x006E7B80 in 10 rows, its deleting destructor 0x006E7BD0 in 12, the deleting destructor of `CIsThingAlive` 0x00CDF160 in 4.
- **Six Mains have another loop than HEAD's text.** 0x00E6EA30 0x00EF12F0 0x00EF25E0 0x00EF2BA0 0x00EF45B0: `for (;; NewScriptFrame())` with the terminate check at its head and once more behind it, for `while (!IsActiveThreadTerminating()) { .. NewScriptFrame(); }`. 0x00E7BB30: an endless wait, `while (true)` with the check in it and once more behind it, for `do { NewScriptFrame(); } while (!IsActiveThreadTerminating());`. These are the forms FableWin.exe shows, and with them the calls of the handles' destructors need no inline control (section 1).
- **Every object differs from HEAD's in more than names,** so all 78 rows have a new test on their own object. The tests that stood there held models of the scripts, or no longer link.

The three tests of the owner, in one line each: *matches retail:* own functions (112,900 bytes) are equal in 78 of 78 rows, 124 of the 150 used copies that differ at HEAD now have the homes' bytes. *Behaves as retail:* 78 tests run the rows' own functions from the rows' objects. *Clean portable C++:* the rows' own class models gave way to shared headers in 42 rows, one class is left; every pragma stands under `_MSC_VER`, no asm, no volatile.

## 1. The cause and the cure

- **Main is an inline function in retail** (FableWin.pdb: all Mains of register_scripts.obj have their lines in .hpp files). At HEAD each was a strong function of its own file, so the compiler had made `~CIsThingAlive` before or only knew its declaration, and the deleting destructor 0x00CDF160 called it (30 bytes) where the home has it expanded (45 bytes).
- **Now 51 Mains are `inline`** and are reached through their class table, which a helper function in an unnamed namespace has the compiler write by making an object. The helpers are never called and carry their `Fidelity: scaffolding` line. HOME_CHANGE.tsv has a line for each of the 51, strong to pick-any; all stand on the list of home_change.py: 0x00E6FC40 0x00E70460 0x00E70BC0 0x00E740C0 0x00E7BB30 0x00E8BEF0 0x00E95E80 0x00E998F0 0x00EA0090 0x00EA0B10 0x00EA8F40 0x00EAAFE0 0x00EABB30 0x00EAC5B0 0x00EACF00 0x00EADBB0 0x00EB7B00 0x00EB8900 0x00EBE620 0x00EBFD10 0x00EC0BA0 0x00EC1EF0 0x00EC42F0 0x00EC5DE0 0x00EC68A0 0x00EC8300 0x00EC9D30 0x00ECB0E0 0x00ECD530 0x00ECD9E0 0x00ECE7F0 0x00EE06B0 0x00EE0A20 0x00EE3B20 0x00EE3EE0 0x00EE3FC0 0x00EED8B0 0x00EF12F0 0x00EF1690 0x00EF1E10 0x00EF2290 0x00EF25E0 0x00EF2BA0 0x00EF3200 0x00EF34A0 0x00EF3840 0x00EF3AA0 0x00EF45B0 0x00EF54A0 0x00EF5670 0x00EF71E0. Six of them (0x00EBFD10 0x00EC0BA0 0x00EC1EF0 0x00EF2290 0x00EF25E0 0x00EF2BA0) use the class's real constructor in the helper; their Alloc is only declared, because its home is strong.
- **The endless loop as in retail** (0x00E6EA30 0x00EF12F0 0x00EF25E0 0x00EF2BA0 0x00EF45B0). FableWin.exe tests a constant at the head of the loop and jumps from there to a terminate check behind it (0x039C6285, 0x03AE9969, 0x03AEEE49, 0x03AEFADA, 0x03AF434D): a `for` under the unit's macro `#define for if(0){}else for`, with the script language's generated check after it (0x00EF4320 and `CLookAtMe1::Main` stand under the same macro). With this form VC7.1 calls `~CScriptThing` 0x004AA840 (0x00EF45B0: the handle's destructor 0x007E74D0) exactly where Fable.exe does. The first draft had an `inline_depth(0)` region in three of these rows, and in 0x00EF25E0 a named variable for the orb's position to make room for it; both are gone, and HEAD's statement `Game.CreateExperienceOrb(Me.GetPos() + C3DVector(1.0f, 1.0f, 0.0f), 10);` stands again. 0x00EF12F0 loses the two regions it had at HEAD, and 0x00E6EA30 its two regions round the movies: it has no inline control any more. The measured forms are in TRIES_loops.tsv.
- **`#pragma inline_depth(0)` at the end of the predicate's block:** Fable.exe calls `~CIsThingAlive` 0x00E241B0 there. In its object the destructor stood compiled since `CTraderToEscort::Main` 0x00E20600; in a small file it would be expanded. Each place has its `Inline-budget` line.
- **0x00E7BB30** uses the shared handle class now, and the endless wait of FableWin.exe (0x039E8F1C tests the constant 1; the check stands behind it). With it VC7.1 calls the handle's destructor 0x007E74D0 at the end of Main (0x00E7BBC7) as Fable.exe does, without a control; with the `do` loop it is expanded, 217 bytes for 162. The used copy 0x007E7520 has the home's bytes.
- **Two more controls were needless:** the one at an exit of 0x00EC8300 and the one at the end of 0x00EF2290 are gone, the bytes are the same.
- **One try for every other row with a control or a helper that is never called** (logs/TRIES_loops_rows.tsv, 176 compiles of 52 rows): retail's loop form where the row has an endless loop, without the regions, and without the helpers that only use the predicate or a handle. No other row gets free: without the region at the predicate's block Main expands `~CIsThingAlive`, and without the helpers a used copy or Main itself differs. What stays besides the predicate's region: one region each in 0x00EB8900, 0x00EBE620, 0x00EC4A00 and 0x00EF4B40.
- **0x00EF71E0 and the 16 predicate functions include the landed file of 0x00EF5FF0** (`CCinemaMan::Main`), whose predicates of up to six terms are the first users in Fable.exe; 0x00EF54A0 and 0x00EF5670 include that of 0x00E1ED50, as 0x00EF5FF0 does. The 16 have no code of their own any more.
- **0x00EF4B40 loses its flag /d2inlT36** (CATALOG_EDITS.tsv): inline_depth round one declaration does the same with the plain flags.
- **The map of a cut scene's cast** (0x00E9E420, 0x00EA59E0, 0x00EC4A00): `_M_erase` 0x00CD344A, `~pair` 0x00CD27B4 and, where it is used, `operator[]` 0x00CD3D2E are size-optimized code of another unit; the rows only declare them now.
- **`~CSpawnedFuncBase` 0x00CDD4C0** calls the predicate pointer's destructor 0x00CDD4F0 in 0x00E801A0, 0x00EA59E0, 0x00EE8390 and 0x00EEA020, as its home does.

## 2. The headers

| Header | Switch | User | What it does |
|---|---|---|---|
| CPersonalScript_EmptyScript.h | FABLE_RETAIL_MEANBANDIT_PREDICATE_DTOR_CALLED | 0x00EF4320 | in `CMeanBandit::Main` the predicate has its own block with inline_depth(0) at its end; without the switch the line of HEAD stands there |
| | FABLE_RETAIL_CVILLAGER_CRATE | 0x00EF8D30 (C_NHEAD_1, waits for this kit) | the member `Crate` at +0x1c of `CVillager`; Ego_r.pdb has it there and gives the class 0x28 bytes |
| | FABLE_RETAIL_CTESTPOS_ONPERSIST | 0x00EF3840 | declares the override `CTestPos::OnPersist` 0x00EF5450, slot 4 of the table 0x012F63D0 |
| CEntityScriptBase.h | FABLE_RETAIL_SCRIPT_FOR_MACRO | 0x00E6EA30 0x00EF12F0 0x00EF25E0 0x00EF2BA0 0x00EF4320 0x00EF45B0 | the `for` macro of register_scripts.obj, `#define for if(0){}else for`, for VC7.1 only |
| CV_TravellingHeroesScript.h | FABLE_RETAIL_CTH_TRIGGER_x_OVERRIDES, x = GUILD_MAZE, GUILD_ROSE, NORTHERNWASTES, OAKVALE, OAKVALE_GOSSIP | 0x00EE3B20 0x00EE3EE0 0x00EE3FC0 0x00EE0A20 0x00EE06B0 | declare the overrides `Init` and `OnPredicateFail`, as the header has it for five other classes |
| CV_KnotholeGladeGatesScript.h | FABLE_RETAIL_CV_KNOTHOLEGLADEGATESSCRIPT_CKGG_VILLAGEROUTSIDE | 0x00EA0090 | the entity class `CKGG_VillagerOutside`, 0x20 bytes, table 0x012EDA38 |
| NScript_CV_RandomPopulationSimScript.h | FABLE_RETAIL_RANDOMPOPULATIONSIMSCRIPT_CREATURE | 0x00EC1EF0 | the entity class `CRandomPopulationCreature`, 0x30 bytes, table 0x012F1390; it stands beside the switch _REGIONSIM of C_NFAULT_1, which stays as landed |
| CV_RockTrollFirstEncounterScript.h | FABLE_RETAIL_CV_ROCKTROLLFIRSTENCOUNTERSCRIPT_TRIGGER | 0x00EC42F0 | the entity class `CM_RTFERockTrollTrigger`, 0x1c bytes, table 0x012F166C; before, only its name was declared |

Layouts are those of Ego_r.pdb, names and access those of Ego_r.pdb and FableWin.pdb; every slot was read in Fable.exe's class tables. **The `for` macro and the other headers.** It holds for everything behind CEntityScriptBase.h. The preprocessed text of its six rows was searched: no loop of an inline body of another header stands behind it; the only loop of a header there is Main of 0x00EF4320 itself, in CPersonalScript_EmptyScript.h. The loops of shared bodies (seven in 0x00E6EA30, one each in 0x00EF12F0 0x00EF25E0 0x00EF2BA0 0x00EF45B0, none in 0x00EF4320) stand in front of it, so no include had to move.

With the switches off the preprocessed text of the rows that see a header is the same as before: 26 + 26 + 5 + 4 + 4 rows, and 3,942 for CEntityScriptBase.h; 0 differ.

**The pragma in `CMeanBandit::Main`.** At HEAD Main is equal, but the copy of the deleting destructor of `CIsThingAlive` in the row's class table (used) has 30 bytes for the home's 45, because `~CIsThingAlive` is only declared. 45 other forms were measured (TRIES_00ef4320.tsv): the body at the end of the file; the body in front with never-called helpers that destroy, delete, make or hold a predicate, in many orders, also as inline functions; the opt-ins of engine/CIsThingAlive.h; pragmas in the row file round the header, round the destructor, and inside the statement. 41 of them were measured again with the unit's `for` macro and the terminate check behind the loop: each gives the same bytes. With the landed files of the destructor's first users in Fable.exe in front (0x00E20600, 0x00E1ED50, 0x00EF5FF0) Main has 389 bytes. Four of the 45 do not compile; in the others either Main has other bytes than Fable.exe's 420 (mostly 431, the destructor expanded) or the deleting destructor calls the destructor (30 bytes). No form but this one has both right.

With the second switch C_NHEAD_1's text of 0x00EF8D30 comes out equal (1,013 bytes).

## 2a. Local classes

Counted by script against HEAD, every row (logs/local_classes.tsv has row, classes and enums):

- **42 rows lost classes of their own for shared headers:** 30 script rows and 12 predicate rows (their `CPredicate_And`).
- **34 rows lost enums of their own** for engine/EScriptAIPriority.h, EScriptEntityMoveType.h, ETextGroupSelectionMethod.h, EHeroAbility.h, EOpinionPostDeedType.h. Every bare number cast to one of them is its enumerator now; the gameflow positions, `MTE_FIND_HIDDEN_GEM` and the two `PARANOID_STATES` too.
- **What stays, whole list:**

| Row | Own type | Why |
|---|---|---|
| 0x00E998F0 | class `CSpectator` | engine/NScript_CV_HeroDuelScript.h declares its name only; it stood in the row at HEAD too |
| 0x00EC68A0 0x00ECB0E0 | enum `ECrime` | no header has its values, engine/fable_nscript_forward.h only names it |
| 0x00EC68A0 | enum `ELeaderState` | belongs to the function |

No row has a new class or enum of its own. With the shared classes these members have their PDB names: `CQ_SunnyvaleMasterData::PostSavePosition` and `WhisperKilledByHero` (were `Clock` and `WhisperHandled` in 0x00EE06B0 0x00EE0A20), `RockTrollTriggered` (was `RockTrollSpawned` in 0x00EC42F0). In 0x00EE3EE0 the local game interface had wrong names: slot 293 is `RemoveQuestCardFromGuild` (was SetQuestAsFailed), 477 `SetThingPersistent`, 108 `RemoveThing`, 7 `NewScriptFrame`.

## 3. What stays as at HEAD

| Home | Copy | Rows |
|---|---|---|
| 0x006E7B80 `~CScriptGameResourceObjectMovieBase` | 25 bytes | 0x00E6FC40 0x00E801A0 0x00EA8F40 0x00EAAFE0 0x00EABB30 0x00EAC5B0 0x00EACF00 0x00EADBB0 0x00EB8900 0x00ECE7F0 |
| 0x006E7BD0 its deleting destructor | 46 bytes | the same ten, 0x00EE8390, 0x00EEA020 |
| 0x00CDF160 deleting destructor of `CIsThingAlive` | 30 bytes | 0x00E6EA30 0x00E801A0 0x00E9E420 0x00EA59E0 |

In the ten rows Fable.exe expands the movie handle's destructor at some exits of Main, with a call of the release 0x006E7AB0, and calls it at others. With the release in sight the copy is right and Main is not; with the release declared Main is right and the copy is not. The research tried both, forms with inline_depth at each exit, and other flags. For 0x00E6EA30, 0x00E9E420 and 0x00EA59E0 a search over the known forms found none (0x00E6EA30 was tried again with the shared classes). A lead for the ten rows: with the loop of section 1 and the release in sight, 0x00E6FC40 differs from Fable.exe at one exit only (0x00E7012E, or 0x00E70272 without the helper that uses the movie handle; the switch's `default` that FableWin.exe has there changes nothing).

## 4. The tests

- **61 script functions** run from the row's own object with stand-ins for everything outside: the game interface, the things, the handles. Each stand-in writes its name and what it was given into a log. A test holds several scenarios (answers of the game, changes in the parent script), each with its whole log; and it ends the thread at every earlier question once and compares what follows then. After each run every reference, text and spawned function has to be accounted for. The logs were written down from runs of the row, whose bytes are those of Fable.exe. They were compared with the statements of the script for 0x00E6FC40, 0x00EC1EF0, 0x00EC42F0, 0x00EF3200 and 0x00EF34A0, not for all.
- **0x00EAED90** (constructor): every member, and that the ones it does not set stay untouched.
- **16 predicate functions:** all class tables, every term with its thing, references, the order in which the terms end, the block given back only with bit 0.
- **Error control,** in the linked test: each conditional jump of the own function turned round, each store, field and number changed, one at a time.
  In the 16 predicate functions the offsets of address instructions (`lea`) count too, else 0x00EF5B50 would have nothing to change. 11,321 errors in 78 rows, 10,329 noticed (CONTROL.tsv has the numbers of each row); in 33 rows all are. It ran again for the 43 rows whose classes, loops or controls changed last; in the other 35 only enums, comments, the place of the `for` macro or nothing changed since, and own bytes and tests are the same. What is not noticed: a flag that is only compared with zero gets another value than 1; the branch that frees a thing whose last reference is gone, which the tests cannot reach because they hold one; and places that no scenario came to, mostly waits behind waits late in long scripts. Lowest: 0x00E70BC0 160 of 194, 0x00E9E420 478 of 577, 0x00ECB0E0 249 of 304, 0x00EE8390 73 of 117, 0x00EF54A0 29 of 35, 0x00EF71E0 46 of 55. In 0x00EE8390 most of the rest are the links of the map's header block, which only the map reads.
- **None of the 78 tests links without the row's object** (kit_tests.log).

## 5. Evidence

- **Before the build, on trial objects:** own functions equal in 78 of 78 rows. Compared with Fable.exe alone, every byte and every target: 78 rows equal. Pick-any copies beside strong homes: 0 pairs (78 objects), and the strong-definition check at the head has 0 clashes. Call targets: 2,208 functions compared, 0 new differences, one as at HEAD (0x00E998F0, the compiler's vector destructor iterator 0x00401400 under its two names). Class tables: 710 tables with 10,082 slots read from Fable.exe, no slot names another function; what the 12 rows named on top have in slot 0 is the right name with other bytes. New local classes: 0. Rows outside the kit that include a source of it: 0. Callers to change: 0, no name changes.
- **On the built objects, against Fable.exe alone:** 78 rows equal, every byte and every target (logs/retail.tsv, logs/exe.txt); used copies that differ 26, unused 12, none new; 78 tests pass (logs/kit_tests.log).
- **Names:** no own function and no callee got another decorated name. Besides the rows of section 2a two rows spell members by their PDB names now: 0x00E998F0 (`GotToExecutionTree`, `OkToCheer`, `SupportThunder`, `StopSupportersCheering`, `SaidSurprisedLine`, `TimesHitSpectators`, `FacingThunder`) and 0x00EC0BA0 (`ParanoidState`, was Stage, and `StartPos`, was HomePosition).
- **New names in the objects,** looked up in the lists of the three PDBs: all there but helpers of STLport's vector and 45 implicit copy constructors (44 entity classes, `CEntityScriptBase`), which the helper that makes an object leaves behind. No code in any object refers to one of them.
- **HEAD's object against the new one:** every row differs in more than symbol names, so no row is in MODEL_TESTS.tsv.

## 6. Not checked

- The order of functions in a linked image.
- What a function does with a thing whose last reference it holds: the tests keep one reference of their own.
- Freed memory is not looked at.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 38 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 26 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 12.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??_GCIsThingAlive@NScript@@UAEPAXI@Z` | 0x00CDF160 | 4: 0x00E6EA30 0x00E801A0 0x00E9E420 0x00EA59E0 | 0x00E6EA30 0x00E801A0 0x00E9E420 0x00EA59E0 |
| `??1CScriptGameResourceObjectMovieBase@@UAE@XZ` | 0x006E7B80 | 12: 0x00E6FC40 0x00E801A0 0x00EA8F40 0x00EAAFE0 0x00EABB30 0x00EAC5B0 0x00EACF00 0x00EADBB0 0x00EB8900 0x00ECE7F0 0x00EE8390 0x00EEA020 | 0x00E6FC40 0x00E801A0 0x00EA8F40 0x00EAAFE0 0x00EABB30 0x00EAC5B0 0x00EACF00 0x00EADBB0 0x00EB8900 0x00ECE7F0 |
| `??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z` | 0x006E7BD0 | 12: 0x00E6FC40 0x00E801A0 0x00EA8F40 0x00EAAFE0 0x00EABB30 0x00EAC5B0 0x00EACF00 0x00EADBB0 0x00EB8900 0x00ECE7F0 0x00EE8390 0x00EEA020 | 0x00E6FC40 0x00E801A0 0x00EA8F40 0x00EAAFE0 0x00EABB30 0x00EAC5B0 0x00EACF00 0x00EADBB0 0x00EB8900 0x00ECE7F0 0x00EE8390 0x00EEA020 |
| `?ReleaseData@?$CCountedPointer@VCScriptGameResourceObjectScriptedThingBase@@@@QAEXXZ` | 0x007E70E0 | 3: 0x00E9E420 0x00EC4A00 0x00EE8390 | none |
| `?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@@std@@QAEXXZ` | 0x00CD3699 | 4: 0x00E9E420 0x00EA59E0 0x00EC4A00 0x00EE8390 | none |
| `??BCDefString@@QBE?AVCCharString@@XZ` | 0x00415DD0 | 1: 0x00EC4A00 | none |
| `??1CIsThingConscious@NScript@@UAE@XZ` | 0x00EF7AB0 | 2: 0x00EEA020 0x00EF4B40 | none |

## Landing
- Queue subject: `land: 78 script rows carry the homes' own copies of the predicate and handle destructors (C_WCURE_16)`
- Body: `Their Mains are inline functions as in retail, so the copies of the shared destructors come out with the homes' bytes: used copies that differ go from 150 to 26, none is new. No own function changes a byte.`
