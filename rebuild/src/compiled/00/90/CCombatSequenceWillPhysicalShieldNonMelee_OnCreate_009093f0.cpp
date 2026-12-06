// Leaf: ?OnCreate@CCombatSequence_WillPhysicalShieldNonMelee@@UAEXXZ
// CCombatSequence_WillPhysicalShieldNonMelee::OnCreate -- enqueue the buildup animation and physical shield spell.
// Naming wave 18: the global stand-in g_01375550 (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
// Respell (agent BEH7, runs/pca, T3 nf297 remainder): the row-local CRetailString adapter (a CCharString subclass that only restored the
//   implicit literal conversion with the default length) is gone; FABLE_RETAIL_CCHARSTRING gives CCharString's own CCharString(const char*,
//   long = -1) 0x0099EBF0, so the 0x008B7F80 call binds ??0CCreatureAction_PlayCombatAnimation@@QAE@AAVCThingCreatureBase@@0ABVCCharString@@_N@Z and the
//   0x008BB6F0 call ??0CCreatureAction_CastPhysicalShieldSpell@@QAE@AAVCThingCreatureBase@@J_NABVCCharString@@JM@Z (both Ego_r.pdb + FableWin.pdb).
#define FABLE_RETAIL_CCHARSTRING
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
#define CCombatSequence_WillPhysicalShieldNonMelee CCombatSequence_WillPhysicalShieldNonMelee_PDB
#include "engine/CCombatSequence_WillPhysicalShieldNonMelee.h"
#undef CCombatSequence_WillPhysicalShieldNonMelee
#define CCreatureAction_PlayCombatAnimation CCreatureAction_PlayCombatAnimation_PDB
#include "engine/CCreatureAction_PlayCombatAnimation.h"
#undef CCreatureAction_PlayCombatAnimation
#define CCreatureAction_CastPhysicalShieldSpell CCreatureAction_CastPhysicalShieldSpell_PDB
#include "engine/CCreatureAction_CastPhysicalShieldSpell.h"
#undef CCreatureAction_CastPhysicalShieldSpell
#define CCreatureActionBase CCreatureActionBase_PDB
#include "engine/CCreatureActionBase.h"
#undef CCreatureActionBase
#define CCombatActionBase CCombatActionBase_PDB
#include "engine/_quarantine/CCombatActionBase.h"
#undef CCombatActionBase
#include "fable_string.h"
// PDB8F0D10 PlayCombatAnimation takes two Creature references;8F3C30 shield takes Creature reference.
class CThingCreatureBase;
class CThing;
class CCreatureActionBase { public: unsigned char nativeStorage[0xa8]; };
class CCombatActionBase : public CCreatureActionBase { public: unsigned char nativeTail[0x6c]; };
class CCreatureAction_PlayCombatAnimation : public CCombatActionBase { public:
    bool FaceTarget;
    bool UsePhysics;
    bool AlwaysUseMovementInAnim;
    unsigned char padding117;
    CCreatureAction_PlayCombatAnimation(CThingCreatureBase&, CThingCreatureBase&, const CCharString&, bool); // 0x008B7F80
};
class CCreatureAction_CastPhysicalShieldSpell : public CCombatActionBase { public:
    bool ImmediateCast;                 // native +0x114
    bool OneAnimCast;                    // native +0x115
    unsigned char padding116[2];
    long LevelToCast;                    // native +0x118
    long TimeLimit;                      // native +0x11c
    float ShieldHealth;                  // native +0x120
    CCreatureAction_CastPhysicalShieldSpell(CThingCreatureBase&, long, bool, const CCharString&, long, float); // 0x008BB6F0
};
struct SCountBlock { long refs; void (FABLE_FASTCALL* destroy)(void*); void* object; };
template<class T> class CCountedPointer { public:
    T* object;
    SCountBlock* count;
    CCountedPointer() : object(0), count(0) {}
    CCountedPointer& operator=(T* p){Reset(p);return *this;}
    void Reset(T*); // 0x00905FD0
    ~CCountedPointer() {
        if (count) {
            --count->refs;
            if (!count->refs) { count->destroy(count->object); delete count; }
        }
        object = 0;
        count = 0;
    }
};
class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};
struct CCombatSequence_WillPhysicalShieldNonMelee {
    unsigned char nativePrefix[0x18];
    CThingCreatureBase* ownerAt1c;
    CThingCreatureBase* targetAt20;
    CThingCreatureBase& GetCreature()const{return *ownerAt1c;}
    CThingCreatureBase& GetTarget()const{return *targetAt20;}
    void AddAction(const CCountedPointer<CCreatureActionBase>&); // 0x008B0B10
    virtual void OnCreate();
    void OnCreateBase(); // 0x008B0650
};
void CCombatSequence_WillPhysicalShieldNonMelee::OnCreate() {
    long timeLimit = CMainGameComponent::GetConstantFPS() * 0xf;
    CCountedPointer<CCreatureActionBase> action;
    action=new CCreatureAction_PlayCombatAnimation(GetCreature(),GetTarget(),"ST_BUILDUP_PHYSICAL_SHIELD",true);
    AddAction(action);
    action=new CCreatureAction_CastPhysicalShieldSpell(GetCreature(),2,true,"",timeLimit,0.0f);
    AddAction(action);
    OnCreateBase();
}