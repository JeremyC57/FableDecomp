// CTCExplodingObject::CTCExplodingObject(CThing& thing) -- default blast values, then those of the object's definition and of its explosion
// Leaf: ??0CTCExplodingObject@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00750BE0, 234 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCBase::CTCBase 0x00686800, CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10, GetSubDef<CExplodingObjectDef> 0x007510D0, CTCBase::GetWorld
//   0x00686A70, GetDef<CThingBaseDef> 0x0042AF3C, GetSubDef<CExplosionDef> 0x00751190.
// Class tables: 0x01269674, 0x01238C6C.
// Unit: the file also has 0x00750CD0, 0x007512A0, as in Fable.exe.
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_CEXPLOSIONDEF_RELEASE_SIZE_BODY
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CWORLD_PEEKDEFINITIONMANAGER
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_EXPLODING_OBJECT_DEF
#define FABLE_RETAIL_CEXPLODINGOBJECTDEF_TYPENAME
#define FABLE_RETAIL_CEXPLOSIONDEF_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTCEXPLODINGOBJECT_PASS22
#define FABLE_RETAIL_VT_CTCEXPLODINGOBJECT
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCDExplosion.h"   // the size body of CDefPointer<const CExplosionDef>
#include "engine/CThingBaseDef.h"
#include "engine/ThingAlive.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CWorld.h"
#include "engine/CExplodingObjectDef.h"
#include "engine/CExplosionDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CTCExplodingObject.h"

CTCExplodingObject::CTCExplodingObject(CThing& thing)
    : CTCBase(thing), MaxDamage(10.0f), Radius(10.0f), FireDamage(10), CountdownTimer(-1), TriggeredOnCreatureProximity(false), TriggerRadius(5.0f)
{
    ParentThing->PeekBaseDef().GetSubDef(&PDef);
    TriggeredOnCreatureProximity = PDef->TriggeredOnCreatureProximity;
    TriggerRadius = PDef->TriggerRadius;
    CDefPointer<const CExplosionDef> explosion_def;
    CDefPointer<const CThingBaseDef> thing_def;
    if (GetWorld().PeekDefinitionManager().GetDef(PDef->ExplosionDef, &thing_def)) {
        if (thing_def->GetSubDef(&explosion_def)) {
            MaxDamage = explosion_def->Damage;
            Radius = explosion_def->ExplosionRadius;
            FireDamage = explosion_def->FireDamage;
        }
    }
}

CTCExplodingObject::~CTCExplodingObject()
{
    if (IS_THING_ALIVE(PProximityParticle))
        PProximityParticle->Kill(true);
}
