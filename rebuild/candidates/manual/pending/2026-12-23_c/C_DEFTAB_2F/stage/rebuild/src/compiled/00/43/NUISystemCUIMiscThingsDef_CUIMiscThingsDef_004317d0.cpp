// NUISystem::CUIMiscThingsDef::~CUIMiscThingsDef() -- release the UI maps and strings, then the parent definition resource.
// Leaf: ??1CUIMiscThingsDef@NUISystem@@UAE@XZ
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_STLP_TREE_ULONG_ULONG_SIZE_OWNER_PASS26    // _M_erase and clear copies as 0x0042FE07 / 0x00430046
#define FABLE_RETAIL_STLP_TREE_ULONG_ULONG_DTOR_SIZE_OWNER    // ~_Rb_tree copy as 0x004301F3
#define FABLE_RETAIL_STLP_CHAR_LONG_ERASE_OWNER_PASS26    // _M_erase of map<CCharString, long> as 0x0043020A
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/NUISystem_CUIMiscThingsDef.h"
// Fidelity: scaffolding, not retail. STLport's bodies of the two tree constructors of map<CCharString, long>, compiled for size as their
//   homes 0x00430022 and 0x0043019F are; the function below still expands them.
#pragma optimize("s", on)
namespace std {
typedef pair<const CCharString, long> SStringLongValue;
typedef _Rb_tree<CCharString, SStringLongValue, _Select1st<SStringLongValue>, less<CCharString>, allocator<SStringLongValue> > SStringLongTree;
template<> inline _Rb_tree_base<SStringLongValue, allocator<SStringLongValue> >::_Rb_tree_base(const allocator<SStringLongValue>& a)
    : _M_header(allocator<_Rb_tree_node<SStringLongValue> >(), (_Rb_tree_node<SStringLongValue>*)0)
{ _M_header._M_data = _M_header.allocate(1); }
template<> inline SStringLongTree::_Rb_tree(const less<CCharString>& c, const allocator<SStringLongValue>& a)
    : _Rb_tree_base<SStringLongValue, allocator<SStringLongValue> >(a), _M_node_count(0), _M_key_compare(c) { _M_empty_initialize(); }
}
#pragma optimize("", on)
namespace {   // Fidelity: scaffolding, not retail
// Never called: destroys an object, which makes the compiler write the implicit destructor above it in this file.
void KillOne(NUISystem::CUIMiscThingsDef* p) { p->NUISystem::CUIMiscThingsDef::~CUIMiscThingsDef(); }
}
