// Leaf: ?DeleteScreenFilterEntry@CScreenEffectPriorityStack@NScreenEffect@@QAEXPAXM@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_DELETE_ENTRIES
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_DECL_ONLY
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_BYPASSCOLORFILTER
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_FULL
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_SCREENFILTERENTRY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_INSERT_FILTER_PASS30
#include "fable_string.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CThing.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/NScreenEffect_CScreenEffectPriorityStack.h"
#include "engine/CMainGameComponent.h"
#include "engine/GFDebugPDynamicCast.h"
#include "engine/GFLimit.h"

void NScreenEffect::CScreenEffectPriorityStack::DeleteScreenFilterEntry(void* key, float dur_secs)
{
    CStackEntry* e = static_cast<CStackEntry*>(key);
    CScreenFilterEntry* n = GFDebugPDynamicCast(e, (CScreenFilterEntry*)0);
    if (ScreenFilterKeys.erase(n) > 0) {
        n->fadingout = true;
        CEnvironmentSpellEffectInterface::CScreenFilterParams p;
        for (long i = 0; i < NUM_SCREEN_EFFECT_PRIORITIES; ++i) {
            std::list<CScreenFilterEntry>& s = ScreenFilterParamStack[i];
            std::list<CScreenFilterEntry>::iterator it, endit;
            bool found = false;
            for (it = s.begin(), endit = s.end(); it != endit; ++it) {
                CStackEntry* next = &*it;
                CScreenFilterEntry* next_sfe = GFDebugPDynamicCast(next, (CScreenFilterEntry*)0);
                float lerp = 1.0f;
                if (next->durationcount > 0) {
                    lerp = (float)next->curdurationcount / next->durationcount;
                    GFLimit(lerp, 0, 1.0f);
                }
                p = p.LerpTo(next_sfe->param, lerp);
                if (next_sfe == n) {
                    found = true;
                    n->param.Alpha = p.Alpha;
                    n->param.Saturation = p.Saturation;
                    n->param.Contrast = p.Contrast;
                    n->param.Brightness = p.Brightness;
                    n->param.Tint = p.Tint;
                    break;
                }
            }
            if (found) break;
        }
        e->curdurationcount = 0;
        e->durationcount = (long)(dur_secs * CMainGameComponent::GetConstantFPS());
    }
}
