# C_SCRIPTTAB_04: class tables of 200 rows name retail's functions (destructor line and class table edit, rows 402 to 601 of 802)

Account C kit (builder CB3). Edits by account A (`name_risk/research/RS1`, destructor line and class table edit, rows 402 to 601 of 802), by plan C1 and by plan C2. 200 rows; no shared header, compiler flag or function name of a landed row changes.
Built with `respell_batch.py prep / build` (`--model`, `--hand`). Built at f8d65c4609, gated at afa6ec796c.

## 1. What changes, and why

**Problem.** These rows hold a short local class for a quest script or one of its entities, and that class left out virtual functions that retail's class has or gave them placeholder names. The compiler then filled the class table (`??_7`) of the row's object
with the base class's functions or with names that exist nowhere. VC7.1 marks the table as pick-any: a link may take it in place of the right one, and every object of the class would then run the wrong function.

**Edits**

| Edit | Rows | What it does |
|---|---|---|
| RS1 | 200 | the missing virtual functions are declared in slot order and with the PDB's access label, with the PDB's names |
| SCRIPTDTOR | 200 | the line `virtual ~X();` of the local class is deleted: retail's class has no destructor of its own, the compiler makes it (both PDBs mark it so) |

**Effect, measured on the objects before and after** (every section except debug data):

- Class tables: 310 slots in 200 rows name another function than before; 107 classes.
- Deleting destructors: 173 copies call another destructor now, bytes the same.
- Bytes of a copy changed: `??_GCAC_HighScorePost@CV_ArcheryCompetitionScript@NScript@@UAEPAXI@Z` in 0x00E334C0 0x00E33580.
- Bytes of a copy changed: `??_GCM_AssassinTrigger@CV_AssassinAttacksScript@NScript@@UAEPAXI@Z` in 0x00E37D50.
- Bytes of a copy changed: `??_GCBordelloLady@CV_BordelloScript@NScript@@UAEPAXI@Z` in 0x00E3AB90 0x00E3BA80.
- Bytes of a copy changed: `??_GCTollBandit@CV_BanditTollScript@NScript@@UAEPAXI@Z` in 0x00E48B40 0x00E4B400.
- Bytes of a copy changed: `??_GCBS_Teacher@CV_BookCollectingScript@NScript@@UAEPAXI@Z` in 0x00E54580 0x00E54620.
- Bytes of a copy changed: `??_GCCOE_AcolyteEvil@CV_ChapelOfEvilScript@NScript@@UAEPAXI@Z` in 0x00E6A500 0x00E6A5A0 0x00E6A5B0 0x00E6A5C0.
- Bytes of a copy changed: `??_GCFisherman@CV_FishermanScript@NScript@@UAEPAXI@Z` in 0x00E7B7B0 0x00E7B850.
- Bytes of a copy changed: `??_GCTyler@CV_FisticuffsClubScript@NScript@@UAEPAXI@Z` in 0x00E83570.
- Bytes of a copy changed: `??_GCBS_Teacher@CV_HeroDollsScript@NScript@@UAEPAXI@Z` in 0x00E96FB0 0x00E97050.
- Bytes of a copy changed: `??_GCTrophiesIntroWatcher@CV_IntroductionToTrophiesScript@NScript@@UAEPAXI@Z` in 0x00E9CEE0 0x00E9CF80.
- Bytes of a copy changed: `??_GCBriarRose@CV_IntroductionToTrophiesScript@NScript@@UAEPAXI@Z` in 0x00E9D9D0 0x00E9DA70 0x00E9DA80.
- Bytes of a copy changed: `??_GCMurderTwistAssassinGuard@CV_MurderTwistFinalScript@NScript@@UAEPAXI@Z` in 0x00EB5450 0x00EB54F0 0x00EB69D0.
- Bytes of a copy changed: `??_GCRandomPopulationCreature@CV_RandomPopulationSimScript@NScript@@UAEPAXI@Z` in 0x00EC1B70.
- Changed lines, all of them: 200 access labels added (`private:` or another, as in the PDB) (200 files); 200 destructor declarations removed (200 files); 310 virtual functions declared (200 files).
- The row's own function: no difference in any row.

## 2. Evidence

