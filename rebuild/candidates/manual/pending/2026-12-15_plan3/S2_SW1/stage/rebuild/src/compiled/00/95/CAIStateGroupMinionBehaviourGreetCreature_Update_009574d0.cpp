// CAIStateGroup_MinionBehaviourGreetCreature::Update() -- while the creature to greet is alive, turn to face it;
// Leaf: ?Update@CAIStateGroup_MinionBehaviourGreetCreature@@UAEXXZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// once facing, play the STANDARD_WAVE animation and wait for it; finish the update either way.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009574D0, length 239 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (IS_THING_ALIVE, twice), CAIStateGroupBase::AIAction_LookAtThing
// @ 0x0097D6F0 (repeat 1, by-value CIntelligentPointer copy built in its argument slot: ctor @ 0x00A01B10, vtable
// 0x01237F1C, SetPItem @ 0x00A01B90; flags 0xB, turn speed 1/72), CCharString(const char*, long) @ 0x0099EBF0
// ("STANDARD_WAVE" @ 0x012593EC), CCreatureAction_PlayAnimation(creature, anim, float, sound, ...) @ 0x00843A80,
// CAIStateGroupBase::AIAction_PerformActionAndWait @ 0x0097DB70, ~CCreatureActionBase @ 0x00693EF0, ~CCharString
// @ 0x0099EAE0, the state-group finish call @ 0x008FCF40 (manifest "CXMVPlaybackInfo" is propagated and wrong).
// Shape: a NAMED CCharString in the inner block; the action result is a named long (compared after the action dtor); `if (result != 2) { Terminate(); return; }` inside the block
// (Terminate before the string dtor on that path), the common Terminate after it. No engine header.
// Name fix (agentNF7 2026-11-10): the local CIntelligentPointer wrapper structs replaced by the shared CIntelligentPointer<T> (engine/CIntelligentPointer.h), so the vtables bind ??_7?$CIntelligentPointer@VCThing@@@@6B@ 0x01238C6C / ??_7?$CIntelligentPointer@$$CBVCThing@@@@6B@ 0x01237F1C.
class CThing;
class CThingCreatureBase;

class CBaseObject;
#include "engine/EAIAction.h"
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#include "engine/CIntelligentPointer.h"

// CIntelligentPointerConstThing = the shared CIntelligentPointer<const CThing> (engine/CIntelligentPointer.h).
class CCharString { public:
    void* m_pData;
    CCharString(const char* text, long length = -1);    // 0x0099EBF0
    ~CCharString();                                 // 0x0099EAE0
};

class CSoundPair { public:
    long m_first;
    long m_second;
    CSoundPair() : m_first(0), m_second(0) { }
};

class CCreatureActionBase { public:
    virtual void v00();
    unsigned char _body[0xa4];                      // +0x04..+0xa7
    virtual ~CCreatureActionBase();                         // 0x00693EF0
};

class CCreatureAction_PlayAnimation : public CCreatureActionBase { public:
    unsigned char _anim[0x0c];                      // +0xa8..+0xb3
    CCreatureAction_PlayAnimation(CThingCreatureBase& creature, const CCharString& animation, float blend,
        const CSoundPair& sound, bool a, bool b, bool c, long d, long e);   // 0x00843A80
};

class CAIBrain { public:
    unsigned char _pad[0x18];
    CThingCreatureBase* PCreature;                  // +0x18
};

class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    CAIBrain* PBrain;                               // +0x04
    unsigned char _pad[0x0c];                       // +0x08..+0x13
    CThingCreatureBase* GetCreature() const { return PBrain->PCreature; }
    protected: EAIActionReturn AIAction_LookAtThing(EAIActionRepeat repeat, CIntelligentPointer<const CThing> thing, long flags, float turnSpeed); public:   protected: // 0x0097D6F0
    EAIActionReturn AIAction_PerformActionAndWait(const CCreatureActionBase& action, bool flag); public:   // 0x0097DB70 (EAIActionReturn)
    void Terminate();                               // 0x008FCF40 ?Terminate@CAIStateGroupBase@@QAEXXZ (Ego_r / FableWin; the donor Update calls it)
};

struct CThingAlive { unsigned char _pad[0x91]; unsigned char m_flags91; };

inline bool IS_THING_ALIVE(const CBaseIntelligentPointer& p)
{
    if (((CThing*)p.GetPItem()) != 0) {
        if (!(((CThingAlive*)p.GetPItem())->m_flags91 & 1))
            return true;
    }
    return false;
}

struct CAIStateGroup_MinionBehaviourGreetCreature : CAIStateGroupBase {
    CIntelligentPointer<const CThing> PCreatureToGreet; // +0x14
    virtual void Update();   // virtual: RTTI slot, Ego_r / FableWin `U` (plan 3 kit SW1)
};

void CAIStateGroup_MinionBehaviourGreetCreature::Update()
{
    if (IS_THING_ALIVE(PCreatureToGreet) && AIAction_LookAtThing(ACTION_REPEAT_UNTIL_FINISHED, PCreatureToGreet, 0xb, 0.013888889f) == 2) {
        CCharString animation("STANDARD_WAVE");
        long result = AIAction_PerformActionAndWait(CCreatureAction_PlayAnimation(*GetCreature(), animation, 0.0f,
                CSoundPair(), false, true, false, 0, 0), false);
        if (result != 2) {
            Terminate();
            return;
        }
    }
    Terminate();
}