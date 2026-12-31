// std::map<CCharString, CCountedPointer<NUISystem::CComponent> >::operator[](const CCharString& key) -- STLport 4.6 _map.h: lower_bound, insert (key, null counted pointer) when absent, return the value
// Leaf: ??A?$map@VCCharString@@V?$CCountedPointer@VCComponent@NUISystem@@@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCComponent@NUISystem@@@@@std@@@4@@std@@QAEAAV?$CCountedPointer@VCComponent@NUISystem@@@@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0042D45D, length 118 bytes, `ret 4` after `leave`; size-optimised TU.
// Name: the map type of all three PDB name sets (CManager::BastardChildren); callers: NUISystem::CManager::CreateMenuEntryComponent (0x004284D4, 0x004284F3, 0x00428511, 0x00428671).
// Callees: _M_lower_bound 0x0042AE58, less<CCharString>::operator() 0x0042AAB3, pair<const CCharString, CCountedPointer<CComponent> > constructor 0x00429F9C,
//   insert(iterator, const value_type&) 0x0042D2A9, CCountedPointer<CComponent>::ReleaseData 0x004291DE, ~CCharString 0x0099EAE0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS
#define FABLE_RETAIL_STLP_LESS_CCHARSTRING_SIZE_BODY
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_map.h"
#pragma optimize("s", on)
namespace NUISystem { class CComponent; }
template CCountedPointer<NUISystem::CComponent>& std::map<CCharString, CCountedPointer<NUISystem::CComponent> >::operator[](const CCharString&);
