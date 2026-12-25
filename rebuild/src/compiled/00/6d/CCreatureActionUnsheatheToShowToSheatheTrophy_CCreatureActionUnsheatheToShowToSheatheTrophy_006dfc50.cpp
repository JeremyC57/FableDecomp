// CCreatureAction_UnsheatheToShowToSheatheTrophy::CCreatureAction_UnsheatheToShowToSheatheTrophy(const CCreatureAction_UnsheatheToShowToSheatheTrophy&) -- copy constructor: base CCreatureAction_UnsheatheItemFromInventory(other), own vtable (0x0125F8D4), the animation name at +0xb8 copied, the CIntelligentPointer at +0xbc copied through GetPItem/SetPItem
// Leaf: ??0CCreatureAction_UnsheatheToShowToSheatheTrophy@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006DFC50, length 85 bytes.
// Callees: CCreatureAction_UnsheatheItemFromInventory::CCreatureAction_UnsheatheItemFromInventory(const CCreatureAction_UnsheatheItemFromInventory&) @ 0x006A0E80,
// CCharString::CCharString(const CCharString&) @ 0x0099EC30, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 (then the
// CIntelligentPointer vtable 0x01238C6C), CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CBaseIntelligentPointer::SetPItem @ 0x00A01B90.
// Shape: the landed 30-body copy-constructor family (0x008C9790): the source rides in ebx, the pointer member's user copy
// constructor (`CBaseIntelligentPointer() { SetPItem(other.GetPItem()); }`) is inlined after the string copy. `ret 4`.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTION_UNSHEATHE_COPYCTOR
#define FABLE_RETAIL_CCREATUREACTION_UNSHEATHETOSHOWTOSHEATHETROPHY_IMPLICIT_DTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_UnsheatheToShowToSheatheTrophy.h"
CCreatureAction_UnsheatheToShowToSheatheTrophy::CCreatureAction_UnsheatheToShowToSheatheTrophy(const CCreatureAction_UnsheatheToShowToSheatheTrophy& other)
    : CCreatureAction_UnsheatheItemFromInventory(other)
    , ShowAnimName(other.ShowAnimName)
    , Trophy(other.Trophy)
{
}

namespace {
void ReferenceDestructor(CCreatureAction_UnsheatheToShowToSheatheTrophy& action) { action.CCreatureAction_UnsheatheToShowToSheatheTrophy::~CCreatureAction_UnsheatheToShowToSheatheTrophy(); }   // unused: with it the compiler expands the implicit destructor in the deleting destructor, as Fable.exe has it
}