- Every slot was read from Fable.exe by gate step 6 (RS1 `tools/step6.sh`, run on the finished objects): 200 OK.
- Names: all 310 declared functions stand in FableWin.pdb with exactly this symbol. Ego_r.pdb has 153 of them with the same symbol; for 157 it has the same class and function name (`egor_obj_functions.tsv`), but the release build folded equal bodies and the list gives the symbol of another function there; none stands in one PDB only. A's proof per row is in RS1 `PROVEN.tsv`, plan C1's in its `EDITS.tsv`.
- `NOHOME_BOOK.tsv` books copies whose bytes changed at their landed rows, so that gate step 5 compares them with Fable.exe: `??_GCAC_HighScorePost@CV_ArcheryCompetitionScript@NScript@@UAEPAXI@Z` at 0x00E37310, `??_GCM_AssassinTrigger@CV_AssassinAttacksScript@NScript@@UAEPAXI@Z` at 0x00E37E10, `??_GCBordelloLady@CV_BordelloScript@NScript@@UAEPAXI@Z` at 0x00E3AC40, `??_GCTollBandit@CV_BanditTollScript@NScript@@UAEPAXI@Z` at 0x00E4B1A0, `??_GCBS_Teacher@CV_BookCollectingScript@NScript@@UAEPAXI@Z` at 0x00E546A0, `??_GCCOE_AcolyteEvil@CV_ChapelOfEvilScript@NScript@@UAEPAXI@Z` at 0x00E6A5D0, `??_GCFisherman@CV_FishermanScript@NScript@@UAEPAXI@Z` at 0x00E7B860, `??_GCTyler@CV_FisticuffsClubScript@NScript@@UAEPAXI@Z` at 0x00E836C0, `??_GCBS_Teacher@CV_HeroDollsScript@NScript@@UAEPAXI@Z` at 0x00E98430, `??_GCTrophiesIntroWatcher@CV_IntroductionToTrophiesScript@NScript@@UAEPAXI@Z` at 0x00E9CFA0, `??_GCBriarRose@CV_IntroductionToTrophiesScript@NScript@@UAEPAXI@Z` at 0x00E9DA90, `??_GCMurderTwistAssassinGuard@CV_MurderTwistFinalScript@NScript@@UAEPAXI@Z` at 0x00EB6340, `??_GCRandomPopulationCreature@CV_RandomPopulationSimScript@NScript@@UAEPAXI@Z` at 0x00EC2830.
- Behaviour tests: `logs/kit_tests.log`: KIT_TESTS C_SCRIPTTAB_04 200 rows, 0 not PASS.

## 3. Counts by list entry

- RS1, wrong class table lines: **310** closed.
- Plan C1: **200** copies closed (SCRIPTDTOR 200).
- Plan C2, G1 (one entry per class): **93** of 541 entries closed, 1 more in part.

## 4. Not checked, and left out

- The rows keep a local class; whether the shared header could take its place is not judged here (A's ruling in RS1 `REPORT.md`: interim step).
- The order of functions in a linked image was not looked at.

## Search for reached copies without an address

A copy that the row itself reaches (mostly the deleting destructor in slot 0 of the class table it stores) has an address in Fable.exe. When an edit changes such a copy, gate step 5 wants that address. The rows were searched for this by script before the gate, with the gate's own comparison (`kit/debt_changed.py`: bytes and called names): 200 rows, 13 such copies, each booked in `NOHOME_BOOK.tsv` at the landed row and equal to Fable.exe there: `??_GCAC_HighScorePost@CV_ArcheryCompetitionScript@NScript@@UAEPAXI@Z` at 0x00E37310 (rows 0x00E334C0 0x00E33580); `??_GCM_AssassinTrigger@CV_AssassinAttacksScript@NScript@@UAEPAXI@Z` at 0x00E37E10 (rows 0x00E37D50); `??_GCBordelloLady@CV_BordelloScript@NScript@@UAEPAXI@Z` at 0x00E3AC40 (rows 0x00E3AB90 0x00E3BA80); `??_GCTollBandit@CV_BanditTollScript@NScript@@UAEPAXI@Z` at 0x00E4B1A0 (rows 0x00E48B40 0x00E4B400); `??_GCBS_Teacher@CV_BookCollectingScript@NScript@@UAEPAXI@Z` at 0x00E546A0 (rows 0x00E54580 0x00E54620); `??_GCCOE_AcolyteEvil@CV_ChapelOfEvilScript@NScript@@UAEPAXI@Z` at 0x00E6A5D0 (rows 0x00E6A500 0x00E6A5A0 0x00E6A5B0 0x00E6A5C0); `??_GCFisherman@CV_FishermanScript@NScript@@UAEPAXI@Z` at 0x00E7B860 (rows 0x00E7B7B0 0x00E7B850); `??_GCTyler@CV_FisticuffsClubScript@NScript@@UAEPAXI@Z` at 0x00E836C0 (rows 0x00E83570); `??_GCBS_Teacher@CV_HeroDollsScript@NScript@@UAEPAXI@Z` at 0x00E98430 (rows 0x00E96FB0 0x00E97050); `??_GCTrophiesIntroWatcher@CV_IntroductionToTrophiesScript@NScript@@UAEPAXI@Z` at 0x00E9CFA0 (rows 0x00E9CEE0 0x00E9CF80); `??_GCBriarRose@CV_IntroductionToTrophiesScript@NScript@@UAEPAXI@Z` at 0x00E9DA90 (rows 0x00E9D9D0 0x00E9DA70 0x00E9DA80); `??_GCMurderTwistAssassinGuard@CV_MurderTwistFinalScript@NScript@@UAEPAXI@Z` at 0x00EB6340 (rows 0x00EB5450 0x00EB54F0 0x00EB69D0); `??_GCRandomPopulationCreature@CV_RandomPopulationSimScript@NScript@@UAEPAXI@Z` at 0x00EC2830 (rows 0x00EC1B70). Nothing else.

## Copies of homes that gate step 5 sees since 2026-12-23

Gate step 5 did not see the landed homes whose name stands only in the `// Leaf:` line of their source (A, 446310fced). The step was run again on the kit's objects with the new `pk_all.py`: 1093 copies of such homes are equal, none differs.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: class tables of 200 script rows name retail's own functions (C_SCRIPTTAB_04)`
- Body: `Name-risk work, account C with the text of account A (RS1 destructor line and class table edit, rows 402 to 601 of 802) and plans C1 and C2. The local classes left out virtual functions, so 310 slots of the rows' class tables named a base class function or a made-up name. They are declared in slot order with the PDB names; 200 rows also lose a destructor line that retail's class does not have. No own function changes its bytes; every table read against Fable.exe.`
