// CThingSearchTools::GetPBestThing<CFilter_Bind3<CThingFilter_IsNot, CThingFilter_IsNot, CThingFilter_HasScriptName >, CThingCompare_Nearest, CThing>(const CFilter_Bind3<CThingFilter_IsNot, CThingFilter_IsNot, CThingFilter_HasScriptName >&, const CThingCompare_Nearest&, CThing**) -- nearest scan-visible thing passing all three bound filters (byte twin of 0x004A9E50)
// Leaf: ??$GetPBestThing@V?$CFilter_Bind3@VCThingFilter_IsNot@@V1@VCThingFilter_HasScriptName@@@@VCThingCompare_Nearest@@VCThing@@@CThingSearchTools@@QBE_NABV?$CFilter_Bind3@VCThingFilter_IsNot@@V1@VCThingFilter_HasScriptName@@@@ABVCThingCompare_Nearest@@PAPAVCThing@@@Z
// Naming (NF448, 2026-11-25): callee-only rebind of the list getter 0x0049C770 from the stand-in CThingSearchToolsMethods::PeekAllThings
// to its PDB spelling (Ego_r.pdb / FableWin.pdb) CThingSearchTools::PeekClassList() const (protected; this row's caller derives from
// CThingSearchTools), declared by the engine/CThingSearchTools.h add-only opt-in FABLE_RETAIL_CTHINGSEARCHTOOLS_PEEKCLASSLIST; the row
// keeps its CThingList view of the returned std::list<CClass*>. Leaf bytes and relocation offsets unchanged.
// Naming (naming wave 24): the search templates call the filter on a reference (`filter(*p)`); CFilter_Bind2/3 hold their filters by pointer (Ego_r.pdb F1/F2/F3) and forward the reference; each CThingFilter_X::operator() takes its PDB `const T&` (DECISIONS_W22_RESOLVED item 2; wave 24: the six rows DECISIONS_W23_RESOLVED item 5 held out, re-identified from the filter addresses they call).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009223A0, length 160 bytes (`ret 0Ch`).
// Callees: PeekClassList() 0x0049C770, CThingFilter_IsNot::operator() (Identity, naming wave 24: was CThingFilter_HasTC; FableWin.pdb instantiates this template on CThingFilter_IsNot and the callee label names it) 0x006A76A0, CThingFilter_IsNot::operator() (Identity, naming wave 24: was CThingFilter_InRegion; FableWin.pdb instantiates this template on CThingFilter_IsNot and the callee label names it) 0x006A76A0, CThingFilter_HasScriptName::operator() (Identity, naming wave 24: was CThingFilter_IsRegionEntranceActive; FableWin.pdb instantiates this template on CThingFilter_HasScriptName and the callee label names it) 0x006A7E30 (manifest: CThingFilter_HasScriptData), CThingCompare_Nearest::operator()<CThing> 0x004A8D80.
// Model: CThingSearchTools from engine/CThingSearchTools.h (this is only passed through to the list
// getter); CThing is a local retail-layout model (see below; retail sits 0x10 below Ego_r.pdb from
// ThingTypeFlags on). The thing type is selected by its THING_TYPE mask (TThing::ThingTypeMask).
// Label check: the callees differ from the label (IsNot, IsNot, a script-name filter); same template shape.
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_PEEKCLASSLIST
// Name fix (PLAN3 S2 port): Ego_r.pdb / FableWin.pdb ??$GetPBestThing@..@CThingSearchTools@@QBE_N..@Z: the const member template is
//   CThingSearchTools's own (flattened-branch opt-in FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTTHING_DECL, as 0x0093F8A0), was the derived
//   stand-in CThingSearchToolsMethods (QAE). The other search templates stay on the stand-in.
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTTHING_DECL
#include "engine/CThingSearchTools.h"

// ---- CThing (retail layout; Ego_r.pdb offsets in brackets) -------------------------------------
// Retail CThing sits 0x10 below the PDB from ThingTypeFlags on (the PDB bitset<274> and vector map
// carry debug padding): UsingComponents +0x20 [PDB +0x20], ThingTypeFlags +0x6c [PDB +0x7c],
// the state bit byte +0x91 [PDB +0xa1] = Dead 0x01, IncludeInThingScans 0x04, Activated 0x08, InLimbo 0x20.
class CThing { public:
    enum { ThingTypeMask = 0 };                       // every thing matches the CThing type mask
    unsigned char _pad_0x00[0x20];
    unsigned long UsingComponents[9];                 // +0x20 bitset of present thing components
    unsigned char _pad_0x44[0x6c - 0x44];
    unsigned long ThingTypeFlags;                     // +0x6c THING_TYPE_* inheritance bits
    unsigned char _pad_0x70[0x91 - 0x70];
    unsigned char StateBits;                          // +0x91 Dead / IncludeInThingScans / Activated / InLimbo

    // CThing::IsIncludedInThingScans (out of line at 0x0048BC40), inlined here.
    bool IsIncludedInThingScans() const
    {
        unsigned char f = StateBits;
        unsigned char nf = ~f;
        if ((f & 0x04) && (f & 0x08) && (nf & 0x01) && !(f & 0x20))
            return true;
        return false;
    }
};

