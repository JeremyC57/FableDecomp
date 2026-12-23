// CCoda3DSource::`vector deleting destructor'(unsigned int flags) -- destroy one source or an array of 0x1DC-byte sources, freeing through the class operator delete
// Leaf: ??_ECCoda3DSource@@UAEPAXI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3D910, 87 bytes, thiscall, `ret 4`
// Name: slot 0 of the 3D source vftable 0x012B5AB0 (engine/CCoda3DSource.h); GameCODA SDK 2.10 CODAApi.lib defines this symbol; the landed
//   CCodaContext::Create 0x00C3DFD0 emits it. Was ??_ECUnprovenObject_00c3d910@@UAEPAXI@Z.
// Callees: `eh vector destructor iterator' 0x00BFEED8 (element size 0x1DC), ~CCoda3DSource 0x00C3D0E0, CodaFree 0x00C3C370.
// Shape (family L127): VC7.1 emits the vector form only when the TU holds an array new of the class, hence the anchor below.
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE   // CCodaObjectBase::operator new[] / delete[]
#include "engine/CCoda3DSource.h"
// Fidelity: scaffolding, not retail: never called, makes the compiler emit the copy.
namespace {
CCoda3DSource* NewArray_00c3d910(unsigned int count)
{
    return new CCoda3DSource[count];
}
}
