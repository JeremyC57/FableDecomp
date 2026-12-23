// CSalBaseReverb::~CSalBaseReverb() -- compiler-generated: only the inline ~CCodaObjectBase is left (its vftable store)
// Leaf: ??1CSalBaseReverb@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C6AC50, 7 bytes
// Name: GameCODA SDK 2.10 CODAApi.lib SalBaseReverb.obj (one source, descriptive line). Was the shared stand-in ??1T@@QAE@XZ.
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CSALREVERB_IMPLICIT_DTOR
#include "engine/CSalOpenALReverb.h"
namespace {   // Emission harness (not a retail function): a qualified call makes VC7.1 emit the implicit destructor's COMDAT
void DestroyReverb(CSalBaseReverb* reverb) { reverb->CSalBaseReverb::~CSalBaseReverb(); }
}
