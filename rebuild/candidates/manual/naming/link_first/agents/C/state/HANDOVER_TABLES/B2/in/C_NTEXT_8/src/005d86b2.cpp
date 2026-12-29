// std::list<std::pair<CWideString,long> >::push_back(const value_type& x) -- STLport: insert(end(), x), the insert out of line
// Leaf: ?push_back@?$list@U?$pair@VCWideString@@J@std@@V?$allocator@U?$pair@VCWideString@@J@std@@@2@@std@@QAEXABU?$pair@VCWideString@@J@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005D86B2, 26 bytes, thiscall `ret 4`; frame-pointer size TU.
// Identity: the sole caller is the landed CTCInventoryStats::ConvertMap 0x005CD6B7, whose Ego_r.pdb / FableWin.pdb
//   signature is ConvertMap(const map<unsigned long,long>&, list<pair<CWideString,long> >&): it appends to that list.
//   FableWin.pdb / Ego_r.pdb carry list<pair<CWideString,long> > instantiations (push_back among them). The callee
//   0x005D8626 is the list's insert(iterator, const value_type&). The earlier generated ListPushFrontWrapper_005d86b2 /
//   catalog "Lua_CreateClosure" labels were propagated.
// Shape: `end()` is the sentinel node word (`mov edx,[ecx]`); the iterator has a user copy constructor, so the by-value
//   argument is copy-built in its stack slot (`push ecx ; mov eax,esp ; mov [eax],edx`); the hidden iterator result
//   reuses the dead `x` argument slot (`lea eax,[ebp+8]`).
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
typedef std::pair<CWideString, long> CWideStringLongPair;
#pragma optimize("s", on)
#pragma optimize("y", off)
namespace std { template <> list<CWideStringLongPair>::iterator list<CWideStringLongPair>::insert(iterator position, const CWideStringLongPair& x); }   // 0x005D8626
template void std::list<CWideStringLongPair>::push_back(const CWideStringLongPair&);
