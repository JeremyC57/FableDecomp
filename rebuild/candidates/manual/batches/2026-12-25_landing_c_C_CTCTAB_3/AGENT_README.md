# C_CTCTAB_3: class tables of the action-use, light and appearance components

Account C kit (builder CB3), from the list of wrong class tables `research/sweep/GROUPS2.tsv` (groups CTC, order 1 and 2). 69 rows, 29 headers (13 of `engine/` changed, 16 new). No compiler flag changes. The sources come from the table tool (`lanes/TABLES_BRIEF.md`) and, where the tool had no answer, from the hand. Built with `respell_batch.py prep / build` (`--model`, `--hand`, `--headers`) at b666c02dfa, gated at 8a67e56124.

**On top: rows that are not the plain pattern**

- **Six homes outside the tables get their real names**, because a table slot names them: 0x00640D00 `CTCLight::FrameUpdate`, 0x00642670 `CTCLight`'s deleting destructor, 0x00705FE0 `CTCHeroAttachableAppearanceModifiers::HandleMessage`, 0x00709970 the deleting destructor of that class, 0x007ECE60 `CTCCarriedActionUseBase::OnActionUseInHand`, 0x007EDFD0 `CTCCarriedActionUseTrophy::OnActionUseInHand`.
- **The homes 0x00642670 and 0x00709970 go from strong to pick-any.** They are deleting destructors, which the compiler writes beside the class table; they are thin rows of the files that store the tables now (0x00640F80, 0x00706E00). `home_change.py` asks no line for a deleting destructor.
- **Constructor and destructor in one file.** 0x00686830, 0x0070B3F0, 0x00729A90, 0x0077B250 and 0x0077B9B0 hold the constructor and the destructor of their class; the other rows of the class are thin rows of that file. Fable.exe has the destructor in line in the deleting destructor of these classes, and VC7.1 only does that when it sees the destructor's body in the file that stores the class table.

## 1. What changes, and why

**Problem.** The objects of these rows wrote class tables (`??_7`) with functions of the base class, with placeholder names, or too short. VC7.1 marks the table as pick-any: a link may take it in place of the right one, and every object of the class would then run the wrong functions.

**Change.** The class takes its virtual functions from a shared header, as the class record in FableWin.pdb has them (one PDB; order, access and names; the names stand in Ego_r.pdb too where it has the class). Declarations only.

- **Changed headers.** Each has one new switch, off by default, with the whole list of virtual functions of the class. With it off, every includer has the same text after the preprocessor (measured, section 2).

| Header | New switch |
|---|---|
| `engine/CTCActionUseBase.h` | `FABLE_RETAIL_VT_CTCACTIONUSEBASE` |
| `engine/CTCActionUseScriptedHook.h` | `FABLE_RETAIL_VT_CTCACTIONUSESCRIPTEDHOOK` |
| `engine/CTCCarriedActionUseBase.h` | `FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEBASE` (sets the one of `CTCActionUseBase`) |
| `engine/CTCCarriedActionUseAbility.h` | `FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEABILITY` (sets the one of `CTCCarriedActionUseBase`, as the next three) |
| `engine/CTCCarriedActionUseActivateQuest.h` | `FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEACTIVATEQUEST` |
| `engine/CTCCarriedActionUsePotion.h` | `FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEPOTION` |
| `engine/CTCCarriedActionUseSpade.h` | `FABLE_RETAIL_VT_CTCCARRIEDACTIONUSESPADE` |
| `engine/CTCHeroAttachableAppearanceModifiers.h` | `FABLE_RETAIL_VT_CTCHEROATTACHABLEAPPEARANCEMODIFIERS` |
| `engine/CTCWallMountEffects.h` | `FABLE_RETAIL_VT_CTCWALLMOUNTEFFECTS` |
| `engine/NGraphicAppearance_CTCGraphicAppearanceAnimatedMesh.h` | `FABLE_RETAIL_VT_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCEANIMATEDMESH` |
| `engine/NGraphicAppearance_CTCGraphicAppearanceStaticMesh.h` | `FABLE_RETAIL_VT_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCESTATICMESH` |
| `engine/NGraphicAppearance_CAGraphicAppearanceComponent.h` | `FABLE_RETAIL_CAGRAPHICAPPEARANCECOMPONENT_INLINE`: the empty constructor and destructor with their bodies. Fable.exe has both in line in every derived class |
| `engine/CTCAnimationBase.h` | `FABLE_RETAIL_CTCANIMATIONBASE_CONSTRUCT`: the constructor with its body, which only calls `CTCBase`'s. Fable.exe has it in line at 0x0070B3F0 |

