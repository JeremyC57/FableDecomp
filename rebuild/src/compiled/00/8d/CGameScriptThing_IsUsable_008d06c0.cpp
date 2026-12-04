// Leaf: ?IsUsable@CGameScriptThing@@UBE_NXZ
// CGameScriptThing::IsUsable() const -- whether the scripted thing is alive and its usable component (kind 0x0d) has its usable flag set
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D06C0, length 112 bytes (padded).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (three calls: null test, dead bit +0x91, mask word),
//          the const component-map LowerBound @ 0x004365B0 (kind 0x0d).
// Shape: the PThing intelligent pointer at +0x0c is re-read for every test (no local), the mask word +0x20 bit 13
// tested through `test ch,20h`, the flag byte read from the component at +0x10.
#include "fable_compiler.h"
#include "engine/ETCInterfaceType.h"
class CTCBase;
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<ETCInterfaceType,CTCBase*> > CThingComponentMap;
struct CThing_Retail {
    unsigned char  _pad00[0x20];
    unsigned long  m_tcMask[8];                    // +0x20: which component kinds the thing holds
    unsigned char  _pad40[4];
    CThingComponentMap m_tcs;                          // +0x44
    unsigned char  _pad54[0x3d];
    unsigned char  m_dead : 1;                     // +0x91 bit 0
    unsigned char  m_91_1 : 7;
    FABLE_FORCEINLINE unsigned long HasTC(long kind) const { return m_tcMask[kind >> 5] & (1UL << (kind & 31)); }
    FABLE_FORCEINLINE CTCBase* GetTC(long kind) { const CThingComponentMap& map=m_tcs; return map.Find((ETCInterfaceType)kind)->second; }
    FABLE_FORCEINLINE CTCBase* GetTC(long kind) const { const CThingComponentMap& map=m_tcs; return map.Find((ETCInterfaceType)kind)->second; }
    template <class T> FABLE_FORCEINLINE bool GetInterface(T** out, long kind)   // the out-parameter lookup: the component stays in eax
    {
        if (HasTC(kind)) {
            *out = (T*)GetTC(kind);
            return true;
        }
        return false;
    }
    template <class T> FABLE_FORCEINLINE bool GetInterface(T** out, long kind) const
    {
        if (HasTC(kind)) {
            *out = (T*)GetTC(kind);
            return true;
        }
        return false;
    }
    FABLE_FORCEINLINE CTCBase* GetTCIfPresent(long kind)   // the component, deliberately unset when the mask bit is clear (retail reads a dead slot)
    {
        CTCBase* tc;
        if (HasTC(kind))
            tc = GetTC(kind);
        return tc;
    }
    FABLE_FORCEINLINE const CTCBase* GetTCIfPresent(long kind) const
    {
        const CTCBase* tc;
        if (HasTC(kind))
            tc = GetTC(kind);
        return tc;
    }
};
struct CBaseIntelligentPointer {                   // CIntelligentPointer<CThing>: vptr + item (8 bytes)
    void*          m_pVtbl;
    void*          m_pItem;
    CThing_Retail* GetPItem() const;               // 0x00A01B50
};
struct CTCUsable_Retail {
    unsigned char  _pad00[0x10];
    bool           m_usable;                       // +0x10
};
class CGameScriptThing { public:
        unsigned char           _pad04[8];
    CBaseIntelligentPointer PThing;                // +0x0c CIntelligentPointer<CThing>
    virtual bool IsUsable() const;
};

bool CGameScriptThing::IsUsable() const
{
    if (PThing.GetPItem() && !PThing.GetPItem()->m_dead) {
        const CTCUsable_Retail* usable;
        if (PThing.GetPItem()->GetInterface(&usable, 0x0d))
            return usable->m_usable;
    }
    return false;
}