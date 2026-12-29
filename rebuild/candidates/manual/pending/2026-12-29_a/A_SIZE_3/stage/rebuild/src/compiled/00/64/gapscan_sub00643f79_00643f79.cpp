// CDrawQuestInfo::UpdateTimer(id, time) -- does nothing in the release build
// Leaf: ?UpdateTimer@CDrawQuestInfo@NPlayerGui@@QAEXJM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00643F79, 3 bytes, `ret 8`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb; the empty body is FableWin's too.
// Size mode: 0x00643F79 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CDRAWQUESTINFO_UPDATETIMER
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/NPlayerGui_CDrawQuestInfo.h"

void NPlayerGui::CDrawQuestInfo::UpdateTimer(long id, float time)
{
}
