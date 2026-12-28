#ifndef FABLE_ENGINE_NUISYSTEM_CACTIONPARAMSLONG_H
#define FABLE_ENGINE_NUISYSTEM_CACTIONPARAMSLONG_H
#ifndef FABLE_RETAIL_CACTIONPARAMSLONG
#error "engine/NUISystem_CActionParamSLONG.h is a retail model: define FABLE_RETAIL_CACTIONPARAMSLONG"
#endif
// Retail model (new, chunk 735): NUISystem::CActionParamSLONG, the signed-long UI action parameter. Ego_r.pdb / FableWin.pdb
// ??0CActionParamSLONG@NUISystem@@QAE@J@Z (inline in retail: CTCInventoryExperience::AddStatToList 0x005729D8 stores vptr
// 0x012366F4, ActionParamType 3 = UI_ACTION_PARAM_TYPE_SLONG at +4 and the value at +8 after `new(0xc)`),
// ??1CActionParamSLONG@NUISystem@@UAE@XZ (the only virtual; out of line). Value +8 (PDB), sizeof 0xC (operator new size).
#include "engine/NUISystem_CComponent.h"
namespace NUISystem {
#if defined(FABLE_RETAIL_CACTIONPARAMSLONG_SIZE_OWNER) && defined(_MSC_VER)
// Opt-in (Q04), off by default. Fidelity: scaffolding, not retail. The kept copy of ??_GCActionParamSLONG@NUISystem@@UAEPAXI@Z 0x0047CEBD comes from a size
// unit (`pop ecx` after operator delete); a speed unit writes 31 bytes (`add esp,4`). VC7.1 gives the deleting destructor the optimize mode in force
// at the class (as FABLE_RETAIL_CACTIONPARAM_SIZE_OWNER of engine/NUISystem_CComponent.h). Ends with optimize("", on): no optimize pragma of the row
// above this include.
#pragma optimize("s", on)
#endif
class CActionParamSLONG : public CActionParam {
public:
    CActionParamSLONG(long value) : CActionParam(UI_ACTION_PARAM_TYPE_SLONG), Value(value) { }
#ifdef FABLE_RETAIL_CACTIONPARAMSLONG_INLINE_DTOR_PASS27
    virtual ~CActionParamSLONG() { }
#else
    virtual ~CActionParamSLONG();
#endif
    long Value;                                                       // +0x08
};
#if defined(FABLE_RETAIL_CACTIONPARAMSLONG_SIZE_OWNER) && defined(_MSC_VER)
#pragma optimize("", on)
#endif
}
FABLE_STATIC_ASSERT_AT(19, sizeof(NUISystem::CActionParamSLONG) == 0xc);
#endif
