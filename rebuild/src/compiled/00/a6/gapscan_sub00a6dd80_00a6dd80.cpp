// CCountedPointer<const CIPhysicsFacesSegmentBase>::DeleteData(void* data) -- the count block's per-type deleter: deletes the segment through its virtual destructor
// Leaf: ?DeleteData@?$CCountedPointer@$$CBVCIPhysicsFacesSegmentBase@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A6DD80, oracle length 12 bytes, static __fastcall (pointer in ecx).
// Retail bytes:  test ecx,ecx ; je R ; mov eax,[ecx] ; push 1 ; call [eax+0Ch] ; R: ret
// Name (LF6 link-first, 2026-12-19): FableWin.pdb 0x030FCA00 (one PDB set) ?DeleteData@?$CCountedPointer@$$CBVCIPhysicsFacesSegmentBase@@@@SIXPAX@Z;
//   CCountedPointer<const CIPhysicsFacesSegmentBase>::Reset 0x00A6E9A0 stores 0x00A6DD80 as the count block's delete function. Was the
//   gap-scan placeholder (an extern "C" __fastcall helper on a local four-slot view).
// Form: an explicit instantiation of the shared engine/CCountedPointer.h DeleteData (`delete static_cast<T*>(data)`: the polymorphic form, the
//   scalar deleting destructor in slot 3 called with 1), pick-any like every other instance of the template, as the landed 0x008364B0;
//   T from the shared engine/CIPhysicsFacesSegmentBase.h (virtual ~CIPhysicsFacesSegmentBase in slot 3, offset 0x0C).
#include "engine/CCountedPointer.h"
#include "engine/CIPhysicsFacesSegmentBase.h"
template void CCountedPointer<const CIPhysicsFacesSegmentBase>::DeleteData(void* data);
