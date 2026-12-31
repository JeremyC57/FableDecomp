// DeleteIfSet_00a0bb40(Obj*) -- delete the object of a counted pointer when there is one (the DeleteData of CCountedPointer<T>; T is not proven)
// Leaf: @DeleteIfSet_00a0bb40@4
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A0BB40, 325 bytes.
struct Obj { virtual void Destroy(int flags); };
extern "C" void __fastcall DeleteIfSet_00a0bb40(Obj* p) { if (p) p->Destroy(1); }
