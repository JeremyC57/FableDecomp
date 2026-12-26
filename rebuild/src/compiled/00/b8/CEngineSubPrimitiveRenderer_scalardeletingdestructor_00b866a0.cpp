// CEngineSubPrimitiveRenderer::`scalar deleting destructor'(unsigned int) -- run the destructor, then free the object when flag bit 0 is set
// Leaf: ??_GCEngineSubPrimitiveRenderer@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B866A0, 30 bytes, thiscall, `ret 4`.
// Identity (proven, chunk c670): slot 0 of vtable 0x012A3A60 (RTTI CEngineSubPrimitiveRenderer), calls ??1CEngineSubPrimitiveRenderer 0x00B84390 (Ego_r has ??_E for the class).
// Callees: CEngineSubPrimitiveRenderer::~CEngineSubPrimitiveRenderer 0x00B84390 (??1CEngineSubPrimitiveRenderer@@UAE@XZ), operator delete 0x00BFE9BC.
// Naming wave 16: landed as the CEngineSubPrimitiveRenderer::ScalarDeletingDestructor (member stand-in)
//   calling CEngineSubPrimitiveRenderer::Dtor(); re-authored on the proven compiler-generated ??_G (name-only: bytes unchanged).
// TU: VC7.1 emits this function beside the vtables, in the units whose code stores them; 0x00B84390
//   (??1CEngineSubPrimitiveRenderer@@UAE@XZ) is such a unit and is included below, with no code of its own (the thin-row pattern of 0x00B2AB10).
#include "../src/compiled/00/b8/CEngineSubPrimitiveRenderer_CEngineSubPrimitiveRenderer_00b84390.cpp"
