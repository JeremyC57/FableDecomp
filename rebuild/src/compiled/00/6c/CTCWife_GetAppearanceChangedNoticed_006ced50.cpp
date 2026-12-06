// CTCWife::GetAppearanceChangedNoticed(EWifeAppearanceCategories& category) -- among the appearance categories whose change the wife noticed within
//   the def's notice window, report the one with the highest priority; true if any
// Leaf: ?GetAppearanceChangedNoticed@CTCWife@@QAE_NAAW4EWifeAppearanceCategories@@@Z
// Agent BEH6 (2026-12-06, run wife; NAME_FIXES_QUEUE PRIORITY beh5): ported onto engine/CTCWife.h (FABLE_RETAIL_CTCWIFE + the add-only
//   FABLE_RETAIL_CTCWIFE_NOTICEQUERIES opt-in); the self is the Ego_r.pdb (0x00703C20) + FableWin.pdb (0x02489F60) spelling
//   ?GetAppearanceChangedNoticed@CTCWife@@QAE_NAAW4EWifeAppearanceCategories@@@Z (was the row-local model's ...@@QAE_NPAJ@Z, a long*).
//   The priority table 0x0125ED00 is the private static CTCWife::AppearanceChangePriorities (?AppearanceChangePriorities@CTCWife@@0QBJB:
//   FableWin.pdb S_PUB32 + S_LDATA32 at 0003:0x20B8D8, the 16 longs FableWin's own GetAppearanceChangedNoticed reads, equal to retail's;
//   Ego_d carved names agree); was the descriptive global g_AppearanceCategoryPriority. The notice window is CHeroMarriageDef +0x40
//   SecondsMaxTimeWithinNoticingCanReact (engine/CHeroMarriageDef.h; was a row-local AppearanceChangeNoticeSeconds), the frame counter
//   engine/CWorld.h. The binder 0x00985F40 moves with this row.
// Naming wave 18: the global stand-in g_FramesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006CED50, length 334 bytes (`ret 4`).
// Layout: retail FrameNoticedChangeInAppearance sits at +0xA4 (Ego_r +0xAC: retail's STLport map / set are 12 bytes, the PDB's 16).
// Shape: a 16-pass counted loop the RTM compiler unrolls by 4 (pointer walks over the array and the table, the counter kept 2 high);
//   `best` in ecx, the bool in al, the window recomputed per pass; `best` is assigned before the out-parameter store (the other order
//   swaps eax/ecx in the second unrolled pass).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCWIFE
#define FABLE_RETAIL_CTCWIFE_MARRY
#define FABLE_RETAIL_CTCWIFE_NOTICEQUERIES
#define FABLE_RETAIL_CWORLD
#include "engine/CTCWife.h"
#include "engine/CHeroMarriageDef.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"

bool CTCWife::GetAppearanceChangedNoticed(EWifeAppearanceCategories& category)
{
    long now = CWorld::GetFrame();
    long best = 0;
    bool found = false;
    for (long i = 0; i < 16; ++i) {
        long noticed = FrameNoticedChangeInAppearance[i];
        if (noticed > 0 && now - noticed < PHeroMarriageDef->SecondsMaxTimeWithinNoticingCanReact * CMainGameComponent::GetConstantFPS()
            && AppearanceChangePriorities[i] > best) {
            best = AppearanceChangePriorities[i];
            category = (EWifeAppearanceCategories)i;
            found = true;
        }
    }
    return found;
}
