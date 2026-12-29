# Check of C_WSCRIPT_2: faults

## 0057b783 (must_fix True)
The README (section 3) lists the local classes as "not tried", which RULES.md names as a fault. The reason given covers only CTCHeroStats and CTCBase. At least five of the local types do go over to the shared headers. The two bare number casts can also become named enumerators.
Evidence: in/C_WSCRIPT_2/src/0057b783.cpp declares local CPlayer, CWorld, CMainGameComponent, `enum EOpinionPostDeedType { }` and an empty CTCHeroOnlineScoreboard::EOnlineScoreboardActivity. It uses `(EOpinionPostDeedType)7` and `(CTCHeroOnlineScoreboard::EOnlineScoreboardActivity)15`. engine/EOpinionPostDeedType.h has OPINION_POST_DEED_TYPE_ALL = 7. engine/CTCHeroOnlineScoreboard.h:37 has OSA_PUKINGS=15 (under its NETWORK switch). My try is chk_ws2/try/0057b783.cpp. It includes engine/CPlayer.h with FABLE_RETAIL_PLAYER, engine/CMainGameComponent.h, engine/CWorld.h and engine/EOpinionPostDeedType.h, uses OPINION_POST_DEED_TYPE_ALL, and puts OSA_PUKINGS = 15 in the enum that stays local. Result: copiesonly --retail EQUAL, 648 bytes in 7 sections (chk_ws2/try.tsv). Used copies ~CCreatureAction_PlayIntoLoopOutOfAnimation and LowerBound are EQUAL, and the only differing copy is the unused HasTC that the kit already has (chk_ws2/uc_try.out). I did not try CThingCreatureBase, CCreatureActionBase, CTCHeroOpinionDeedLog, CGameDefinitionManager or CHeroStatsDef; shared headers exist for all of them.

## 005958f5 (must_fix True)
The local `class CManager : public CManagerDonor`, with its `#define CManager CManagerDonor` trick, is missing from the README list of local classes, although engine/NUISystem_CManager.h declares everything the row needs. The README also says that CWideString cannot be shared because the used copy of ~vector 0x00412130 comes out wrong. With this header it can be shared.
Evidence: src/005958f5.cpp has the define/include/undef of CManager and the local class in namespace NUISystem; `grep CManager README_C_WSCRIPT_2.md` finds nothing. engine/NUISystem_CManager.h:23 has GetInstance, :29 SetDefinitionManager (switch FABLE_RETAIL_CMANAGER_DESCRIPTIONSCROLLING), :51-52 SetMeshBank and SetInputManager (switch FABLE_RETAIL_CMANAGER_WORLDINIT). My try is chk_ws2/try/005958f5.cpp: both switches, the shared header, SetInputManager(input), and no local CManager or CWideString. Result: copiesonly --retail EQUAL, 182 bytes, all targets proven. uc_count shows the same five copies as the kit, all EQUAL, and no ~vector copy.

## 005f957e (must_fix True)
Local `enum EHeroAbility { HERO_ABILITY_NULL = 0 };` stays although engine/EHeroAbility.h exists. The README names only `vector, pair` for this row and gives no try for the enum. The kit itself uses that header in 005f8750, 005f87c0 and 005f9853.
Evidence: src/005f957e.cpp, line `enum EHeroAbility { HERO_ABILITY_NULL = 0 };` before `namespace std`. I replaced it with `#include "engine/EHeroAbility.h"` and compiled with the row's flags: copiesonly --retail EQUAL, 181 bytes, all targets proven, and no differing copy in uc_count.

## 00656d5e (must_fix True)
Local `class CCharString { public: void* PStringData; };` stays although fable_string.h has the class. The README names only `vector, pair` for this row, so the class is neither listed nor tried.
Evidence: src/00656d5e.cpp, line after `inline void* operator new`. I replaced it with `#define FABLE_RETAIL_CCHARSTRING` and `#include "fable_string.h"`, keeping the local vector and pair: copiesonly --retail EQUAL, 174 bytes, all targets proven, and no differing copy in uc_count.

