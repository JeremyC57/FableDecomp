// CCodaListener::CCodaListener() -- a listener that is not created: m_ffUpdate = 0x80000000
// Leaf: ??0CCodaListener@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3CE50, 25 bytes, thiscall, plain `ret`; its class table is 0x012B5A80. Its only reference is the
//   `eh vector constructor iterator` push in CCodaContext::Create 0x00C3DFD0, which makes an array of listeners of 0x4C bytes.
// Name: GameCODA 2.10 SDK CODAApi.lib, CodaContext.obj ??0CCodaListener@@QAE@XZ, an in-class body used at the same place (one source).
// Callees: CCodaObject::CCodaObject 0x00C4CF20.
// Shape: the body stands in the class (engine/CCodaListener.h), as in the SDK, so CreateListener 0x00C3DCD0 has it in line. This is the copy that the array form calls.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODALISTENER_LIFETIME
#define FABLE_RETAIL_CCODAOBJECTBASE_ARRAY_NEW   // 0x00C3D9A0 frees the array with CodaFree 0x00C3C370
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#include "engine/CCodaObject.h"
#include "engine/CCodaListener.h"

// Fidelity: scaffolding, not retail text: the same array form as in CCodaContext::Create, which makes the compiler emit the constructor and the class table
// with its vector deleting destructor 0x00C3D9A0. Never called.
namespace {
CCodaListener* CreateListeners(unsigned int count) { return new CCodaListener[count]; }
}
