// std::map<CHeroLogBook::CHeroLogBookEntry::ECategory, std::vector<CHeroLogBook::CHeroLogBookEntry> >::operator[](const ECategory& k) -- lower_bound, insert an empty entry vector when the category is missing, return the mapped vector
// Retail: Fable.exe (TLC, VC7.1) @ 0x0047CB50, 207 bytes, `ret 4`.
// Callees: vector<CHeroLogBookEntry>::vector(const vector&) @ 0x0047BB90 (the pair's second),
// _Rb_tree::insert_unique(iterator hint, const value_type&) @ 0x0047C8C0 (iterator by hidden pointer),
// std::__destroy_aux<CHeroLogBookEntry*>(first, last, const __false_type&) @ 0x0047BAF0 (both temporaries' ~vector),
// free @ 0x00BFEA14.
// Shape: STLport 4.x `T& operator[](const key_type& k) { iterator i = lower_bound(k); if (i == end() ||
// key_comp()(k, (*i).first)) i = insert(i, value_type(k, T())); return (*i).second; }` with lower_bound inlined
// (aligned loop, signed `jl`: the enum key); the by-value hint iterator has a user copy constructor (built in its
// argument slot), the insert's result and the destroy tags reuse the dead key-argument slot. The temporaries die in
// reverse order (the pair, then `T()`, whose null start/finish the compiler propagates: `xor edx,edx ; xor ecx,ecx`
// and no free). That propagation, and the start pointer kept in esi across the destroy call, need the callees in
// THIS TU and out of line (`auto_inline(off)`), as retail's are (0x0047BAF0, 0x0047BB90, 0x0047C500, 0x0047C8C0 all
// sit beside it): VC7.1 then knows the temporaries' addresses do not escape. With them only declared, it reloads
// the pair's start and the `T()` members after the calls (218 v 207 bytes). All of them are the shared header's
// bodies, kept out of line by the opt-ins below. Speed TU (CHeroLogBook::LogEntries).
// Label correction: catalog "CHeroLogBook_InsertEntry" is a guess; this is the LogEntries map's operator[].
// Leaf: ??A?$map@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$vector@VCHeroLogBookEntry@CHeroLogBook@@V?$allocator@VCHeroLogBookEntry@CHeroLogBook@@@std@@@std@@U?$less@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@@5@V?$allocator@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$vector@VCHeroLogBookEntry@CHeroLogBook@@V?$allocator@VCHeroLogBookEntry@CHeroLogBook@@@std@@@std@@@std@@@5@@std@@QAEAAV?$vector@VCHeroLogBookEntry@CHeroLogBook@@V?$allocator@VCHeroLogBookEntry@CHeroLogBook@@@std@@@1@ABW4ECategory@CHeroLogBookEntry@CHeroLogBook@@@Z
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_TREE_DEC_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_INC_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY   // __uninitialized_copy 0x0047B710, __fastcall
#define FABLE_RETAIL_STLP_VECTOR_COPY_OUTOFLINE   // copy 0x0047BB90 stays a call, body visible
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CHeroLogBook.h"
typedef CHeroLogBook::CHeroLogBookEntry TEntry;
template std::vector<TEntry>& std::map<TEntry::ECategory, std::vector<TEntry> >::operator[](const TEntry::ECategory&);
