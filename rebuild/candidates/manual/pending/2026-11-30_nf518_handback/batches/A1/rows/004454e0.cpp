// CCountedPointer<NPlayerGui::CDrawGuildSeal>::DeleteData(void* data) -- the counted pointer's per-type deleter: `delete (T*)data`,
// null-guarded; the implicit ~CDrawGuildSeal is called out of line (0x00444ED0), then operator delete 0x00BFE9BC.
// Leaf: ?DeleteData@?$CCountedPointer@VCDrawGuildSeal@NPlayerGui@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004454E0, a static __fastcall member (data in ecx), plain `ret`. Only its address is used: the
//   one reference in the image is CCountedPointer<NPlayerGui::CDrawGuildSeal>::Reset 0x00445520 storing it as the count block's
//   DeleteFunc (no rel32 caller).
// Name fix (NF518, R514-1 / RHP23-1): was the free stand-in `extern "C" void __fastcall OnDie(T*)` (@OnDie@4, a made-up name shared by the
//   other drawers' deleters) over a local `T::Cleanup_00444ed0`. Ego_r.pdb + FableWin.pdb ?DeleteData@?$CCountedPointer@VCDrawGuildSeal@NPlayerGui@@@@SIXPAX@Z;
//   Ego_r CPlayerGui::PDrawGuildSeal is CCountedPointer<NPlayerGui::CDrawGuildSeal>. The form is NF517's 0x00443890 (J1) with the
//   preamble of HP23's drawer pair 0x00444ED0 / 0x00445390 (whose objects already carry this DeleteData copy): the drawer's `??1` is the
//   landed 0x00444ED0 ??1CDrawGuildSeal@NPlayerGui@@QAE@XZ through engine/NPlayerGui_CDrawGuildSeal.h.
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
// RHP23-2: the queue's deque destructor is retail's out-of-line 0x004432B0 (its own landed row); this row-local declaration-only explicit
// specialization keeps the TU from emitting a second copy from the shared STLport body (NEQ). The call names the same symbol either way.
template<> std::deque<std::pair<CCharString, long>, std::allocator<std::pair<CCharString, long> > >::~deque();

template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CDrawGuildSeal>::DeleteData(void*);
