// 00881690 NScreenEffect::CScreenEffectPriorityStack::InsertRadialBlurEntry -- append and index a timed radial blur.
// Leaf: ?InsertRadialBlurEntry@CScreenEffectPriorityStack@NScreenEffect@@QAEPAXMABUCRadialBlurParams@CEnvironmentSpellEffectInterface@@ABUCRadialBlurPositionParams@4@W4ScreenEffectPriority@2@@Z
// Retail:00881690,229 bytes,thiscall.
// Option S unit (PLAN3 G08, finding G07-1): part of retail Screen_Effect_Priority_Stack.obj (Ego_r 0x008C25F0 / 0x008C3390, FableWin
//   0x02A58790 / 0x02A588C0). It holds, in retail address order, InsertRadialBlurEntry 0x00881690 and the CRadialBlurEntry copy
//   constructor 0x00882C90 (Ego_r ??0CRadialBlurEntry@CScreenEffectPriorityStack@NScreenEffect@@QAE@ABU012@@Z), which 0x00882C90 includes
//   as a thin row. Defined after its caller it is still called, not inlined, and compiles to retail's 104 bytes (the base copy inlined:
//   vptr stores, the three fields); the former definition before the caller under `#pragma auto_inline(off)` called the CStackEntry copy
//   constructor instead (92 bytes) and was a second strong definition beside the home's (LNK2005).
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_FULL
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CMainGameComponent.h"
#include "engine/NScreenEffect_CScreenEffectPriorityStack.h"
void* NScreenEffect::CScreenEffectPriorityStack::InsertRadialBlurEntry(float dur_secs,const CEnvironmentSpellEffectInterface::CRadialBlurParams& p,const CEnvironmentSpellEffectInterface::CRadialBlurPositionParams& pp,ScreenEffectPriority pri)
{
 long d=(long)(dur_secs*CMainGameComponent::GetConstantFPS());
 RadialParamStack[pri].push_back(CRadialBlurEntry(p,pp,d));
 CStackEntry* e=&RadialParamStack[pri].back();
 RadialBlurKeys.insert(e);
 void* k=e;
 return k;
}

// 0x00882C90 (Option S thin row of this unit)
NScreenEffect::CScreenEffectPriorityStack::CRadialBlurEntry::CRadialBlurEntry(const CRadialBlurEntry& other)
 :CStackEntry(other),param(other.param),posparam(other.posparam){}
