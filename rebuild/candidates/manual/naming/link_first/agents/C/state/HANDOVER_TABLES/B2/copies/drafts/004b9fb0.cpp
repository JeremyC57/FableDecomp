// std::__median(const std::pair<CCharString, NQuestManager::CRuntimeQuestPersistence::CPersistInfo >& a, const std::pair<CCharString, NQuestManager::CRuntimeQuestPersistence::CPersistInfo >& b, const std::pair<CCharString, NQuestManager::CRuntimeQuestPersistence::CPersistInfo >& c, CKeyPairCompareLess<CCharString, NQuestManager::CRuntimeQuestPersistence::CPersistInfo > comp) -- STLport median-of-three (introsort pivot choice) over the CRuntimeQuestPersistence vector-map entries
// Leaf: ??$__median@U?$pair@VCCharString@@VCPersistInfo@CRuntimeQuestPersistence@NQuestManager@@@std@@V?$CKeyPairCompareLess@VCCharString@@VCPersistInfo@CRuntimeQuestPersistence@NQuestManager@@@@@std@@YIABU?$pair@VCCharString@@VCPersistInfo@CRuntimeQuestPersistence@NQuestManager@@@0@ABU10@00V?$CKeyPairCompareLess@VCCharString@@VCPersistInfo@CRuntimeQuestPersistence@NQuestManager@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004B9FB0, 194 bytes (+int3 pad to 208), `__fastcall` `ret 8` (a in ecx, b in edx;
//   c and the empty comparator slot on the stack); returns the chosen reference in eax.
// Callee: CBasicString<char>::operator< 0x00429950 (the string-data compare behind the inline CCharString::operator<).
// Identity (proven): _Tp = std::pair<CCharString, NQuestManager::CRuntimeQuestPersistence::CPersistInfo >, _Compare = CKeyPairCompareLess<CCharString, NQuestManager::CRuntimeQuestPersistence::CPersistInfo >. Its only caller 0x004BBA40 (__introsort_loop: 12-byte elements, `imul 2AAAAAABh ; sar edx,1`, the pivot built by three CCharString copies) is reached from sort 0x004BBB40, which CRuntimeQuestPersistence::SetQuestMasterDataPersistScript / LoadFromGameStateScript call on their CVectorMap<CCharString, NQuestManager::CRuntimeQuestPersistence::CPersistInfo, CKeyPairCompareLess<...> > members (struct_layouts_egor PersistScripts / MasterDataPersistScripts; CPersistInfo = QuestName + PersistScript, 8 bytes; Ego_r name set ??$_Push_heap@PAU?$pair@VCCharString@@VCPersistInfo@CRuntimeQuestPersistence@NQuestManager@@...).
//   Family H002 (7 byte-identical bodies; retail has no identical-code folding, so each address is exactly one instantiation);
//   the manifest label "_Med3<pair<CCharString,CCharString>*, CKeyPairCompareLess<...> >" is a propagated Dinkumware spelling.
// Shape: STLport 4.6 _algo.c __median verbatim (nested if/else returning a, b or c); CKeyPairCompareLess::operator() and
//   CCharString::operator< inline (equal data -> false, null left -> true, null right -> false, else the data compare).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE        // CCharString::operator< expanded over the string data
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY         // CBasicString<char>::operator< = the body of its home 0x00429950
#include "fable_string.h"

namespace NQuestManager {
class CRuntimeQuestPersistence {
public:
    class CPersistInfo {                                // Ego_r: 8 bytes
    public:
        CCharString QuestName;                          // +0
        CCharString PersistScript;                      // +4
    };
};
}
namespace std {
template <class _T1, class _T2> struct pair {
    _T1 first;
    _T2 second;
};
}

template <class K, class V> class CKeyPairCompareLess {
public:
    bool operator()(const std::pair<K, V>& a, const std::pair<K, V>& b) const { return a.first < b.first; }
};

namespace std {
template <class _Tp, class _Compare>
const _Tp& __fastcall __median(const _Tp& __a, const _Tp& __b, const _Tp& __c, _Compare __comp)
{
    if (__comp(__a, __b))
        if (__comp(__b, __c))
            return __b;
        else if (__comp(__a, __c))
            return __c;
        else
            return __a;
    else if (__comp(__a, __c))
        return __a;
    else if (__comp(__b, __c))
        return __c;
    else
        return __b;
}
}

template const std::pair<CCharString, NQuestManager::CRuntimeQuestPersistence::CPersistInfo >& __fastcall std::__median<std::pair<CCharString, NQuestManager::CRuntimeQuestPersistence::CPersistInfo >, CKeyPairCompareLess<CCharString, NQuestManager::CRuntimeQuestPersistence::CPersistInfo > >(
    const std::pair<CCharString, NQuestManager::CRuntimeQuestPersistence::CPersistInfo >&, const std::pair<CCharString, NQuestManager::CRuntimeQuestPersistence::CPersistInfo >&, const std::pair<CCharString, NQuestManager::CRuntimeQuestPersistence::CPersistInfo >&, CKeyPairCompareLess<CCharString, NQuestManager::CRuntimeQuestPersistence::CPersistInfo >);