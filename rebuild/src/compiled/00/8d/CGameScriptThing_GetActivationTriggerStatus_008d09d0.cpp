// Leaf: ?GetActivationTriggerStatus@CGameScriptThing@@UBE_NXZ
// CGameScriptThing::GetActivationTriggerStatus() const -- the activation-trigger flag (+0x18) of the scripted thing's kind-0x66 component; false when the thing is gone or dead
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D09D0, length 112 bytes (padded).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (three calls), the const component-map LowerBound @ 0x004365B0 (kind 0x66).
// Shape: the component comes from an inline accessor whose local stays UNSET when the mask bit (+0x2c bit 6) is clear, so
// retail reads the dead key slot (`mov eax,[esp+4]`) and duplicates the flag read on that path.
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
struct CTCActivationTrigger_Retail {
    unsigned char  _pad00[0x18];
    bool           m_status;                       // +0x18
};
class CGameScriptThing { public:
        unsigned char           _pad04[8];
    CBaseIntelligentPointer PThing;                // +0x0c CIntelligentPointer<CThing>
    virtual bool GetActivationTriggerStatus() const;
};

bool CGameScriptThing::GetActivationTriggerStatus() const
{
    if (PThing.GetPItem() && !PThing.GetPItem()->m_dead)
        return ((const CTCActivationTrigger_Retail*)PThing.GetPItem()->GetTCIfPresent(0x66))->m_status;
    return false;
}