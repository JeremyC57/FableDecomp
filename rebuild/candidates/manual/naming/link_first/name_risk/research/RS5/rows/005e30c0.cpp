// __thiscall std::map<class CCharString, class CIVCountedPointer<class CAnimComponentBase>, struct std::less<class CCharString>, class std::allocator<struct std::pair<class CCharString const, class CIVCountedPointer<class CAnimComponentBase>>>>::~map<class CCharString, class CIVCountedPointer<class CAnimComponentBase>, struct std::less<class CCharString>, class std::allocator<struct std::pair<class CCharString const, class CIVCountedPointer<class CAnimComponentBase>>>>(void)
// Leaf: ??1?$map@VCCharString@@V?$CIVCountedPointer@VCAnimComponentBase@@@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005E30C0
// Name: the landed _M_erase name gives key and value.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x005E1F30 + pair order. Was ??1CRetailTree_erase005e1f30@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x005E1F30 has its own row.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CIVCountedPointer.h"
class CAnimComponentBase;

template std::map<CCharString, CIVCountedPointer<CAnimComponentBase >, std::less<CCharString >, std::allocator<std::pair<CCharString const, CIVCountedPointer<CAnimComponentBase > > > >::~map();
