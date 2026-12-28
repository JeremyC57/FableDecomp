#ifndef FABLE_ENGINE_NUISYSTEM_CACTIONPARAMULONG_H
#define FABLE_ENGINE_NUISYSTEM_CACTIONPARAMULONG_H
#ifndef FABLE_RETAIL_CACTIONPARAMULONG
#error "engine/NUISystem_CActionParamULONG.h is a retail model: define FABLE_RETAIL_CACTIONPARAMULONG"
#endif
// Retail model (new, chunk 867, row 0x005F59C7 CTCInventoryAbilities::ConstructPCExpressionsList): NUISystem::CActionParamULONG,
// the unsigned-long UI action parameter, the twin of engine/NUISystem_CActionParamSLONG.h. Ego_r.pdb / FableWin.pdb
// ??0CActionParamULONG@NUISystem@@QAE@K@Z (inline in retail: 0x005F5CEA stores ActionParamType 5 = UI_ACTION_PARAM_TYPE_ULONG at
// +4, vptr 0x0122F844 (rebuild/manifest/rtti-vtables.tsv ??_7CActionParamULONG@NUISystem@@6B@) and the value at +8 after
// `new(0xc)`), ??1CActionParamULONG@NUISystem@@UAE@XZ (the only virtual; out of line). Value +8 (Ego_r.pdb struct_layouts_egor.tsv:
// CActionParamULONG 12 bytes, `ulong Value` at 8), sizeof 0xC (operator new size).
#include "engine/NUISystem_CComponent.h"
namespace NUISystem {
#if defined(FABLE_RETAIL_CACTIONPARAMULONG_SIZE_OWNER) && defined(_MSC_VER)
// Opt-in (Q04), off by default. Fidelity: scaffolding, not retail. The kept copy of ??_GCActionParamULONG@NUISystem@@UAEPAXI@Z 0x0041C8C5 comes from a size
// unit (`pop ecx` after operator delete); a speed unit writes 31 bytes (`add esp,4`). VC7.1 gives the deleting destructor the optimize mode in force
// at the class (as FABLE_RETAIL_CACTIONPARAM_SIZE_OWNER of engine/NUISystem_CComponent.h). Ends with optimize("", on): no optimize pragma of the row
// above this include.
#pragma optimize("s", on)
#endif
class CActionParamULONG : public CActionParam {
public:
    CActionParamULONG(unsigned long value) : CActionParam(UI_ACTION_PARAM_TYPE_ULONG), Value(value) { }
#ifdef FABLE_RETAIL_CACTIONPARAMULONG_INLINE_DTOR
    // DEF48 opt-in (row 0x0041C8C5 ??_GCActionParamULONG@NUISystem@@UAEPAXI@Z): retail's deleting destructor expands this destructor
    // and CActionParam's inline one (a single CActionParam vftable 0x0122F83C store, then operator delete), as the SLONG twin
    // FABLE_RETAIL_CACTIONPARAMSLONG_INLINE_DTOR_PASS27; FableWin.pdb ??1CActionParamULONG@NUISystem@@UAE@XZ is the debug build's copy.
    virtual ~CActionParamULONG() { }
#else
    virtual ~CActionParamULONG();
#endif
    unsigned long Value;                                              // +0x08
};
#if defined(FABLE_RETAIL_CACTIONPARAMULONG_SIZE_OWNER) && defined(_MSC_VER)
#pragma optimize("", on)
#endif
}
FABLE_STATIC_ASSERT_AT(21, sizeof(NUISystem::CActionParamULONG) == 0xc);
#endif
