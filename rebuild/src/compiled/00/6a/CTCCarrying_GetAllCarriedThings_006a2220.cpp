// CTCCarrying::GetAllCarriedThings(vector<CThing*>& things) const -- collect the things in the carry slots
// Leaf: ?GetAllCarriedThings@CTCCarrying@@QBEXAAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006A2220, 161 bytes (+ int3 padding; `ret 4`). Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50 (twice per slot), vector<CThing*>::_M_insert_overflow 0x00436AC0.
// Option S unit for CTCCarrying: owner 0x006A2220 GetAllCarriedThings, thin rows 0x006A2370 OnSetInLimbo and 0x006A23E0
// ResetAllCarriedThingsAsBypassFilter (consecutive in retail and in the Ego_r.pdb / FableWin.pdb member order).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_ENVIRONMENT
#define FABLE_RETAIL_CENVIRONMENT_SPELLEFFECTINTERPOLATOR
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_ARGPASSER
#define FABLE_RETAIL_CTCCARRYING_MEMBERS
#define FABLE_RETAIL_CTCCARRYING_ALLCARRIED
#define FABLE_RETAIL_CTCCARRYING_ONSETINLIMBO
#define FABLE_RETAIL_CTCCARRYING_RESETBYPASSFILTER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_MEM_FUN1_PTR
#define FABLE_RETAIL_STLP_BIND2ND
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
#include "engine/CTCCarrying.h"
#include "engine/CWorld.h"
#include "engine/CEnvironment.h"
#include "engine/CEnvironmentSpellEffectInterpolator.h"

void CTCCarrying::GetAllCarriedThings(std::vector<CThing*>& things) const
{
    for (unsigned long i = 0; i < CarrySlots.size(); ++i) {
        if ((CarrySlots.begin() + i)->second.GetPItem()) {
            CThing* thing = (CarrySlots.begin() + i)->second.Get();
            things.push_back(thing);
        }
    }
}

void CTCCarrying::OnSetInLimbo(bool in_limbo)
{
    std::vector<CThing*> things;
    GetAllCarriedThings(things);
    std::for_each(things.begin(), things.end(), std::bind2nd(std::mem_fun(&CThing::SetInLimbo), in_limbo));
}

void CTCCarrying::ResetAllCarriedThingsAsBypassFilter()
{
    typedef NScreenEffect::CScreenEffectPriorityStack Stack;
    Stack::ThingGraphicArgPassers entries;
    std::vector<CThing*> things;
    GetAllCarriedThings(things);
    for (std::vector<CThing*>::iterator it = things.begin(); it != things.end(); ++it)
        entries.push_back(Stack::CThingGraphicArgPasser(*it, true));
    GetWorld().GetEnvironment().GetSpellEffectInterpolator().ScreenFilterSetFlags(entries, Key);
}
