// Leaf: ?GetExclusiveQuestScriptName@CGameScriptInterface@@UBEABVCCharString@@XZ
// NF558 (2026-11-30, callee NAME_FIX R499-2): retail tail-jumps (`mov ecx,[0x013B89FC] ; jmp 0x004B0540`) to the const
//   CQuestManager::GetActiveExclusiveQuestName, as Ego_r 0x008D01C0 (jmp 0x004B53A0) and FableWin 0x02AACB20 call
//   ?GetActiveExclusiveQuestName@CQuestManager@@QBEABVCCharString@@XZ; the row-local declaration was non-const (QAE).
class CCharString;
// Name fix (agentNF7 2026-11-10): 0x013B89FC bound as the PDB's CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass through the shared engine/CTBaseSingletonNoDefaultAlloc.h (was a private stand-in global).

class CQuestManager
{
public:
    const CCharString& GetActiveExclusiveQuestName() const;   // 0x004B0540 (Ego_r / FableWin QBE)
};

// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"

#include "engine/CTBaseSingletonNoDefaultAlloc.h"
// 0x013B89FC = CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass (private static; reached through the public inline Get())

const CCharString&
CGameScriptInterface::GetExclusiveQuestScriptName() const
{
    return (&CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get())
        ->GetActiveExclusiveQuestName();
}
