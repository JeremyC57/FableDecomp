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
#ifdef FABLE_RETAIL_CTRAPDEF_STATGETTYPENAME
    // Opt-in (ED2, 2026-12-23): inline, as GetSubDef<CTrapDef> 0x00788E53 builds the name in place.
    // Name: FableWin.pdb ?StatGetTypeName@CTrapDef@@SI?AVCCharString@@XZ. No layout change.
    static CCharString FABLE_FASTCALL StatGetTypeName() { return CCharString("CTrapDef", -1); }
#endif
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
#ifdef FABLE_RETAIL_CTRAPDEF_ALLOC
// Opt-in (agent DEF, 2026-12-06, row 0x004E5CF2 CTrapDef::Alloc): the static allocator ?Alloc@CTrapDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CTRAPDEF_CTOR_DECL
    // Opt-in (agent DEF, 2026-12-06, row 0x004E5CF2 CTrapDef::Alloc): declarations only, no layout change.
    // ??0CTrapDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the landed out-of-line default constructor 0x004E3E2A; Alloc reaches it by a tail `jmp` after operator new.
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
public:
#ifndef FABLE_RETAIL_CTRAPDEF_IMPLICIT_CTOR
    CTrapDef();
#endif
#endif
};
FABLE_STATIC_ASSERT_AT(31, offsetof(CTrapDef, TrapDamage) == 0x44);
FABLE_STATIC_ASSERT_AT(32, sizeof(CTrapDef) == 0x64);
#endif
