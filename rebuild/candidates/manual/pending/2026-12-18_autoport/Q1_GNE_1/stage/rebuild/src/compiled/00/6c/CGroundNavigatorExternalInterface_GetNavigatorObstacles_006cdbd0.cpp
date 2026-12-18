// CGroundNavigatorExternalInterface::GetNavigatorObstacles() const -- the obstacle record (+0x40) of the creature's navigation component (kind 7); the component pointer is left uninitialised (the dead key slot) when the creature has none
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006CDBD0, length 80 bytes.
// PLAN7 Q1 (2026-12-18): the body now reads the creature's navigation component through CThing::PeekTC / GetTC (FABLE_RETAIL_CTHING_GETTC_EXPANDED)
// and the CTCCreatureNavigation accessors (engine/CTCCreatureNavigation.h, opt-in FABLE_RETAIL_CTCCREATURENAVIGATION_ACCESSORS) in place of the
// row-local creature / component-map / navigation models; the self takes its RTTI-slot PDB spelling (engine/CGroundNavigatorExternalInterface.h,
// FABLE_RETAIL_CGROUNDNAVIGATOREXTERNALINTERFACE_VIRTUAL_MODEL). Kit Q1_GNE_1 proves it against HEAD.
// Leaf: ?GetNavigatorObstacles@CGroundNavigatorExternalInterface@@UBEABV?$vector@PBVCSteeringAgent@@V?$allocator@PBVCSteeringAgent@@@std@@@std@@XZ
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
const std::vector<const CSteeringAgent*>& CGroundNavigatorExternalInterface::GetNavigatorObstacles() const
{
    const CTCCreatureNavigation* navigation;
    Creature->PeekTC(TCI_NAVIGATION, &navigation);
    return navigation->GetAgents();
}
