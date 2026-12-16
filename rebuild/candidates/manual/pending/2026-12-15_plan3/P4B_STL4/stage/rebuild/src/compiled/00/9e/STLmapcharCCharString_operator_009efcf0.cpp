// std::map<char, CCharString>::operator[](const char&) -- find the key's string, inserting an empty one when absent (the console key-binding map)
// Retail: Fable.exe (TLC, VC7.1) @ 0x009EFCF0, 147 bytes (`ret 4`). Catalog label "CCharMap_FindOrInsert" was close;
//   this is the STLport map<char, CCharString>::operator[] (CConsole::KeyBindingMap, PDB
//   map<char,CCharString,std::less<char>>).
// Callees: CCharString() 0x0099E4B0, CCharString copy ctor 0x0099EC30, ~CCharString 0x0099EAE0 (twice: the pair, then
//   the default value), _Rb_tree::insert_unique(iterator, const value_type&) 0x009EF4D0 (hidden result, iterator by value).
// Shape: STLport operator[] verbatim: inline lower_bound (signed char compare, key hoisted into dl), then
//   `__i == end() || key_comp()(__k, (*__i).first)` and `__i = insert(__i, value_type(__k, _STLP_DEFAULT_CONSTRUCTED(_Tp)))`.
//   Two inline-return layers are load-bearing: _STLP_DEFAULT_CONSTRUCTED as `__default_constructed((_Tp*)0)` (a bare `_Tp()`
//   reuses the ctor's eax; retail re-derives `lea edx,[esp+1Ch]`), and map::insert as an inline wrapper over
//   _M_t.insert_unique (a direct call reads the result through eax; retail re-reads the local `mov esi,[esp+0Ch]`).
//   The iterator has a user copy ctor (built in place in the argument slot: `push ecx ; mov eax,esp ; mov [eax],esi`).
// Leaf: ??A?$map@DVCCharString@@U?$less@D@std@@V?$allocator@U?$pair@$$CBDVCCharString@@@std@@@3@@std@@QAEAAVCCharString@@ABD@Z
// Port (P4B_STL4, PLAN4 rulings R7 / C5-R1: the shared header's emitted spelling is canonical; R7 port class, the callee takes
//   what the ported caller relocates to): the row-local STLport model is replaced by the unmodified stlport/fable_map.h
//   (FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ, FABLE_RETAIL_STLP_MAP); the row keeps its element types. LEAFEQ PASS against HEAD (same bytes and
//   relocations under the respell map).
//   Was ??A?$map@DVCCharString@@U?$less@D@std@@@std@@QAEAAVCCharString@@ABD@Z.
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ
#define FABLE_RETAIL_STLP_MAP
#include <new>
#include "stlport/fable_map.h"
class CCharString
{
public:
    void* PStringData;
    CCharString();                                  // 0x0099E4B0
    CCharString(const CCharString& other);          // 0x0099EC30
    ~CCharString();                                 // 0x0099EAE0
};

namespace std {
template CCharString& map<char, CCharString>::operator[](const char&);
}
