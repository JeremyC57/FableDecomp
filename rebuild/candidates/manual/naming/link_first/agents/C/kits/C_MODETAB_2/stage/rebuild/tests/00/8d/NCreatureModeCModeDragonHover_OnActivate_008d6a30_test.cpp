// NCreatureMode::CModeDragonHover::OnActivate (0x008D6A30): the stand mode's OnActivate runs once, then the mode's creature (+0x04) is made no target of epic spells
#include <cstdio>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_DRAINED
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#define FABLE_RETAIL_JACKDRAGON_HOVER_PASS27
#define FABLE_RETAIL_NCREATUREMODE_CMODEDRAGONHOVER_VIRTUALS
#define FABLE_RETAIL_CTCWILLRESPONSE_EPICSPELLABLE_SET
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/NCreatureMode_CModeDragonHover.h"
#include "engine/CTCWillResponse.h"

static int g_h1 = 0, g_h2 = 0; static char g_flag = 9; static void* g_mode = 0; static CThing* g_thing = 0;
void CModeStandBase::OnActivate() { g_h1++; g_mode = this; }
void __fastcall CTCWillResponse::SetThingIsEpicSpellable(CThing* thing, bool flag) { g_h2 += g_h1; g_flag = flag; g_thing = thing; }
int main()
{
    static unsigned char creature[0x400];
    static void* mode[0x100];
    mode[1] = creature;
    ((NCreatureMode::CModeDragonHover*)mode)->NCreatureMode::CModeDragonHover::OnActivate();
    if (g_h1 != 1 || g_h2 != 1) { std::printf("BAD_CALL\n"); return 1; }
    if (g_flag != 0) { std::printf("BAD_FLAG\n"); return 1; }
    if (g_mode != (void*)mode || g_thing != (CThing*)(void*)creature) { std::printf("BAD_THIS\n"); return 1; }
    std::printf("DESTVALV_008d6a30_OK\n"); return 0;
}
