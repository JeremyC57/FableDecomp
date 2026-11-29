#ifndef FABLE_ENGINE_CTRAPDEF_H
#define FABLE_ENGINE_CTRAPDEF_H
#include "engine/CSubDefClassBase.h"
#include "engine/ETrapType.h"
#include "engine/CDefString.h"
#include "stlport/fable_map.h"

// FableWin/Ego_r record the original base, member order and names. The retail
// Transfer at 004E5D08 passes the following member offsets to the stream.
enum ETrapTriggerType { TRAP_TRIGGER_MANUAL, TRAP_TRIGGER_PROXIMITY };
class CTrapDef : public CSubDefClassBase {
public:
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();

    std::map<CCharString,long> Sound;
    ETrapTriggerType TriggerType;
    ETrapType TrapType;
    float TriggerRadius;
    CDefString TriggerHelperName;
    float TrapDamage;
    long TriggeredCollisionMesh;
    long UntriggeredCollisionMesh;
    long ExplosionDefIndex;
    long PhysicalObstructionDefIndex;
    long NumShotsToFireBeforeIdle;
    float SecondsIdle;
    float SecondsBetweenShots;
};
FABLE_STATIC_ASSERT(offsetof(CTrapDef, TrapDamage) == 0x44);
FABLE_STATIC_ASSERT(sizeof(CTrapDef) == 0x64);
#endif
