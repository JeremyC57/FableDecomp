# C_CTCTAB_5: class tables of the spell components and other thing components

Account C kit (builder CB3), from the list of wrong class tables `research/sweep/GROUPS2.tsv` (group CTC; tables that C_CTCTAB_1 and C_CTCTAB_3 left open because these rows still wrote them). NROWS rows, NHDR headers (NCHG of `engine/` changed, NNEW new). No compiler flag changes. The sources come from the table tool (`lanes/TABLES_BRIEF.md`) and, where the tool had no answer, from the hand. Built with `respell_batch.py prep / build` (`--model`, `--hand`, `--headers`) at BASESHA, gated at GATEDSHA.

**On top: rows that are not the plain pattern**

- **The homes 0x004DA939, 0x004E1437 and 0x004E74F8 go from strong to pick-any** (`HOME_CHANGE.tsv`, all on the MAY list). 0x004DA939 is the constructor of `CTCActionUseBase`: Fable.exe expands it in 0x0072A630 and 0x0072E690, so its body was in the class header. Ego_r.pdb and FableWin.pdb both take it from `tc_register.obj`, the object of the component factories and not of the class; all 19 calls in Fable.exe stand in that object, and the two places that expand it stand in others. It is a thin row of 0x0072A630 now. A switch of `engine/CTCActionUseBase.h` holds the body, compiled for size like the home.
- 0x004E1437 and 0x004E74F8 are `CTCKraken::~CTCKraken` and `CTCCarrying::~CTCCarrying`. The class records in all three PDBs mark both as compiler-generated, and their only callers are the deleting destructors 0x004E141B and 0x004E74DC. The files expand the implicit destructor in a small function in an anonymous namespace (`DestroyOne`, marked "scaffolding, not retail") so that the compiler writes it.
- **0x004E1856 is written the same way**: `CTCAISummon::~CTCAISummon`, pick-any before and after. It had local models of the class, its base and its members, and it wrote a class table of its own; it writes none now. The right one comes from the constructor 0x004DF2D4 (`VT_GONE.tsv`).
- **0x0074AB00 is `CTCCreatureGenerator::~CTCCreatureGenerator`** (written by hand in all three PDBs, so it stays strong). It was a free function with a made-up name. The counter that it lowers is the class's static member `RegionCreationCount`.
- **0x004D56F3 is `CTCHitOnCollision::Alloc`**, a static member in all three PDBs. It was a free function over a class of its own. The constructor 0x007C81B0 is private in the PDBs; a member may call it, so no friend is declared.
- **Constructor and destructor in one file.** 0x0071A670 `CTCMapwho`, 0x0072A630 `CTCActionUseBuyOrSteal`, 0x0072E690 `CTCActionUseBuyHouse`, 0x0079A6E0 `CTCSummonSpell` and 0x007A43A0 `CTCWillEnflame` hold both functions of their class; the destructors 0x0071A790, 0x0072A680, 0x0072E6C0, 0x0079A620 and 0x007A4310 are thin rows of them. 0x007E2760 `CTCFineDialogue::~CTCFineDialogue` takes the constructor in as well, and 0x007E2730 is a thin row of it, like 0x007E2D70. Fable.exe has the destructor in line in the deleting destructor of these classes, and VC7.1 only does that when it sees the destructor's body in the file that stores the class table.
- **0x0065B400 `CTCVillage::CTCVillage` has the frame pointer switched on around the class text only** (`#pragma optimize("y", ...)`). The constructor needs a frame pointer, the deleting destructor 0x0066126B has none in Fable.exe, and VC7.1 takes the setting that stands at the class text for it.
- 0x007941D0 `CTCUnholyPower::CTCUnholyPower` sets the landed switch `FABLE_RETAIL_CTCUNHOLYPOWER_IMPLICIT_INFO_DTORS`: the two info structures have compiler-generated destructors in Fable.exe. 0x007CD390 `CTCMultiStrike::CTCMultiStrike` sets the landed `FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY` ("scaffolding, not retail"), so that its copies of `CDefPointer<CDefClassBase>` have the bytes of 0x00485033 and 0x0048550C.
- **Three rows set a landed switch for one copy.** `FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32` (0x0079A6E0) and `FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32` (0x007A09B0, 0x007C6760) in `engine/CIntelligentPointer.h` ("scaffolding, not retail"). With them the copies of the deleting destructor of `CIntelligentPointer<T>` have the 28 bytes of their homes 0x004D6931 and 0x004D6915; without them 30.

## 1. What changes, and why

**Problem.** The objects of these rows wrote class tables (`??_7`) with functions of the base class, with placeholder names, or too short. VC7.1 marks the table as pick-any: a link may take it in place of the right one, and every object of the class would then run the wrong functions.

**Change.** The class takes its virtual functions from a shared header, as the class record in FableWin.pdb has them (one PDB; order, access and names; the names stand in Ego_r.pdb too where it has the class). Declarations only.

HDRTABLE

**Deleting destructors.** NDEL homes in slot 0 had made-up names (`..._ScalarDeletingDestructor`). They are thin rows of the file that stores the table of their class, where the compiler writes the function itself. They are pick-any by nature. DELLIST

KEEPOWN

VTTABLE

**Effect, measured on the objects before and after** (every section except debug data)

EFFECTTEXT

**Tests.** TESTTEXT

## 2. Evidence

- Every slot and the length of every table were read from Fable.exe by gate step 6, on the finished objects: STEP6.
- Copies, used or not, against their homes (`uc_count.py --all`): NDTEXT
- Includers with the switches off: INCLTEXT
- Checks before the gate, with the kit applied at PREBASE: STEPS
- Behaviour tests, `logs/kit_tests.log`: TESTLINE.

## 3. Counts by list entry

- `GROUPS2.tsv`: NTAB tables closed.
- Tracker: MOVESTEXT

## 4. Not checked, and left out

- **Rows outside the kit that still hold one of its tables:** OUTROWS
- 0x004B8920, the base constructor of `std::list<CIntelligentPointer<CThing> >`, keeps its made-up name; it and its seven callers are a kit of their own.
- The order of functions in a linked image.

## Landing
- Queue subject: `land: class tables of the spell components and other thing components (C_CTCTAB_5)`
- Body: `The class tables in the objects of these rows named functions of the base class or placeholders, or were too short. The classes take their virtual functions from shared headers now, as FableWin.pdb has them, and the destructors that the tables lead to get their real names. No function changes a byte; every table was read against Fable.exe.`
