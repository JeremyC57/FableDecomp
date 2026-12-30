// std::_Rb_tree::insert_unique(iterator position, const value_type& v) -- (_Rb_tree<CHeroLogBook::CHeroLogBookEntry::ECategory, pair<CHeroLogBook::CHeroLogBookEntry::ECategory const, std::vector<CHeroLogBook::CHeroLogBookEntry> >, ...>) STLport 4.6 hinted unique insert: the begin / end / interior hint cases, falling back on the unhinted insert_unique when the hint does not bracket v
// Leaf: ?insert_unique@?$_Rb_tree@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$vector@VCHeroLogBookEntry@CHeroLogBook@@V?$allocator@VCHeroLogBookEntry@CHeroLogBook@@@std@@@std@@@std@@U?$_Select1st@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$vector@VCHeroLogBookEntry@CHeroLogBook@@V?$allocator@VCHeroLogBookEntry@CHeroLogBook@@@std@@@std@@@std@@@5@U?$less@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@@5@V?$allocator@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$vector@VCHeroLogBookEntry@CHeroLogBook@@V?$allocator@VCHeroLogBookEntry@CHeroLogBook@@@std@@@std@@@std@@@5@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$vector@VCHeroLogBookEntry@CHeroLogBook@@V?$allocator@VCHeroLogBookEntry@CHeroLogBook@@@std@@@std@@@std@@U?$_Nonconst_traits@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$vector@VCHeroLogBookEntry@CHeroLogBook@@V?$allocator@VCHeroLogBookEntry@CHeroLogBook@@@std@@@std@@@std@@@2@@2@U32@ABU?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$vector@VCHeroLogBookEntry@CHeroLogBook@@V?$allocator@VCHeroLogBookEntry@CHeroLogBook@@@std@@@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0047C8C0, 518 bytes (+ int3 padding), thiscall `ret 0Ch` (hidden iterator result,
//   position, v).
// Identity: _Rb_tree<CHeroLogBook::CHeroLogBookEntry::ECategory, pair<CHeroLogBook::CHeroLogBookEntry::ECategory const, std::vector<CHeroLogBook::CHeroLogBookEntry> >, ...> -- proven; evidence: its callers are the map's insert(iterator, const value_type&) 0x0047CB20 and operator[] 0x0047CB50 (catalogue "CHeroLogBook_InsertEntry"), whose default value is an empty vector copied through vector<CHeroLogBook::CHeroLogBookEntry>::vector(const vector&) 0x0047BB90 (G068) = Ego_r CHeroLogBook::LogEntries (map<CHeroLogBookEntry::ECategory, vector<CHeroLogBookEntry> >); _M_insert 0x0047C500 mallocs 0x20-byte nodes (enum key + the 12-byte vector).
// Label: the manifest's "RBTree_InsertOrFindPosition" is propagated across byte-identical bodies (the seven rows differ only in their call
//   displacements); this is STLport 4.6 `_Rb_tree::insert_unique(iterator, const value_type&)` with a signed
//   (long / enum) key at node +0x10 (the signed compares are the only difference from this chunk's G028 rows).
// Callees (this instantiation): insert_unique(v) @ 0x0047C720 (pair result through a hidden pointer), _M_insert @ 0x0047C500,
//   iterator operator++ @ 0x0047B3E0 / operator-- @ 0x0047B760 (out of line, thiscall on the iterator).
// Model: the shared stlport/fable_map.h under the switches of the row 0x0047CB50 (map::operator[] of the same unit), without its out-of-line
//   switches: the compiler itself calls operator++ / operator-- here, with the bodies of 0x0047B3E0 / 0x0047B760.
// Flags: /O2 /Oy /W3 /Gr
//   The unit's __cdecl-by-default helpers are __fastcall in Fable.exe: __destroy_aux<CHeroLogBookEntry*> 0x0047BAF0 and __uninitialized_copy
//   0x0047B710 take their arguments in ecx / edx.
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CHeroLogBook.h"
typedef CHeroLogBook::CHeroLogBookEntry TEntry;
typedef std::pair<const TEntry::ECategory, std::vector<TEntry> > TValue;
typedef std::_Rb_tree<TEntry::ECategory, TValue, std::_Select1st<TValue>, std::less<TEntry::ECategory>, std::allocator<TValue> > TTree;
template TTree::iterator TTree::insert_unique(TTree::iterator, const TValue&);
