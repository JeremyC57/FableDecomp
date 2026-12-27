// CThingBuilding::`scalar deleting destructor'(unsigned int flags) -- ~CThingBuilding, which is ~CThingGameObject only, then CThing's operator
//   delete for flag bit 0
// Leaf: ??_GCThingBuilding@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005299A0, 28 bytes; slot 0 of the class table 0x0124509C.
// Callees: CThingGameObject::~CThingGameObject() 0x00838A00, CThing::operator delete(void*) 0x004C73B0
// Unit: the compiler makes this function with the class table, in the file of CThingBuilding::Alloc 0x0052AC10, which is included below (no
//   code of its own).
#include "../src/compiled/00/52/CThingBuilding_Alloc_0052ac10.cpp"
