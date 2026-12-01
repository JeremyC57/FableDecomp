// CTCUnholyPower scalar deleting destructor -- run ~CTCUnholyPower, free the object when bit 0 of the flags is set, return it
// Leaf: ?CTCUnholyPower_scalar_deleting_destructor@@YIPAXPAVCTCUnholyPower@@HI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00798310 (thiscall, flags on the stack, `ret 4`; modelled as a __fastcall free function with
//   the unused edx slot: the same register / stack shape). The compiler's ??_G / ??_E body; the self stays this free stand-in
//   (a hand-written deleting destructor cannot carry the compiler's name).
// Callee: CTCUnholyPower::~CTCUnholyPower() @ 0x00794AC0 (Ego_r.pdb / FableWin.pdb ??1CTCUnholyPower@@UAE@XZ, public virtual), called
//   non-virtually (qualified); operator delete(void*).
// wfn2 WN2A (2026-12-01): the destructor callee moved off the free stand-in ?CTCUnholyPower_dtor@@YIXPAVCTCUnholyPower@@@Z onto the
//   shared engine/CTCUnholyPower.h (opt-ins as the landed 0x00798180 HasFrameUpdate) and its PDB destructor.
// Header: engine/CTCUnholyPower.h (opt-ins as in the landed row CTCUnholyPower_HasFrameUpdate_00798180.cpp).
#define FABLE_RETAIL_CTCUNHOLYPOWER_CANCELFORCUTSCENE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_ADDANDCOPYTC
#define FABLE_RETAIL_CTHING_GETTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_FINISHACTION
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCSPECIALABILITIES_FULL
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_ENVIRONMENT
#define FABLE_RETAIL_CENVIRONMENT
#define FABLE_RETAIL_CENVIRONMENT_DEFAULTTHEME
#define FABLE_RETAIL_CTCSOUNDPLAYER
#include "engine/CThingCreatureBase.h"
#include "engine/CTCUnholyPower.h"
#include "engine/CTCSpecialAbilities.h"
#include "engine/CWorld.h"
#include "engine/CEnvironment.h"
#include "engine/ThingAlive.h"

void operator delete(void*);

void* __fastcall CTCUnholyPower_scalar_deleting_destructor(CTCUnholyPower* power, int edx_unused, unsigned int flags)
{
    power->CTCUnholyPower::~CTCUnholyPower();
    if (flags & 1)
        operator delete(power);
    return power;
}
