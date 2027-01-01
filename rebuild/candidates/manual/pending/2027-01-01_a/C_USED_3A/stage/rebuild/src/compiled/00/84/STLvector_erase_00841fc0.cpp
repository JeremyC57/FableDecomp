// std::vector::erase(iterator first, iterator last) -- STLport range erase of a vector<basic_string<char> >: assign the tail down over the erased range, destroy (free) the strings left past the new end, return first
// Leaf: ?erase@?$vector@V?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$allocator@V?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@@std@@QAEPAV?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@2@PAV32@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00841FC0, length 84 bytes (+ int3 padding), thiscall, `ret 8`.
// Callers: 9 sites, among them LHNetworkLib::LHHttpHeaders::Reset 0x0083FBC0 (landed; clear() as erase(begin(), end()))
//   and LHHttpHeaderStatus::Reset 0x0083FB60, 0x0083FFCF / 0x0083FFF2 (LHHttp2::Reset), 0x00840674 .. 0x00842027.
// Callees: __copy(first, last, result, const random_access_iterator_tag&, int*) @ 0x00841DE0 (landed; __fastcall, the
//   string assignment loop), free @ 0x00BFEA14 (each dead string's inline destructor).
// Label: catalog "std::vector_move_and_cleanup" is descriptive.
// Shape: STLport 4.6 `erase(iterator __first, iterator __last) { pointer __i = __copy_ptrs(__last, _M_finish, __first,
//   _TrivialAss()); _Destroy(__i, _M_finish); _M_finish = __i; return __first; }`: __copy_ptrs (the __false_type arm)
//   inlines to the counted __copy call with `random_access_iterator_tag()` and `(int*)0`; retail homes that tag on the
//   LIVE `first` slot (returned at the end), which takes a same-TU stand-in body of __copy that never reads the tag;
//   _Destroy's loop and the string destructor (`if (_M_start) free(_M_start)`) are inline.
#define FABLE_RETAIL_STLP_VECTOR_ERASE_CONST_SOURCE
#include "../src/compiled/00/84/std_copystdbasicstringcharstdchartraitscharstdallocatorcharconststdbasicstringcharstdchartraitscharstdallocatorcharint_00841de0.cpp"
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > TString;
template TString* std::vector<TString>::erase(TString*, TString*);
