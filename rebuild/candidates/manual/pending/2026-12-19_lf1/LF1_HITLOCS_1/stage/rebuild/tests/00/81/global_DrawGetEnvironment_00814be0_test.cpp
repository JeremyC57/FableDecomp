#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_HITLOCATIONS_BOUND
#define FABLE_RETAIL_HITLOCATIONS_ACTIVATE_PASS30
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "rebuild_abi.h"
#include "engine/CThing.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CThingBaseDef.h"
#include "engine/CHitLocationsDef.h"
#include "engine/CArmourDef.h"
#include "engine/CTCHitLocations.h"
#include <cstdio>
#include <cstring>

int main()
{
    union { unsigned long alignment; unsigned char bytes[sizeof(CTCHitLocations)]; } storage;
    unsigned long locations[32];
    for (unsigned i = 0; i <= 32; ++i) {
        std::memset(storage.bytes, 0xa5, sizeof(storage.bytes));
        NHitLocations::CHitLocation* expected = i == 32 ? 0 : reinterpret_cast<NHitLocations::CHitLocation*>(&locations[i]);
        std::memcpy(storage.bytes + 0x18, &expected, sizeof(expected));
        CTCHitLocations* component = reinterpret_cast<CTCHitLocations*>(storage.bytes);
        if (component->GetPDefaultHitLocation() != expected) { std::puts("AUTO_TINY_00814be0_TEST FAIL"); return 1; }
    }
    std::puts("AUTO_TINY_00814be0_TEST PASS");
    return 0;
}
