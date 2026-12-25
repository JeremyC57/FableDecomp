// NCreatureMode::CModeOutOfActionBase::~CModeOutOfActionBase() -- store the class vtable; if the mode's emitter thing still exists and is not dead, kill it; then destroy the PEmitter pointer and run ~CModeStandBase
// Leaf: ??1CModeOutOfActionBase@NCreatureMode@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D7580, 72 bytes, thiscall, tail `jmp ~CModeStandBase`.
// Identity (proven): (1) it stores the NCreatureMode::CModeOutOfActionBase vtable 0x0126743C (rtti-vtables.tsv; the landed
//   CModeStunned ctor 0x00740160 builds the same base with that vtable) first; its callers are the class's own ??_G 0x0073DA30
//   and the derived scalar deleting destructors 0x00740220 / 0x00740310 (CModeStunned / CModeDazed); (2) Ego_r.pdb / FableWin.pdb
//   ??1CModeOutOfActionBase@NCreatureMode@@UAE@XZ, and Ego_r's CModeOutOfActionBase = CModeStandBase (0x68) + RecoveryCount +0x68,
//   Recoverable +0x6C, PEmitter (CIntelligentPointer<CThing>) +0x6D: the unaligned `lea esi,[edi+6Dh]` here.
//   The catalog label "CModeOutOfActionBase::~CModeOutOfActionBase" lacks the NCreatureMode namespace.
// Callees: CBaseIntelligentPointer::GetPItem() const 0x00A01B50 (Ego_r ?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ; three
//   calls: CIntelligentPointer<CThing>::GetPItem is inline over it), CThing::Kill(bool) 0x004C9B80 (Ego_r ?Kill@CThing@@QAEX_N@Z),
//   CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10 (the member's implicit CIntelligentPointer<CThing> dtor stores no
//   vtable), CModeStandBase::~CModeStandBase 0x0073D860 (Ego_r ??1CModeStandBase@@UAE@XZ, global namespace).
// Shape: `if (PEmitter.GetPItem() && !PEmitter.GetPItem()->IsDead()) PEmitter.GetPItem()->Kill(true);` -- IsDead (FableWin
//   ?IsDead@CThing@@QBE_NXZ, inline in release) tests CThing::Dead (+0x91 bit 0, Ego_r +0xA1).
// Layout: CModeStandBase is engine/CModeStandBase.h's 0x68 bytes, but that header is flattened (vptr as a data member), so a
//   local polymorphic base stands in; the out-of-action members are byte-packed (pack(1), PDB offset 109 = +0x6D).
// Class (account C, 2026-12-24): the shared engine/NCreatureMode_CModeOutOfActionBase.h in place of the local copies; the class table 0x0126743c has retail's 16 slots.
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/NCreatureMode_CModeOutOfActionBase.h"
#pragma auto_inline(off)   // the deleting destructor 0x0073DA30 calls it
namespace NCreatureMode {
CModeOutOfActionBase::~CModeOutOfActionBase()
{
    if (PEmitter.Get() && !PEmitter.Get()->IsDead())
        PEmitter.Get()->Kill(true);
}
}
#pragma auto_inline(on)
