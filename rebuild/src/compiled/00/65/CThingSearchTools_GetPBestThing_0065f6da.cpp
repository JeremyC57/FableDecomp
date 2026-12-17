// CThingSearchTools::GetPBestThing(const TFilter& filter, const TCompare& compare, TThing** out) [TFilter = std::binary_compose<std::logical_or<bool>, CThingFilter_HasTC, CThingFilter_HasTC>, TCompare = CThingCompare_Nearest, TThing = CThing] -- the nearest scan-visible thing that has either of two thing components
// Leaf: ??$GetPBestThing@V?$binary_compose@U?$logical_or@_N@std@@VCThingFilter_HasTC@@V3@@std@@VCThingCompare_Nearest@@VCThing@@@CThingSearchTools@@QBE_NABV?$binary_compose@U?$logical_or@_N@std@@VCThingFilter_HasTC@@V3@@std@@ABVCThingCompare_Nearest@@PAPAVCThing@@@Z
// Name fix (P4A round 23, CThingSearchTools template unit): Ego_r.pdb / FableWin.pdb ??$GetPBestThing@..@CThingSearchTools@@QBE..@Z: the const
//   member template is CThingSearchTools's own (flattened-branch opt-in FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTTHING_DECL), was the derived stand-in
//   CThingSearchToolsMethods (QAE). The unused stand-in members of the row went with it.
// Naming (NF448, 2026-11-25): callee-only rebind of the list getter 0x0049C770 from the stand-in CThingSearchToolsMethods::PeekAllThings
// to its PDB spelling (Ego_r.pdb / FableWin.pdb) CThingSearchTools::PeekClassList() const (protected; this row's caller derives from
// CThingSearchTools), declared by the engine/CThingSearchTools.h add-only opt-in FABLE_RETAIL_CTHINGSEARCHTOOLS_PEEKCLASSLIST; the row
// keeps its CThingList view of the returned std::list<CClass*>. Leaf bytes and relocation offsets unchanged.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065F6DA, 106 bytes (`ret 0Ch`).
// Callees: PeekClassList() 0x0049C770, CThing::IsIncludedInThingScans 0x0048BC40, binary_compose::operator() 0x004AA6C0, CThingCompare_Nearest::operator()<CThing> 0x004A8D80.
// Size-optimised TU with a frame pointer (odd address): `#pragma optimize("y", off)` + `#pragma optimize("s", on)`;
// IsIncludedInThingScans and the composed filter are called, the type test and list iterator are __forceinline.
// Model: CThingSearchTools from engine/CThingSearchTools.h (`this` is only passed through to the list getter);
// CThing is a local retail-layout model; the filters and comparators are local models (Ego_r.pdb members),
// called out of line with the thing by reference; the CFilter_BindN / CFilter_Not hold their filters by reference.
// Shape: the template body of the landed siblings (0x00936950 GetPBestLeafThing, GetPBestThing re-reading `*it`).
#include "fable_compiler.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTTHING_DECL
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_PEEKCLASSLIST
#include "engine/CThingSearchTools.h"

// ---- CThing (retail layout; Ego_r.pdb offsets in brackets) -------------------------------------
// Retail CThing sits 0x10 below the PDB from ThingTypeFlags on: ThingTypeFlags +0x6c [PDB +0x7c], the state
// bit byte +0x91 [PDB +0xa1] = Dead 0x01, IncludeInThingScans 0x04, Activated 0x08, InLimbo 0x20.
class CThing { public:
    enum { ThingTypeMask = 0 };                       // every thing matches the CThing type mask
    unsigned char _pad_0x00[0x6c];
    unsigned long ThingTypeFlags;                     // +0x6c THING_TYPE_* inheritance bits
    unsigned char _pad_0x70[0x91 - 0x70];
    unsigned char StateBits;                          // +0x91 Dead / IncludeInThingScans / Activated / InLimbo

    bool IsIncludedInThingScans() const;              // 0x0048BC40 (called: this TU is size-optimised)
};

// The type test: the mask is copied into a local first, so VC7.1 folds `x & 0` for CThing late
// and keeps retail's `xor al,al ; jne` (a constant enum operand folds the whole test away).
template <class T> FABLE_FORCEINLINE bool IsThingOfType(const CThing* thing)
{
    unsigned long mask = T::ThingTypeMask;
    return (thing->ThingTypeFlags & mask) == mask;
}
// std::list<CThing*> (STLport: the node pointer at +0, node = next, prev, value).
struct CThingList {
    struct SNode { SNode* m_pNext; SNode* m_pPrev; CThing* m_value; };
    SNode* m_pHead;
    struct iterator {
        SNode* m_pNode;
        FABLE_FORCEINLINE iterator(SNode* node) : m_pNode(node) {}
        FABLE_FORCEINLINE CThing* operator*() const { return m_pNode->m_value; }
        FABLE_FORCEINLINE iterator& operator++() { m_pNode = m_pNode->m_pNext; return *this; }
        FABLE_FORCEINLINE bool operator!=(const iterator& o) const { return m_pNode != o.m_pNode; }
    };
    FABLE_FORCEINLINE iterator begin() { return iterator(m_pHead->m_pNext); }
    FABLE_FORCEINLINE iterator end() { return iterator(m_pHead); }
};

#include "engine/C3DVector.h"
class CThingFilter_HasTC { public:
    long Type;                                        // ETCInterfaceType
    bool operator()(const CThing& thing) const;       // 0x006A80A0
};
namespace std {
template <class T> struct logical_or { };
template <class Op1, class Op2, class Op3> class binary_compose {   // _M_fn1(_M_fn2(x), _M_fn3(x))
protected:
    Op1 _M_fn1;
    Op2 _M_fn2;
    Op3 _M_fn3;
public:
    bool operator()(const CThing& x) const;           // 0x004AA6C0 (out of line in this size-optimised TU)
};
}
class CThingCompare_Nearest { public:                       // out-of-line member template per thing type
    C3DVector Pos;
    template <class T> T* operator()(T* best, T* candidate) const;
};

// Best (by the comparator) scan-visible TThing of the whole thing list that passes the filter.
template <class TFilter, class TCompare, class TThing>
bool CThingSearchTools::GetPBestThing(const TFilter& filter, const TCompare& compare, TThing** out) const
{
    TThing* best = 0;
    CThingList* things = const_cast<CThingList*>(reinterpret_cast<const CThingList*>(&PeekClassList()));
    for (CThingList::iterator it = things->begin(); it != things->end(); ++it)
    {
        // `*it` read once into a named local for the (called) scan test and the candidate, so the thing stays in one
        // callee-saved register (retail's `mov ebx,[esi+8] ; mov ecx,ebx`); the type test reads a fresh `*it` --
        // given `thing` itself VC7.1 treats it as dereferenced and drops retail's `test ebx,ebx`.
        CThing* thing = *it;
        if (thing->IsIncludedInThingScans() && IsThingOfType<TThing>(*it))
        {
            TThing* candidate = (TThing*)thing;
            if (candidate && filter(*candidate))
                best = compare(best, candidate);
        }
    }
    *out = best;
    return best != 0;
}

template bool CThingSearchTools::GetPBestThing<std::binary_compose<std::logical_or<bool>, CThingFilter_HasTC, CThingFilter_HasTC>, CThingCompare_Nearest, CThing >(const std::binary_compose<std::logical_or<bool>, CThingFilter_HasTC, CThingFilter_HasTC>&, const CThingCompare_Nearest&, CThing**) const;