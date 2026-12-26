// CAIStateGroup_BanditSitRoundCampfire::OnReplace() -- free the campfire seat, and if the bandit is sitting, schedule the next sit, ask the brain to stand up and drop the sitting mode; re-draw the weapon if it was carried
// Leaf: ?OnReplace@CAIStateGroup_BanditSitRoundCampfire@@UAEXXZ
// Name fix (PLAN3 S2_E2W, RTTI vtable slot + Ego_r.pdb / FableWin.pdb): the member is virtual in retail (its vftable slot, RTTI class CAIStateGroup_BanditSitRoundCampfire);
//   the local model declares it public virtual (the base model already has its vptr, so nothing moves).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Grade: RELOCATION_MATCH -- retry wave 2 (sec4): the inline Random() reads the range into a local after GFROR13 and before
//   the seed store (the store may alias the range global, so source order fixes the schedule: load, compare, store, div).
// Name fix (agentNF6 2026-11-10): CTCCreatureModeManager::GetCurrentMode 0x0073A6E0 is ?GetCurrentMode@CTCCreatureModeManager@@QBEAAVCModeBase@1@XZ (Ego_r.pdb / FableWin.pdb; engine/CTCCreatureModeManager.h): const, returns a reference to the nested CTCCreatureModeManager::CModeBase.
// Name fix (agentNF26, 2026-11-12, FAM09 follow-up): the object binders below now use the PDB object names (Ego_r.pdb + FableWin.pdb
//   `dynamic initializer for '...'`, defining rows named by agentFAM09):
//   0x013BB708 GET_UP_FROM_FLOOR_ANIM_NAME (anonymous namespace; initializer 0x01221BD0), was g_SitStandUpAnim.
//   0x013BB70C MIN_TIME_TO_LEAVE_BETWEEN_SITTINGS (anonymous namespace, const long ConstantFPS * 10; initializer 0x01221BF0), was g_SitDelayBase
//     (unsigned long).
//   0x013BB710 RANGE_TIME_TO_LEAVE_BETWEEN_SITTINGS (anonymous namespace, const long ConstantFPS * 50; initializer 0x01221C00), was
//     g_SitDelayRange (unsigned long).
// Class (account C, 2026-12-25): the shared headers in place of the local action classes. The table 0x01276C2C belongs to CCreatureAction_GetUpFromSitting (its RTTI name; the row called it StandUp); it has retail's 81 slots.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CTHINGCREATUREBASE_UNSHEATHEDEFAULTWEAPON_DECL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_GETUPFROMSITTING_RTTI_DECLS
#define FABLE_RETAIL_CCREATUREACTION_GETUPFROMSITTING_CTOR_INLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CVectorMap.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_GetUpFromSitting.h"
long __fastcall GFROR13(unsigned long value);    // 0x00497890

class CNavigationInput { public:
    C3DVector Destination;
    float Proximity;
    long MovementType;
    float Speed;
};
class CBrainOutput { public:
    unsigned long                       Types;            // +0x00
    long                                LookFlags;        // +0x04
    CNavigationInput                    NavigationInput;  // +0x08
    CCountedPointer<CCreatureActionBase> PAction;         // +0x20
    C3DVector                           MoveToPos;        // +0x28
    C3DVector                           LookAtPos;        // +0x34
    CBaseIntelligentPointer             LookAtThing;      // +0x40
    CBrainOutput();                             // 0x00835620
    ~CBrainOutput() { }
    void SetAction(const CCreatureActionBase& action)
    {
        Types |= 8;
        PAction.Reset(action.Clone());
    }
};

namespace { extern CCharString GET_UP_FROM_FLOOR_ANIM_NAME; }            // 0x013BB708
namespace { extern const long MIN_TIME_TO_LEAVE_BETWEEN_SITTINGS; }     // 0x013BB70C
namespace { extern const long RANGE_TIME_TO_LEAVE_BETWEEN_SITTINGS; }   // 0x013BB710


