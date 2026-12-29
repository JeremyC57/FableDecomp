// CAIStateGroup_WorkHammerAnvil::GetName() -- static: the AI state group name "SG_WORK_HAMMER_ANVIL" as a CCharString
// Leaf: ?GetName@CAIStateGroup_WorkHammerAnvil@@SI?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008FDAA2: push esi; push -1; push "SG_WORK_HAMMER_ANVIL"; mov esi, ecx; call
//   CCharString::CCharString(const char*, long) 0x0099EBF0; mov eax, esi; pop esi; ret -- a static __fastcall
//   returning CCharString by value (hidden result in ecx).
// Identity (namepass 2026-10-26): static init call 0x122040c registers this GetName with Alloc 0x9024da (pushed before it); Alloc 0x9024da -> ctor 0x8ffdce stores (last) the vtable of CAIStateGroup_WorkHammerAnvil at this+0; literal "SG_WORK_HAMMER_ANVIL"; PDB name set ?GetName@CAIStateGroup_WorkHammerAnvil@@SI?AVCCharString@@XZ and ?Alloc@CAIStateGroup_WorkHammerAnvil@@SIPAVCAIStateGroupBase@@XZ.
// Callee: CCharString(const char*, long) 0x0099EBF0 = PDB ??0CCharString@@QAE@PBDJ@Z (was the invented
//   FableCharStringResult_008fdaa2::build).
// Size mode: 0x008FDAA2 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define CAIStateGroup_WorkHammerAnvil CAIStateGroup_WorkHammerAnvilLayout
#include "engine/CAIStateGroup_WorkHammerAnvil.h"
#undef CAIStateGroup_WorkHammerAnvil

class CCharString
{
public:
    void* PStringData;
    CCharString(const char* text, long length = -1);       // 0x0099EBF0
    ~CCharString();                                         // 0x0099EAE0
};

class CAIStateGroup_WorkHammerAnvil : public CAIStateGroup_WorkHammerAnvilLayout
{
public:
    static CCharString __fastcall GetName();
};

CCharString __fastcall CAIStateGroup_WorkHammerAnvil::GetName()
{
    return CCharString("SG_WORK_HAMMER_ANVIL", -1);   // "SG_WORK_HAMMER_ANVIL"
}
