// Leaf: ?IsSneaking@CGameScriptThing@@UBE_NXZ
// CGameScriptThing::IsSneaking() const -- whether the scripted thing is alive and its sneak component (kind 0x36) reports sneaking
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D0B30, length 112 bytes (padded).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (three calls: null test, dead bit +0x91, mask word),
//          the const component-map LowerBound @ 0x004365B0 (kind 0x36).
// Shape: as IsUsable -- the out-parameter GetInterface keeps the component in eax (`mov eax,[eax+4] ; mov al,[eax+0Fh]`);
// the mask word +0x24 bit 22 is tested in memory.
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
struct CTCSneak_Retail {
    unsigned char  _pad00[0x0f];
    bool           m_sneaking;                     // +0x0f
};
class CGameScriptThing { public:
        unsigned char           _pad04[8];
    CBaseIntelligentPointer PThing;                // +0x0c CIntelligentPointer<CThing>
    virtual bool IsSneaking() const;
};

bool CGameScriptThing::IsSneaking() const
{
    if (PThing.GetPItem() && !PThing.GetPItem()->m_dead) {
        const CTCSneak_Retail* sneak;
        if (PThing.GetPItem()->GetInterface(&sneak, 0x36))
            return sneak->m_sneaking;
    }
    return false;
}