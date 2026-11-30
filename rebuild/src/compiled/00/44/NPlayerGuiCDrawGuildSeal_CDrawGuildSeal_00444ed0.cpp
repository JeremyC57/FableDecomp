// NPlayerGui::CDrawGuildSeal::~CDrawGuildSeal() -- implicit destructor: the message queue, the level-up position vector's storage, then CDrawBase's primitive-handle vector (virtual element destructors, then free the storage)
// Leaf: ??1CDrawGuildSeal@NPlayerGui@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00444ED0, plain `ret` (thiscall).
// Callees: ~deque<pair<CCharString, long> > @ 0x004432B0 (the queue's container, out of line; manifest
// "CBankFileAsyncData::FreeBuffer" is propagated), free @ 0x00BFEA14; the handle destructors run through vtable slot 0.
// Label: the catalog "AsyncData_Destructor" is behavioural. Callers: the `scalar deleting destructor' 0x00445390 and the
// CCountedPointer deleter 0x004454E0, whose Reset (0x00445520) the CPlayerGui constructor uses for the member it fills with
// `new (0x90) CDrawGuildSeal` (ctor 0x00651904, landed).
// Names: Ego_r.pdb (0x00450E00) and FableWin.pdb (0x01A8D6C0) ??1CDrawGuildSeal@NPlayerGui@@QAE@XZ.
// Layout (engine/NPlayerGui_CDrawGuildSeal.h, both PDB records, sizeof 144 asserted): CDrawBase::PrimitiveHandles +0x1C, Enabled +0x28,
// ReadyToLevelUp +0x29, FlashAlpha +0x2A, FlashCycles +0x2C, FadeInOut +0x30 (trivial destructor), ReminderTime +0x4C, LevelUpPositions
// +0x50 (vector<C2DVector>: trivial elements, so only the storage is freed), LevelUpGraphic +0x5C, CurrentMessageEndFrame +0x60,
// NextMessageDelayEndFrame +0x64, Messages +0x68 (queue<pair<CCharString, long> > over a 0x28-byte STLport deque).
// Shape (HP23, 2026-11-30, 0x00441CB0's form): the header's user destructor is dropped by the new opt-in
//   FABLE_RETAIL_NPLAYERGUI_CDRAWGUILDSEAL_IMPLICIT_DTOR, so VC7.1 emits the compiler-generated destructor (no vtable store, as retail)
//   out of line for CCountedPointer<CDrawGuildSeal>::DeleteData, which alone is instantiated to make the TU emit it (R499-3b). Was a
//   row-local model of CDrawBase / CDrawGuildSeal / the STLport containers.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_QUEUE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWGUILDSEAL_PASS23
#define FABLE_RETAIL_NPLAYERGUI_CDRAWGUILDSEAL_IMPLICIT_DTOR
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
class CEnginePrimitivePrepareInfo;   // Draw's parameter type (engine/CEnginePrimitivePrepareInfo.h defines it; a forward declaration emits nothing)
#include "engine/NPlayerGui_CDrawGuildSeal.h"
#include "engine/CCountedPointer.h"
// HP23: the queue's deque destructor is retail's out-of-line 0x004432B0 (landed on its own fitted model, 150 bytes); declaring the explicit
// specialization (the landed `template<> ...::~_List_base();` form) keeps this TU from emitting a second copy from the shared STLport body
// (154 bytes, NEQ: its __destroy_aux call is not retail's fastcall form). The call names the same symbol either way.
template<> std::deque<std::pair<CCharString, long>, std::allocator<std::pair<CCharString, long> > >::~deque();

template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CDrawGuildSeal>::DeleteData(void*);   // 0x004454E0
