// NScreenEffect::CScreenEffectPriorityStack::DeleteRadialBlurEntry(void* key, float fadeTime) -- erases the entry from RadialBlurKeys and, if it was there, starts its fade-out over fadeTime seconds
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00881820, length 59 bytes.
// Leaf: ?DeleteRadialBlurEntry@CScreenEffectPriorityStack@NScreenEffect@@QAEXPAXM@Z
// Name: Ego_r / FableWin ?DeleteRadialBlurEntry@CScreenEffectPriorityStack@NScreenEffect@@QAEXPAXM@Z: the entry arrives as the void* handle
//   InsertRadialBlurEntry handed out; the key is cast back as the landed DeleteScreenFilterEntry 0x008818A0 does (plan 3 kit S2_04).
// Retail bytes: push esi ; mov esi,[esp+8] ; lea eax,[esp+8] ; push eax ; add ecx,10h ; mov [esp+0Ch],esi ; call erase ; test eax,eax ; jbe E ;
//               mov byte ptr [esi+0Ch],1 ; mov dword ptr [esi+4],0 ; fild [CMainGameComponent::GetConstantFPS()] ; fmul [esp+0Ch] ; call __ftol2 ; mov [esi+8],eax ; E: pop esi ; ret 8
// Callees: the RadialBlurKeys/DisplacementKeys set's find @ 0x008839E0 (iterator through the hidden result) and erase(key) @ 0x00884710.
// Caller: CEnvironmentSpellEffectInterpolator (its priority stack at +0x90, 0x006B82E0..0x006B83A0).
// The manifest calls this body "DeleteDisplacementEntry" (propagated from 0x00881860, which erases from DisplacementKeys
// at +0x78); this one erases from RadialBlurKeys (+0x10). `test ; jbe` is the unsigned `count > 0`; `fild [g] ; fmul [arg]` is
// `fadeTime * CMainGameComponent::GetConstantFPS()` (the right operand is loaded first), truncated through __ftol2 @ 0x00BFEA70.
// Text: the shared headers, as in the landed sibling DeleteScreenFilterEntry 0x008818A0.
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
#include "fable_string.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CThing.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/NScreenEffect_CScreenEffectPriorityStack.h"
#include "engine/CMainGameComponent.h"
#include "engine/GFDebugPDynamicCast.h"

void NScreenEffect::CScreenEffectPriorityStack::DeleteRadialBlurEntry(void* key, float dur_secs)
{
    CStackEntry* e = static_cast<CStackEntry*>(key);
    CRadialBlurEntry* n = GFDebugPDynamicCast(e, (CRadialBlurEntry*)0);
    if (RadialBlurKeys.erase(n) > 0) {
        n->fadingout = true;
        n->curdurationcount = 0;
        n->durationcount = (long)(dur_secs * CMainGameComponent::GetConstantFPS());
    }
}
