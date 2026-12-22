// CTCActivationReceptorBase::~CTCActivationReceptorBase() -- the compiler-generated destructor: the vector at +0x10 (Triggers) frees its storage, then the out-of-line ~CTCBase
// Leaf: ??1CTCActivationReceptorBase@@UAE@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x004DE60A. Identity: its callers are the scalar deleting destructors of the class 0x007F7A50 and of its Chest, CreatureGenerator, Door and
//   Relay subclasses 0x004E080B, 0x004E0844, 0x004E08AB, 0x004E08E4; Ego_r.pdb / FableWin.pdb ??1CTCActivationReceptorBase@@UAE@XZ.
//   Was CTCInventoryItem::OnDie, a row-local stand-in.
// Compiler-generated (owner ruling 2026-12-19, EXTRA_RULES): the Ego_r.pdb and FableWin.pdb type records flag ~CTCActivationReceptorBase compiler-generated
//   (LF_ONEMETHOD attr 0x107, compgenx), and the retail body stores no vftable of its own.
// Callees: free 0x00BFEA14 (the STLport malloc allocator), CTCBase::~CTCBase 0x00686830.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_ACTIVATION_RECEPTOR_FRAME_PASS32
#include "engine/CTCActivationReceptorBase.h"

// Fidelity: scaffolding, not retail: the class declares no destructor (retail's stores no vtable); a qualified
// call makes VC7.1 emit the implicit destructor's COMDAT, as the deleting destructors' calls do in retail.
void DestroyCTCActivationReceptorBase(CTCActivationReceptorBase* receptor)
{
    receptor->CTCActivationReceptorBase::~CTCActivationReceptorBase();
}
