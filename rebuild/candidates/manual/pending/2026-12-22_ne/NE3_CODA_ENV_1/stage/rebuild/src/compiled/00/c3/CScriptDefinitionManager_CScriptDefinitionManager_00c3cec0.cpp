// CCodaEnvironment::~CCodaEnvironment() -- release, then the object base
// Leaf: ??1CCodaEnvironment@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3CEC0, oracle length 79 bytes. Built under /EHsc.
// Identity: stores the vtable 0x012B5A84; element destructor of the 128-byte environments (0x00C3D0F0, CCodaContext::Create 0x00C3DFD0). GameCODA 2.10 SDK CODAApi.lib defines the symbol: Release, then ~CCodaObject. It was ~CScriptDefinitionManager, a propagated label.
#define FABLE_RETAIL_CCODAOBJECTBASE_ARRAY_NEW
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_LIFETIME
#define FABLE_RETAIL_CCODAOBJECTLIST_CDTOR
#define FABLE_RETAIL_CCODAENVIRONMENT_LIFETIME
#define FABLE_RETAIL_CCODAENVIRONMENT_CTOR_DECLARED
#include "engine/CodaEnvironment.h"

CCodaEnvironment::~CCodaEnvironment()
{
    Release();
}

namespace {   // Fidelity: scaffolding, not retail: the class table names the vector deleting destructor 0x00C3D0F0; without the array form this object would carry a scalar one of its own; never called
CCodaEnvironment* MakeArray(unsigned int count) { return new CCodaEnvironment[count]; }
}
