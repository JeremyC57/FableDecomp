// std::map<CCharString, MirroredCriminalStatus>::operator[](const CCharString& k) -- STLport subscript on the hero's per-region criminal records: lower_bound, insert (k, MirroredCriminalStatus()) when absent, return the record
// Leaf: ??A?$map@VCCharString@@UMirroredCriminalStatus@CTCHeroStats@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@UMirroredCriminalStatus@CTCHeroStats@@@std@@@5@@std@@QAEAAUMirroredCriminalStatus@CTCHeroStats@@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005812DF, 111 bytes, `ret 4`.
// Callees: _M_lower_bound(k) @ 0x0057FE4A (node pointer in eax), less<CCharString>::operator() @ 0x0042AAB3 (landed),
// CTCHeroStats::MirroredCriminalStatus::MirroredCriminalStatus() @ 0x0057A5DD (landed), pair<const CCharString,
// MirroredCriminalStatus>::pair(const CCharString&, const MirroredCriminalStatus&) @ 0x0057ED6C (out of line here:
// CCharString copy ctor + a 17-dword block), map::insert(iterator, const value_type&) @ 0x0058117E (the tree insert
// with a hint), ~CCharString @ 0x0099EAE0 (the value_type temporary's key; the record has no destructor).
// Callers: fourteen sites in the CTCHeroStats crime code (0x0057D9BF .. 0x0057EB40) and two at 0x0065C656/0x0065C744.
// Label: the catalog "DeserializeStdMap_WithPairs" is descriptive: the body is STLport 4.x `map::operator[]`
// verbatim, the same template as the landed map<CCharString, unsigned long>::operator[] 0x0042D131: the key_comp()
// temporary in the high byte of the dead `k` slot (`lea ecx,[ebp+0Bh]`, which needs the visible noinline functor
// body), the `_Tp()` temporary (0x44 bytes) and the value_type temporary (0x48 bytes) in the frame, the iterator
// argument rebuilt in its slot by the iterator copy ctor and the result returned through the dead `k` slot; the value
// is node + 0x14 (key CCharString at node + 0x10).
// The `_Tp()` default value matches only as a named local of the insert block (`T def; i = insert(i, value_type(k,
// def));`): it is re-addressed with `lea` after its out-of-line ctor and takes the frame slot above the pair
// temporary, and the insert result lands in the dead `k` slot. The bare `value_type(k, T())` temporary pushes the
// ctor's eax, swaps the two frame slots and gives the result its own word (105 v 111), with the forwarder or the
// direct insert alike.
// Model: MirroredCriminalStatus has the Ego_r.pdb layout (0x44 bytes, as the landed ctor 0x0057A5DD models it).
// Shape: frame-pointer size TU: `optimize("y", off)` + `optimize("s", on)`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CTCHeroStats.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
typedef std::pair<const CCharString, CTCHeroStats::MirroredCriminalStatus> TValue;
typedef std::map<CCharString, CTCHeroStats::MirroredCriminalStatus> TMap;
typedef std::_Rb_tree<CCharString, TValue, std::_Select1st<TValue>, std::less<CCharString>, std::allocator<TValue> > TTree;
extern template std::pair<const CCharString, CTCHeroStats::MirroredCriminalStatus>::pair(const CCharString&, const CTCHeroStats::MirroredCriminalStatus&);   // 0x0057ED6C
extern template std::_Rb_tree_node<TValue>* TTree::_M_lower_bound(const CCharString&) const;   // 0x0057FE4A
extern template TMap::iterator TMap::insert(TMap::iterator, const TValue&);                     // 0x0058117E
// STLport's operator[] with the default value as a named local: Fable.exe reuses the argument slot for the iterator that insert returns
// (`lea eax,[ebp+8]`), which the header's text (an unnamed temporary) does not give.
template <> inline CTCHeroStats::MirroredCriminalStatus& TMap::operator[](const CCharString& key)
{
    iterator i = lower_bound(key);
    if (i == end() || key_comp()(key, (*i).first)) {
        CTCHeroStats::MirroredCriminalStatus status;
        i = insert(i, value_type(key, status));
    }
    return (*i).second;
}
namespace { CTCHeroStats::MirroredCriminalStatus& IndexOutstandingCrimes(TMap& crimes, const CCharString& region) { return crimes[region]; } }   // makes this file hold the function; not a row
