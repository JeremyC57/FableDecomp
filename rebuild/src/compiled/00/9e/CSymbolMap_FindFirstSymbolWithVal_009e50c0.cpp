// CSymbolMap::FindFirstSymbolWithVal(const CCharString& group, long value) -- walk the SLONGMap vector map's pairs in order and return the first symbol info (pair.second) whose GroupName equals the given group (the inlined CCharString ==: same data block, or both present with equal lengths and Compare @ 0x00411570 == 0) AND whose Val equals the value, or 0
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E50C0, length 95 bytes.
// Callees: Compare(const char*, const char*) @ 0x00411570 (`__fastcall`: entry text in ecx, key text in edx).
// Shape: the end word cached in ebx (loaded before the begin word), the key's data block and the value loaded
// once AFTER the empty test (edi/ebp) and kept across the Compare call; `neg ; sbb al,al ; inc al` for
// `Compare == 0`; `lea eax,[esi+4]` (the address of pair.second) in the found tail; `ret 8`. Retail's
// loop-invariant block load across a call reproduces with the end and the key block in locals read inside the
// guard of a bottom-tested loop (a for-loop with the key local hoists that load above the guard).
// Model: PDB CSymbolMap (+4 SLONGMap, the retail 12-byte vector), pair<CCharString, CSymbolInfo>.
// Leaf: ?FindFirstSymbolWithVal@CSymbolMap@@QBEPBVCSymbolInfo@1@ABVCCharString@@J@Z
// Respell (NF133, q4688): CSymbolInfo is nested in CSymbolMap and class-keyed, as FableWin.pdb 0x03093EF0 / Ego_r.pdb 0x00B36A50
//   ?FindFirstSymbolWithVal@CSymbolMap@@QBEPBVCSymbolInfo@1@ABVCCharString@@J@Z and engine/CSymbolMap.h (FABLE_RETAIL_CSYMBOLMAP) spell
//   it; the four landed callers bind that spelling. In-place respelling of the row's existing local CSymbolInfo (was a global struct,
//   leaf PBUCSymbolInfo@@); layout and body unchanged.
#include "fable_compiler.h"
// LF8 (link-first, Compare_00411570 family E): the local CCharStringData / CCharString model, the SameText helper and the made-up declaration
//   `long __fastcall Compare_00411570(const char*, const char*)` are replaced by the shared fable_string.h; the inlined
//   CCharString::operator== calls ?Compare@?$CBasicString@D@@KIJPBD0@Z, the PDB name of 0x00411570 (the landed home), whose body
//   stays visible through FABLE_RETAIL_CBASICSTRING_COMPARE_BODY as a pick-any copy identical to the home (with it VC7.1 knows the
//   call writes no memory and keeps the key's data block in a register across the calls, as retail does).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#include "fable_string.h"

struct SSymbolPair;

struct CSymbolVectorMap {                          // the retail 12-byte vector first
    SSymbolPair* m_pFirst;                         // +0x00
    SSymbolPair* m_pLast;                          // +0x04
    SSymbolPair* m_pEnd;                           // +0x08
};

class CSymbolMap { public:
    class CSymbolInfo { public:                    // PDB CSymbolMap::CSymbolInfo (nested, class-keyed), 12 bytes
        CCharString GroupName;                     // +0x00
        CCharString EntryName;                     // +0x04
        long        Val;                           // +0x08
    };
    void*            _padding_;                    // +0x00
    CSymbolVectorMap SLONGMap;                     // +0x04
    const CSymbolInfo* FindFirstSymbolWithVal(const CCharString& group, long value) const;
};

struct SSymbolPair {                               // std::pair<CCharString, CSymbolMap::CSymbolInfo>, 16 bytes
    CCharString             first;                 // +0x00
    CSymbolMap::CSymbolInfo second;                // +0x04
};

const CSymbolMap::CSymbolInfo* CSymbolMap::FindFirstSymbolWithVal(const CCharString& group, long value) const
{
    const SSymbolPair* end = SLONGMap.m_pLast;
    const SSymbolPair* it = SLONGMap.m_pFirst;
    if (it != end) {
        do {
            if (it->second.GroupName == group && it->second.Val == value)
                return &it->second;
        } while (++it != end);
    }
    return 0;
}