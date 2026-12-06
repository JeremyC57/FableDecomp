// NHitLocationCodelets::HLCStrawDummy(CThing& thing, const CHitParameters& hit_parameters) -- the straw dummy's hit-location codelet: plays GET_HIT, or
// WOBBLE / GET_HIT_SPIN by the kind of hit, on the dummy's animating component, each hit at a higher priority than the last
// Leaf: ?HLCStrawDummy@NHitLocationCodelets@@YIXAAVCThing@@ABVCHitParameters@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008F5D40, 180 bytes, __fastcall, plain `ret`. Speed TU, no EH frame (the NHitLocationCodelets bodies; landed
//   siblings HLCAutoKill 0x008F5CF0 / HLCTrapDeactivate 0x008F5D00 / HLCDragon 0x008F5E00).
// Name: Ego_r.pdb / FableWin.pdb ?HLCStrawDummy@NHitLocationCodelets@@YIXAAVCThing@@ABVCHitParameters@@@Z.
// Callees: CThing::GetTC(TCI_ANIMATING_OBJECT = 131, &anim) expanded as HLCDragon's (FABLE_RETAIL_CTHING_GETTC_EXPANDED: the UsingComponents bit test, which
//   skips the whole body when clear, the out-of-line CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound 0x0040F020, the end-or-greater choice);
//   CCharString::CCharString(const char*, -1) 0x0099EBF0, operator=(const char*) 0x0099EFE0, ~CCharString 0x0099EAE0; CHitParameters::IsHitNegated (+0x27,
//   inline), ?IsMeleeStrike@CHitParameters@@QBE_NXZ 0x00868860, GetPWeapon (+0x58) / GetPThingHitting (+0x50) through
//   CBaseIntelligentPointer::GetPItem 0x00A01B50; ?PlayAnimation@CTCAnimatingObject@@QAEXABVCCharString@@J_N@Z 0x007F90B0.
// Strings: "GET_HIT" 0x01268414, "GET_HIT_SPIN" 0x01288BD4, "WOBBLE" 0x01288BCC (pooled literals).
// Static: 0x013BAFF0 (zero-initialised, read and written only here: the two references 0x008F5DCD / 0x008F5DDD) is pre-incremented and passed as
//   PlayAnimation's priority. No PDB name set or other source names it: descriptive name s_hit_animation_priority, a function-local static (TABLE_CHANGES add).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCANIMATINGOBJECT_PLAYANIMATION_NAME
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCAnimatingObject.h"
#include "engine/CHitParameters.h"

namespace NHitLocationCodelets {
void __fastcall HLCStrawDummy(CThing& thing, const CHitParameters& hit_parameters)
{
    static long s_hit_animation_priority = 0;
    CTCAnimatingObject* animating_object;
    if (thing.GetTC(TCI_ANIMATING_OBJECT, &animating_object)) {
        CCharString animation("GET_HIT");
        if (hit_parameters.IsHitNegated()) {
            animation = "WOBBLE";
        } else if (hit_parameters.IsMeleeStrike()) {
            CThing* weapon = hit_parameters.GetPWeapon();
            if (weapon && weapon != hit_parameters.GetPThingHitting())
                animation = "GET_HIT_SPIN";
            else
                animation = "WOBBLE";
        }
        animating_object->PlayAnimation(animation, ++s_hit_animation_priority, false);
    }
}
}