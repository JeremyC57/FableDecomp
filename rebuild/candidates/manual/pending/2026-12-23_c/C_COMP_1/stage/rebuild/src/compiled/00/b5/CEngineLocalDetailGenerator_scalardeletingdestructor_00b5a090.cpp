// CEngineLocalDetailGenerator::`scalar deleting destructor'(unsigned int) -- run the destructor, then free the object when flag bit 0 is set
// Leaf: ??_GCEngineLocalDetailGenerator@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B5A090, 30 bytes, thiscall, `ret 4`.
// Identity (proven, chunk c671): slot 0 of vtable 0x012A2588; Ego_r/FableWin name set.
// Callees: CEngineLocalDetailGenerator::~CEngineLocalDetailGenerator 0x00B59BE0 (??1CEngineLocalDetailGenerator@@UAE@XZ), operator delete 0x00BFE9BC.
// Naming wave 16: landed as the free __fastcall CEngineLocalDetailGenerator_scalar_deleting_destructor
//   calling CEngineLocalDetailGenerator_dtor; re-authored on the proven compiler-generated ??_G (name-only: bytes unchanged).
// TU: VC7.1 emits this function as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr. The row of the destructor, 0x00B59BE0
//   ??1CEngineLocalDetailGenerator@@UAE@XZ, does, and has retail's bytes for this function; it is included below with no code of its own
//   (thin row). The row defined the class's constructor with an empty body before, a second and different body beside the landed constructor.
#include "../src/compiled/00/b5/CEngineLocalDetailGenerator_CEngineLocalDetailGenerator_00b59be0.cpp"
