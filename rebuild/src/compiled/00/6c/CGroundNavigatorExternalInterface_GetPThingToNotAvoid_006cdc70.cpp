// CGroundNavigatorExternalInterface::GetPThingToNotAvoid() const -- the word at +0x20 of the record (+0x0c) of the navigation component of the thing the creature's navigation component (kind 7) is told not to avoid; 0 when there is no such thing or it has no navigation component
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006CDC70, length 135 bytes (padded to 144).
// PLAN7 Q1 (2026-12-18): the body now reads the creature's navigation component through CThing::PeekTC / GetTC (FABLE_RETAIL_CTHING_GETTC_EXPANDED)
// and the CTCCreatureNavigation accessors (engine/CTCCreatureNavigation.h, opt-in FABLE_RETAIL_CTCCREATURENAVIGATION_ACCESSORS) in place of the
// row-local creature / component-map / navigation models; the self takes its RTTI-slot PDB spelling (engine/CGroundNavigatorExternalInterface.h,
// FABLE_RETAIL_CGROUNDNAVIGATOREXTERNALINTERFACE_VIRTUAL_MODEL). Kit Q1_GNE_1 proves it against HEAD.
// Leaf: ?GetPThingToNotAvoid@CGroundNavigatorExternalInterface@@UBEPBVCSteeringAgent@@XZ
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
#define FABLE_RETAIL_GROUP_ACTION_NAVIGATION
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CNAVIGATORBASE
#define FABLE_RETAIL_CTCCREATURENAVIGATION_FRAMEUPDATE
#define FABLE_RETAIL_CTCCREATURENAVIGATION_ACCESSORS
#define FABLE_RETAIL_CGROUNDNAVIGATOREXTERNALINTERFACE_VIRTUAL_MODEL
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CNavigatorBase.h"
#include "engine/CTCCreatureNavigation.h"
#include "engine/CGroundNavigatorExternalInterface.h"
const CSteeringAgent* CGroundNavigatorExternalInterface::GetPThingToNotAvoid() const
{
    const CTCCreatureNavigation* navigation;
    Creature->PeekTC(TCI_NAVIGATION, &navigation);
    const CThing* other = navigation->GetPThingToNotAvoid();
    const CTCCreatureNavigation* other_navigation = 0;
    if (other)
        other->PeekTC(TCI_NAVIGATION, &other_navigation);
    if (!other_navigation)
        return 0;
    return other_navigation->GetSteeringAgent();
}
