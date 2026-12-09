// CSalSw3DVoice::`vector deleting destructor'(unsigned int flags) -- slot 0 of the CSalSw3DVoice vftable 0x012B8AE0: destroy one object
//   or an array of 0x248-byte objects, freeing through the class operator delete when flags bit 0 is set
// Leaf: ??_ECSalSw3DVoice@@UAEPAXI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3F0B0, 87 bytes, thiscall, `ret 4`.
// Callees: `eh vector destructor iterator' 0x00BFEED8 (??_M, element size 0x248, destructor ??1CSalSw3DVoice 0x00C55130), the
//   destructor itself, the class operator delete / delete[] (both the inline CodaFree forwarders, 0x00C3C370).
// Name: best-evidence, slot-position (SDK 2.10 fork; body differs). The compiler-generated vector deleting destructor of the class
//   whose vftable 0x012B8AE0 holds it in slot 0 (its only retail reference); the SDK release objects carry the scalar ??_G form with
//   the destructor inlined. No PDB set names it. Was ??_ECUnprovenObject_00c3f0b0@@UAEPAXI@Z.
// Shape (family L127): VC7.1 emits the vector form (rather than an alias of the scalar ??_G) only when the TU holds an array new of
//   the class -- in retail the TU of CSalPlatform::CreateSwVoices 0x00C3F800 (`new CSalSw3DVoice[n]`), which sits next to this address.
//   The row keeps its array-new anchor and takes the vftable-emitting destructor from the translation unit of 0x00C55130, included below.
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE   // CCodaObjectBase::operator new[] / delete[]
#include "../src/compiled/00/c5/CLandscapeBackgroundTreeNode_CLandscapeBackgroundTreeNode_00c55130.cpp"

// An array new in the TU makes VC7.1 emit the vector deleting destructor (??_E) for the vtable.
CSalSw3DVoice* NewArray_00c3f0b0(unsigned int count)
{
    return new CSalSw3DVoice[count];
}
