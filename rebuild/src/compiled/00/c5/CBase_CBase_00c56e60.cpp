// CSalOutput::~CSalOutput() -- the GameCODA output base class destructor: nothing to release; its own vptr store is dead under the inlined
//   root destructor, so the body is the CCodaObjectBase vptr restore (`mov dword ptr [ecx], 0x012B5868 ; ret`).
// Leaf: ??1CSalOutput@@UAE@XZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C56E60, 7 bytes (C7 01 68 58 2B 01 C3).
// Name: one source, the SDK. GameCODA SDK 2.10 CODAApi.lib Release SalOutputDs.obj / SalOutputKS.obj / SalOutputMM.obj / SalOutputNull.obj define
//   ??1CSalOutput@@UAE@XZ as this 7-byte pick-any COMDAT; retail's out-of-line copy is the target of ~CSalOutputDs's unwind funclet 0x012162B0
//   and of the call in ??_GCSalOutput 0x00C572D0 (vtable 0x012B8DD0 slot 0). T3 nf404 named it (??1T = ??1CSalOutput). Was the stand-in
//   ??1T@@QAE@XZ (a local `struct T`; no self_symbols line at HEAD).
// Form (the 0x00C3C830 ??1CCodaObjectBase precedent, NF404): the destructor is an inline member of engine/CSalOutputKS.h
//   (FABLE_RETAIL_CSALOUTPUTKS_INLINE_MEMBERS, with FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR which it requires, and
//   FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23 for the retail slot order); the qualified call below makes VC7.1 emit it out of line as a
//   pick-any COMDAT, the copy retail kept.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALOUTPUTKS_INLINE_MEMBERS
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#include "engine/CSalOutputKS.h"
namespace {
// Fidelity: scaffolding, not retail: the qualified (non-virtual) destructor call names the header's inline destructor, so VC7.1 emits it
// out of line as a pick-any COMDAT (retail's 0x00C56E60). Internal to this TU; never called.
class CSalOutputDestructorReference {
public:
    static void Reference(CSalOutput* object);
};
// Out of class, so it is an ordinary (not inline) function that VC7.1 compiles even though nothing calls it.
void CSalOutputDestructorReference::Reference(CSalOutput* object)
{
    object->CSalOutput::~CSalOutput();
}
}
