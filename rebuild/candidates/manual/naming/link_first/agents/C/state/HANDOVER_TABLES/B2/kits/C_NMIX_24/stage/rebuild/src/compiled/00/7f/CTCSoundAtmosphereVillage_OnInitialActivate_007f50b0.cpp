// CTCSoundAtmosphereVillage::OnInitialActivate() -- the sound-atmosphere activation, then count the village's living spaces by summing the def value of every village building
// Leaf: ?OnInitialActivate@CTCSoundAtmosphereVillage@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007F50B0, length 156 bytes (padded row 160); CTCSoundAtmosphereVillage vtable 0x0124111C
// slot 6 (CTCBase::OnInitialActivate). Name: Ego_r.pdb and FableWin.pdb ?OnInitialActivate@CTCSoundAtmosphereVillage@@UAEXXZ.
// Callees: CTCSoundAtmosphere::OnInitialActivate @ 0x007F53A0 (base vtable 0x01271DFC slot 6; GetSubDef into PDef +0x10; manifest label
// "CTCInventoryAbilities::AddLearnedExpression" is a byte twin), CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound @ 0x0040F020 (inlined
// lookup of the village component, interface 0x22 = bit 2 of CThing+0x24), CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CThingBuilding
// ::PeekPSimDefinition 0x0082D2D0 (returns the CDefPointer by value through the hidden pointer), the def's
// virtual slot 1 (destroy).
// Layout: Ego_r.pdb CTCSoundAtmosphereVillage (0x1C): TimeUntilNextUpdate +0x0C, PDef +0x10, NumLivingSpaces +0x14, NumVillageMembers +0x18.
// CTCVillage::VillageBuildings +0x28; CSimBuildingDef::LiveSpaces +0x44.
// Shape: the village comes from GetTC, whose out word is unset when the component is absent (retail reads the dead frame word).
// Classes: the shared headers.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_TCI
#define FABLE_RETAIL_CTCVILLAGE_PEEKVILLAGEBUILDINGS
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTHINGBUILDING_PEEKSIMDEF
#define FABLE_RETAIL_CSIMBUILDINGDEF
#include "fable_compiler.h"
#include "engine/CThing.h"
#include "engine/CTCVillage.h"
#include "engine/CSimBuildingDef.h"
#include "engine/CThingBuilding.h"
#include "engine/CTCSoundAtmosphere.h"

void CTCSoundAtmosphereVillage::OnInitialActivate()
{
    CTCSoundAtmosphere::OnInitialActivate();
    CTCVillage* village;
    ParentThing->GetTC(&village);
    NumLivingSpaces = 0;
    const std::list<CIntelligentPointer<CThingBuilding> >& buildings = village->PeekVillageBuildings();
    for (std::list<CIntelligentPointer<CThingBuilding> >::const_iterator it = buildings.begin(); it != buildings.end(); ++it) {
        CDefPointer<const CSimBuildingDef> def = (*it)->PeekPSimDefinition();
        if (def.Get())
            NumLivingSpaces += def->LiveSpaces;
    }
}
