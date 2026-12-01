#ifndef FABLE_ENGINE_CKRAKENDEF_H
#define FABLE_ENGINE_CKRAKENDEF_H
#include "engine/CSubDefClassBase.h"
#include "stlport/fable_containers.h"
class CPersistContext;
// Layout: complete original Ego3168d/FW3433f; retail124 after vector reduction.
class CKrakenDef:public CSubDefClassBase {
public:
 virtual void Copy(const CDefClassBase * p0);
 virtual unsigned long GetSizeofClass();
 static CDefClassBase * FABLE_FASTCALL Alloc();
 static CCharString FABLE_FASTCALL StatGetTypeName();
 float HeightOffset;
 float PoolRadius;
 float HeadRiseDelay;
 float HeadIdleTime;
 long LowStrikesBeforeHigh;
 long LowStrikeChargeLoops;
 long LowStrikeAttackLoops;
 long HighStrikeAttackLoops;
 long RoarLoops;
 float DelayBeforeLowBeam;
 float DelayBeforeHighBeam;
 float BeamExplosionRadius;
 float BeamTrackSpeed;
 float TargetingTrackSpeed;
 float BeamMouthDistLow;
 float BeamMouthDistHigh;
 long TicksBetweenBeamExplosions;
 std::vector<long,std::allocator<long> > TentacleDefIndex;
 float TentacleMaxRiseDelay;
 virtual void Transfer(CPersistContext & p0);
 CKrakenDef(const CKrakenDef & p0);
 CKrakenDef();
#ifndef FABLE_RETAIL_CKRAKENDEF_IMPLICIT_DTOR
 virtual ~CKrakenDef();
#endif
 // Opt-in FABLE_RETAIL_CKRAKENDEF_IMPLICIT_DTOR (wfb1 WFB1P1 F-B1-1 / wfh4 F-WB1-DEFS, row 0x004E13DF ??1CKrakenDef@@UAE@XZ): the destructor is the
 // implicit one (virtual through CDefPointeeBase). Retail 0x004E13DF stores no CKrakenDef vftable before it frees TentacleDefIndex; a
 // user-declared destructor makes VC7.1 emit that store (probe: 37 v 31 bytes). The declaration is dropped only under the opt-in; no
 // layout change. A TU that defines or calls the declared destructor must not take the opt-in.
 CKrakenDef & operator=(const CKrakenDef & p0);
};
FABLE_STATIC_ASSERT_AT(38, sizeof(CKrakenDef)==124);
#endif
