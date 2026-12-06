# runs/wife -- CTCWife respells (NAME_FIXES_QUEUE PRIORITY beh5) ported onto engine/CTCWife.h (agent BEH6, 2026-12-06; worktree wt_BEH6 = 1d6ab4d391)

Rows (rows.txt): 0x006CEEF0 WantsNiceGift, 0x006CECD0 ClearAppearanceChangedNoticed, 0x006CED50 GetAppearanceChangedNoticed (owners), 0x00985F40
WifeClothingUpdate (binder; self unchanged). Retail callers (E8 scan): 0x006CEEF0 <- 0x0098617C only (0x00986140, unlanded: batches/b1);
0x006CED50 <- 0x00985ED3 (0x00985E90, unlanded: b1) and 0x00985F8C (binder 0x00985F40); 0x006CECD0 <- 0x00985FDE (binder 0x00985F40) only.

| row | old self | new self | sources |
|---|---|---|---|
| 006ceef0 | ?WantsNiceGift@CTCWife_Retail@@QAE_NXZ | ?WantsNiceGift@CTCWife@@QAE_NXZ | Ego_r 0x00703DB0, FableWin 0x0248D840 |
| 006cecd0 | ?ClearAppearanceChangedNoticed@CTCWife_Methods@@QAEXPAJ@Z | ?ClearAppearanceChangedNoticed@CTCWife@@QAEXAAW4EWifeAppearanceCategories@@@Z | Ego_r 0x00703B70, FableWin 0x0248A040 |
| 006ced50 | ?GetAppearanceChangedNoticed@CTCWife@@QAE_NPAJ@Z | ?GetAppearanceChangedNoticed@CTCWife@@QAE_NAAW4EWifeAppearanceCategories@@@Z | Ego_r 0x00703C20, FableWin 0x02489F60 |

- **Port** (port_onto_header, R522-7: the row-local CTCWife_Retail / CTCWife_Methods / CTCWife / CHeroMarriageDef(Calls) / CWorld / CMainGameComponent
  models go): the retail branch of engine/CTCWife.h (`FABLE_RETAIL_CTCWIFE`, the landed 0x006CEEA0 preamble) + a new add-only opt-in
  `FABLE_RETAIL_CTCWIFE_NOTICEQUERIES` (the three public declarations, the private static table, the forward enum when `_APPEARANCEBOOL` is
  off); engine/CHeroMarriageDef.h (+0x40 SecondsMaxTimeWithinNoticingCanReact, +0x48 SecondsBetweenReceivingGiftOpinionReactionCanHappen),
  engine/CWorld.h (GetFrame), engine/CMainGameComponent.h (GetConstantFPS), all unchanged.
- **0x006CECD0 is unqueued**: its row-local carrier would have to stay for the binder otherwise; it goes in the run because its one caller, the
  binder 0x00985F40, can only drop its local CTCWife model if both callees take their PDB spellings (NAME_FIXES.tsv line).
- **Global 0x0125ED00**: `?g_AppearanceCategoryPriority@@3QBJB` (descriptive) -> `?AppearanceChangePriorities@CTCWife@@0QBJB`, private static const
  long[16]. FableWin.pdb S_PUB32 + S_LDATA32 `CTCWife::AppearanceChangePriorities` at 0003:0x20B8D8 = VA 0x042208D8, the table FableWin's own
  GetAppearanceChangedNoticed 0x02489F60 indexes (`mov ecx,[eax*4+0x42208D8]`), holding the same 16 longs as retail 0x0125ED00 (the 64 bytes compare equal, by script); Ego_d carved names agree. Coordinator: drop the descriptive_names.tsv line
  `0125ed00 ?g_AppearanceCategoryPriority@@3QBJB` (only this row emitted it). The tracker reads pdb_sets `egod` for it (FableWin's data symbol is
  not in fablewin_pdb_names.tsv).
- **Binder 0x00985F40**: the local `class CTCWife` replaced by `#define FABLE_RETAIL_CTCWIFE` + `_NOTICEQUERIES` + `#include "engine/CTCWife.h"` at
  the same spot (so the CThing / CVectorMap / CWorld branches above stay as at HEAD; engine/CTCBase.h is first included by CTCWife.h); `long category`
  -> `EWifeAppearanceCategories category` passed by reference. Bytes unchanged. Its local CAIBrain model stays (pre-existing: the one strict WARN).
- Tests: unchanged (HEAD tests are self-contained behaviour models; `tests/` empty).
- Table: TABLE_CHANGES.tsv, 3 `replace` lines witnessed by run rows. Old-spelling census (every landed source and header): no other row emits
  `CTCWife_Retail::WantsNiceGift`, `CTCWife_Methods::ClearAppearanceChangedNoticed`, the `PBJ` / `PAJ` spellings or `g_AppearanceCategoryPriority`.
- **Holds**: T3_PORT_QUEUE nf378 names 0x006CEEF0 and asks for exactly this port (T3_PULL.tsv); land_check pre stops there (FAIL at holds).
- Not touched (NAME_FIXES.tsv): 0x013BAB40 has three spellings in the table (`g_WifeAppearanceLinePrefix` from this binder,
  `?WifeAppearanceDialogueGroupStemNames@CTCWife@@2PAVCCharString@@A` from 0x0121E260, an auto name from 0x01229480).
- Regrade note: 0x006CEEF0 / 0x006CED50 now include engine/CWorld.h and engine/CHeroMarriageDef.h (DEF3's header set, unchanged here). Both were
  identical to the repo copy after DEF3's 2026-12-06 landing (checked); if DEF3 changes either before this run lands, regrade the two rows.
- Re-checked after the concurrent landing: orig/ = repo HEAD, head/payload.json = a fresh recheck.py payload, the overlay CTCWife.h base = the repo
  copy, T3 nf378 still at T3_PORT_QUEUE.tsv:2860; land_check pre re-run (FAIL at holds only).
