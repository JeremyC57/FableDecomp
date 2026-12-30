// Leaf: ?InitialiseToggleTorchTypes@CTCVillage@@AAEXAAVCThingObject@@@Z
// CTCVillage::InitialiseToggleTorchTypes(CThingObject&) -- if the object has a light component (type 0x27), toggles that light's active state
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00659295, length 77 bytes (PDB `?InitialiseToggleTorchTypes@CTCVillage@@AAEXAAVCThingObject@@@Z`).
// Frame-pointer size TU (`push ebp ; mov ebp,esp` with no locals, the lookup key homed in the dead argument slot
// `[ebp+8]`): `optimize("s",on)`.
// Callees: std::bitset<>::test(size_t) const @ 0x00410DE0 (the object's interface bitset at +0x20), CVectorMap<
// ETCInterfaceType, CTCBase*>::LowerBound @ 0x0040F020 (the map at +0x44), CTCLight::SetActive(bool) @ 0x006412B0.
// Shape: CThing::GetTC (engine/CThing.h) is expanded: the out-of-line bitset call, then the lookup in the map
// (end or larger key -> end entry). `!light->IsActive()` is `cmp byte ptr [ecx+1Ch],0 ; sete al ; push eax`. `this` is unused.
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER
#define FABLE_RETAIL_TRADE_COMPONENT_QUERY_PASS33
#define FABLE_RETAIL_CTHING_COMPONENT_QUERY_PASS27
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTCLIGHT_ACTIVE_PASS27
#define FABLE_RETAIL_CLIGHTDEF
#define FABLE_RETAIL_CTCVILLAGE_TOGGLETORCHTYPES
#include "fable_string.h"
#include "engine/CRGBColour.h"
#include "engine/CThing.h"
#include "engine/CThingObject.h"
#include "engine/CTCLight.h"
#include "engine/CTCVillage.h"
#ifdef _MSC_VER
#pragma optimize("s", on)   // below the includes: header switches end with optimize("", on)
#endif

void CTCVillage::InitialiseToggleTorchTypes(CThingObject& object)
{
    CTCLight* light;
    if (object.GetTC(&light))
        light->SetActive(!light->IsActive());
}
