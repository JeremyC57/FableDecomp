// CAIStateGroup_JackDragon::FlyOutOfGround() -- kill the invisible bodge creature, stop head turning and wait out the anim loop, then (enemy alive and not stopping) build the fly-out route on a random side (left/right ground-exit positions), remember the side's third point as the previous flight position, take off along it and choose the hover/strafe state; terminate otherwise
// Leaf: ?FlyOutOfGround@CAIStateGroup_JackDragon@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00951B20, length 553 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CThing::Kill @ 0x004C9B80, SetHeadTurning @ 0x00950BB0,
// WaitForAnimLoop @ 0x00950950, CAIStateGroupBase::IsStopping @ 0x008FD010, Terminate @ 0x008FCF40, C3DVector::RotateAboutZ
// @ 0x00A14040, CThing::GetPos @ 0x004C73D0, GetPWorld @ 0x008FCFC0, CWorld::GetWorldSeed @ 0x0049D810, GFROR13
// @ 0x00497890 (`__fastcall`), vector<C3DVector>::push_back @ 0x0066E630, CCreatureAction_DragonTakeOffIntoFlying ctor
// @ 0x009533E0 / dtor @ 0x00953470, AIAction_PerformActionAndWait @ 0x0097DB70, ChooseHoverOrStrafeState @ 0x0094FFF0,
// free @ 0x00BFEA14.
// Layout: Ego_r.pdb CAIStateGroup_JackDragon (packed): PEnemy +0x14, PInvisibleBodgeCreature +0x44, CurrentState +0x5c,
// GoLeft +0x60, PreviousFlightPos +0x65, DragonPosOutOfGround1/2/3Left/3Right/4Left/4Right +0x72/+0x7e/+0x8a/+0x96/+0xa2/+0xae.
// Name fix (agentNF5 2026-11-10): CWorld 0x0049D810 is ?GetWorldSeed@CWorld@@QBEPAKXZ (Ego_r.pdb / FableWin.pdb; engine/CWorld.h), was GetPRandomSeed.
// NF134 (2026-11-20, q5021): AIAction_PerformActionAndWait 0x0097DB70 declared protected in place (access only), binding the PDB
//   ?AIAction_PerformActionAndWait@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@ABVCCreatureActionBase@@_N@Z (Ego_r.pdb 0x00848940 + FableWin.pdb 0x02892570).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTION_DRAGONTAKEOFFINTOFLYING_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_DRAGONTAKEOFFINTOFLYING_TYPED_MEMBERS
#define FABLE_RETAIL_CCREATUREACTION_DRAGONTAKEOFFINTOFLYING_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
struct CPhysicsBody {
    virtual void v00();
    // slot 63 (+0xfc)
};
struct CTCPhysicsBase {
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03(); virtual void s04(); virtual void s05();
    virtual void s06(); virtual void s07(); virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29();
    virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39(); virtual void s40(); virtual void s41();
    virtual void s42(); virtual void s43(); virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47();
    virtual void s48(); virtual void s49(); virtual void s50(); virtual void s51(); virtual void s52(); virtual void s53();
    virtual void s54(); virtual void s55(); virtual void s56(); virtual void s57(); virtual void s58(); virtual void s59();
    virtual void s60(); virtual void s61(); virtual void s62();
    virtual float GetHeading();                 // slot 63 (+0xfc)
};
#include "engine/CThing.h"
class CThingCreatureBase : public CThing { public: };
class CBaseObject;
class CBaseObjectPointer;
#include "engine/CIntelligentPointer.h"

inline bool IS_THING_ALIVE(const CIntelligentPointer<CThing>& p)
{
    if (p.Get() != 0) {
        if (!p.Get()->IsDead())
            return true;
    }
    return false;
}
long __fastcall GFROR13(unsigned long);      // 0x00497890
class CWorld { public:
    unsigned long* GetWorldSeed() const;            // 0x0049D810
};
inline long WorldRandomRange(unsigned long* seed, unsigned long range)
{
    *seed = *seed * 0x24A1 + 0x24DF;
    *seed = GFROR13(*seed);
    return *seed % range;
}
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_DragonTakeOffIntoFlying.h"   // ctor 0x009533E0, sizeof 0x150
class CAIBrain { public:
    unsigned char _pad[0x18];
    CThingCreatureBase* PCreature;              // +0x18
};
enum EAIActionReturn { };
class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    CAIBrain* PBrain;                           // +0x04
    unsigned char _pad08[0x0c];
    CThingCreatureBase* GetCreature() const { return PBrain->PCreature; }
