// CAIStateGroup_SummonerLightningAttack::Update() -- with a live target and the summoner free to act: mark the target's stealth as in danger, sheathe any live weapon in the primary slot, turn to face the target, play the lightning-orb-into action, wait out any running action, play the ground-smash out-of action and schedule the next preemptive use from the def's delay; always terminates
// Leaf: ?Update@CAIStateGroup_SummonerLightningAttack@@UAEXXZ
// Link-first (strong-copy rows, 2026-12-22): IS_THING_ALIVE is the shared engine/ThingAlive.h template under its PDB name (FableWin.pdb), kept out
//   of line (_NOINLINE), where the row had a non-template declaration on a local pointer struct.
//   CThing and its component lookup come from engine/CThing.h; AIAction_LookAtThing 0x0097D6F0 and the converting constructor 0x007C2930 take their PDB names.
// Name fix (NF96 part 2, q11460): the local CTCStealth declared SetAsInDanger (CThing* source, long status) and bound a stand-in spelling of 0x00747B80;
//   now the Ego_r.pdb + FableWin.pdb ?SetAsInDanger@CTCStealth@@QAEXABVCThing@@W4EDangerStatus@NStealth@@@Z (engine/CTCStealth.h signature;
//   the reference and the enum push the same words).
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Naming wave 18: the global stand-in g_FramesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0096FCD0, length 568 bytes (0x128 frame: three action temporaries share it).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CVectorMap::LowerBound @ 0x0040F020 (0x36 stealth, ternary
//   pick) / const @ 0x004365B0 (0x46 carrying), CTCStealth::SetAsInDanger @ 0x00747B80, CTCCarrying::GetThingInPrimarySlot
//   @ 0x006A1440, CCreatureAction_SummonerSheatheWeapon ctor @ 0x008CBF00, CCreatureAction_SummonerLightningOrbInto ctor
//   @ 0x008CBD90 / dtor @ 0x00719C30, the ground-smash out-of action ctor @ 0x00970240 (unlabelled), ~CCombatActionBase
//   @ 0x0062E900, AIAction_CombatPerformActionAndWait @ 0x0097DA40, AIAction_LookAtThing @ 0x0097D6F0 (the target passed
//   by value through CIntelligentPointer<const CThing>(const CIntelligentPointer<CThing>&) @ 0x007C2930),
//   IS_THING_ALIVE<CIntelligentPointer<CThing>> @ 0x004CC340 (__fastcall), IsPerformingAnyAction @ 0x006622A0,
//   AIAction_DoNothing @ 0x0097E200, GetPWorld @ 0x008FCFC0 (evaluated for the static CWorld::GetFrame @ 0x0049D870),
//   Terminate @ 0x008FCF40; frame rate global 0x01375550, ftol 0x00BFEA70.
// Layout: Ego_r.pdb CAIStateGroup_SummonerLightningAttack (PTarget +0x14, PDef +0x1c, NextFrameForPreemptiveUse +0x20) over
//   the landed CAIStateGroupBase model (the generated header flattens the vptr into __vftable/_pad bytes); creature flag
//   byte +0x1c8 bit 1 (retail), CSummonerDef +0x38 the lightning delay (retail).
// Shape: the sheathe loop is `for (;;)` with `break`/`continue` exits and `if (result != 1) continue; Terminate(); return;`
//   (keeps retail's unrotated loop and the in-loop Terminate epilogue); every perform result is a NAMED long (an inline
//   `== 1` on the call materialises a bool because of the temporary's destructor); the delay and the frame rate are read
//   into locals before the GetWorldFrame call.
// Naming (NF459, r454b unit with 0x008CBF00): the CCreatureAction_SummonerSheatheWeapon constructor takes `CThingCreatureBase&` (PDB spelling ??0CCreatureAction_SummonerSheatheWeapon@@QAE@AAVCThingCreatureBase@@@Z); the construction passes `*p` for `p`, the same pointer, so the object is unchanged but for the callee name.
#include "fable_compiler.h"
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
class CThingCreatureBase : public CThing { public:
    unsigned char _pad98[0x1c8 - sizeof(CThing)];
    unsigned char CreatureFlags1c8;             // +0x1c8 bit 1: busy (retail)
    bool IsPerformingAnyAction() const;               // 0x006622A0
};
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE_OUTOFLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_ITEM_NE
#include "engine/CIntelligentPointer.h"
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE
#include "rebuild_abi.h"
#include "engine/ThingAlive.h"
inline bool IsTargetAlive(const CIntelligentPointer<CThing>& p)
{
    if (((CThing*)p.GetPItem()) != 0) {
        if (!((CThing*)p.GetPItem())->IsDead())
            return true;
    }
    return false;
}
namespace NStealth {   // Ego_d.pdb LF_ENUM NStealth::EDangerStatus (the enumerators of engine/CTCStealth.h FABLE_RETAIL_NSTEALTH_EDANGERSTATUS)
enum EDangerStatus { DANGER_STATUS_NULL=0, DANGER_STATUS_INVESTIGATING=1, DANGER_STATUS_CHASING=2, DANGER_STATUS_COMBAT=3, DANGER_STATUS_RANGED_COMBAT=4 };
}
class CTCStealth { public:                             // interface 0x36
    void SetAsInDanger(const CThing& source, NStealth::EDangerStatus status);   // 0x00747B80
};
class CTCCarrying { public:                            // interface 0x46
    CThing* GetThingInPrimarySlot() const;            // 0x006A1440
};
class CCreatureActionBase { public:
    virtual void v00();
    unsigned char _body[0xa4];
};
class CCombatActionBase : public CCreatureActionBase { public:
    unsigned char _combat[0x6c];
    virtual ~CCombatActionBase();                       // 0x0062E900
};
class CCreatureAction_SummonerSheatheWeapon : public CCombatActionBase { public:
    unsigned char Flag;                         // +0x114
    CCreatureAction_SummonerSheatheWeapon(CThingCreatureBase& owner);   // 0x008CBF00
};
class CCreatureAction_SummonerLightningOrbInto : public CCombatActionBase { public:
    CBaseIntelligentPointer PTarget;            // +0x114
    CCreatureAction_SummonerLightningOrbInto(CThingCreatureBase& owner, CThing& target);   // 0x008CBD90
    ~CCreatureAction_SummonerLightningOrbInto();   // 0x00719C30
};
class CCreatureAction_SummonerLightningOrbOutOfGroundSmash : public CCombatActionBase { public:
    CCreatureAction_SummonerLightningOrbOutOfGroundSmash(CThingCreatureBase* owner);   // 0x00970240
};
class CWorld { public:
    static long __fastcall GetFrame();                // 0x0049D870
};
class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};
class CSummonerDef { public:
    unsigned char _pad[0x38];
    float LightningPreemptiveDelay;             // +0x38
};
class CAIBrain { public:
    unsigned char _pad[0x18];
    CThingCreatureBase* PCreature;              // +0x18
};
#include "engine/fable_ai_action_enums.h"
class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    CAIBrain* PBrain;                           // +0x04
    long ScriptAIPriority;                      // +0x08
    void* Name_PStringData;                     // +0x0c
    unsigned char Terminated;                   // +0x10
    unsigned char Priority;
    unsigned char Enabled;
    unsigned char _pad_0x13;