- **New headers.** 15 classes derived from `CTCActionUseBase` or `CTCCarriedActionUseBase` had no header: `CTCActionUseAcceptBoast`, `...BlowHorn`, `...Chest`, `...KickChicken`, `...MapTable`, `...PickUpGenericBox`, `...Sign`, `...Torch`, `...WallMount`, `CTCCarriedActionUseDrop`, `...Food`, `...Give`, `...GoldBag`, `...Trophy`, `...WallMount`. The base class and the virtual functions are those of FableWin.pdb's class record, the members those of Ego_r.pdb. `engine/NTCMessages_CMessageBase.h` has the base class of the messages that `CTCBase::HandleMessage` takes.
- `CTCCarriedActionUseTrophy::OnActionUseCommon` is private in FableWin.pdb and declared so.

**Rows that keep a class of their own (5).** Each takes its base class from the shared header and declares the class's virtual functions as FableWin.pdb has them; the table is right. The shared header of the class does not fit yet:

| Row | Class | What the shared header lacks |
|---|---|---|
| 0x004DCEDD | `CTCLightningOrb` | the inline constructor that this row expands |
| 0x00640F00, 0x00640F80 | `CTCLight` | `CLightDef` is incomplete there, and `CDefPointer` of it needs the whole class |
| 0x00706E00 | `CTCHeroAttachableAppearanceModifiers` | with it the destructor comes out at 55 bytes, not 182: the members have no destructors of their own there |
| 0x007DF610 | `CTCWallMountEffects` | the values of its confirmation enum |

**Tables before and after.** "wrong" = the slot names a function that stands at another address. "unnamed" = the name in the slot belongs to no landed row. One slot stays unnamed in two tables (0x01240A2C, 0x0126FC84): our object names the deleting destructor there with its real name, and the landed row still has a made-up one.

