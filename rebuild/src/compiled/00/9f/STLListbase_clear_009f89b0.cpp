// std::_List_base::clear() -- free every graphic data-bank entry of the bank manager's list (counted bank released, bank handle string destroyed) and relink the sentinel to itself
// Name: the STLport 4.6 form of this body on its real element type (no PDB name set lists this instance).
// Leaf: ?clear@?$_List_base@VCGraphicDataBankInfo@CGraphicBankManager@@V?$allocator@VCGraphicDataBankInfo@CGraphicBankManager@@@std@@@std@@QAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F89B0, 97 bytes (+ int3 padding), thiscall, plain `ret`.
// Identity: called by ~CGraphicBankManager 0x009F86C0 (at 0x009F8710), ~_List_base 0x009F8A90 (at 0x009F8A93) and ~list 0x009F8AD0
//   (at 0x009F8AD3). Element = Ego_r.pdb CGraphicBankManager::CGraphicDataBankInfo (Init +0x00, the 0x2c bytes of a
//   CGraphicDataBankInit; BankHandle +0x2c; GraphicDataBank +0x30).
// Callees: the count block's DeleteFunc, operator delete @ 0x00BFE9BC (the count block), CCharString::~CCharString @
//   0x0099EAE0, free @ 0x00BFEA14 (the node).
// Shape: STLport 4.x `_List_base::clear()` (as 0x00A17390): the implicit ~CGraphicDataBankInfo releases GraphicDataBank
//   first, then destroys BankHandle.
// TU: one unit with 0x009F8A90, 0x009F8AD0 (Option S thin rows): caller and function carry the same names, as in one retail
//   object file.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFCLASS
#define FABLE_RETAIL_CGRAPHICBANKMANAGER_BANKINFO
#define FABLE_RETAIL_CCOUNTEDPOINTER_CGRAPHICDATABANK_RELEASEDATA_SIZE_BODY
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
// Fidelity: scaffolding, not retail: this unit expands both functions, and the compiler still writes a pick-any copy of each. Fable.exe has the copies of a
// unit built for size: ~CCountedPointer<CGraphicDataBank> 0x004194B5 and ReleaseData 0x00419108 (its body is the switch above). The text is the header's own.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template<> inline CCountedPointer<CGraphicDataBank>::~CCountedPointer() { ReleaseData(); }
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#include "engine/CGraphicBankManager.h"
typedef CGraphicBankManager::CGraphicDataBankInfo Element;
template void std::_List_base<Element, std::allocator<Element> >::clear();
template std::_List_base<Element, std::allocator<Element> >::~_List_base();
template std::list<Element, std::allocator<Element> >::~list();
