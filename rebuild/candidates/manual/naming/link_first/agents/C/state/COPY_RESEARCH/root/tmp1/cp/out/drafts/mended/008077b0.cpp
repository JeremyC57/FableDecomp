// CThingFilter_ViableProjectileAimingTarget::operator()(CThing* thing) -- rejects things of class 0x0D and things whose creature sub-def has the +0xe4 flag set (the ghost flag), accepts everything else
// Leaf: ??RCThingFilter_ViableProjectileAimingTarget@?A0x@@QBE_NABVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008077B0, length 114 bytes (+ int3 padding).
// Callees: CDefClassBase::GetSubDef<T>(CDefPointer<const T>*) @ 0x00485815 (manifest names a propagated CAbilityDef instantiation),
// the defs' slot 1 (Destroy) on release.
// Layout: retail CThing class byte at +0x10 (0x0D rejected), PDef at +0x70; the creature sub-def's flag byte at +0xe4 (the
// same flag CThingFilter_IsValidAttackTargetForCreature 0x007F6D70 reads as IAmAGhostExclaim; local model).
// Shape: the thing def is a raw local with hand-written null-tested add-ref/release around GetSubDef (the bool result
// kept in bl); the out pointer is a CDefPointer local whose dtor null-tests, so the arm that dereferenced it releases
// without the test; it lives in the dead thing argument slot.
// Callee body: the genuine GetSubDef text of engine/CDefClassBase_GetSubDef.h, as the size-mode copy Fable.exe holds (0x00485815); the caller
// needs it visible (the out pointer does not escape). The hand-written stand-in body and the local def models are gone.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_CCREATUREDEF_RESPAWN_PASS24
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFCLASSBASE_CREATURE_OWNER_SIZE_PASS26
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CCreatureDef.h"
struct CThingBase {
    unsigned char _pad00[0x10];
    unsigned char m_class;                      // +0x10
};
namespace {
class CThingFilter_ViableProjectileAimingTarget { public:
    bool operator()(const CThing& thing) const;
};

bool CThingFilter_ViableProjectileAimingTarget::operator()(const CThing& thing) const
{
    if (((const CThingBase&)thing).m_class == 0x0d)
        return false;
    CDefPointer<const CCreatureDef> def;
    bool got = thing.GetPBaseDef()->GetSubDef(&def);
    if (got && def->AGhostIsWhatIBe)
        return false;
    return true;
}
}
namespace {
bool Keep_008077b0(const CThingFilter_ViableProjectileAimingTarget& f, const CThing& t) { return f(t); }   // Fidelity: scaffolding, as in 0x007F3D60
}
// Inline-budget: optimize("s", on) at the end of the unit -- the CDefPointer member copies of this unit (0x00485033 and family) are size code in Fable.exe
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
