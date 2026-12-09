#ifndef FABLE_ENGINE_NCREATUREMODE_CMODEHOVERBASE_H
#define FABLE_ENGINE_NCREATUREMODE_CMODEHOVERBASE_H
// NEW header (agent BEH68, 2026-12-08; RN67-4): NCreatureMode::CModeHoverBase : CTCCreatureModeManager::CModeBase, the base of the hover modes
// (CModeHoverNormal 0x00744040, CModeWalkInAllDirections 0x00743DB0). The model the landed 0x00743D40 (BEH67 uHV) declared row-locally, moved here.
// - Layout: Ego_r.pdb record (sizeof 0x4C) at retail offsets (retail CModeBase 0x1C, STLport 12-byte vector and one-pointer list): HoverStates +0x1C, CurrentName +0x28, PCurrentState +0x2C, CurrentMovementType +0x30, AnimQueue +0x34, PParticleEffect +0x38; sizeof 0x40 (the derived Filter is +0x40).
//   Nested CRadialArea (ThetaLow, ThetaHigh, RadHigh) and CHoverState (AnimName, Area, MovementType, MovementSpeed) from Ego_r.
// - Members: the ctor ??0CModeHoverBase@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r 0x009111A0, FableWin; 0x008EAC40). No user-declared destructor: ~CModeHoverBase is `public virtual compiler-generated` in Ego_r and FableWin (R1); its pick-any copy is 0x00743D40.
// - Virtuals (retail vftable 0x01287D14, RTTI .?AVCModeHoverBase@NCreatureMode@@, 16 slots): AnimUpdate 2 (0x008EAC30), OnActivate 5 (0x008EACB0),
//   OnDeactivate 6 (0x008EA9B0), GetMovementSpeed 7 (0x008EA8A0); protected pure GetAnimPrefix 12 / GetAnimUpdateType 13 (_purecall in retail); protected GetEffectName 14 (0x00743DD0) / GetEffectHelperPointName 15 (0x00743DF0) (Ego_r / FableWin MBE spellings).
// DEF63 hover2: add-only, default-off opt-in FABLE_RETAIL_CMODEHOVERBASE_UPDATEHOVERANIM declares the private non-virtual UpdateHoverAnim (Ego_r / FableWin ?UpdateHoverAnim@CModeHoverBase@NCreatureMode@@AAEXXZ, landed self 0x008EA9F0; row 0x008EAC30); 2 lines joined above so the asserts keep their __LINE__.
// Needs FABLE_RETAIL_CMODEBASE_VIRTUALS (the CModeBase slots 2..11), FABLE_RETAIL_CCHARSTRING, FABLE_RETAIL_CINTELLIGENTPOINTER and FABLE_RETAIL_C3DVECTOR (the includer's macro set, as every NCreatureMode row on the typed view).
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/EAnimUpdateMode.h"
namespace NCreatureMode {
class CModeHoverBase : public CTCCreatureModeManager::CModeBase {
public:
    class CRadialArea {                                                  // 12 bytes
    public:
        float ThetaLow;                                                  // +0x00
        float ThetaHigh;                                                 // +0x04
        float RadHigh;                                                   // +0x08
#ifdef FABLE_RETAIL_CMODEHOVERBASE_HOVERSTATE_CTORS
        CRadialArea(float thetaLow, float thetaHigh) : ThetaLow(thetaLow), ThetaHigh(thetaHigh), RadHigh(100.0f) { }   // DEF65 hover5: inlined in OnActivate 0x008EACB0
#endif
#ifdef FABLE_RETAIL_CMODEHOVERBASE_HOVERSTATE_PREDICATES
        bool IsPosInArea(const C2DVector& pos, bool checkRadius) const;  // 0x008EA3F0
#endif
    };
    class CHoverState {                                                  // 0x18 bytes
    public:
        CCharString   AnimName;                                          // +0x00
        CRadialArea   Area;                                              // +0x04
        EMovementType MovementType;                                      // +0x10
        float         MovementSpeed;                                     // +0x14
#ifdef FABLE_RETAIL_CMODEHOVERBASE_HOVERSTATE_CTORS
        CHoverState(const CCharString& animName, const CRadialArea& area, EMovementType movementType)                  // DEF65 hover5: inlined in OnActivate 0x008EACB0
            : AnimName(animName), Area(area), MovementType(movementType), MovementSpeed(0.0f) { }
#endif
    };
    class CHoverAnim;
#ifdef FABLE_RETAIL_CMODEHOVERBASE_HOVERANIM
    // DEF66 hover7: add-only, default-off opt-in: the definition of the nested CHoverAnim (Ego_r.pdb record, 12 bytes: AnimToUse +0, AnimName +4, Looping +8;
    // FableWin.pdb ??0CHoverAnim@CModeHoverBase@NCreatureMode@@QAE@ABVCAnimationEntry@@ABVCCharString@@_N@Z, inline in retail). Rows that delete or build one
    // (CCountedPointer<CHoverAnim>::DeleteData 0x008EBDD0, UpdateHoverAnim 0x008EA9F0) need it complete. The includer declares CAnimationEntry first. The parameter names are descriptive.
    class CHoverAnim {                                                   // 12 bytes
    public:
        const CAnimationEntry* AnimToUse;                                // +0x00
        CCharString            AnimName;                                 // +0x04
        bool                   Looping;                                  // +0x08
        CHoverAnim(const CAnimationEntry& anim, const CCharString& animName, bool looping) : AnimToUse(&anim), AnimName(animName), Looping(looping) { }
    };
#endif
#ifdef FABLE_RETAIL_CMODEHOVERBASE_HOVERSTATE_PREDICATES
    // DEF65 hover3: add-only, default-off opt-in. The two hover-state predicates std::find_if takes by value in GetMovementSpeed 0x008EA8A0 / GetBestHoverState
    // 0x008EA930 (Ego_r / FableWin ??$_Find_if@PBVCHoverState@CModeHoverBase@NCreatureMode@@VCIsValidHoverStateForMovementType@23@@std@@...; retail's STLport
    // instances are __find_if 0x008EBB50 / 0x008EBC90), built in the argument slot as {C2DVector, EMovementType} (12 bytes) and {C2DVector} (8 bytes);
    // operator() is declared only (the __find_if rows hold its inline body). Member names are descriptive (no PDB field list holds them). Also
    // CRadialArea::IsPosInArea above (Ego_r 0x009108C0 / FableWin QBE_NABVC2DVector@@_N@Z) and the private GetBestHoverState below
    // (Ego_r 0x00910E50 ?GetBestHoverState@CModeHoverBase@NCreatureMode@@ABEPBVCHoverState@12@ABVC3DVector@@0@Z). Needs std::unary_function (stlport/fable_containers.h) and
    // a complete C2DVector: the includer includes engine/C2DVector.h first (an #include block here changes clang -E -P's blank lines for four includers).
    class CIsValidHoverStateForMovementType : public std::unary_function<CHoverState, bool> {
    public:
        C2DVector     MvDir;                                             // +0x00
        EMovementType Type;                                              // +0x08
        CIsValidHoverStateForMovementType(const C2DVector& direction, EMovementType type) : MvDir(direction), Type(type) { }
        bool operator()(const CHoverState& state) const;
    };
    class CIsValidHoverStateForVelocity : public std::unary_function<CHoverState, bool> {
    public:
        C2DVector Vel;                                                   // +0x00
        CIsValidHoverStateForVelocity(const C2DVector& velocity) : Vel(velocity) { }
        bool operator()(const CHoverState& state) const;
    };
#endif
    CModeHoverBase(CThing& thing);                                       // 0x008EAC40
    virtual void AnimUpdate(CAnimateThing& animation);                   // slot 2, 0x008EAC30
    virtual void OnActivate();                                           // slot 5, 0x008EACB0
    virtual void OnDeactivate();                                         // slot 6, 0x008EA9B0
    virtual float GetMovementSpeed(const C3DVector& direction, const C3DVector& facing, EMovementType type) const;   // slot 7, 0x008EA8A0
protected:
    virtual CCharString GetAnimPrefix() const = 0;                       // slot 12 (_purecall in 0x01287D14)
    virtual EAnimUpdateMode GetAnimUpdateType() const = 0;               // slot 13 (_purecall)
    virtual CCharString GetEffectName() const;                           // slot 14, 0x00743DD0
    virtual CCharString GetEffectHelperPointName() const;                // slot 15, 0x00743DF0
private:
#ifdef FABLE_RETAIL_CMODEHOVERBASE_UPDATEHOVERANIM
    void UpdateHoverAnim();                                              // 0x008EA9F0 (opt-in: see the header comment)
#endif
#ifdef FABLE_RETAIL_CMODEHOVERBASE_INITIALISEMOVEMENTSPEEDS
    // DEF65 hover3: add-only, default-off opt-in: Ego_r / FableWin ?InitialiseMovementSpeeds@CModeHoverBase@NCreatureMode@@AAEXXZ (private, non-virtual).
    void InitialiseMovementSpeeds();                                     // 0x008EA500
#endif
#ifdef FABLE_RETAIL_CMODEHOVERBASE_HOVERSTATE_PREDICATES
    const CHoverState* GetBestHoverState(const C3DVector& direction, const C3DVector& facing) const;   // 0x008EA930
#endif
    std::vector<CHoverState>                    HoverStates;             // +0x1C
    CCharString                                 CurrentName;             // +0x28
    CHoverState*                                PCurrentState;           // +0x2C
    EMovementType                               CurrentMovementType;     // +0x30
    std::list<CCountedPointer<CHoverAnim> >     AnimQueue;               // +0x34
    CIntelligentPointer<CThing>                 PParticleEffect;         // +0x38
};
FABLE_STATIC_ASSERT_AT(56, sizeof(CModeHoverBase::CHoverState) == 0x18);
FABLE_STATIC_ASSERT_AT(57, sizeof(CModeHoverBase) == 0x40);
}
// DEF65 hover3: the two asserts are pinned (FABLE_STATIC_ASSERT_AT 56 / 57). The comment lines DEF63 joined above stay joined: wrapping them changes
//   clang -E -P's blank-line output for four includers (the ppid proof), though no token. New add-only, default-off opt-ins, described at their blocks:
//   FABLE_RETAIL_CMODEHOVERBASE_HOVERSTATE_PREDICATES and FABLE_RETAIL_CMODEHOVERBASE_INITIALISEMOVEMENTSPEEDS.
// DEF65 hover5: add-only, default-off opt-in FABLE_RETAIL_CMODEHOVERBASE_HOVERSTATE_CTORS: the inline CRadialArea(float, float) and CHoverState(name, area, type)
//   constructors OnActivate 0x008EACB0 builds its push_back temporaries with (parameter and argument names descriptive).
#endif
