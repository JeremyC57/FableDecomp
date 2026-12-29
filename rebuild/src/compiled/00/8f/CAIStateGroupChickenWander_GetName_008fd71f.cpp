// CAIStateGroup_ChickenWander::GetName() -- static: the AI state group name "SG_CHICKEN_WANDER" as a CCharString
// Leaf: ?GetName@CAIStateGroup_ChickenWander@@SI?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008FD71F: push esi; push -1; push "SG_CHICKEN_WANDER"; mov esi, ecx; call
//   CCharString::CCharString(const char*, long) 0x0099EBF0; mov eax, esi; pop esi; ret -- a static __fastcall
//   returning CCharString by value (hidden result in ecx).
// Identity (namepass 2026-10-26): static init call 0x121fffc registers this GetName with Alloc 0x8ff6a0 (pushed before it); Alloc 0x8ff6a0 stores the vtable of CAIStateGroup_ChickenWander into the new object; literal "SG_CHICKEN_WANDER"; PDB name set ?GetName@CAIStateGroup_ChickenWander@@SI?AVCCharString@@XZ and ?Alloc@CAIStateGroup_ChickenWander@@SIPAVCAIStateGroupBase@@XZ.
// Callee: CCharString(const char*, long) 0x0099EBF0 = PDB ??0CCharString@@QAE@PBDJ@Z (was the invented
//   FableCharStringResult_008fd71f::build).
// Size mode: 0x008FD71F is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
class CCharString
{
public:
    void* PStringData;
    CCharString(const char* text, long length = -1);       // 0x0099EBF0
    ~CCharString();                                         // 0x0099EAE0
};

class CAIStateGroup_ChickenWander
{
public:
    static CCharString __fastcall GetName();
};

CCharString __fastcall CAIStateGroup_ChickenWander::GetName()
{
    return CCharString("SG_CHICKEN_WANDER", -1);   // "SG_CHICKEN_WANDER"
}
