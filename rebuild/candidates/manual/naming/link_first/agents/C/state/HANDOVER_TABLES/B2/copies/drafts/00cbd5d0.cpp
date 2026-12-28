// CVectorMap<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> >::Insert(const unsigned __int64& key, const CCountedPointer<CActiveEntityScriptBase>& value) -- append a (key, entry) pair to the map's vector (STLport push_back, overflow out of line) and mark the map unsorted
// Leaf: ?Insert@?$CVectorMap@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@V?$CKeyPairCompareLess@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@@@@@QAEXAB_KABV?$CCountedPointer@VCActiveEntityScriptBase@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CBD5D0, length 145 bytes (padded to 160), `ret 8`.
// Callees: vector<pair<K, CCountedPointer<...> > >::_M_insert_overflow(pos, const T&, const __false_type&, size_type, bool)
// @ 0x00CBC850 (catalog "CVectorMap_EntryScriptBase::AllocateGrowth"), the pair temporary's counted-pointer release: the
// count block's destroy function (+4, object +8 in ecx) and operator delete @ 0x00BFE9BC.
// Layout: engine/CVectorMap.h {vector +0, Compare +0xc, Dirty +0xd}; element = 16 bytes: the 64-bit key, then CCountedPointer {Data, Info}.
//   The map is CScriptBase::EntityScripts: its growth 0x00CBC850 is the landed instance of this element type.
// Shape: the pair is a frame temporary whose words stay in registers for the inline placement copy of push_back; the __false_type tag temporary
//   lands in the dead `key` argument slot.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY            // the growth 0x00CBC850 calls 0x00CBA3E0 / 0x00CBA420 / 0x00CBB1B0 (__fastcall)
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#include "engine/CCountedPointer.h"
#include "engine/CVectorMap.h"
class CActiveEntityScriptBase;
template void CVectorMap<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> >::Insert(const unsigned __int64&, const CCountedPointer<CActiveEntityScriptBase>&);
