// NPlayerGui::CDrawGuildSeal::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated non-virtual deleting destructor: the implicit destructor (out of line, 0x00444ED0), then operator delete when bit 0 is set
// Leaf: ??_GCDrawGuildSeal@NPlayerGui@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00445390, 30 bytes, `ret 4`; unreferenced in retail (like its siblings 0x00442960 / 0x00442DA0).
//   Was the stand-in T::VecDel calling the stand-in ?Dtor_00444ed0@T@@QAEXXZ (no reloc_bindings line).
// Identity: its one call relocates to 0x00444ED0, ~CDrawGuildSeal (Ego_r / FableWin), which the deleter 0x004454E0 also calls; FableWin.pdb
//   ??_GCDrawGuildSeal@NPlayerGui@@QAEPAXI@Z (0x01A8C420, in the player_gui ??_G run). Non-virtual (`QAE`). Ego_r.pdb has no ??_G names
//   (one PDB, owner 2026-11-30).
// Shape (HP23, 2026-11-30, 0x00442DA0's form): the TU instantiates CCountedPointer<CDrawGuildSeal>::DeleteData (retail 0x004454E0), whose
//   `delete static_cast<T*>(data)` makes VC7.1 emit this ??_G COMDAT; the implicit destructor stays an out-of-line call in both.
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
