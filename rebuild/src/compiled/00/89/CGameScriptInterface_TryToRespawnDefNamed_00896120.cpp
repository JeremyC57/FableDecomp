// CGameScriptInterface::TryToRespawnDefNamed(const CScriptThing& village, const CCharString& def_name, const C3DVector& position) const -- asks the village component of the script thing to respawn the named def; the script thing of the respawned creature, else an empty script thing
// Leaf: ?TryToRespawnDefNamed@CGameScriptInterface@@UBE?AVCScriptThing@@ABV2@ABVCCharString@@ABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00896120, length 143 bytes.
// Callees: CScriptThing::GetPThing (virtual slot 11, +0x2c), CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound 0x0040F020 (inside the inline CThing::GetTC),
//   CTCVillage::TryToRespawnDefNamed 0x0065B349, CThing::GetScriptThing 0x004C7E50 (into the hidden result), CBaseClass::CBaseClass 0x0099A2D0 and the
//   CScriptThing class table 0x01238C8C (the inline default constructor of the empty script thing).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_TCI
#define FABLE_RETAIL_CTCVILLAGE_TRYTORESPAWNDEFNAMED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#include "engine/CGameScriptInterface.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/ThingAlive.h"
#include "engine/CTCVillage.h"
inline CScriptThing::CScriptThing() { }

CScriptThing CGameScriptInterface::TryToRespawnDefNamed(const CScriptThing& village, const CCharString& def_name, const C3DVector& position) const
{
    CThing* thing = village.GetPThing();
    if (IS_THING_ALIVE(thing)) {
        CTCVillage* village_tc;
        if (thing->GetTC(&village_tc)) {
            CThing* creature = village_tc->TryToRespawnDefNamed(def_name, position);
            if (creature)
                return creature->GetScriptThing();
        }
    }
    return CScriptThing();
}
