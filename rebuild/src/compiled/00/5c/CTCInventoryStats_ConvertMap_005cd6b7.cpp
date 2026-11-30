// CTCInventoryStats::ConvertMap(const map<unsigned long, long>& creatures, list<pair<CWideString, long> >& out) -- folds a creatures-killed map (creature group -> count) into a list of (group display name, count) pairs, summing the counts of groups that share a display name
// Leaf: ?ConvertMap@CTCInventoryStats@@QAEXABV?$map@KJU?$less@K@std@@V?$allocator@U?$pair@$$CBKJ@std@@@2@@std@@AAV?$list@U?$pair@VCWideString@@J@std@@V?$allocator@U?$pair@VCWideString@@J@std@@@2@@3@@Z
// Retail: Fable.exe @ 0x005CD6B7, 176 bytes, __fastcall `ret 8`. Ego_r.pdb
// `?ConvertMap@CTCInventoryStats@@QAEXABV?$map@KJU?$less@K@std@@...@std@@AAV?$list@U?$pair@VCWideString@@J@std@@...@3@@Z`.
// Callers: 0x005CE97C, 0x005D2F72 (the stats screen's kill lists).
// Callees: CTCInventoryStats::GetCreatureGroupAsString(unsigned long) @ 0x005CC9AD (CWideString by hidden pointer),
// CWideString::operator=='s Compare_Unsigned16Array @ 0x0040F0A0 (cdecl bool), CWideString::CWideString(const CWideString&)
// @ 0x0099B720, ~CWideString @ 0x0099B510, list<pair<CWideString, long> >::push_back(const value_type&) @ 0x005D86B2,
// std::_Rb_global<bool>::_M_increment(_Rb_tree_node_base*) @ 0x004292C0 (STLport, cdecl).
// Shape: frame-pointer size TU; `this` spilled to [ebp-8] (edi = map node, esi = list node, ebx = the cached list end);
// the name search is a for loop over a cached end() with a found flag: the match adds the count in a block VC puts after
// the epilogue and the flag is threaded away; otherwise push_back of a pair temporary built by the pair constructor
// (copy, then the count; `__forceinline`, a plain inline stays a call under /Os: 167v176) and destroyed after the call.
// A break + `li != out.end()` re-test keeps `out` in ebx, re-reads end() and homes the name in the dead `out` slot.
// Layout: STLport map header node (begin = header->_M_left +8; key +0x10, value +0x14), list sentinel (_M_next +0, data +8).
// Label: the catalog's CTCInventoryStats_AggregateCreatureGroupStats is this method.
// Option S unit (NF556, 2026-11-30; R496-1 / R505-4, NF547-1): this function's one body lives in its retail TU-mates. The landed rows
//   0x005CE0E6 (ConstructPersonalityList) and 0x005D1F0C (ConstructPersonalityListPC) each define the PDB self
//   ?ConvertMap@CTCInventoryStats@@QAEXABV?$map@KJU?$less@K@std@@V?$allocator@U?$pair@$$CBKJ@std@@@2@@std@@AAV?$list@U?$pair@VCWideString@@J@std@@V?$allocator@U?$pair@VCWideString@@J@std@@@2@@3@@Z
//   strong as a same-TU body ahead of their own function, and both copies read EQ at this address (pk_all --addrs, 176 bytes, leaf=y):
//   a standalone strong self here would be a third strong definition (NF530-6; a standalone header port read leaf raw-equal 176 / 176,
//   kept in the NF556 notes). This row includes the first of them, 0x005CE0E6, with no code of its own.
#include "../src/compiled/00/5c/CTCInventoryStats_ConstructPersonalityList_005ce0e6.cpp"
