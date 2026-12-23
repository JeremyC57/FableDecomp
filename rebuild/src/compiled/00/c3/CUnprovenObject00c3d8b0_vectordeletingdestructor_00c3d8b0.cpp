// CCoda2DSource::`vector deleting destructor'(unsigned int flags) -- destroy one source or an array of 0x1BC-byte sources, freeing through the class operator delete
// Leaf: ??_ECCoda2DSource@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3D8B0, 87 bytes, thiscall, `ret 4`
// Flags: /EHsc
// Name: slot 0 of the 2D source vftable 0x012B7B88 (engine/CCoda2DSource.h); GameCODA SDK 2.10 CODAApi.lib defines this symbol; the landed
//   CCodaContext::Create 0x00C3DFD0 (`new CCoda2DSource[n]`) emits it. Was ??_ECUnprovenObject_00c3d8b0@@UAEPAXI@Z.
// Callees: `eh vector destructor iterator' 0x00BFEED8 (element size 0x1BC), ~CCoda2DSource 0x00C3D0D0, CodaFree 0x00C3C370.
// Shape (family L127): VC7.1 emits the vector form only when the TU holds an array new of the class, hence the anchor below.
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE   // CCodaObjectBase::operator new[] / delete[]
#include "engine/CCoda2DSource.h"
// Fidelity: scaffolding, not retail: never called, makes the compiler emit the copy.
namespace {
CCoda2DSource* NewArray_00c3d8b0(unsigned int count)
{
    return new CCoda2DSource[count];
}
}
