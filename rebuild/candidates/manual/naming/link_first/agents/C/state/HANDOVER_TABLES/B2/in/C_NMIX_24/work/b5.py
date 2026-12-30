from b3 import *
import re
SD='''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTHINGBUILDING_PEEKSIMDEF
#define FABLE_RETAIL_CSIMBUILDINGDEF
'''
if __name__=="__main__": pass
t=rd('007f50b0'); a=t.index('#include "fable_compiler.h"'); h=t[:a]
h=h.replace('''// CTCVillage::VillageBuildings (list<CIntelligentPointer<CThingBuilding> >, one sentinel pointer) +0x28; building def value +0x44.
// Shape: the village comes from an inline accessor returning an unset local on the absent path (retail reads the dead frame word); the def
// pointer is a by-value result whose dtor (`if (Object) { Object->ReleaseTemporary(); Object = 0; }`, DecRef/GetRefCount on the ref-count
// base at +4) merges with the `if (def.Object)` test; the GetPItem call sits between the hidden-pointer push and the call.
''','''// CTCVillage::VillageBuildings +0x28; CSimBuildingDef::LiveSpaces +0x44.
// Shape: the village comes from GetTC, whose out word is unset when the component is absent (retail reads the dead frame word).
// Classes: the shared headers; CTCSoundAtmosphere and CTCSoundAtmosphereVillage have none.
''')
assert 'Classes: the shared' in h
h=re.sub(r'// Plan phase 2 \(2026-11-04\), CVectorMap[^\n]*\n','',h).replace('0x0082D2D0 (returns the building\'s CDefPointer by value through the hidden pointer; manifest "CThingBuilding::PeekPMaterial"), the def\'s','::PeekPSimDefinition 0x0082D2D0 (returns the CDefPointer by value through the hidden pointer), the def\'s')
wr('007f50b0',h+SD.replace('#define FABLE_RETAIL_CTHINGPHYS','#define FABLE_RETAIL_CTCVILLAGE\n#define FABLE_RETAIL_CTCVILLAGE_TCI\n#define FABLE_RETAIL_CTCVILLAGE_PEEKVILLAGEBUILDINGS\n#define FABLE_RETAIL_STLP_LIST\n#define FABLE_RETAIL_CTHINGPHYS')+'''#include "fable_compiler.h"
#include "engine/CThing.h"
#include "engine/CTCVillage.h"
#include "engine/CSimBuildingDef.h"
#include "engine/CThingBuilding.h"
class CSoundAtmospheresDef;
class CTCSoundAtmosphere : public CTCBase { public:          // Ego_r.pdb
    virtual void OnInitialActivate();                        // slot 6, 0x007F53A0
    float TimeUntilNextUpdate;                               // +0x0c
    CDefPointer<const CSoundAtmospheresDef> PDef;            // +0x10
};
class CTCSoundAtmosphereVillage : public CTCSoundAtmosphere { public:
    virtual void OnInitialActivate();                        // slot 6, 0x007F50B0
    long NumLivingSpaces;                                    // +0x14
    long NumVillageMembers;                                  // +0x18
};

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
}''')
AI='''#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
'''
if __name__=="__main__": pass
t=rd('0090c2d0'); a=t.index('#include "fable_compiler.h"'); h=t[:a]
h=re.sub(r'// Plan phase 2[^\n]*\n','',h); i=h.index('// Naming wave 18'); j=h.index('// Retail:'); h=h[:i]+h[j:]
i=h.index('// Layout: no engine header'); h=h[:i]+'''// Classes: the shared headers. The player's component 0x75 is CTCVolumeContainmentTracker (the thing he is inside), 0xBD CTCTrespassable, 0xD5 CTCBuyableHouse.
'''
h=h.replace('0xBD the\n// shop sign, 0xD5 on the building','0xBD and\n// 0xD5 on the building').replace(' (twice; manifest "IS_THING_ALIVE" is wrong)',' (twice)').replace('\n// (twice; manifest "IS_THING_ALIVE" is wrong)','\n// (twice)')
wr('0090c2d0',h+SD+AI+'''#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVOLUMECONTAINMENTTRACKER_UPDATE
#define FABLE_RETAIL_CTCTRESPASSABLE
#define FABLE_RETAIL_CTCBUYABLEHOUSE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_PEEKMYPLAYER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SMART_POINTER_ACCESSORS
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_STLP_LIST
#include "fable_compiler.h"
#include "engine/CSimBuildingDef.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBuilding.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCVillage.h"
#include "engine/CTCVillageMember.h"
#include "engine/CTCVolumeContainmentTracker.h"
#include "engine/CTCTrespassable.h"
#include "engine/CTCBuyableHouse.h"
#include "engine/CPlayer.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_MinionGuardFollowPlayer.h"

inline bool IS_THING_ALIVE(const CThing* thing)
{
    if (thing && !thing->IsDead())
        return true;
    return false;
}

bool CAIStateGroup_MinionGuardFollowPlayer::IsStillValidInternal(bool) const
{
    const CThingPlayerCreature* player = CMainGameComponent::Get()->PeekWorld().PeekMyPlayer()->GetPControlledCreature();
    if (player && !player->IsDead()) {
        const CTCVolumeContainmentTracker* inside;
        if (player->PeekTC(TCI_VOLUME_CONTAINMENT_TRACKER, &inside) && IS_THING_ALIVE(inside->GetPThingInside())) {
            const CThingBuilding* building = static_cast<const CThingBuilding*>(inside->GetPThingInside());
            CTCVillageMember* member;
            if (building->GetType() == CThingBuilding::StatGetType() && GetCreature().GetTC(&member) && member->GetPVillage()) {
                return true;
            }
        }
    }
    return false;
}''')
