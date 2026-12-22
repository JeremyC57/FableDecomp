// CSalOutputConfigDs::~CSalOutputConfigDs() -- the implicit destructor; only the store of the root vtable 0x012B5868 is left
// Leaf: ??1CSalOutputConfigDs@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3E510.
// Identity: called by the deleting destructor 0x00C3E4F0, slot 0 of the vtable 0x012B5BB0. The class is in the GameCODA 2.10 SDK (SalPlatform.obj expands the destructor in ??_GCSalOutputConfigDs).
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALOUTPUTCONFIG_DS
#include "engine/CSalOutputConfig.h"

namespace {   // Fidelity: scaffolding, not retail: the smallest use of the implicit destructor, so that this object emits it; never called
void Destroy(CSalOutputConfigDs* object) { object->CSalOutputConfigDs::~CSalOutputConfigDs(); }
}
