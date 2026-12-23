// CPersistContext::TransferMap<long, unsigned long>(const char* name, std::map<unsigned long, long>& map) -- transfer a map with a zero default value
// Leaf: ??$TransferMap@JK@CPersistContext@@QAEXPBDAAV?$map@KJU?$less@K@std@@V?$allocator@U?$pair@$$CBKJ@std@@@2@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005D8C6A, 27 bytes, thiscall `ret 8`; size TU.
// Name: FableWin.pdb. Callee: the overload with the default value 0x005D8978. Caller: CTCInventoryStats::OnSerialise 0x005D7FAB ("CreaturesKilled2").
// Shape: the default is a `_Tp()` temporary (`and dword ptr [ebp-4],0`); `this` stays in ecx. Same form as landed 0x00757160.
#pragma optimize("s", on)
namespace std {
template <class _Tp> class allocator;
template <class _Tp> struct less;
template <class _T1, class _T2> struct pair;
template <class _Key, class _Tp, class _Compare = less<_Key>, class _Alloc = allocator<pair<const _Key, _Tp> > >
class map;
}

class CPersistContext {
public:
    template <class _Tp, class _Key> void TransferMap(const char* name, std::map<_Key, _Tp>& map, const _Tp& defaultValue);   // 0x005D8978
    template <class _Tp, class _Key> void TransferMap(const char* name, std::map<_Key, _Tp>& map)
    {
        TransferMap(name, map, _Tp());
    }
};

template void CPersistContext::TransferMap<long, unsigned long>(const char*, std::map<unsigned long, long>&);
