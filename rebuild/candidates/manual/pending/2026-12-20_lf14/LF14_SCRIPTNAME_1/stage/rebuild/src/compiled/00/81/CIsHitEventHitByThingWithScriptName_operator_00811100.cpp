// NEntityEvents::CIsHitEventHitByThingWithScriptName::operator()(const CEventHitBase* event) const -- true when the filter's script name is
//   empty, or when the event's hitting thing is alive and carries that script name
// Leaf: ??RCIsHitEventHitByThingWithScriptName@NEntityEvents@@QBE_NPBVCEventHitBase@1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00811100, length 130 bytes (`ret 4`, bool in al).
// Name: Ego_r.pdb 0x00807220 + FableWin.pdb 0x025A7680 ??RCIsHitEventHitByThingWithScriptName@NEntityEvents@@QBE_NPBVCEventHitBase@1@@Z; the
//   landed GetEvent instances 0x008D4840 / 0x008D48F0 / 0x008D49B0 / 0x008D4A90 / 0x008D4B50 / 0x008D4C10 / 0x008D4CD0 and the CFilter_Bind4
//   operator 0x008D45A0 call it by that spelling.
// Callees: CBasicString<char>::operator==(const char*) @ 0x004115A0 ("" @ 0x0122D70E), CBaseIntelligentPointer::GetPItem @ 0x00A01B50, the
//   __fastcall CBasicString<char>::Compare @ 0x00411570.
// Link-first (kit LF14_SCRIPTNAME_1): respelled from the made-up ??RCIsHitEventHitByThingWithScriptName@@QBE_NABUCHitEvent@@@Z (a global
//   class on local CHitEvent / CHitRecord / CThing / CCharString / CBasicString / CIntelligentPointer models) onto the shared headers: the
//   class from engine/NEntityEvents_EventFilters.h (FRAME_FILTERS + SCRIPTNAME_FILTER: CCharString ScriptName +0, Ego_r.pdb), the event from
//   engine/NEntityEvents_CEventHitBase.h (PHitParams +8), the hit parameters from engine/CHitParameters.h (PThingHitting +0x50), the
//   thing from engine/CThing.h (ScriptName +0x74, Dead +0x91 bit 0; IsDead, GetScriptName) and CCharString from fable_string.h.
// Shape: both CCharString equalities expand in place: operator==(const char*) (a null block compares the literal with "" as `repe cmpsb`,
//   else the out-of-line CBasicString compare 0x004115A0) and operator==(const CCharString&) with its CBasicString length-then-Compare body
//   (fable_string.h's per-TU FABLE_RETAIL_CCHARSTRING_FORCEINLINE_EQ, as the landed 0x005E78F0). CEventHitBase::GetPHitBy (out of line at
//   0x00810FC0, its own row) is expanded here in retail (same unit: `mov eax,[ecx+8] ; lea ecx,[eax+50h] ; call GetPItem`); the row reads
//   PHitParams->GetPThingHitting() in place, the same expression, because a visible inline GetPHitBy body would emit a pick-any copy beside
//   the out-of-line home 0x00810FC0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_EQ
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETSCRIPTNAME
#define FABLE_RETAIL_NENTITYEVENTS_FRAME_FILTERS
#define FABLE_RETAIL_NENTITYEVENTS_SCRIPTNAME_FILTER
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/NEntityEvents_CEventHitBase.h"
#include "engine/NEntityEvents_EventFilters.h"
bool NEntityEvents::CIsHitEventHitByThingWithScriptName::operator()(const CEventHitBase* event) const
{
    if (ScriptName == "")
        return true;
    CThing* thing = event->PHitParams->GetPThingHitting();
    if (thing && !thing->IsDead() && thing->GetScriptName() == ScriptName)
        return true;
    return false;
}
