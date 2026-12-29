// NUISystem::CControllerDisconnect::ProcessEvent(EEvent) -- the observer event is ignored (empty override)
// Leaf: ?ProcessEvent@CControllerDisconnect@NUISystem@@UAEXW4EEvent@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041CC11, 3 bytes, `ret 4`; slot 1 of the CObserver vftable 0x0122FD3C.
// Name: FableWin.pdb (one PDB). Was ?ProcessEvent@CControllerDisconnect@@QAEXH@Z.
// Size mode: 0x0041CC11 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
namespace NUISystem {
enum EEvent { };
class CControllerDisconnect {
public:
    virtual void ProcessEvent(EEvent event);
};
void CControllerDisconnect::ProcessEvent(EEvent) { }
}