## 0042c43f 0042c48b 0042c4d6 0042c521 0042c56c 0042c5b7 0042c602 0042c64d 0042c699 0042c6e4 0042c72f 0042c77a 0042c7c5 0042c810 0042c85c 0042c8a8 0042c8f4 (must_fix True)
All 17 files keep an empty local `enum ETCInterfaceType { };` although engine/ETCInterfaceType.h exists. The README table lists only `the stand-in classes` and says they go when the names are settled. The enum does not depend on those names, and no try is reported.
Evidence: For example src/0042c43f.cpp and src/0042c48b.cpp: `enum ETCInterfaceType { };   // CTCBase interface type (values unused here)`. I replaced that line with `#include "engine/ETCInterfaceType.h"` in all 17 rows and compiled them: 17 of 17 EQUAL in copiesonly --retail (75 or 76 bytes, all targets proven), and no differing copy in uc_count.

## Checked
Paths below are under the scratchpad. My work folder is chk_ws2; I changed nothing in the kit.

**Sources**
- I diffed all 90 sources against the reading tree, whose head 6f19eb851e equals PIN, and read every diff. For the five rewritten STLport tree rows I read the new text whole. I found no changed statement in an own function, except that 0059fafe now uses the shared types, enumerators and GetDeletion().Method.
- 64 rows lose the "y" pragma and 26 gain the end pragma under _MSC_VER.
- 23 Leaf lines changed: the 22 of the README plus 005f9714. All 90 rows have one whole-symbol Leaf line.
- 29 Flags lines match CATALOG_EDITS.tsv. The _M_create_node row has the same flag at HEAD in 28 of 29 cases; the exception is 0059388f, and the comment in 00593bd6 is worded for that.

**Against Fable.exe**
- copiesonly.py --retail on the kit's objects: 90 EQUAL.
- 20 rows that I compiled again from the kit's sources, including all 14 with replaced classes: 20 EQUAL.
- The 29 flag rows compiled without the flag: own functions 29 EQUAL, as the comments say.
- I did not read rows by hand in the disassembly.

**README numbers that agree with the logs**
- Used copies that differ: 103 to 0. Unused: 66 to 18. Used copies equal: 24 at HEAD, 131 now.
- LowerBound: 22 rows. Own functions: 13,488 bytes.
- Error control: 1504 / 1473, 72 of 89 rows complete. The 31 unnoticed errors add up by group; I did not prove each one harmless.
- Tests: 90 PASS in the log. I did not run the tests again.
- calltgt NEW 7, 6b 0 clashes and 1 HEAD debt, slots 6, selections 0, includers 0, callers 0.
- No direct call, jump or pointer in Fable.exe goes to the 17 rows 0042c43f to 0042c8f4.

**Tests read**
- Whole or nearly whole: 0042b98b, 0042c43f, 0057b783, 0059db82 and 0059fafe. Most of 007884f5. 004e5425 by diff against 0042b98b. The other tests only through the logs.
- 007884f5 includes its source, as other landed tests do.

**Local classes**
- I scanned all 90 sources for local types that have a shared header; that scan gave the faults.
- engine/CTCInventoryTrade.h does not declare RecurseRefreshEntriesAmountsAndAvailabilitiesPC, and engine/CTCHeroStats.h does not declare Vomit, as the README says.

**Logs**
- chk_ws2/try holds the texts for 0057b783 and 005958f5. try.tsv and uc_try.out now show only the last run (0057b783). I deleted the try texts and objects of 005f957e, 00656d5e and the 17 rows, so those results are not in a file any more; the one-line edits in the evidence make them again.

**Rows left out**
- The four rows have reasons in BACK.tsv and in the README. I did not repeat their 6b clash runs.
