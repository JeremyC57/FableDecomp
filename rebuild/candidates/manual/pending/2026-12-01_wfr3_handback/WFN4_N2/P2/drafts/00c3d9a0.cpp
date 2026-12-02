// CCodaListener::`vector deleting destructor'(unsigned int flags) -- compiler-generated: for an array (bit 1) destroy every 0x4C-byte element through `eh vector destructor iterator` and free the block from its count word, else destroy this one; free through CCodaObjectBase::operator delete when bit 0 is set
// Leaf: ??_ECCodaListener@@UAEPAXI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3D9A0, 84 bytes, thiscall `ret 4`.
// Identity: slot 0 of vtable 0x012B5A80 (??_7CCodaListener@@6B@, tabled under 0x00C3D7B0), the GameCODA SDK listener whose destructor
//   0x00C3D7B0 is ??1CCodaListener@@UAE@XZ (stores 0x012B5A80, resets m_ffUpdate +0x48, tail-jumps to ~CCodaObject 0x00C4CF40).
//   CCodaContext::Create 0x00C3DFD0 builds its listener array with `new CCodaListener[n]` (`eh vector constructor iterator`), so the
//   slot is `??_E`. Both frees go to 0x00C3C370 (CodaFree: CCodaObjectBase::operator delete / delete[]).
// Name (wfn4 F-N2-3; was ??_ECMorphAction_00c3dcd0@@UAEPAXI@Z on a row-local CCodaObjectBase / CBase_00c4cf20 / CMorphAction_00c3dcd0
//   model of the same class): ??_ECCodaListener@@UAEPAXI@Z, the vector deleting destructor VC7.1 emits for engine/CCodaListener.h (GameCODA
//   SDK class, no PDB: one-source, DESCRIPTIVE line).
// Callees: ~CCodaListener 0x00C3D7B0, `eh vector destructor iterator` 0x00BFEED8, CodaFree 0x00C3C370.
// Shape: the compiler-generated `??_E`, emitted by the array-new harness below (the same construct as the landed 0x00C3DFD0; a
//   model device, not graded; internal to this TU, never called).
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#include "engine/CCodaListener.h"

namespace {
CCodaListener* CreateListeners(unsigned int count)
{
    return new CCodaListener[count];
}
}
