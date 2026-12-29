// CAIStateGroup_CreatureFindCover::GetName() -- static: the AI state group name "SG_CREATURE_FIND_COVER" as a CCharString
// Leaf: ?GetName@CAIStateGroup_CreatureFindCover@@SI?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008FD77C: push esi; push -1; push "SG_CREATURE_FIND_COVER"; mov esi, ecx; call
//   CCharString::CCharString(const char*, long) 0x0099EBF0; mov eax, esi; pop esi; ret -- a static __fastcall
//   returning CCharString by value (hidden result in ecx).
// Identity (namepass 2026-10-26): static init call 0x121fe44 registers this GetName with Alloc 0x9034b5 (pushed before it); Alloc 0x9034b5 stores the vtable of CAIStateGroup_CreatureFindCover into the new object; literal "SG_CREATURE_FIND_COVER"; PDB name set ?GetName@CAIStateGroup_CreatureFindCover@@SI?AVCCharString@@XZ and ?Alloc@CAIStateGroup_CreatureFindCover@@SIPAVCAIStateGroupBase@@XZ.
// Callee: CCharString(const char*, long) 0x0099EBF0 = PDB ??0CCharString@@QAE@PBDJ@Z (was the invented
//   FableCharStringResult_008fd77c::build).
// Size mode: 0x008FD77C is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define CAIStateGroup_CreatureFindCover CAIStateGroup_CreatureFindCoverLayout
#include "engine/CAIStateGroup_CreatureFindCover.h"
#undef CAIStateGroup_CreatureFindCover

class CCharString
{
public:
    void* PStringData;
    CCharString(const char* text, long length = -1);       // 0x0099EBF0
    ~CCharString();                                         // 0x0099EAE0
};

class CAIStateGroup_CreatureFindCover : public CAIStateGroup_CreatureFindCoverLayout
{
public:
    static CCharString __fastcall GetName();
};

CCharString __fastcall CAIStateGroup_CreatureFindCover::GetName()
{
    return CCharString("SG_CREATURE_FIND_COVER", -1);   // "SG_CREATURE_FIND_COVER"
}
