// CEngineBillboardGenerator::`scalar deleting destructor'(unsigned int) -- run the destructor, then free the object when flag bit 0 is set
// Leaf: ??_GCEngineBillboardGenerator@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B8C7A0, 30 bytes, thiscall, `ret 4`.
// Identity (proven, chunk c670): slot 0 of vtable 0x012A3BF4, calls ??1CEngineBillboardGenerator 0x00B8C7C0; Ego_r ??_GCEngineBillboardGenerator@@UAEPAXI@Z.
// Callees: CEngineBillboardGenerator::~CEngineBillboardGenerator 0x00B8C7C0 (??1CEngineBillboardGenerator@@UAE@XZ), operator delete 0x00BFE9BC.
// Naming wave 16: landed as the free __fastcall CEngineBillboardGenerator_scalar_deleting_destructor
//   calling CEngineBillboardGenerator_dtor; re-authored on the proven compiler-generated ??_G (name-only: bytes unchanged).
// Option S thin row: the row of the constructor 0x00B8B630, ??0CEngineBillboardGenerator@@QAE@XZ, stores the class's tables, so VC7.1 makes this function there
//   as a pick-any COMDAT, with retail's bytes; it is included below with no code of its own. The row defined that function a second time before,
//   only to make the compiler write the tables.
#include "../src/compiled/00/b8/CEngineBillboardGenerator_CEngineBillboardGenerator_00b8b630.cpp"