| Table | Slots in Fable.exe | At HEAD | Now | Rows |
|---|---|---|---|---|
| 0x0123F124 `CTCActionUseTorch` | 32 | 28 slots, 2 wrong, 1 unnamed | right | 0x004DA987 0x004DBFAF |
| 0x0123F1AC `CTCActionUseSign` | 32 | 28 slots, 2 wrong, 1 unnamed | right | 0x004DA9AF 0x004DBFE8 |
| 0x0123F344 `CTCActionUsePickUpGenericBox` | 32 | 28 slots, 2 wrong, 1 unnamed | right | 0x004DAA7C 0x004DC0BB |
| 0x0123F454 `CTCActionUseMapTable` | 32 | 28 slots, 2 wrong, 1 unnamed | right | 0x004DAACC 0x004DC12D |
| 0x0123F564 `CTCActionUseBlowHorn` | 32 | 28 slots, 2 wrong, 1 unnamed | right | 0x004DAB1C 0x004DC19F |
| 0x0123F674 `CTCActionUseAcceptBoast` | 32 | 28 slots, 2 wrong, 1 unnamed | right | 0x004DAB6C 0x004DC211 |
| 0x0123F80C `CTCActionUseKickChicken` | 32 | 28 slots, 2 wrong, 1 unnamed | right | 0x004DAC36 0x004DC2A0 |
| 0x0123F894 `CTCCarriedActionUseBase` | 33 | 28 slots, 3 wrong | right | 0x004DAC61 0x004DC2BC |
| 0x0123F9A4 `CTCCarriedActionUseDrop` | 33 | 28 slots, 2 wrong, 1 unnamed | right | 0x004DACAD 0x004DC32E |
| 0x0123FAB4 `CTCCarriedActionUseGive` | 33 | 28 slots, 2 wrong, 1 unnamed | right | 0x004DACFD 0x004DC3A0 |
| 0x0123FBC4 `CTCCarriedActionUseGoldBag` | 33 | 28 slots, 2 wrong, 1 unnamed | right | 0x004DAD52 0x004DC412 |
| 0x0123FCD4 `CTCCarriedActionUseFood` | 33 | 28 slots, 2 wrong, 1 unnamed | right | 0x004DADA2 0x004DC484 |
| 0x0123FDE4 `CTCCarriedActionUsePotion` | 33 | 28 slots, 2 wrong, 1 unnamed | right | 0x004DADF5 0x004DC4F6 |
| 0x0123FE6C `CTCCarriedActionUseWallMount` | 33 | 28 slots, 2 wrong, 1 unnamed | right | 0x004DAE20 0x004DC52F 0x004DC568 |
| 0x0123FEF4 `CTCCarriedActionUseTrophy` | 33 | 28 slots, 2 wrong, 1 unnamed | right | 0x004DAE4D 0x004DC568 |
| 0x012400F4 `CTCActionUseChest` | 32 | 28 slots, 2 wrong, 1 unnamed | right | 0x004DAFA2 0x004DC69E |
| 0x0124036C `CTCCarriedActionUseActivateQuest` | 33 | 28 slots, 2 wrong, 1 unnamed | right | 0x004DB0FC 0x004DC953 |
| 0x012405AC `CTCActionUseWallMount` | 32 | 28 slots, 2 wrong, 1 unnamed | right | 0x004DB23D 0x004DCC0B |
| 0x012406BC `CTCCarriedActionUseSpade` | 33 | 28 slots, 2 wrong, 1 unnamed | right | 0x004DB28D 0x004DCC7D |
| 0x01240A2C `CTCLightningOrb` | 28 | 29 slots, 7 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x004DB4D7 0x004DCEDD |
| 0x01240B1C `CTCCarriedActionUseAbility` | 33 | 28 slots, 2 wrong, 1 unnamed | right | 0x004DB575 0x004DCF8B |
| 0x0125A170 `NGraphicAppearance::CAGraphicAppearanceComponent` | 5 | 2 slots, 2 wrong | right | 0x00640F00 0x00640F80 0x00642670 0x00706D10 0x00706E00 0x00709970 0x0077B250 0x0077B290 0x0077B6B0 0x0077B9B0 0x0077B9F0 0x0077BD20 |
| 0x0125A194 `CTCLight{for `CTCBase'}` | 28 | 28 slots, 7 wrong, 1 unnamed | right | 0x00640F00 0x00640F80 0x00642670 |
| 0x0125A208 `CTCLight{for `NGraphicAppearance::CAGraphicAppearanceComponent'}` | 5 | 1 slot, 1 unnamed | right | 0x00640F00 0x00640F80 0x00642670 |
| 0x0125BE0C `CTCBase` | 28 | 2 slots, 1 wrong, 1 unnamed | right | 0x00686800 0x00686830 0x0070BB80 |
| 0x01264EF4 `CTCHeroAttachableAppearanceModifiers{for `NGraphicAppearance::CAGraphicAppearanceComponent'}` | 5 | 1 slot, 1 unnamed | right | 0x00706D10 0x00706E00 0x00709970 |
| 0x01264F0C `CTCHeroAttachableAppearanceModifiers{for `CTCBase'}` | 28 | 28 slots, 9 wrong, 1 unnamed | right | 0x00706D10 0x00706E00 0x00709970 |
| 0x012650A4 `CTCAnimationComplex` | 32 | 2 slots, 1 wrong, 1 unnamed | right | 0x0070B3F0 0x0070B5B0 0x0070BB80 |
| 0x0126664C `CTCActionUseScriptedHook` | 28 | 28 slots, 5 wrong | right | 0x00729A50 0x00729A90 0x0072A450 |
| 0x0126ACC0 `NGraphicAppearance::CTCGraphicAppearanceAnimatedMesh{for `NGraphicAppearance::CAGraphicAppearanceComponent'}` | 5 | 5 slots, 1 wrong | right | 0x0077B250 0x0077B290 0x0077B6B0 |
| 0x0126ACDC `NGraphicAppearance::CTCGraphicAppearanceAnimatedMesh{for `CTCBase'}` | 28 | 28 slots, 3 wrong | right | 0x0077B250 0x0077B290 0x0077B6B0 |
| 0x0126AD50 `NGraphicAppearance::CTCGraphicAppearanceStaticMesh{for `NGraphicAppearance::CAGraphicAppearanceComponent'}` | 5 | 5 slots, 1 wrong | right | 0x0077B9B0 0x0077B9F0 0x0077BD20 |
| 0x0126AD6C `NGraphicAppearance::CTCGraphicAppearanceStaticMesh{for `CTCBase'}` | 28 | 28 slots, 1 wrong | right | 0x0077B9B0 0x0077B9F0 0x0077BD20 |
| 0x0126FC84 `CTCWallMountEffects` | 28 | 28 slots, 7 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x007DF610 0x007DFAF0 |

