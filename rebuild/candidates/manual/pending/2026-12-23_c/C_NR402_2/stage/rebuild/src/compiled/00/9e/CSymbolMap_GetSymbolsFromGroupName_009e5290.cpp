// CSymbolMap::GetSymbolsFromGroupName(const CCharString& group, CArray<CSymbolInfo>& symbols) -- append every SLONGMap symbol whose GroupName equals the group to the array; true when at least one was found
// Leaf: ?GetSymbolsFromGroupName@CSymbolMap@@QBE_NABVCCharString@@AAV?$CArray@VCSymbolInfo@CSymbolMap@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E5290, length 185 bytes.
//   PDB: ?GetSymbolsFromGroupName@CSymbolMap@@QBE_NABVCCharString@@AAV?$CArray@VCSymbolInfo@CSymbolMap@@@@@Z.
// Label correction: the catalog's "CCombatWheel_TryInsertMatchingString" is CSymbolMap::GetSymbolsFromGroupName: the walk is
//   over the 16-byte pair<CCharString, CSymbolInfo> entries of SLONGMap (+4 / +8), comparing pair.second.GroupName (+4).
// Callees: CBasicString<char>::Compare @ 0x00411570 (inside the inline CCharString::operator==), the CCharString copy
//   constructor @ 0x0099EC30 (twice: the implicit CSymbolInfo copy), STLport vector<CSymbolInfo>::_M_insert_overflow
//   @ 0x009E76F0 (manifest "CCombatWheel::InsertElements" is propagated).
// Model: CSymbolMap {_padding_ +0, SLONGMap +4} as the landed GetSymbolSLONG 0x009E5120; CArray<T> is the retail 12-byte
//   STLport vector. CCharString is the one of fable_string.h, std::vector the one of stlport/fable_containers.h, CArray the one of engine/CArray.h.
//   engine/CSymbolMap.h does not declare this function, so CSymbolMap stays local (the header has the typed map, under FABLE_RETAIL_CSYMBOLMAP_SLONGMAP).
// Shape: the `found` bool lives in a frame byte (and `this` is spilled: ebx/ebp/esi/edi hold the pair, the array and the
//   copy pointers); the group reference is re-read each pass, end() re-read through the spilled `this`. push_back is the
//   STLport inline: null-tested placement copy and `add [finish],0Ch`, else `_M_insert_overflow(finish, x, __false_type(),
//   1, true)` with the empty tag homed in the dead `symbols` argument slot (the array pointer lives in ebp).
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"

#include "engine/CArray.h"

class CSymbolMap {
public:
    class CSymbolInfo {                            // 12 bytes
    public:
        CCharString GroupName;                     // +0x00
        CCharString EntryName;                     // +0x04
        long        Val;                           // +0x08
    };
    struct SSymbolPair {                           // pair<CCharString, CSymbolInfo>, 16 bytes
        CCharString first;
        CSymbolInfo second;
    };
    struct CSymbolVectorMap {
        SSymbolPair* m_pFirst;
        SSymbolPair* m_pLast;
        SSymbolPair* m_pEnd;
    };
    int              _padding_;                    // +0x00
    CSymbolVectorMap SLONGMap;                     // +0x04
    bool GetSymbolsFromGroupName(const CCharString& group, CArray<CSymbolInfo>& symbols) const;
};

namespace std { template<> void vector<CSymbolMap::CSymbolInfo>::_M_insert_overflow(CSymbolMap::CSymbolInfo*, const CSymbolMap::CSymbolInfo&, const __false_type&, unsigned int, bool); }   // 0x009E76F0 has its own row

bool CSymbolMap::GetSymbolsFromGroupName(const CCharString& group, CArray<CSymbolInfo>& symbols) const
{
    bool found = false;
    for (const SSymbolPair* it = SLONGMap.m_pFirst; it != SLONGMap.m_pLast; ++it) {
        if (it->second.GroupName == group) {
            symbols.push_back(it->second);
            found = true;
        }
    }
    return found;
}
