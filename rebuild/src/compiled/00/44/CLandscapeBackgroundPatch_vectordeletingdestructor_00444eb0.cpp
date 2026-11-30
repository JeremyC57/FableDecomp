// NPlayerGui::CDrawQuestInfo::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated non-virtual deleting destructor: the implicit destructor (out of line, 0x00443D70), then operator delete when bit 0 is set
// Leaf: ??_GCDrawQuestInfo@NPlayerGui@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00444EB0, 30 bytes, `ret 4`; unreferenced in retail (like its siblings 0x00443010 / 0x00444E90).
//   Was the stand-in ?VecDel@T@@QAEPAXI@Z calling the row-local stand-in ?Dtor_00443d70@T@@QAEXXZ (no reloc_bindings line).
// Identity: its one call relocates to 0x00443D70, ~CDrawQuestInfo (Ego_r / FableWin), which the deleter 0x00445370 also calls; FableWin.pdb
//   ??_GCDrawQuestInfo@NPlayerGui@@QAEPAXI@Z (0x01A8C3E0, in the player_gui ??_G run). Non-virtual (`QAE`). Ego_r.pdb has no ??_G names (one PDB,
//   owner 2026-11-30).
// Shape (HP25, 2026-11-30, 0x00444E90's form): the TU instantiates CCountedPointer<CDrawQuestInfo>::DeleteData (retail 0x00445370), whose
//   `delete static_cast<T*>(data)` makes VC7.1 emit this ??_G COMDAT; the implicit destructor stays an out-of-line call in both.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CIntelligentPointer.h"
#include "engine/NPlayerGui_CDrawQuestInfo.h"
#include "engine/CCountedPointer.h"

// Retail calls the list<long> base destructor COMDAT out of line (0x0042AB73); declared only, so this TU emits no copy of its own.
template<> std::_List_base<long, std::allocator<long> >::~_List_base();

template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CDrawQuestInfo>::DeleteData(void*);   // 0x00445370