2 more tables have every slot right, as at HEAD.

The objects of 0x0070B3F0, 0x0070B5B0 and 0x0070BB80 also hold the table of `CTCAnimationBase` (0x01265024) now. Step 6 does not know its address, so it was compared by hand with `rtti-vtables-full.tsv`: 31 slots as in Fable.exe, 30 of them name the landed function. Slot 0 has the real name of the deleting destructor; its landed row 0x0070B680 still has a made-up one.

**Effect, measured on the objects before and after** (every section except debug data)

- The rows' own functions: no byte differs. Every row has a changed class table.
- **One pragma line at the end of four rows closes four used copies that differed at HEAD.** The class table of `CIntelligentPointer<T>` refers to the deleting destructor of the template, and VC7.1 compiles that function with the setting that stands at the end of the file. 0x004DB4D7 and 0x004DCEDD end in `#pragma optimize("", on)`: the copy for `CThing` has 30 bytes now and equals 0x004A9710 (28 before). 0x007DF610 and 0x007DFAF0 end in `#pragma optimize("s", on)`: the copy for `CThingCreatureBase` has 28 bytes and equals 0x004D6915 (30 before). The setting at the end also reaches the other template functions of the file. In 0x004DB4D7, 0x007DF610 and 0x007DFAF0 it would have changed two unused copies that were equal, `Release` and the destructor of `CDefPointer` (0x004D6BD8 0x004D9B6F, 0x007DF950 0x007DF980); these two stand in the three files as explicit specializations with the bodies of `engine/CDefPointer.h`, marked "scaffolding, not retail": the pragma at the end does not reach them there, and both copies equal their homes as before. Measured on the four objects: own function and class tables the same, 0 used copies that differ, no copy that differs new.
- 20 helper functions `MakeOne` and four of the same kind (`CreateAnimatedMesh`, `MakeStaticMesh`, `NewCTCActionUseScriptedHook`, another `MakeOne`) leave the objects. They only made the compiler write a deleting destructor; the thin rows need none.
- The copies of the deleting destructors of `CTCActionUseScriptedHook`, `CTCGraphicAppearanceAnimatedMesh` and `CTCGraphicAppearanceStaticMesh` in the constructors' objects have the destructor in line now, as Fable.exe has.
- 40 objects get copies of `~CTCActionUseBase`, of the destructor of `CDefPointer<const CActionUseDef>` and of its `Release`; 10 of them one of `~CTCCarriedActionUseBase`. The compiler writes them for the deleting destructors.

