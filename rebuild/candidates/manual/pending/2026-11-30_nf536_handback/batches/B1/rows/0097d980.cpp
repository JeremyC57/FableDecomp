// CAIStateGroupBase::AIAction_PumpCombatActions() -- unless stopping, post a brain output with the pump-combat-actions flag (0x20), yield once, and report 1 (stopping) or 4 (pumped)
// Leaf: ?AIAction_PumpCombatActions@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@XZ
// Naming (NF536, 2026-11-30): Ego_r.pdb / FableWin.pdb ?AIAction_PumpCombatActions@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@XZ (protected, an
//   EAIActionReturn result); engine/CAIStateGroupBase.h declares `EAIActionReturn AIAction_PumpCombatActions();` protected (NF533-1: the header's
//   declaration mangles to the new self; the row-local model is respelled: access and the result type from engine/EAIAction.h, 1 =
//   AI_ACTION_TERMINATE_PROCESS, 4 = AI_ACTION_IN_PROGRESS). Was self ?AIAction_PumpCombatActions@CAIStateGroupBase@@QAEJXZ.
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0097D980, length 177 bytes (+ int3 padding).
// Callees: CAIStateGroupBase::IsStopping @ 0x008FD010 (twice), CBrainOutput::CBrainOutput @ 0x00835620,
// CAIBrain::SetOutput(const CBrainOutput&) @ 0x0088B8F0, PBrain virtual slot 2 (+0x08, yield),
// CBaseIntelligentPointer::~CBaseIntelligentPointer @ 0x00A01C10 (output +0x40), operator delete @ 0x00BFE9BC.
// Shape: the implicit ~CBrainOutput is inlined on both returns (member order reversed: +0x40 pointer, then the
// CCountedPointer at +0x20 whose block {count, destroy, object} is released with the member re-read after each store;
// the dead zero stores of the counted pointer are dropped on the stack object).
class CThing;

class CBaseObject;
class CBaseObjectPointer;
#include "engine/EAIAction.h"
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"

struct CCountBlock                                  // CCountedPointer's shared block
{
    long Count;                                     // +0x00
    void (__fastcall* Destroy)(void* object);       // +0x04
    void* Object;                                   // +0x08
};

struct CCountedPointer                              // CCountedPointer<..> {object, block}
{
    void* Object;                                   // +0x00
    CCountBlock* Block;                             // +0x04
    void Reset(void* object);                       // 0x00668D90
    ~CCountedPointer()
    {
        if (Block)
        {
            --Block->Count;
            if (Block->Count == 0)
            {
                Block->Destroy(Block->Object);
                delete Block;
            }
        }
        Object = 0;
        Block = 0;
    }
};

class CBrainOutput                                 // 0x48 bytes
{ public:
    unsigned long Flags;                            // +0x00 (8: perform action, 0x20: pump combat actions)
    unsigned char _pad04[0x20 - 0x04];
    CCountedPointer PAction;                        // +0x20
    unsigned char _pad28[0x40 - 0x28];
    CBaseIntelligentPointer PTarget;                // +0x40 CIntelligentPointer<const CThing>
    CBrainOutput();                                 // 0x00835620

};

class CAIBrain
{ public:
    virtual void v00(); virtual void v01();
    virtual bool SuspendSuspendableProcess();                           // slot 2 (+0x08) 0x00A44840 ?SuspendSuspendableProcess@CSuspendableProcessMicrothread@@UAE_NXZ (Ego_r.pdb + FableWin.pdb, inherited; was the stand-in Yield; name-fix 2026-11-12)
    unsigned char _pad04[0x18 - 0x04];
    CThing* Creature;                               // +0x18
    void SetOutput(const CBrainOutput& output);  // 0x0088B8F0 ?SetOutput@CAIBrain@@QAEXABVCBrainOutput@@@Z (Ego_r.pdb + FableWin.pdb; was the stand-in SetOutput; name-fix 2026-11-12) (manifest "CQuestManager::RemoveAvailableQuestCardType" is propagated)
};

class CAIStateGroupBase
{ public:
    virtual void v00();
    CAIBrain* PBrain;                               // +0x04
    unsigned char _pad08[0x0c];                     // +0x08
protected:
    bool IsStopping() const;                              // 0x008FD010 (Ego_r.pdb protected const)
    EAIActionReturn AIAction_PumpCombatActions();
};

EAIActionReturn CAIStateGroupBase::AIAction_PumpCombatActions()
{
    if (IsStopping())
        return AI_ACTION_TERMINATE_PROCESS;
    CBrainOutput output;
    output.Flags |= 0x20;
    PBrain->SetOutput(output);
    PBrain->SuspendSuspendableProcess();
    if (IsStopping())
        return AI_ACTION_TERMINATE_PROCESS;
    return AI_ACTION_IN_PROGRESS;
}