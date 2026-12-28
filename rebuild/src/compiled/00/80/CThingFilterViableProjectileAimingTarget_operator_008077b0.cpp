// CThingFilter_ViableProjectileAimingTarget::operator()(CThing* thing) -- rejects things of class 0x0D and things whose creature sub-def has the +0xe4 flag set (the ghost flag), accepts everything else
// Leaf: ??RCThingFilter_ViableProjectileAimingTarget@@QBE_NPAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008077B0, length 114 bytes (+ int3 padding).
// Callees: CDefClassBase::GetSubDef<T>(CDefPointer<const T>*) @ 0x00485815 (manifest names a propagated CAbilityDef instantiation),
// the defs' slot 1 (Delete) on release.
// Layout: retail CThing class byte at +0x10 (0x0D rejected), PDef at +0x70; the creature sub-def's flag byte at +0xe4 (the
// same flag CThingFilter_IsValidAttackTargetForCreature 0x007F6D70 reads; CCreatureDef::AGhostIsWhatIBe).
// Shape: the thing def is a raw local with hand-written null-tested add-ref/release around GetSubDef (the bool result
// kept in bl); the out pointer is a CDefPointer local whose dtor null-tests, so the arm that dereferenced it releases
// without the test; it lives in the dead thing argument slot.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_CCREATUREDEF_RESPAWN_PASS24
#define FABLE_RETAIL_CDEFPOINTER_CCREATUREDEF_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CCreatureDef.h"
#include "engine/CDefinitionManager.h"
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CCREATUREDEF_SIZE_BODY
#include "engine/CDefClassBase_GetSubDef.h"
class CThing;
struct CThingBase {
    unsigned char _pad00[0x10];
    unsigned char m_class;                      // +0x10
    unsigned char _pad11[0x70 - 0x11];
    CDefClassBase* PDef;                        // +0x70 (CDefPointer object)
};
struct CThingFilter_ViableProjectileAimingTarget {
    bool operator()(CThing* thing) const;
};

bool CThingFilter_ViableProjectileAimingTarget::operator()(CThing* pthing) const
{
    CThingBase* thing = (CThingBase*)pthing;
    if (thing->m_class == 0x0d)
        return false;
    CDefClassBase* thingDef = thing->PDef;
    CDefPointer<const CCreatureDef> def;
    if (thingDef)
        ++thingDef->IVRefCount;
    bool got = thingDef->GetSubDef(&def);
    if (thingDef && --thingDef->IVRefCount == 0)
        thingDef->Delete();
    if (got && def->AGhostIsWhatIBe)
        return false;
    return true;
}