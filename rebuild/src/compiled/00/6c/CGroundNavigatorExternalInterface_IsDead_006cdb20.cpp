// CGroundNavigatorExternalInterface::IsDead() const -- true when there is no creature or its dead bit (+0x91 bit 0) is set
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006CDB20, length 48 bytes.
// PLAN7 Q1 (2026-12-18): the body now tests the creature through engine/CThingCreatureBase.h (CThing::IsDead, the Dead bit at +0x91) in place
// of the row-local creature model and IsAlive helper (the `unsigned char` local keeps retail's materialised alive byte); the self takes its
// RTTI-slot PDB spelling (engine/CGroundNavigatorExternalInterface.h, FABLE_RETAIL_CGROUNDNAVIGATOREXTERNALINTERFACE_VIRTUAL_MODEL). Kit Q1_GNE_1
// proves it against HEAD.
// Leaf: ?IsDead@CGroundNavigatorExternalInterface@@UBE_NXZ
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCCREATURENAVIGATION
#define FABLE_RETAIL_CTCCREATURENAVIGATION_FRAMEUPDATE
#define FABLE_RETAIL_CTCCREATURENAVIGATION_ACCESSORS
#define FABLE_RETAIL_CGROUNDNAVIGATOREXTERNALINTERFACE_VIRTUAL_MODEL
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCCreatureNavigation.h"
#include "engine/CGroundNavigatorExternalInterface.h"
bool CGroundNavigatorExternalInterface::IsDead() const
{
    unsigned char alive = Creature != 0 && !Creature->IsDead();
    return !alive;
}
