#ifndef FABLE_ENGINE_CTCASSASSINRUSH_H
#define FABLE_ENGINE_CTCASSASSINRUSH_H
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#ifdef FABLE_RETAIL_ASSASSIN_RUSH_TELEPORT_PASS32
class CSpecialAbilitiesAssassinRushDef;
class CCreatureActionBase;
class CThingCreatureBase;
class CTCPhysicsBase;
class CWorldMap;
#endif
#pragma pack(push,1)
class CTCAssassinRush : public CTCBase {
#ifdef FABLE_RETAIL_CTCASSASSINRUSH_SETPTARGET
    // Opt-in (row 0x007A9AB0): Ego_r.pdb and FableWin.pdb ?SetPTarget@CTCAssassinRush@@QAEXPAVCThing@@_N@Z. Declaration only, no layout change.
public:
    void SetPTarget(CThing* target, bool isZTargetting);
private:
#endif
#ifdef FABLE_RETAIL_CTCASSASSINRUSH_SETTHINGCOLLISIONPTR
    // Opt-in (agent BEH18, 2026-12-06, row 0x004C8DA0 CThing::OnCollision): FableWin.pdb ?StatGetInterfaceType@CTCAssassinRush@@SI?AW4ETCInterfaceType@@XZ
    // (one PDB set; inline in retail: the TCI_ASSASSIN_RUSH 169 key of the inlined GetTC) and Ego_r.pdb + FableWin.pdb
    // ?SetThingCollisionPtr@CTCAssassinRush@@QAEXPAVCThing@@@Z (retail 0x004CBFB0, landed row). Declarations only: no layout change.
public:
    static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_ASSASSIN_RUSH; }
    void SetThingCollisionPtr(CThing* thing);
private:
#endif
#ifdef FABLE_RETAIL_ASSASSIN_RUSH_TELEPORT_PASS32
    bool IsValidTeleportPos(const C3DVector& target_pos, const C3DVector& teleport_pos,
                            const CWorldMap& worldmap, const CTCPhysicsBase* ptc_creature_physics,
                            float creature_safe_radius);
#endif
    CIntelligentPointer<CThing> PTarget;
    CDefPointer<const CSpecialAbilitiesAssassinRushDef> PDef;
    CIntelligentPointer<CThing> AssassinTrail, AssassinDisplacementTrail;
    long TrailDelay;
    bool StartTrailDelay;
    C3DVector PositionStartedFrom;
    CIntelligentPointer<CThing> CollidedThing;
    bool StartedMoving, JustReleased;
    unsigned char _pad43;
    long SlowTimeLength;
    bool DirectionOverride;
    C3DVector DirectionOverrideVector, BehindTargetPos;
    unsigned char _pad61[3];
    std::vector<CIntelligentPointer<CThing> > ItemAlphaList;
    float DashDistance;
    C3DVector LocalRelativeVectorForCamera, RelativeVectorForCamera;
    long SpellLevel;
    CCountedPointer<CCreatureActionBase> FinalAction;
    void* RadialBlurFadeKey;
    bool UseCollision, IsZTargetting, ScheduleForCancel, FakeCollideWithSomething;
    long RushDelayFrameCount;
    bool CompletedExitModes;
    unsigned char _padA5[3];
    void CleanUpEffects();
    void FinishMove(CThingCreatureBase&);
    void SetupFacingDirection(C3DVector&);
    C3DVector GetValidTeleportPos(const CTCPhysicsBase*);
    void RushForwards();
};
#pragma pack(pop)
FABLE_STATIC_ASSERT_AT(40, sizeof(CTCAssassinRush)==0xa8);
#endif
