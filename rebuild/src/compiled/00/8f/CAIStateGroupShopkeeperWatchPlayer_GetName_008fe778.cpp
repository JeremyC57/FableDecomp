// CAIStateGroup_ShopkeeperWatchPlayer::GetName() -- static: the AI state group name "SG_SHOPKEEPER_WATCH_PLAYER" as a CCharString
// Leaf: ?GetName@CAIStateGroup_ShopkeeperWatchPlayer@@SI?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008FE778: push esi; push -1; push "SG_SHOPKEEPER_WATCH_PLAYER"; mov esi, ecx; call
//   CCharString::CCharString(const char*, long) 0x0099EBF0; mov eax, esi; pop esi; ret -- a static __fastcall
//   returning CCharString by value (hidden result in ecx).
// Identity (namepass 2026-10-26): static init call 0x12215dc registers this GetName with Alloc 0x8fe762 (pushed before it); Alloc 0x8fe762 -> ctor 0x927c00 stores (last) the vtable of CAIStateGroup_ShopkeeperWatchPlayer at this+0; literal "SG_SHOPKEEPER_WATCH_PLAYER"; PDB name set ?GetName@CAIStateGroup_ShopkeeperWatchPlayer@@SI?AVCCharString@@XZ and ?Alloc@CAIStateGroup_ShopkeeperWatchPlayer@@SIPAVCAIStateGroupBase@@XZ.
// Callee: CCharString(const char*, long) 0x0099EBF0 = PDB ??0CCharString@@QAE@PBDJ@Z (was the invented
//   FableCharStringResult_008fe778::build).
// Size mode: 0x008FE778 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
class CCharString
{
public:
    void* PStringData;
    CCharString(const char* text, long length = -1);       // 0x0099EBF0
    ~CCharString();                                         // 0x0099EAE0
};

class CAIStateGroup_ShopkeeperWatchPlayer
{
public:
    static CCharString __fastcall GetName();
};

CCharString __fastcall CAIStateGroup_ShopkeeperWatchPlayer::GetName()
{
    return CCharString("SG_SHOPKEEPER_WATCH_PLAYER", -1);   // "SG_SHOPKEEPER_WATCH_PLAYER"
}