// The type test: the mask is copied into a local first, so VC7.1 folds `x & 0` for CThing late
// and keeps retail's `xor al,al ; jne` (a constant enum operand folds the whole test away).
template <class T> inline bool IsThingOfType(const CThing* thing)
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
        iterator(SNode* node) : m_pNode(node) {}
        CThing* operator*() const { return m_pNode->m_value; }
        iterator& operator++() { m_pNode = m_pNode->m_pNext; return *this; }
        bool operator!=(const iterator& o) const { return m_pNode != o.m_pNode; }
    };
    iterator begin() { return iterator(m_pHead->m_pNext); }
    iterator end() { return iterator(m_pHead); }
};


class CThingFilter_IsNot { public:
    const void* Thing;                            // the excluded thing
    bool operator()(const CThing& thing) const;      // 0x006A76A0
};
class CThingFilter_HasScriptName { public:
    const void* ScriptName;
    bool operator()(const CThing& thing) const;      // 0x006A7E30 (manifest: CThingFilter_HasScriptData)
};
template <class A, class B> class CFilter_Bind2 { public:     // Ego_r.pdb: both filters held by pointer
    const A* F1;
    const B* F2;
    CFilter_Bind2(const A& f1, const B& f2) : F1(&f1), F2(&f2) {}
    template <class T> bool operator()(const T& thing) const { return (*F1)(thing) && (*F2)(thing); }
};
template <class A, class B, class C> class CFilter_Bind3 { public:     // Ego_r.pdb: the filters held by pointer
    const A* F1;
    const B* F2;
    const C* F3;
    CFilter_Bind3(const A& f1, const B& f2, const C& f3) : F1(&f1), F2(&f2), F3(&f3) {}
    template <class T> bool operator()(const T& thing) const { return (*F1)(thing) && (*F2)(thing) && (*F3)(thing); }
};
class CThingCompare_Nearest { public:                       // out-of-line member template per thing type
    float X, Y, Z;
    template <class T> T* operator()(T* best, T* candidate) const;
};

struct CThingSearchToolsMethods : CThingSearchTools {
    CThingList* PeekTypeList(long type);              // 0x0049C780: the per-type thing list
    template <class TFilter, class TThing> bool GetPFirstThing(const TFilter& filter, TThing** out);
    template <class TFilter, class TThing> bool GetPFirstLeafThing(const TFilter& filter, TThing** out);
    template <class TFilter, class TCompare, class TThing> bool GetPBestLeafThing(const TFilter& filter, const TCompare& compare, TThing** out);
};

// First thing of the whole thing list that is of type TThing, scan-visible and passes the filter.
template <class TFilter, class TThing>
bool CThingSearchToolsMethods::GetPFirstThing(const TFilter& filter, TThing** out)
{
    CThingList* things = const_cast<CThingList*>(reinterpret_cast<const CThingList*>(&PeekClassList()));
    for (CThingList::iterator it = things->begin(); it != things->end(); ++it)
    {
        CThing* thing = *it;
        if (IsThingOfType<TThing>(thing) && thing->IsIncludedInThingScans() && filter(*(TThing*)thing))
        {
            *out = (TThing*)thing;
            return true;
        }
    }
    return false;
}

// First scan-visible thing of TThing's own type list that passes the filter.
template <class TFilter, class TThing>
bool CThingSearchToolsMethods::GetPFirstLeafThing(const TFilter& filter, TThing** out)
{
    CThingList* things = PeekTypeList(TThing::ThingListType);
    for (CThingList::iterator it = things->begin(); it != things->end(); ++it)
    {
        CThing* thing = *it;
        if (thing->IsIncludedInThingScans() && filter(*(TThing*)thing))
        {
            *out = (TThing*)thing;
            return true;
        }
    }
    return false;
}

// Best (by the comparator) scan-visible TThing of the whole thing list that passes the filter.
template <class TFilter, class TCompare, class TThing>
bool CThingSearchTools::GetPBestThing(const TFilter& filter, const TCompare& compare, TThing** out) const
{
    TThing* best = 0;
    CThingList* things = const_cast<CThingList*>(reinterpret_cast<const CThingList*>(&PeekClassList()));
    for (CThingList::iterator it = things->begin(); it != things->end(); ++it)
    {
        // `*it` is re-read for each use: VC7.1 drops a null test on a pointer it has seen dereferenced,
        // and only a fresh `*it` keeps retail's `test esi,esi` after the type test.
        if ((*it)->IsIncludedInThingScans() && IsThingOfType<TThing>(*it))
        {
            TThing* candidate = (TThing*)*it;
            if (candidate && filter(*candidate))
                best = compare(best, candidate);
        }
    }
    *out = best;
    return best != 0;
}

// Best scan-visible thing of TThing's own type list that passes the filter.
template <class TFilter, class TCompare, class TThing>
bool CThingSearchToolsMethods::GetPBestLeafThing(const TFilter& filter, const TCompare& compare, TThing** out)
{
    TThing* best = 0;
    CThingList* things = PeekTypeList(TThing::ThingListType);
    for (CThingList::iterator it = things->begin(); it != things->end(); ++it)
    {
        CThing* thing = *it;
        if (thing->IsIncludedInThingScans() && filter(*(TThing*)thing))
            best = compare(best, (TThing*)thing);
    }
    *out = best;
    return best != 0;
}

template bool CThingSearchTools::GetPBestThing<CFilter_Bind3<CThingFilter_IsNot, CThingFilter_IsNot, CThingFilter_HasScriptName >, CThingCompare_Nearest, CThing >(const CFilter_Bind3<CThingFilter_IsNot, CThingFilter_IsNot, CThingFilter_HasScriptName >&, const CThingCompare_Nearest&, CThing**) const;