#ifndef FABLE_ENGINE_CCAMERAMODEDEF_H
#define FABLE_ENGINE_CCAMERAMODEDEF_H
#ifdef FABLE_RETAIL_CCAMERAMODEDEF_CYLINDER
// Retail opt-in (Codex pass23): both original TPI records inherit CParentDefClassBase.
// Ego_r full fields shifted-4 by retail parent STLport layout; native0085c5c3 reads ViewHeroXYOffsetMultiplier+c8.
#include "engine/CParentDefClassBase.h"
class CCameraModeDef: public CParentDefClassBase {
public:
    long CameraMode;
    float StringLengthXY;
    float CageRadius;
    float HeightOffsetZ;
    float LookOffsetZ;
    float FOV;
    float RollAngle;
    long TransitionInFrames;
    float LazyLookAtPosWeight;
    bool RaiseUpWhenClose;
    bool StretchAroundHero;
    float ZTargetBaseOffset;
    float ZTargetLookAtTargetOffset;
    float ZTargetStringLengthToObservedThing;
    float ZTargetStringLengthPerpendicularToObservedThing;
    bool PerformExtendedOcclusionTests;
    float XAxisDisplacementCoupling;
    float XAxisVelocityDamping;
    float XAxisAttractorCoupling;
    float XAxisAttractorFallOff;
    float YAxisDisplacementCoupling;
    float YAxisVelocityDamping;
    float YAxisAttractorCoupling;
    float YAxisAttractorFallOff;
    bool ProjectileCameraFOVZoom;
    bool ProjectileCameraZoomToggle;
    float ProjectileCameraDefaultTranslationalZoomOffset;
    float ProjectileCameraInitialPhiOffsetForCamera;
    float ProjectileCameraInitialHeightParamForCamera;
    float PhiRotationCouple;
    float ThetaRotationCouple;
    float DollyLength;
    long NumberOfFramesToAverageInputsOver;
    float DollyLengthBlendResistance;
    float ThetaAngleLimitUp;
    float ThetaAngleLimitDown;
    float SecondsToReset;
    float ViewHeroXYOffsetMultiplier;
    float ViewHeroXYRotationMaxVelocity;
    float ViewHeroHeightParamMaxVelocity;
    float ViewHeroGroundHeightOffset;
#ifdef FABLE_RETAIL_CCAMERAMODEDEF_ALLOC
// Opt-in (agent DEF5, 2026-12-06, row 0x0045D4D9 CCameraModeDef::Alloc): the static allocator ?Alloc@CCameraModeDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CCAMERAMODEDEF_DEF_VIRTUALS
    // Opt-in (agent DEF5, 2026-12-06, row 0x0045D4D9 CCameraModeDef::Alloc): declarations only, no layout change. R1 (owner 2026-12-06): no ctor is
    // declared: Ego_r.pdb and FableWin.pdb type records mark CCameraModeDef's default ctor compiler-generated, so the class keeps the implicit one.
    // CDefClassBase pure-virtual overrides that both PDBs' CCameraModeDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@CCameraModeDef@@UAEXAAVCPersistContext@@@Z 0x00456564 (Ego_r.pdb + FableWin.pdb)
    //   ?Copy@CCameraModeDef@@UAEXPBVCDefClassBase@@@Z 0x0045D33F (Ego_r.pdb + FableWin.pdb)
    //   ?GetSizeofClass@CCameraModeDef@@UAEKXZ 0x0045655E (Ego_r.pdb + FableWin.pdb)
public:
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
};
FABLE_STATIC_ASSERT_AT(51, sizeof(CCameraModeDef)==0xd8);
#endif
#endif
