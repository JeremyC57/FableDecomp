// CMemAllocator::~CMemAllocator() -- the DirectShow base-class destructor: Decommit() (statically bound, on the
// IMemAllocatorCallbackTemp subobject), ReallyFree(), then ~CBaseAllocator(); EH-framed
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/amfilter.cpp) ??1CMemAllocator@@UAE@XZ -- 96 bytes verified against Fable.exe 0x00CAA410
// Leaf: ??1CMemAllocator@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CAA410, length 96 bytes. Built under /EHsc.
// Identity: the vendor proof above (amfilter.cpp: `CMemAllocator::~CMemAllocator() { Decommit(); ReallyFree(); }`); its primary
//   vtable 0x012BF83C (no RTTI: slots 0..2 the landed CBaseAllocator::NonDelegatingQueryInterface 0x00CA9D70 / CUnknown AddRef /
//   Release, 3 the deleting destructor 0x00CABC60, 5 the landed CMemAllocator::Alloc 0x00CAC640) and its interface vtable 0x012BF810
//   at +0x0C; the callees are the landed CBaseAllocator::Decommit 0x00CAA160, CMemAllocator::ReallyFree 0x00CAA3C0 (the landed
//   0x00CAC640 binds ?ReallyFree@CMemAllocator@@IAEXXZ) and CBaseAllocator::~CBaseAllocator 0x00CA9D00. The catalog's
//   "CVtable_012bf83c" was a vtable placeholder; agentFAM08 respelled the local vendor model with the strmbase names.
// Shape: in a destructor the call to the virtual Decommit is bound statically and the `this` adjustment to the interface is computed
//   once (`lea eax,[esi+0Ch]`) for the vtable store and the push; EH state 0 covers the body because the base destructor is out of line.
// Layout: engine/CMemAllocator.h.
#include "engine/CMemAllocator.h"

CMemAllocator::~CMemAllocator()
{
    Decommit();
    ReallyFree();
}