protected:
    CWorld& GetWorld() const;                        // 0x008FCFC0 ?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ (Ego_r/FableWin, protected; agentNF16: was GetPWorld)
public:
    void Terminate();                           protected: // 0x008FCF40
    EAIActionReturn AIAction_DoNothing();                         // 0x0097E200
    EAIActionReturn AIAction_LookAtThing(EAIActionRepeat repeat, CIntelligentPointer<const CThing> thing, long frames, float speed);   // 0x0097D6F0
public:
    long AIAction_CombatPerformActionAndWait(CCreatureActionBase* action, bool wait);   // 0x0097DA40
};
struct CAIStateGroup_SummonerLightningAttack : CAIStateGroupBase {
    CIntelligentPointer<CThing> PTarget;           // +0x14
    const CSummonerDef* PDef;                   // +0x1c CDefPointer<const CSummonerDef>
    long NextFrameForPreemptiveUse;             // +0x20
    CThingCreatureBase* GetCreature() const { return PBrain->PCreature; }
    virtual void Update();
};

void CAIStateGroup_SummonerLightningAttack::Update()
{
    if (IsTargetAlive(PTarget) && !(GetCreature()->CreatureFlags1c8 & 2)) {
        CTCStealth* stealth;
        if (((CThing*)PTarget.GetPItem())->GetTC(TCI_STEALTH, &stealth))
            stealth->SetAsInDanger(*GetCreature(), NStealth::DANGER_STATUS_RANGED_COMBAT);
        const CTCCarrying* carrying;
        if (((const CThing*)GetCreature())->PeekTC(TCI_CARRYING, &carrying)) {
            for (;;) {
                CThing* weapon = carrying->GetThingInPrimarySlot();
                if (!weapon)
                    break;
                if (weapon->IsDead())
                    continue;
                long result = AIAction_CombatPerformActionAndWait(&CCreatureAction_SummonerSheatheWeapon(*GetCreature()), false);
                if (result != 1)
                    continue;
                Terminate();
                return;
            }
        }
        if (IsTargetAlive(PTarget)) {
            if (AIAction_LookAtThing(ACTION_REPEAT_UNTIL_FINISHED, PTarget, 1, 0.013888889f) != 1) {
                if (IS_THING_ALIVE(PTarget)) {
                    CThingCreatureBase* creature = GetCreature();
                    long result = AIAction_CombatPerformActionAndWait(&CCreatureAction_SummonerLightningOrbInto(*creature, *((CThing*)PTarget.GetPItem())), false);
                    if (result == 1) {
                        Terminate();
                        return;
                    }
                }
                while (GetCreature()->IsPerformingAnyAction()) {
                    if (AIAction_DoNothing() == 1) {
                        Terminate();
                        return;
                    }
                }
                long result = AIAction_CombatPerformActionAndWait(&CCreatureAction_SummonerLightningOrbOutOfGroundSmash(GetCreature()), false);
                if (result != 1) {
                    float delay = PDef->LightningPreemptiveDelay;
                    CWorld* world = &GetWorld();
                    long fps = CMainGameComponent::GetConstantFPS();
                    NextFrameForPreemptiveUse = (long)((float)world->GetFrame() + (float)fps * delay);
                }
            }
        }
    }
    Terminate();
}