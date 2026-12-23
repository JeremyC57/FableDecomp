// CGameScriptInterface::SetDeadCreaturesAndExperienceOrbsAndDropBagsAsHidden(bool hidden) const -- collect the dead creatures, the experience-orb things (TC 0x69), the chest-reward and small gold-bag objects (by def name) and the TC 0xCC objects into one list and set each live one's drawable flag to !hidden
// Leaf: ?SetDeadCreaturesAndExperienceOrbsAndDropBagsAsHidden@CGameScriptInterface@@UBEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00894EC0, 335 bytes, `ret 4`.
// Identity: Ego_r.pdb / FableWin.pdb ?SetDeadCreaturesAndExperienceOrbsAndDropBagsAsHidden@CGameScriptInterface@@UBEX_N@Z
//   (engine/CGameScriptInterface.h declares the slot).
// Callees: malloc 0x00BFEA0E / free 0x00BFEA14 (STLport list sentinel and nodes); the CThingSearchTools::GetAllThings<T,
//   list<CThing*>, F> instantiations on World->PThingSearchTools (+0x20), named from the Ego_r/FableWin name sets (the only
//   list<CThing*> instantiations with these filters): <CThingDeadCreature, CThingFilter_None> 0x008AC5D0, <CThing,
//   CThingFilter_HasTC> 0x004ACD70 (already bound with that spelling in reloc_bindings.tsv), <CThingObject,
//   CThingFilter_HasDefName> 0x008AC660 (twice), <CThingObject, CThingFilter_HasTC> 0x008AC700 (the manifest's
//   "GetAllThings<CThingAICreature/CThingMarker, vector, ...>" labels are propagated); CCharString(const char*, long)
//   0x0099EBF0 / copy 0x0099EC30 / ~ 0x0099EAE0; CThing::SetAsDrawable(bool) slot 28 (+0x70, FableWin.pdb
//   ?SetAsDrawable@CThing@@UAEX_N@Z, as the landed for_each 0x0071B700).
// Strings: "OBJECT_CHEST_REWARD_ON_DEATH" 0x012694D4, "OBJECT_GOLDBAG_SMALL_WITH_COINS" 0x0125D760 (def names: HasDefName).
// Layout: CThing Dead = bit 0 of +0x91 (Ego_r.pdb +0xA1; IsDead() is the PDB's QBE accessor); filters per Ego_r.pdb
//   (CThingFilter_HasTC {ETCInterfaceType Type}, CThingFilter_HasDefName {CCharString Name}); engine/CThing.h is quarantined, so
//   CThing is a local model with its slot 28; CThingSearchTools uses the Layout include pattern (the header has no members
//   for the template).
// Shape: an STLport list (sentinel node malloc'ed in the ctor, nodes freed in clear()); the empty CThingFilter_None is a named
//   local VC7.1 homes in the dead `hidden` slot; each def-name filter is copy-built from a scoped named CCharString.
//   What matched (chunk 638's lever): the same-TU stand-ins of the search template take the HasTC filter's ADDRESS, so the
//   0x69 / 0xCC type stores sit between the lea of &filter and its push as in retail; the old stand-ins read filter.Type by
//   value and VC7.1 sank the store below the push. The empty None filter's stand-in does not take its address (the real
//   template's filter call reads nothing), which keeps it homed in the dead `hidden` slot.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGOBJECT
#define FABLE_RETAIL_CTHINGOBJECT_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGDEADCREATURE
#define FABLE_RETAIL_CTHINGDEADCREATURE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CWORLD
#include "fable_compiler.h"
#include "engine/CBaseClass.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingDeadCreature.h"
#include "engine/CThingObject.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_None.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CThingFilter_HasDefName.h"
#include "engine/CWorld.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"

void CGameScriptInterface::SetDeadCreaturesAndExperienceOrbsAndDropBagsAsHidden(bool hidden) const
{
    std::list<CThing*> things;
    CThingFilter_None all;
    World->PThingSearchTools_ptr->GetAllThings<CThingDeadCreature>(all, things);
    World->PThingSearchTools_ptr->GetAllThings<CThing>(CThingFilter_HasTC((ETCInterfaceType)0x69), things);
    {
        CCharString name("OBJECT_CHEST_REWARD_ON_DEATH");
        World->PThingSearchTools_ptr->GetAllThings<CThingObject>(CThingFilter_HasDefName(name), things);
    }
    {
        CCharString name("OBJECT_GOLDBAG_SMALL_WITH_COINS");
        World->PThingSearchTools_ptr->GetAllThings<CThingObject>(CThingFilter_HasDefName(name), things);
    }
    World->PThingSearchTools_ptr->GetAllThings<CThingObject>(CThingFilter_HasTC((ETCInterfaceType)0xcc), things);
    for (std::list<CThing*>::iterator it = things.begin(); it != things.end(); ++it) {
        CThing* thing = *it;
        if (thing && !thing->IsDead())
            thing->SetAsDrawable(!hidden);
    }
}