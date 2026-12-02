// Leaf: ?InsertScreenFilterEntry@CScreenEffectPriorityStack@NScreenEffect@@QAEPAXMABUCScreenFilterParams@CEnvironmentSpellEffectInterface@@ABV?$vector@UCThingGraphicArgPasser@CScreenEffectPriorityStack@NScreenEffect@@V?$allocator@UCThingGraphicArgPasser@CScreenEffectPriorityStack@NScreenEffect@@@std@@@std@@W4ScreenEffectPriority@2@@Z
// Flags: /Gr
// NScreenEffect::CScreenEffectPriorityStack::InsertScreenFilterEntry(float, const CScreenFilterParams&, const ThingGraphicArgPassers&,
//   ScreenEffectPriority) -- record each live thing's colour-filter bypass flag (and set the new one), push a timed screen-filter entry
//   holding the params and the saved flags onto the stack of its priority, register it in the key set and return it as the handle.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00881C90, 874 bytes, thiscall (/Gr TU). Self: Ego_r.pdb 0x008C29F0 + FableWin.pdb 0x02A58D60.
// Out-of-line callees: map<CThing*,CThingGraphicByPassFlagState>::operator[] 0x00884C70, map copy-assign 0x00884770, map copy ctor
//   0x00884A40, _Rb_tree::_M_erase 0x008834F0, set<CStackEntry*> insert_unique 0x00883FD0, CTCGraphicAppearance::SetByPassColorFilter
//   0x004BFB00, the CBaseIntelligentPointer members 0x00A01B10..0x00A01C10, __ftol2, malloc / free. The ~CScreenFilterEntry this object
//   emits pick-any is the owner 0x00884B60's body (EQ), which the SFX unit makes pick-any too (wfm4).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_BYPASSCOLORFILTER
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_FULL
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_SCREENFILTERENTRY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_INSERT_FILTER_PASS30
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_STLP_MAP_COPY_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#include "fable_string.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CThing.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/NScreenEffect_CScreenEffectPriorityStack.h"
#include "engine/ThingAlive.h"
#include "engine/CMainGameComponent.h"

namespace NScreenEffect {

void* CScreenEffectPriorityStack::InsertScreenFilterEntry(float dur_secs, const CEnvironmentSpellEffectInterface::CScreenFilterParams& p,
                                                         const ThingGraphicArgPassers& s, ScreenEffectPriority pri)
{
    std::map<CThing*, CScreenFilterEntry::CThingGraphicByPassFlagState> r;
    for (long i = 0; i < static_cast<long>(s.size()); ++i) {
        if (IS_THING_ALIVE(s[i].thing)) {
            NGraphicAppearance::CTCGraphicAppearance* ptc_graphic_appearance = s[i].thing->GetTCGraphicAppearance();
            if (ptc_graphic_appearance) {
                CScreenFilterEntry::CThingGraphicByPassFlagState _r;
                _r.thing = s[i].thing;
                _r.bypassReset = ptc_graphic_appearance->GetByPassColorFilter();
                r[_r.thing.Get()] = _r;
                ptc_graphic_appearance->SetByPassColorFilter(s[i].bypassSet);
            }
        }
    }

    long d = static_cast<long>(dur_secs * CMainGameComponent::GetConstantFPS());
    ScreenFilterParamStack[pri].push_back(CScreenFilterEntry(d));
    ScreenFilterParamStack[pri].back().param = p;
    ScreenFilterParamStack[pri].back().reset = r;

    CStackEntry* e = &ScreenFilterParamStack[pri].back();
    ScreenFilterKeys.insert(e);

    void* k = e;
    return k;
}
}

