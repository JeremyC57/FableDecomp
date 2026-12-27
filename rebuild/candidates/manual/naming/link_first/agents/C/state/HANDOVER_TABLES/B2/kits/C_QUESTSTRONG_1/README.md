# C_QUESTSTRONG_1: CTCInventoryQuests::GetTestQuestsToDisplay is an ordinary function again, in one unit with its five callers

Account C kit, made on C's second machine. 6 rows, no new test, one shared header that loses a block. No own function changes a byte, no compiler flag changes. Built with VC7.1 RTM (cl 13.10.3077) at cb7d2c4003, gated at d4fb431884.

**On top: what needs reading**

- **Changes its selection, pick-any to strong:** 0x0061A8A0 (TO_STRONG.tsv). FableWin.pdb has its lines in tc_inventory_quests.cpp, 1042 to 1061 (srclines.py), and its body stood `inline` in engine/CTCInventoryQuests.h.
- **One unit:** the file of 0x0061A8A0 holds the function and its five callers, in the order of the lines in FableWin.pdb (776 to 1061). The five rows become thin (Option S): 0x0061A9D0 0x0061AA80 0x0061AB30 0x0061AC60 0x0061AD60.
- **Why one unit:** Fable.exe calls the function in all five callers and expands it nowhere, but VC7.1 has to see the body to know that the caller's vector is not kept. With a declaration only, the callers have 174, 182, 295, 256 and 1,633 bytes for 168, 176, 293, 252 and 1,631.
- **engine/CTCInventoryQuests.h loses the block behind `FABLE_RETAIL_CTCINVENTORYQUESTS_GETTESTQUESTSTODISPLAY_BODY`,** with its `auto_inline(off)` and `noinline`. Only the six rows of the kit set that switch. The declaration stays. The other 34 rows that see the header have the same text after the preprocessor as at HEAD.
- **Three unused copies differ from their homes:** `CDefPointer<const CInventoryDef>::Release` (home 0x00484FF9) and its destructor (0x0048548B), 27 bytes for 24 each, and `_Construct<CRGBColour, CRGBColour>` (0x0045BB8F), 39 for 40. 0x0061AD60 has all three at HEAD, with the same bytes. The other five rows hold them now too, because they compile the same text; there they count as new. The homes are compiled for size. Nothing in the objects refers to them. The first two stand in DIFFCOPY_REF.tsv and DIFFCOPY_OK.txt, the third in PK_DEBT.tsv with 0x0061AD60 as emitter: the gate compares it with the copy of the HEAD object.
- Cures tried for 0x0061A8A0 0x00484FF9: the size mode at the end of the file (it changes the copies of CTestQuest, its vector and the console pointer, whose homes are compiled for speed). A declaration only is no cure: 0x0061AD60 has the function expanded.
- Cures tried for 0x0061A9D0 0x00484FF9: the size mode at the end of the file (it changes the copies of CTestQuest, its vector and the console pointer, whose homes are compiled for speed). A declaration only is no cure: 0x0061AD60 has the function expanded.
- Cures tried for 0x0061AA80 0x00484FF9: the size mode at the end of the file (it changes the copies of CTestQuest, its vector and the console pointer, whose homes are compiled for speed). A declaration only is no cure: 0x0061AD60 has the function expanded.
- Cures tried for 0x0061AB30 0x00484FF9: the size mode at the end of the file (it changes the copies of CTestQuest, its vector and the console pointer, whose homes are compiled for speed). A declaration only is no cure: 0x0061AD60 has the function expanded.
- Cures tried for 0x0061AC60 0x00484FF9: the size mode at the end of the file (it changes the copies of CTestQuest, its vector and the console pointer, whose homes are compiled for speed). A declaration only is no cure: 0x0061AD60 has the function expanded.
- Cures tried for 0x0061A8A0 0x0048548B: the size mode at the end of the file (it changes the copies of CTestQuest, its vector and the console pointer, whose homes are compiled for speed). A declaration only is no cure: 0x0061AD60 has the function expanded.
- Cures tried for 0x0061A9D0 0x0048548B: the size mode at the end of the file (it changes the copies of CTestQuest, its vector and the console pointer, whose homes are compiled for speed). A declaration only is no cure: 0x0061AD60 has the function expanded.
- Cures tried for 0x0061AA80 0x0048548B: the size mode at the end of the file (it changes the copies of CTestQuest, its vector and the console pointer, whose homes are compiled for speed). A declaration only is no cure: 0x0061AD60 has the function expanded.
- Cures tried for 0x0061AB30 0x0048548B: the size mode at the end of the file (it changes the copies of CTestQuest, its vector and the console pointer, whose homes are compiled for speed). A declaration only is no cure: 0x0061AD60 has the function expanded.
- Cures tried for 0x0061AC60 0x0048548B: the size mode at the end of the file (it changes the copies of CTestQuest, its vector and the console pointer, whose homes are compiled for speed). A declaration only is no cure: 0x0061AD60 has the function expanded.
- **The kit corrects the form of one function; it cures no fault in behaviour.**

