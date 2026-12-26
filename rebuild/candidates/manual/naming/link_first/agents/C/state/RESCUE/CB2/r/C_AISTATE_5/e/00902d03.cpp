// CAIStateGroup_SummonerLightningAttack::CAIStateGroup_SummonerLightningAttack() -- default constructor: base, target pointer, null def
// Leaf: ??0CAIStateGroup_SummonerLightningAttack@@QAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00902D03, length 40 bytes.
// Callees: CAIStateGroupBase::CAIStateGroupBase() @ 0x008FD255, CBaseIntelligentPointer::
// CBaseIntelligentPointer() @ 0x00A01B10 (the PTarget member at +0x14, engine header
// CAIStateGroup_SummonerLightningAttack.h: CIntelligentPointer<CThing>, whose own vtable 0x01238C6C is
// stored after the base call), this class's vtable 0x0128D2A0 (rtti-vtables.tsv).
// Shape: base constructor, this vtable, the member's inline constructor (base call + vtable), then
// PDef's inline null store as `and dword ptr [esi+1Ch],0` -- the size-optimised zero store, hence
// `#pragma optimize("s", on)`. NextFrameForPreemptiveUse (+0x20) is left uninitialised.
#pragma optimize("s", on)
// Class (account C, 2026-12-26): the default constructor is compiler-generated in Ego_r.pdb and FableWin.pdb. The object of
//   CAIStateGroup_SummonerLightningAttack::Alloc 0x00902EBD writes it, together with the class table, so this row includes that file and has no code of its own.
#include "../src/compiled/00/90/CAIStateGroupSummonerLightningAttack_Alloc_00902ebd.cpp"
