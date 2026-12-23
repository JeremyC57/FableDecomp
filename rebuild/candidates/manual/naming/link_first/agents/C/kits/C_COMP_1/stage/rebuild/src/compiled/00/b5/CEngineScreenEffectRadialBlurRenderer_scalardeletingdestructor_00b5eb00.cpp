// CEngineScreenEffectRadialBlurRenderer::`scalar deleting destructor'(unsigned int) -- run the destructor, then free the object when flag bit 0 is set
// Leaf: ??_GCEngineScreenEffectRadialBlurRenderer@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B5EB00, 30 bytes, thiscall, `ret 4`.
// Identity (proven, chunk c672): slot 0 of RTTI vtable 0x012A2658.
// Callees: CEngineScreenEffectRadialBlurRenderer::~CEngineScreenEffectRadialBlurRenderer 0x00B5C050 (??1CEngineScreenEffectRadialBlurRenderer@@UAE@XZ), operator delete 0x00BFE9BC.
// Naming wave 16: landed as the CEngineScreenEffectRadialBlurRenderer::ScalarDeletingDestructor (member stand-in)
//   calling CEngineScreenEffectRadialBlurRenderer::Dtor(); re-authored on the proven compiler-generated ??_G (name-only: bytes unchanged).
// TU: VC7.1 emits this function as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr. The row of the destructor, 0x00B5C050
//   ??1CEngineScreenEffectRadialBlurRenderer@@UAE@XZ, does, and has retail's bytes for this function; it is included below with no code of its own
//   (thin row). The row defined the class's constructor with an empty body before, a second and different body beside the landed constructor.
#include "../src/compiled/00/b5/CEngineScreenEffectRadialBlurRenderer_CEngineScreenEffectRadialBlurRenderer_00b5c050.cpp"
