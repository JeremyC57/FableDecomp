// CGameScriptThing::InitFromThing(const CThing&) (private) -- bind a thing and copy its script name, unique id, script data, initial position, position and facing
// Leaf: ?InitFromThing@CGameScriptThing@@AAEXABVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CFFE0, length 293 bytes.
// Callees: CBaseIntelligentPointer constructor 0x00A01B10 / SetPItem 0x00A01B90 / GetPItem 0x00A01B50 / destructor 0x00A01C10, CCharString::operator= 0x0099EFB0,
//          CTCPhysicsBase::GetFacingAngleXY (vtable 0x0125D2C4 slot 63, 0x006B1230).
// The home position is taken from the creature's InitialPos (+0xE8) only while HomePos is still zero; a thing of type 1 is a creature.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_TCDRIVER
#define FABLE_RETAIL_CTHING_GETTCDRIVER
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CTCDPHYSICALOBSTRUCTION_CREATE
#define FABLE_RETAIL_CTCDPHYSICALOBSTRUCTION_IGNORE_VECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CGAMESCRIPTTHING
#define FABLE_RETAIL_CGAMESCRIPTTHING_VIRTUALS
#define FABLE_RETAIL_CGAMESCRIPTTHING_INITFROMTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETSCRIPTNAME
#define FABLE_RETAIL_CTHING_GETSCRIPTDATA
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_PEEKINITIALPOS
#define FABLE_RETAIL_C3DVECTOR_NONZERO_SQUARED_XYZ
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CGameScriptThing.h"

void CGameScriptThing::InitFromThing(const CThing& thing)
{
    PThing = CIntelligentPointer<CThing>(const_cast<CThing*>(&thing));
    Name = PThing->GetScriptName();
    ThingUID = PThing->GetUniqueID();
    DataString = PThing->GetScriptData();
    if (!HomePos.IsNonZero() && PThing->GetType() == 1)
        HomePos = static_cast<CThingCreatureBase*>(PThing.Get())->PeekInitialPos();
    if (PThing->GetPhysicsTC()) {
        Pos = PThing->GetPhysicsTC()->GetPosition();
        AngleXY = PThing->GetPhysicsTC()->GetFacingAngleXY();
    }
}
