// CGameScriptThing::GetCurrentScriptPriority() const -- the script priority (+0x1c) of the scripted thing's script-control component (kind 0x1f), 0 when the thing is gone, dead or has none
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D0AC0, length 112 bytes (padded).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (three calls), the const component-map LowerBound @ 0x004365B0 (kind 0x1f).
// Shape: as IsUsable; mask bit 31 of word +0x20 becomes `test ecx,ecx ; jns`.
// Leaf: ?GetCurrentScriptPriority@CGameScriptThing@@UBE?AW4EScriptAIPriority@@XZ
// Name fix (PLAN3 S2_E2X, RTTI vtable slot + Ego_r.pdb / FableWin.pdb): the member is virtual in retail (its vftable slot, RTTI class CGameScriptThing);
//   the local model declares it public virtual const, returning EScriptAIPriority (MS forward enum: engine/EScriptAIPriority.h defines it only under opt-ins this row does not take),
//   its implicit vptr taking the place of the `void* m_pVtbl` word (same layout).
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
struct CTCScriptControl_Retail {
    unsigned char  _pad00[0x1c];
    long           m_priority;                     // +0x1c
};
enum EScriptAIPriority;                            // MS forward enum (int-sized), the PDB return type
class CGameScriptThing { public:
                                                   // +0x00 vptr (implicit: GetCurrentScriptPriority is virtual)
    unsigned char           _pad04[8];
    CBaseIntelligentPointer PThing;                // +0x0c CIntelligentPointer<CThing>
    virtual EScriptAIPriority GetCurrentScriptPriority() const;
};

EScriptAIPriority CGameScriptThing::GetCurrentScriptPriority() const
{
    if (PThing.GetPItem() && !PThing.GetPItem()->m_dead) {
        const CTCScriptControl_Retail* control;
        if (PThing.GetPItem()->GetInterface(&control, 0x1f))
            return (EScriptAIPriority)control->m_priority;
    }
    return (EScriptAIPriority)0;
}