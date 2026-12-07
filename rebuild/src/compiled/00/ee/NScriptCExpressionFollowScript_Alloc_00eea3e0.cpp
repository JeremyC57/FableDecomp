// NScript::CExpression_FollowScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- the script-info factory: a new
//   CExpression_FollowScript(game) (operator new(0x44) 0x00BFEA1A, null-checked, the constructor inlined), returned as its CScriptBase
// Leaf: ?Alloc@CExpression_FollowScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EEA3E0, 46 bytes, static __fastcall (data in ecx, unused; the interface in edx): operator new,
//   then CScriptBase::CScriptBase 0x00CB8110, Game (+0x40) = &game, vftable 0x012F55B8 (no RTTI; bound ??_7CExpression_FollowScript@NScript@@6B@).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CExpression_FollowScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
//   (bound, witness 0x00CD52D0 RegisterScripts, name "Expression_Follow"). Out-of-line ctor copy 0x00EE9F50 (landed).
// Model: no class header: the class declared here on engine/CScriptBase.h, as its landed rows (ctor, RegisterMain / Main / Init,
//   ??_G) and engine/CExpression_StealScript.h model it: CScriptBase + Game +0x40, sizeof 0x44. (Ego_r gives CExpression_FollowScript no member of
//   its own, i.e. Game is CLevelScriptNoMasterBase's; that base form is held: its inline ctor COMDAT fails a VC7.1 link with the
//   landed out-of-line row 0x00CDD2F0, RULINGS_NEEDED.) Ctor ??0CExpression_FollowScript@NScript@@QAE@AAVCGameScriptInterfaceBase@@@Z (FableWin), defined out of
//   line here as in its compiland (Option S, R48-1: the landed ctor row and ??_G row define it the same way), inlined by /O2 (/Ob2) as retail; slots 1-3 the landed RegisterMain / Main / Init rows (Ego_r + FableWin ?..@CExpression_FollowScript@NScript@@UAEXXZ); no
//   user destructor (slot 0 the implicit scalar deleting destructor, ~CScriptBase inlined as retail's ??_G).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptBase.h"
class CGameScriptInterfaceBase;
class CScriptDataBase;
namespace NScript {
class CExpression_FollowScript : public CScriptBase {
public:
    CExpression_FollowScript(CGameScriptInterfaceBase& game);
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase*, CGameScriptInterfaceBase&);
    virtual void RegisterMain();                                         // slot 1  0x00EE9F80
    virtual void Main();                                                 // slot 2  0x00EEA020
    virtual void Init();                                                 // slot 3  0x00EE9F70
    CGameScriptInterfaceBase* Game;                                      // +0x40
};
CExpression_FollowScript::CExpression_FollowScript(CGameScriptInterfaceBase& game) : Game(&game)
{
}
CScriptBase* FABLE_FASTCALL CExpression_FollowScript::Alloc(CScriptDataBase*, CGameScriptInterfaceBase& game)
{
    return new CExpression_FollowScript(game);
}
}
FABLE_STATIC_ASSERT(sizeof(NScript::CExpression_FollowScript) == 0x44);