class CTCCreatureModeManager { public:
    class CModeBase { public: virtual void v00(); virtual long GetType() const; };                 // CTCCreatureModeManager::CModeBase (Ego_r.pdb / FableWin.pdb nested class)
    CModeBase& GetCurrentMode() const;            // 0x0073A6E0
    void RemoveMode(unsigned long type);        // 0x0073ABA0 (Ego_r.pdb: unsigned long)
};
struct CTCUserActionPointBase {
public:
    void SetActionPointAsFree(long a0);   // 0x007FEF40 (Ego_r.pdb ?SetActionPointAsFree@CTCUserActionPointBase@@QAEXJ@Z)
public:
};
class CWorld { public: static long __fastcall GetFrame(); };   // 0x0049D870
class CAIBrain { public:
    unsigned char _pad00[0x18];
    CThingCreatureBase* Creature;               // +0x18
    void SetOutput(const CBrainOutput& output); // 0x0088B8F0
};
class CAIStateGroupBase { public:
    virtual void v00();
    CAIBrain* PBrain;                           // +0x04
    unsigned char _pad08[0x0c];
    CThingCreatureBase* GetCreature() const { return PBrain->Creature; }
protected:
    const CWorld& PeekWorld() const;            // 0x008FCFA0
    unsigned long* GetPWorldSeed() const;       // 0x008FCFD0
public:
    unsigned long Random(const long& range) const        // range: RANGE_TIME_TO_LEAVE_BETWEEN_SITTINGS (const long), read through the reference
    {
        unsigned long* seed = GetPWorldSeed();
        *seed = *seed * 0x24a1 + 0x24df;
        unsigned long r = GFROR13(*seed);
        unsigned long n = range;
        *seed = r;
        return n ? r % n : 0;
    }
};
struct CAIStateGroup_BanditSitRoundCampfire : CAIStateGroupBase {
    CIntelligentPointer<CThing> PCampfire;      // +0x14
    long SeatPosIndex;                          // +0x1c
    bool GotSeatPos;                            // +0x20
    bool Sitting;                               // +0x21
    unsigned long FrameToNextSitOnSeat;         // +0x24
    unsigned long FrameToNextCheckIsRunnable;   // +0x28
    bool WasCarryingWeapon;                     // +0x2c
    virtual void OnReplace();
};

void CAIStateGroup_BanditSitRoundCampfire::OnReplace()
{
    if (GotSeatPos && PCampfire.Get() && !PCampfire.Get()->IsDead()) {
        CTCUserActionPointBase* point;
        CThing* campfire = PCampfire.Get();
        if (campfire->HasTC(TCI_SINGLE_USER_ACTION_POINTS))
            point = (CTCUserActionPointBase*)((CTCUserActionPointBase*)&campfire->GetTC(TCI_SINGLE_USER_ACTION_POINTS));
        ((CTCUserActionPointBase*)point)->SetActionPointAsFree(SeatPosIndex);
    }
    CTCCreatureModeManager* modes;
    CThingCreatureBase* creature = GetCreature();
    if (creature->HasTC(TCI_ENTITY_MODE_MANAGER))
        modes = (CTCCreatureModeManager*)((CTCCreatureModeManager*)&creature->GetTC(TCI_ENTITY_MODE_MANAGER));
    if (Sitting || modes->GetCurrentMode().GetType() == 10) {
        PeekWorld();
        unsigned long delay = Random(RANGE_TIME_TO_LEAVE_BETWEEN_SITTINGS);
        FrameToNextSitOnSeat = CWorld::GetFrame() + MIN_TIME_TO_LEAVE_BETWEEN_SITTINGS + delay;
        CBrainOutput output;
        CCreatureAction_GetUpFromSitting action(*GetCreature(), GET_UP_FROM_FLOOR_ANIM_NAME, 0, false);
        if (GetCreature()->IsFreeToPerformAction(action)) {
            output.SetAction(action);
            PBrain->SetOutput(output);
        }
        modes->RemoveMode(10);
        Sitting = false;
    }
    if (WasCarryingWeapon)
        GetCreature()->UnsheatheDefaultWeapon();
}