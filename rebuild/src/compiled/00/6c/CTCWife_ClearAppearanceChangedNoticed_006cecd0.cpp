// CTCWife::ClearAppearanceChangedNoticed(EWifeAppearanceCategories& category)
// Leaf: ?ClearAppearanceChangedNoticed@CTCWife@@QAEXAAW4EWifeAppearanceCategories@@@Z
// Agent BEH6 (2026-12-06, run wife): ported onto engine/CTCWife.h (FABLE_RETAIL_CTCWIFE + the add-only FABLE_RETAIL_CTCWIFE_NOTICEQUERIES
//   opt-in); the self is the Ego_r.pdb (0x00703B70) + FableWin.pdb (0x0248A040) spelling
//   ?ClearAppearanceChangedNoticed@CTCWife@@QAEXAAW4EWifeAppearanceCategories@@@Z (a reference to the enum). Was the row-local carrier
//   CTCWife_Methods (self ?ClearAppearanceChangedNoticed@CTCWife_Methods@@QAEXPAJ@Z, a long*); its one retail caller, the landed
//   WifeClothingUpdate 0x00985F40, moves with it in this run.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006CECD0, oracle length 20 bytes.
// Retail bytes:  mov eax,[esp+4] ; mov edx,[eax] ; mov dword ptr [ecx+edx*4+0A4h],0 ; ret 4
// engine/CTCWife.h (retail STLport 4.6 layout): +0xA4 long FrameNoticedChangeInAppearance[16], after the 12-byte set
// ThingsSeenThePlayerWear; the store at +0xA4 + category*4 is FrameNoticedChangeInAppearance[category].
// Clears the "frame the wife last noticed a change" entry for one appearance category.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCWIFE
#define FABLE_RETAIL_CTCWIFE_NOTICEQUERIES
#include "engine/CTCWife.h"

void CTCWife::ClearAppearanceChangedNoticed(EWifeAppearanceCategories& category)
{
    FrameNoticedChangeInAppearance[category] = 0;
}
