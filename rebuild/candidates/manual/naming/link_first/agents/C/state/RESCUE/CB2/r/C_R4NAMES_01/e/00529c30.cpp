// CThingMarker::`scalar deleting destructor'(unsigned int) -- the implicit destructor expanded in place (it calls ~CThingGameObject 0x00838A00), then CThing's operator delete 0x004C73B0
// Leaf: ??_GCThingMarker@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00529C30, slot 0 of CThingMarker's class table 0x01245524.
// Name: FableWin.pdb. The class is the one of the shared header; CThingMarker::Create 0x0083D460 is the unit that constructs it, and with
// CThing's operator delete visible the compiler writes this function there.
#define FABLE_RETAIL_CTHING_OPERATORDELETE
#include "../src/compiled/00/83/CThingMarker_Create_0083d460.cpp"
