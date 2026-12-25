// CThingCreatureBase::GetStunnedParticleIndex (0x00662020): the value is read from the creature def (creature +0xE0, def +0xFC)
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREDEF_MEMBERS
#define FABLE_RETAIL_CTHINGCREATUREBASE_GETSTUNNEDPARTICLEINDEX
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CThing.h"
#include "engine/CDefPointer.h"
#include "stlport/fable_containers.h"
#include "engine/EMovementType.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingCreatureDef.h"

int main()
{
    static unsigned char creature[0x400];
    static unsigned char def[0x400];
    memset(creature, 0, sizeof(creature));
    memset(def, 0, sizeof(def));
    *(void**)(creature + 0xE0) = def;
    const CThingCreatureBase* self = (const CThingCreatureBase*)creature;

    *(unsigned long*)(def + 0xFC) = 0x89ABCDEFu;
    if (self->GetStunnedParticleIndex() != (long)0x89ABCDEFu) return 1;

    *(unsigned long*)(def + 0xFC) = 0;
    if (self->GetStunnedParticleIndex() != 0) return 2;

    printf("GETTER_FIELD_E0_FC_TEST PASS\n");
    return 0;
}
