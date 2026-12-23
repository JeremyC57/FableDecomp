// CMemAllocator::`scalar deleting destructor'(unsigned int) -- ~CMemAllocator 0x00CAA410, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCMemAllocator@@UAEPAXI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CABC60, 30 bytes, thiscall, `ret 4`; slot 3 of CMemAllocator's primary vftable 0x012BF83C.
// Name: DirectShow BaseClasses (dxsdk-sum2004) amfilter.cpp; the vendor object amfilter.obj holds this function with these bytes, and the only
//   destructor it calls here is ??1CMemAllocator@@UAE@XZ.
// TU: VC7.1 emits it beside the vftable, in the unit that stores the vftable: ~CMemAllocator 0x00CAA410, included below with no code of its own
//   (Option S, the landed form of 0x00C3CB00 and 0x00C08790).
#include "../src/compiled/00/ca/CMemAllocator_CMemAllocator_00caa410.cpp"