**Tests.** Two tests change. 0x00705FE0: the function is a member function under its real name now, so the test calls it as one. 0x00686800: the class table in the row's object refers to every virtual function of `CTCBase` now, so the test supplies them; the destructor in the object is the row's own, so the test counts the call of the base destructor behind it. What the two tests check is the same.

**Records.** `DESCRIPTIVE.tsv`: the made-up name of 0x00640D00 goes. `LABELS.tsv` and `MANIFEST_RELABEL.tsv`: the names of 0x00640D00, 0x007ECE60 and 0x007EDFD0.

## 2. Evidence

- Every slot and the length of every table were read from Fable.exe by gate step 6, on the finished objects: 68 OK, 1 BETTER. BETTER is 0x004DC568: its object no longer holds a table of `CTCCarriedActionUseWallMount`, because the constructor stands declared only; 0x004DAE20 of this kit writes it, with every slot right (`VT_GONE.tsv`).
- Names, order and access: the class records in FableWin.pdb. 0x007EDFD0: the class record has the virtual function `OnActionUseInHand(CThing &)`; no PDB has the function's symbol.
- Includers with the switches off: 533 landed rows reach the 13 changed headers, through headers, tests or thin rows. All were preprocessed with HEAD's headers and with the kit's: the text differs in none.
- All rows compiled again at 388d89af7c with the kit applied: 1 copy differs from its home, used or not, and HEAD has the same one (`uc_count.py --all`).
- Checks before the gate, with the kit applied at 8adf6a2768: pre-check PASS; step 4: 72 of 72 rows; step 4c: 220 references, 0 BAD, 5 stand-in names as at HEAD; step 4d: 69 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Behaviour tests, `logs/kit_tests.log`: 69 rows, 0 not PASS.

## 3. Counts by list entry

- `GROUPS2.tsv`: 32 tables closed. Two more are right in this kit's objects and stay open in rows outside it (section 4).
- Tracker: 9 predicted moves (`EXPECTED_MOVES.tsv`), all to `agree_pdb`: 0x00640D00 0x00640F80 0x00642670 0x00705FE0 0x00706E00 0x00709970 0x007EAB90 0x007ECE60 0x007EDFD0.

## 4. Not checked, and left out

- **Rows outside the kit that still hold a wrong copy of one of its tables:**
  - 0x0125BE0C `CTCBase`: 0x004E160C (kit C_CTCBASE_1).
  - 0x0125A170 `NGraphicAppearance::CAGraphicAppearanceComponent`: 0x00731D40 0x00731DB0 (C_CTCBASE_1), 0x0077BE40 0x0077C2A0 (C_CTCTAB_4), and 0x00727B40 0x00728000 0x00753170 0x00753290 0x0077C3E0 0x0077C7E0 0x007A66A0 0x007E14C0, whose own classes come in later table kits.
- 0x00687050 joined the kit because its file includes the file of 0x00686830, which the kit changes. Its own text does not change.
- The table 0x0126AE78 of `CTCGraphicAppearanceSprite` (0x0077C3E0, 0x0077C440, 0x0077C7E0) is left out: C_SIG_1 (builder CB4) edits two of its rows first.
- 0x00731BF0 and the tables of `CTCSpotLight` are left out: they need `engine/CTCBase.h`, which about 9,700 rows include. They are the kit C_CTCBASE_1.
- 0x004E160C holds a table of `CTCBase` too and is not in this kit: it needs `engine/CTCDriverBase.h` and goes into C_CTCBASE_1.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 1 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 0 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 1.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??0CTCWallMountEffects@@QAE@AAVCThing@@@Z` | 0x007DF610 | 1: 0x007DFAF0 | none |

## Landing
- Queue subject: `land: class tables of the action-use, light and appearance components (C_CTCTAB_3)`
- Body: `The class tables in the objects of these rows named functions of the base class or placeholders, or were too short. The classes take their virtual functions from shared headers now, as FableWin.pdb has them, and six functions that the tables name get their real names. No function changes a byte; every table was read against Fable.exe.`
