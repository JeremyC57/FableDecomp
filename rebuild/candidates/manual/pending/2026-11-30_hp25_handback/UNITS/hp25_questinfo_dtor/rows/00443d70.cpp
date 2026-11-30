// NPlayerGui::CDrawQuestInfo::~CDrawQuestInfo() -- implicit destructor: the quest-element list, the Text and Name strings, the oracle primitive handles, the oracle-symbol list, then CDrawBase's primitive-handle vector
// Leaf: ??1CDrawQuestInfo@NPlayerGui@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00443D70, length 147 bytes, plain `ret` (thiscall). Callers: the `scalar deleting
//   destructor' 0x00444EB0 and the CCountedPointer<CDrawQuestInfo> deleter 0x00445370, stored by Reset 0x00445470, which
//   CPlayerGui::CPlayerGui 0x0043B570 calls on `new (0x5C) CDrawQuestInfo` (ctor 0x0064F659) for CPlayerGui::PDrawQuestInfo.
// Callees: _List_base<CCountedPointer<CQuestInfoElement> >::clear() @ 0x00441140 (out of line), free @ 0x00BFEA14,
//   CWideString::~CWideString @ 0x0099B510, _List_base<long>::~_List_base @ 0x0042AB73 (out of line); the handle destructors run
//   through vtable slot 0 (`push 0 ; call [vptr]`).
// Names: Ego_r.pdb ??1CDrawQuestInfo@NPlayerGui@@QAE@XZ (0x00451240) and FableWin.pdb (0x01A8D340). The catalog's
//   "EventConversation_Destructor" label is behavioural.
// Layout (engine/NPlayerGui_CDrawQuestInfo.h, Ego_r members, retail sizeof 0x5C asserted): CDrawBase::PrimitiveHandles +0x1C, GuiMode
//   +0x28, FadeInTimer +0x2C, MiniModeTimer +0x30, MiniMode +0x34, FramesUntilMiniMode +0x38, MiniGameElementIndex +0x3C, OracleSymbols
//   +0x40, OraclePrimitiveHandles +0x44, Name +0x50, Text +0x54, Elements +0x58.
// Shape (HP25, 2026-11-30, 0x004420D0's form): neither class declares a destructor (CDrawBase's vtable has no destructor slot), so VC7.1
//   emits the compiler-generated destructor (no vtable store, as retail) out of line for CCountedPointer<CDrawQuestInfo>::DeleteData,
//   which alone is instantiated to make the TU emit it (R499-3b). STLport 4.6 _List_base::clear() is declared only
//   (FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE; retail calls the instantiation at 0x00441140), and the list<long> instantiation's
//   destructor is a declaration-only explicit specialization (RHP23-2's form; retail calls 0x0042AB73). Was a row-local record model
//   with a strong stand-in caller DestroyDrawQuestInfo.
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
