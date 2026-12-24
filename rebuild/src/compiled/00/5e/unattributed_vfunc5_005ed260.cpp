// NCameraModes::CScriptModuleTavernGame::GetModuleFOV(float& fov) const -- gives the fixed field of view 0.2f and returns true
// Leaf: ?GetModuleFOV@CScriptModuleTavernGame@NCameraModes@@UBE_NAAM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005ED260, oracle length 15 bytes.
//
// Retail bytes:  mov eax, dword ptr [esp + 4] ; mov dword ptr [eax], 0x3e4ccccd ; mov al, 1 ; ret 4
// Name: Ego_r.pdb and FableWin.pdb.
namespace NCameraModes {
class CScriptModuleTavernGame {
public:
    virtual bool GetModuleFOV(float& fov) const;
};
bool CScriptModuleTavernGame::GetModuleFOV(float& fov) const
{
    fov = 0.2f;
    return true;
}
}
