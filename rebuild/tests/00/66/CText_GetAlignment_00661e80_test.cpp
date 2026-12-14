// Local model: retail CText holds Value.PStringData at +0x15c (STLport 4.6 layout, engine/CText.h), so the
// flag byte this function tests at +0x15c is not a CText member; the class attribution is suspect
// (flagged in the layout pass). Only the byte at +0x15c is modelled.
//
// Test taken from the Codex pass 33 unit rows/007e0f20/respell/00661e80: the landed test does not link or pass against the respelt object. The comments above are the landed test's.
#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_HEARING
#define FABLE_RETAIL_CTCPERCEIVETHING_SMELL
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_CTCCOMBAT_ISINMELEE
#define FABLE_RETAIL_CCOMBATABILITY
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_LINEOFSIGHT
#define FABLE_RETAIL_STEALTH_DRAW
#define FABLE_RETAIL_CTCSTEALTH_STATTYPE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_PERCEIVERS
#define FABLE_RETAIL_CTHINGFILTER_ISINFOV_CTOR
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_FILTER_BIND3_FUNCTION
#define FABLE_RETAIL_C2DBOXI_CTORS
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREABODY
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_CTCMAPWHO_STATTYPE
#include "engine/CTCPerceiveThing.h"
#include "engine/CPerceivedThingDef.h"
#include "engine/CTCStealth.h"
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCCombat.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CPhysicsMeshObject.h"
#include "engine/CMeshIntersectionData.h"
#include "engine/CThingFilter_IsInFOV.h"
#include "engine/CThingFilter_IsNot.h"
#include "engine/CThingFilter_HasPhysicsMesh.h"
#include "engine/CThingFilter_RadiusIntersectsInfiniteLine.h"
#include "engine/CFilter_Bind3.h"
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingSearchTools.h"
#include "engine/CWorldMap.h"
#include "engine/CWorld.h"
#include "engine/CPlayerGui.h"
#include "engine/C2DBoxI.h"

#include <stdio.h>
#include <assert.h>
#include <string.h>
int main() {
    unsigned cases=0;
    unsigned long storage[sizeof(CThingCreatureBase)/4+1];
    CThingCreatureBase& creature=*reinterpret_cast<CThingCreatureBase*>(storage);
    for(unsigned f=0;f<256;++f)
    for(unsigned neighbor=0;neighbor<256;neighbor+=3) {
        memset(storage,0xa5,sizeof(storage));
        reinterpret_cast<unsigned char*>(storage)[0x15c]=(unsigned char)f;
        reinterpret_cast<unsigned char*>(storage)[0x15d]=(unsigned char)neighbor;
        assert(creature.IsInMelee()==((f&12)!=0));
        assert(reinterpret_cast<unsigned char*>(storage)[0x15c]==f);
        assert(reinterpret_cast<unsigned char*>(storage)[0x15d]==neighbor);
        ++cases;
    }
    printf("00661e80_TEST PASS %u attacker, attacked and neighboring flag masks\n",cases);
    return 0;
}