protected:
    CWorld& GetWorld() const;                        protected: // 0x008FCFC0 ?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ (Ego_r/FableWin, protected; agentNF16: was GetPWorld)
protected:
    EAIActionReturn AIAction_PerformActionAndWait(const CCreatureActionBase& action, bool wait); public:   // 0x0097DB70 (protected: Ego_r.pdb + FableWin.pdb IAE)
    void Terminate();                           // 0x008FCF40
protected:
    bool IsStopping() const;                          // 0x008FD010 (Ego_r.pdb protected const)
public:
};
#pragma pack(push, 1)
struct CAIStateGroup_JackDragon : CAIStateGroupBase {
    CIntelligentPointer<CThing> PEnemy;             // +0x14
    unsigned char _pad1c[0x44 - 0x1c];
    CIntelligentPointer<CThing> PInvisibleBodgeCreature;   // +0x44
    unsigned char _pad4c[0x5c - 0x4c];
    long CurrentState;                          // +0x5c
    long GoLeft;                                // +0x60
    bool BattleTriggered;                       // +0x64
    C3DVector PreviousFlightPos;                // +0x65
    bool IsRangeAttack;                         // +0x71
    C3DVector DragonPosOutOfGround1;            // +0x72
    C3DVector DragonPosOutOfGround2;            // +0x7e
    C3DVector DragonPosOutOfGround3Left;        // +0x8a
    C3DVector DragonPosOutOfGround3Right;       // +0x96
    C3DVector DragonPosOutOfGround4Left;        // +0xa2
    C3DVector DragonPosOutOfGround4Right;       // +0xae
private:                                    // NF35: Ego_r + FableWin private (AAE) members
    enum EDragonState { };
    void SetHeadTurning(bool on);               // 0x00950BB0
    void WaitForAnimLoop(float time);           // 0x00950950 (AAEXM@Z: float)
    EDragonState ChooseHoverOrStrafeState();    // 0x0094FFF0
public:
    private: void FlyOutOfGround(); public:
};
#pragma pack(pop)

void CAIStateGroup_JackDragon::FlyOutOfGround()
{
    if (IS_THING_ALIVE(PInvisibleBodgeCreature))
        PInvisibleBodgeCreature.Get()->Kill(true);
    SetHeadTurning(false);
    WaitForAnimLoop(0.0f);
    bool finished = !IS_THING_ALIVE(PEnemy) || IsStopping();
    if (finished) {
        Terminate();
        return;
    }
    C3DVector up(0.0f, 50.0f, 0.0f);
    up.RotateXY(GetCreature()->GetPhysicsTC()->GetHeading());
    GetCreature()->GetPos();
    std::vector<C3DVector> route;
    if (WorldRandomRange(GetWorld().GetWorldSeed(), 100) > 50)
        GoLeft = 1;
    else
        GoLeft = 0;
    if (GoLeft) {
        route.push_back(DragonPosOutOfGround1);
        route.push_back(DragonPosOutOfGround2);
        route.push_back(DragonPosOutOfGround3Left);
        route.push_back(DragonPosOutOfGround4Left);
        PreviousFlightPos = DragonPosOutOfGround3Left;
    } else {
        route.push_back(DragonPosOutOfGround1);
        route.push_back(DragonPosOutOfGround2);
        route.push_back(DragonPosOutOfGround3Right);
        route.push_back(DragonPosOutOfGround4Right);
        PreviousFlightPos = DragonPosOutOfGround3Right;
    }
    AIAction_PerformActionAndWait(CCreatureAction_DragonTakeOffIntoFlying(*GetCreature(), route), false);
    bool stop = !IS_THING_ALIVE(PEnemy) || IsStopping();
    if (stop)
        Terminate();
    else
        CurrentState = ChooseHoverOrStrafeState();
}