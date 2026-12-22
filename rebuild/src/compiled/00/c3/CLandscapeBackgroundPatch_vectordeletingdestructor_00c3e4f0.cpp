// CSalOutputConfigDs::`scalar deleting destructor'(unsigned int) -- run the destructor, then CodaFree when bit 0 of the flags is set
// Leaf: ??_GCSalOutputConfigDs@@UAEPAXI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3E4F0.
// Identity: slot 0 of the vtable 0x012B5BB0. Compiler-generated; calls the destructor 0x00C3E510. GameCODA 2.10 SDK CODAApi.lib defines the symbol.
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALOUTPUTCONFIG_DS
#include "engine/CSalOutputConfig.h"

namespace {   // Fidelity: scaffolding, not retail: the constructor makes this object emit the class tables and with them the deleting destructor; never called
CSalOutputConfigDs* MakeOne() { return new CSalOutputConfigDs; }
}
