// CSalOutputConfig::~CSalOutputConfig() -- empty; only the store of the root vtable 0x012B5868 is left
// Leaf: ??1CSalOutputConfig@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3E3C0.
// Identity: called by the deleting destructor 0x00C3E3E0, slot 0 of the vtable 0x012B5BA0. GameCODA 2.10 SDK CODAApi.lib defines the symbol (SalPlatform.obj, 7 bytes).
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALOUTPUTCONFIG_DS
#include "engine/CSalOutputConfig.h"

namespace {   // Fidelity: scaffolding, not retail: the smallest use of the inline destructor, so that this object emits it; never called
void Destroy(CSalOutputConfig* object) { object->CSalOutputConfig::~CSalOutputConfig(); }
}
