from b3 import *
t=rd('0065f056'); a=t.index('#include "fable_compiler.h"'); 
wr('0065f056',t[:a].replace('// Shape: the vector helpers are __forceinline (the TU is /Os); the def pointer','// Classes: the shared headers; CNearestBuildingWithProperty has none.\n// Shape: the def pointer')+'''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTHINGBUILDING_PEEKSIMDEF
#define FABLE_RETAIL_CSIMBUILDINGDEF
#include "fable_compiler.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CSimBuildingDef.h"
#include "engine/CThingBuilding.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
class CNearestBuildingWithProperty { public:
    unsigned long   BuildingProperty;              // +0x00 ESimBuildingProperty
    C3DVector       Pos;                           // +0x04
    CThingBuilding* NearestBuilding;               // +0x10
    float           BestDistanceSquared;           // +0x14
    void operator()(const CIntelligentPointer<CThingBuilding>& thing);
};

void CNearestBuildingWithProperty::operator()(const CIntelligentPointer<CThingBuilding>& thing)
{
    CDefPointer<const CSimBuildingDef> def = thing->PeekPSimDefinition();
    if (def.Get()) {
        if (def->Property & BuildingProperty) {
            float distanceSquared = (thing->GetPos() - Pos).GetSquaredMagnitude();
            if (NearestBuilding == 0 || distanceSquared < BestDistanceSquared) {
                NearestBuilding = thing.Get();
                BestDistanceSquared = distanceSquared;
            }
        }
    }
}''')
