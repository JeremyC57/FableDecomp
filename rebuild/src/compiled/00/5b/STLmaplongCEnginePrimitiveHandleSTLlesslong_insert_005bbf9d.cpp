// std::map<long, CEnginePrimitiveHandle>::insert(iterator position, const value_type& x) -- hinted insert: _M_t.insert_unique(position, x).
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BBF9D, 29 bytes, thiscall `ret 0Ch`; its only caller is operator[] 0x005BBFD6 (call at 0x005BC026).
// Advisor kit r20 (2026-12-15): ported with 0x005BBFD6 from the local three-parameter map / one-parameter iterator model onto
//   stlport/fable_map.h (four-parameter map, two-parameter _Rb_tree_iterator), the spelling 0x005BBFD6 now binds. Text: the Codex pass 33
//   respell unit rows/005b9641/respell/005bbf9d, read as text. STLport spelling.
// Leaf: ?insert@?$map@JVCEnginePrimitiveHandle@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@@2@U32@ABU?$pair@$$CBJVCEnginePrimitiveHandle@@@2@@Z
// Flags: /Gr /Os
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_COPY_DECL
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CEnginePrimitiveHandle.h"
#include "stlport/fable_map.h"
namespace std {
typedef map<long,CEnginePrimitiveHandle> HandleMap;
template HandleMap::iterator HandleMap::insert(HandleMap::iterator,const HandleMap::value_type&);
}