## 1. What changes, and why

| Row | At HEAD | Now |
|---|---|---|
| 0x0061A8A0, `GetTestQuestsToDisplay` | a helper that takes the address of the inline function in the header | the plain function, last in the unit |
| 0x0061A9D0, `MoveToNextTestQuest`; 0x0061AA80, `MoveToPreviousTestQuest`; 0x0061AB30, `ActivateSelectedTestQuest`; 0x0061AC60, `DeactivateSelectedTestQuest`; 0x0061AD60, `DrawActiveTestQuests` | each with the inline body from the header | thin rows; their text stands unchanged in the unit |

- The never-called helper of 0x0061A8A0 goes away.
- `FABLE_STLP_OUTOFLINE_UNINIT_FILL_N`, set by five of the rows at HEAD, is not set in the unit: with it 0x0061AD60 differs.

## 2. Evidence

- **Before the build, on 4b37a93047:** own functions equal in 6 of 6 rows. Calls and data targets of 150 functions compared with their homes: 0 new wrong names. One symbol changes its selection, the one above. Strong-definition check: 0 clashes. No class table is written. The kit adds no class model (local_models.py: 0 new).
- **Used copies that differ** (uc_count.py): 0 in total, 0 of them new; 0 at HEAD.
- **On the built objects:** access letters of every name in the objects against the PDBs (access_def.py): objects 6 of 6 missing none | names with another letter 0. The used copies are the same as above.
- **On the built objects,** no function, table or data refers to any of the unused copies (logs/control/unreferenced.txt), and they have the bytes of the copies that were run.
- **The unused copies were run against their homes** from Fable.exe with account B's `emu_valid.py --mut` (logs/control/): 90 runs the same for each, mistakes found 2 of 2, 2 of 2 and 1 of 1. In `_Construct` one of three blocks, the test for a null address, was reached neither in the home nor in the copy.
- **Tests:** the six rows keep their tests, and all pass. See "Open work" for what they are.

## 3. Counts by list entry

- One function of the list "strong or pick-any" is settled: 0x0061A8A0.

## 4. Open work, and what is not checked

- **The six tests are models of the functions; they do not run the rows' own objects.** The kit changes no class and no function text, so it brings no new ones.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 3 copies. They come from classes in the rows that this kit does not touch; they were run against their homes (section 2) and behave the same. 0 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 3.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??$_Construct@VCRGBColour@@V1@@std@@YIXPAVCRGBColour@@ABV1@@Z` | 0x0045BB8F | 1: 0x0061AD60 | none |
| `??1?$CDefPointer@$$CBVCInventoryDef@@@@QAE@XZ` | 0x0048548B | 1: 0x0061AD60 | none |
| `?Release@?$CDefPointer@$$CBVCInventoryDef@@@@QAEXXZ` | 0x00484FF9 | 1: 0x0061AD60 | none |

## Landing
- Order pairs: all are in the tree since 09fce9cdec (the three homes before each of the six rows). Nothing to add for A.
- Queue subject: `land: GetTestQuestsToDisplay is an ordinary function in one unit with its five callers (C_QUESTSTRONG_1)`
- Body: `FableWin.pdb has it in tc_inventory_quests.cpp. The inline body leaves engine/CTCInventoryQuests.h; the callers' rows are thin.`
