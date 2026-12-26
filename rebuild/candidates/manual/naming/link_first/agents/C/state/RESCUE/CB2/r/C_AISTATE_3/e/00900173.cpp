// CAIStateGroup_GoToPub::CAIStateGroup_GoToPub() -- base CAIStateGroupBase(), this vtable, then the five intelligent-pointer members
// Leaf: ??0CAIStateGroup_GoToPub@@QAE@XZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Pragma: optimize("s", on) -- the size TU caches the vtable shared by PBar/PTable in ebx (speed stores it twice).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00900173, length 99 bytes.
// Callees: CAIStateGroupBase::CAIStateGroupBase @ 0x008FD255, CBaseIntelligentPointer::CBaseIntelligentPointer
// @ 0x00A01B10 (x5). Vtables (rtti-vtables.tsv): CAIStateGroup_GoToPub 0x0128BEC4, CIntelligentPointer<..>
// 0x01244344 (PPub), 0x0125A858 (PBar and PTable share one instantiation: the vtable is cached in ebx),
// 0x0123E7E0 (PBarman), 0x01238C6C (PTankard).
//
// the inline default constructor CIntelligentPointer<T>() : CBaseIntelligentPointer() {} (base call, then
// its own vtable store through the member's address register edi). PDB layout (sizeof 0xA8): the five
// pointers at +0x14..+0x34, then SeatIndex, Pos, RHSet and the bar state (C3DVector / CRightHandedSet have
// no constructor code). The engine has no CAIStateGroup_GoToPub header: local model from the PDB layout.
#pragma optimize("s", on)

// Class (account C, 2026-12-26): the default constructor is compiler-generated in Ego_r.pdb and FableWin.pdb. The object of CAIStateGroup_GoToPub::Alloc 0x00902582 writes it, together with
//   the class table, so this row includes that file and has no code of its own.
#include "../src/compiled/00/90/CAIStateGroupGoToPub_Alloc_00902582.cpp"
