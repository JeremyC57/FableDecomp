// CAIStateGroup_MinionReactToBurglary::Update() -- turn to face the burglar; once facing, play the ST_SURPRISED
// Leaf: ?Update@CAIStateGroup_MinionReactToBurglary@@UAEXXZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// animation (sound pair 0x2B); then hand control back (0x008FCF40).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00958000, length 189 bytes (+ int3 padding).
// Callees: CAIStateGroupBase::AIAction_LookAtThing @ 0x0097D6F0 (repeat 1, the by-value CIntelligentPointer
// copy built in its argument slot: ctor @ 0x00A01B10, vtable 0x01237F1C, SetPItem(GetPItem()) @ 0x00A01B90/0x00A01B50,
// flags 0x23, turn speed 1/72), CCharString(const char*, long) @ 0x0099EBF0 ("ST_SURPRISED" @ 0x01294E38),
// CCreatureAction_PlayAnimation ctor @ 0x008424F0, CAIStateGroupBase::AIAction_PerformAction @ 0x0097D8B0,
// ~CCreatureActionBase @ 0x00693EF0, ~CCharString @ 0x0099EAE0, the state-group finish call @ 0x008FCF40
// (manifest "CXMVPlaybackInfo" is propagated and wrong).
// Shape: the `== 2 && PerformAction(&temporary...)` full expression keeps the temporaries' construction flags in ebx
// (`mov ebx,3`, `test bl,2` / `test bl,1` before each destructor); the animation name is an IMPLICIT CCharString
// conversion temporary (a literal argument), which VC7.1 builds before every other argument. No engine header.
// Name fix (agentNF7 2026-11-10): the local CIntelligentPointer wrapper structs replaced by the shared CIntelligentPointer<T> (engine/CIntelligentPointer.h), so the vtables bind ??_7?$CIntelligentPointer@VCThing@@@@6B@ 0x01238C6C / ??_7?$CIntelligentPointer@$$CBVCThing@@@@6B@ 0x01237F1C.
// Naming (NF568, F567-4): the PlayAnimation constructor 0x008424F0 binds its PDB spelling (Ego_r 0x0051CA00 + FableWin 0x01DDEED0)
//   ??0CCreatureAction_PlayAnimation@@QAE@AAVCThingCreatureBase@@ABVCCharString@@ABVCSoundPair@@_N33JJ@Z (was the pointer stand-in); the
//   creature goes by reference as the PDB declares (R489-3).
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
    CSoundPair(long first, long second) : m_first(first), m_second(second) { }
};

class CCreatureActionBase { public:
    virtual void v00();
    unsigned char _body[0xa4];                      // +0x04..+0xa7
    virtual ~CCreatureActionBase();                         // 0x00693EF0
};

class CCreatureAction_PlayAnimation : public CCreatureActionBase { public:
    unsigned char _anim[0x0c];                      // +0xa8..+0xb3
    CCreatureAction_PlayAnimation(CThingCreatureBase& creature, const CCharString& animation,
        const CSoundPair& sound, bool a, bool b, bool c, long d, long e);   // 0x008424F0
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
    protected: EAIActionReturn AIAction_LookAtThing(EAIActionRepeat repeat, CIntelligentPointer<const CThing> thing, long flags, float turnSpeed); public:   // 0x0097D6F0
protected:
    EAIActionReturn AIAction_PerformAction(const CCreatureActionBase& action);   // 0x0097D8B0 (NF35: Ego_r + FableWin IAE?AW4EAIActionReturn@@ABVCCreatureActionBase@@@Z) (EAIActionReturn)
public:
    void Terminate();                               // 0x008FCF40 ?Terminate@CAIStateGroupBase@@QAEXXZ (Ego_r / FableWin; the donor Update calls it)
};

struct CAIStateGroup_MinionReactToBurglary : CAIStateGroupBase {
    CIntelligentPointer<const CThing> PBurglar;         // +0x14
    virtual void Update();   // virtual: RTTI slot, Ego_r / FableWin `U` (plan 3 kit SW1)
};

void CAIStateGroup_MinionReactToBurglary::Update()
{
    AIAction_LookAtThing(ACTION_REPEAT_UNTIL_FINISHED, PBurglar, 0x23, 0.013888889f) == 2 &&
        AIAction_PerformAction(CCreatureAction_PlayAnimation(*GetCreature(), "ST_SURPRISED",
            CSoundPair(0x2b, 0x2b), false, true, false, 0, 0));
    Terminate();
}