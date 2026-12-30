// std::vector<pair<float, CWideString> >::vector(const vector& x) -- STLport vector copy constructor for the online scoreboard's (score, name) rows: allocate x.size() elements (none for an empty source), set start/finish/end of storage, copy-construct the elements through the out-of-line uninitialized copy
// Leaf: ??0?$vector@U?$pair@MVCWideString@@@std@@V?$allocator@U?$pair@MVCWideString@@@std@@@2@@std@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00566CD0, 87 bytes, `ret 4` (thiscall: &x).
// Callees: malloc 0x00BFEA0E (the STLport malloc allocator), `__uninitialized_copy(first, last, result, const
//   __false_type&)` 0x005654B0 (/Gr `__fastcall`; per element: the float word, then the CWideString copy ctor 0x0099B720).
// Callers: seven sites in the CTCHeroOnlineScoreboard TU (0x00568A43 .. 0x0056A6D9).
// Label correction: catalogued as "Vector_Copy_Uint"; the element is the 8-byte pair<float, CWideString> of Ego_r.pdb
//   CTCHeroOnlineScoreboard::DownloadedClanScoreboard (map<EOnlineScoreboardActivity, vector<pair<float, CWideString> > >).
// Layout: STLport `_Vector_base` = { _M_start +0, _M_finish +4, _M_end_of_storage (an _STLP_alloc_proxy over the empty
//   allocator) +8 }.
// Shape: STLport 4.x `vector(const _Self& __x) : _Vector_base<_Tp, _Alloc>(__x.size(), __x.get_allocator()) { _M_finish =
//   __uninitialized_copy(__x._M_start, __x._M_finish, _M_start, _IsPODType()); }` with `_Vector_base(n, a) : _M_start(0),
//   _M_finish(0), _M_end_of_storage(a, 0) { _M_start = allocate(n); _M_finish = _M_start; _M_end_of_storage._M_data =
//   _M_start + n; }`: the three zero stores share the size compare's zero register, the `__false_type` temporary (a pair
//   is not POD to STLport's type traits) lands in the dead `x` argument slot (`lea edx,[esp+10h]`).
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_PASS22_FLARE_ABI
#include "fable_string.h"
#include "stlport/fable_containers.h"
typedef std::pair<float, CWideString> CScoreRow;
extern template CScoreRow* __fastcall std::__uninitialized_copy(const CScoreRow*, const CScoreRow*, CScoreRow*, const std::__false_type&);   // 0x005654B0
template std::vector<CScoreRow>::vector(const std::vector<CScoreRow>&);
