// CAIStateGroup_MinionSitAtHome::GetName() -- static: the AI state group name "SG_MINION_SIT_AT_HOME" as a CCharString
// Leaf: ?GetName@CAIStateGroup_MinionSitAtHome@@SI?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008FD5F3: push esi; push -1; push "SG_MINION_SIT_AT_HOME"; mov esi, ecx; call
//   CCharString::CCharString(const char*, long) 0x0099EBF0; mov eax, esi; pop esi; ret -- a static __fastcall
//   returning CCharString by value (hidden result in ecx).
// Identity (namepass 2026-10-26): static init call 0x121fc3c registers this GetName with Alloc 0x9021f9 (pushed before it); Alloc 0x9021f9 stores the vtable of CAIStateGroup_MinionSitAtHome into the new object; literal "SG_MINION_SIT_AT_HOME"; PDB name set ?GetName@CAIStateGroup_MinionSitAtHome@@SI?AVCCharString@@XZ and ?Alloc@CAIStateGroup_MinionSitAtHome@@SIPAVCAIStateGroupBase@@XZ.
// Callee: CCharString(const char*, long) 0x0099EBF0 = PDB ??0CCharString@@QAE@PBDJ@Z (was the invented
//   FableCharStringResult_008fd5f3::build).
// Size mode: 0x008FD5F3 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
class CCharString
{
public:
    void* PStringData;
    CCharString(const char* text, long length = -1);       // 0x0099EBF0
    ~CCharString();                                         // 0x0099EAE0
};

class CAIStateGroup_MinionSitAtHome
{
public:
    static CCharString __fastcall GetName();
};

CCharString __fastcall CAIStateGroup_MinionSitAtHome::GetName()
{
    return CCharString("SG_MINION_SIT_AT_HOME", -1);   // "SG_MINION_SIT_AT_HOME"
}
