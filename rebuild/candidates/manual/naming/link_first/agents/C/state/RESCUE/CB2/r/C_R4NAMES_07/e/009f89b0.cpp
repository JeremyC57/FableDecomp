// std::_List_base::clear() -- free every graphic data-bank entry of the bank manager's list (counted bank released, bank handle string destroyed) and relink the sentinel to itself
// Instantiation: std::_List_base<CGraphicBankManager::CGraphicDataBankInfo,std::allocator<CGraphicBankManager::CGraphicDataBankInfo> >::clear
// Leaf: ?clear@?$_List_base@VCGraphicDataBankInfo@CGraphicBankManager@@
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F89B0, 97 bytes (+ int3 padding), thiscall, plain `ret`.
// Identity: called by ~CGraphicBankManager 0x009F86C0 (call 0x009F8710) and the STLport `~list` body 0x009F8A90 (catalogued
//   as the propagated CActiveFile::OnReadFinished). Element = Ego_r.pdb CGraphicBankManager::CGraphicDataBankInfo (Init
//   +0x00, a 0x2c-byte POD CGraphicDataBankInit; BankHandle +0x2c; GraphicDataBank +0x30). The catalog label
//   `remove_if<NEntityEvents::CConvFilterToCP<..> >` is propagated.
// Callees: the count block's DeleteFunc, operator delete @ 0x00BFE9BC (the count block), CCharString::~CCharString @
//   0x0099EAE0, free @ 0x00BFEA14 (the node).
// Shape: STLport 4.x `_List_base::clear()` (as 0x00A17390): the implicit ~CGraphicDataBankInfo releases GraphicDataBank
//   first, then destroys BankHandle.
// TU: one unit with 0x009F8A90, 0x009F8AD0 (Option S thin rows): caller and function carry the same names, as in one retail
//   object file.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFCLASS
#define FABLE_RETAIL_CGRAPHICBANKMANAGER_BANKINFO
#include "stlport/fable_containers.h"
#include "engine/CGraphicBankManager.h"
typedef CGraphicBankManager::CGraphicDataBankInfo Element;
template void std::_List_base<Element, std::allocator<Element> >::clear();
template std::_List_base<Element, std::allocator<Element> >::~_List_base();
template std::list<Element, std::allocator<Element> >::~list();
