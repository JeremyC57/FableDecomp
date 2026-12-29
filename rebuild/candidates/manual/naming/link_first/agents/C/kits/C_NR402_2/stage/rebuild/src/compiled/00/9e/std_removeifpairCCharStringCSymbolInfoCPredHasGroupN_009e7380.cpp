// std::remove_if<pair<CCharString, CSymbolInfo>*, CPred_HasGroupName>(first, last, pred) -- drops the symbols of one group
// Retail: Fable.exe 0x009E7380, 110 bytes, __fastcall (/Gr TU: first in ecx, last in edx, the by-value predicate on the
// stack, `ret 4`). STLport 4.6 remove_if: the inline find_if copies the predicate (CCharString copy ctor 0x0099EC30)
// and calls the out-of-line random-access __find_if 0x009E6A70 (pred copy + tag reference), destroys its copy
// (0x0099EAE0); if nothing matched it returns last, else remove_copy_if(++next, last, first, pred) (0x009E6990); the
// by-value predicate is destroyed on exit.
// Identity: the only caller 0x009E5360 (CSymbolMap::RemoveSymbolsOfGroupType region) passes SLONGMap's [begin, end)
// and a CCharString predicate; 0x009E6990 copies 16-byte pair<CCharString, CSymbolInfo> elements whose
// CSymbolInfo::GroupName (+4) differs from the predicate's name. Ego_r.pdb names this instantiation
// ??$remove_if@...@VCPred_HasGroupName@@@std@@ (with Dinkumware iterators; retail's STLport vector iterator is a raw
// pointer). CPred_HasGroupName (Ego_r.pdb): Name CCharString +0, ctor from CCharString, operator()(const pair&).
// Leaf: ??$remove_if@PAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@VCPred_HasGroupName@@@std@@YIPAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@0@PAU10@0VCPred_HasGroupName@@@Z
// Unit: this file also gives std::__find_if<.., CPred_HasGroupName> 0x009E6A70, whose row includes it. The compiler sees that body here, so it knows that the empty
//   tag is never read, and passes the place of the predicate argument for it, as Fable.exe does.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS_BODY
#define FABLE_RETAIL_WHISPER_JUMP_FILTERS_PASS30   // std::remove_if
#include "fable_string.h"
#include "stlport/fable_containers.h"
namespace std { template <class I, class O, class P> O FABLE_FASTCALL remove_copy_if(I, I, O, P); }   // 0x009E6990
#include "stlport/fable_algorithm.h"
#include "engine/CSymbolMap.h"

typedef std::pair<CCharString, CSymbolMap::CSymbolInfo> TSymbolEntry;
class CPred_HasGroupName {                              // Ego_r.pdb
public:
    CCharString Name;                                   // +0x00
    bool operator()(const TSymbolEntry& entry) { return entry.second.GroupName == Name; }
};

template TSymbolEntry* __fastcall std::__find_if<TSymbolEntry*, CPred_HasGroupName>(TSymbolEntry*, TSymbolEntry*,
                                                                                  CPred_HasGroupName,
                                                                                  const std::random_access_iterator_tag&);
template TSymbolEntry* __fastcall std::remove_if<TSymbolEntry*, CPred_HasGroupName>(TSymbolEntry*, TSymbolEntry*, CPred_HasGroupName);
