// public: __thiscall std::_List_base<class CDefPointer<class CAppearanceModifierDef const>, class std::allocator<class CDefPointer<class CAppearanceModifierDef const>>>::_List_base<class CDefPointer<cla
// Leaf: ??0?$_List_base@V?$CDefPointer@$$CBVCAppearanceModifierDef@@@@V?$allocator@V?$CDefPointer@$$CBVCAppearanceModifierDef@@@@@std@@@std@@QAE@ABV?$allocator@V?$CDefPointer@$$CBVCAppearanceModifierDef@@@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BAB9D; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF22_TINST_B1; best evidence, one source): the retail caller 0x005B4EBA (CTCInventoryClothing::CalculateArmorValues) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?DoublyLinkedList_InitializeEmpty_12Bytes@@YIPAPAXPAPAXPAX1@Z.
// Model: the caller 0x005B4EBA's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 61ffd082fe).
#ifdef _MSC_VER
#endif
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_HEROSTATSDEF
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_SELECTEDOWNED
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_ARMOUR
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_CALCULATE
#define FABLE_RETAIL_CLOTHING_DEFS
#define FABLE_RETAIL_CHEROSTATSDEF_APPEARANCESCALING
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_LIST
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCSHOP_VALIDSTOCK
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_UNUSED   // no erase(key) call in this row: no copy of erase(first, last)
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCInventoryClothing.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CDefPointer.h"
#include "engine/CHeroSuitDef.h"
#include "engine/CAppearanceModifierDef.h"
#include "engine/CArmourDef.h"
#include "engine/CInventoryItemDef.h"
#include "engine/CStockItemDef.h"
#include "engine/CHeroStatsDef.h"
#include "engine/CTCHeroAttachableAppearanceModifiers.h"
#include "engine/CTCVolumeContainmentTracker.h"
#include "engine/CTCShop.h"
template<class T> bool FABLE_FASTCALL IS_THING_ALIVE(const T&);
template<> bool FABLE_FASTCALL IS_THING_ALIVE<const CThing*>(const CThing* const& thing);
template<> bool CDefinitionManager::GetDef<CThingBaseDef>(long index,CDefPointer<const CThingBaseDef>* output)const;
template<> bool CDefClassBase::GetSubDef<CHeroSuitDef>(CDefPointer<const CHeroSuitDef>* output)const;
template<> bool CDefClassBase::GetSubDef<CInventoryItemDef>(CDefPointer<const CInventoryItemDef>* output)const;
template<> bool CDefClassBase::GetSubDef<CAppearanceModifierDef>(CDefPointer<const CAppearanceModifierDef>* output)const;
template<> bool CDefClassBase::GetSubDef<CStockItemDef>(CDefPointer<const CStockItemDef>* output)const;

#pragma optimize("s", on)
template  std::_List_base<CDefPointer<CAppearanceModifierDef const>, std::allocator<CDefPointer<CAppearanceModifierDef const> > >::_List_base<CDefPointer<CAppearanceModifierDef const>, std::allocator<CDefPointer<CAppearanceModifierDef const> > >(std::allocator<CDefPointer<CAppearanceModifierDef const> > const &);
