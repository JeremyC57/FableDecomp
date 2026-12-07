// NScript::CGlobal_WatchForHeroDeathScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- the script-info factory: a new
//   CGlobal_WatchForHeroDeathScript(game) (operator new(0x44) 0x00BFEA1A, null-checked, the constructor inlined), returned as its CScriptBase
// Leaf: ?Alloc@CGlobal_WatchForHeroDeathScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EE90A0, 46 bytes, static __fastcall (data in ecx, unused; the interface in edx): operator new,
//   then CScriptBase::CScriptBase 0x00CB8110, Game (+0x40) = &game, vftable 0x012F5470 (no RTTI; bound ??_7CGlobal_WatchForHeroDeathScript@NScript@@6B@).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CGlobal_WatchForHeroDeathScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
//   (bound, witness 0x00CD52D0 RegisterScripts, name "Global_WatchForHeroDeath"). Out-of-line ctor copy 0x00EE8E80 (landed).
// Model: no class header: the class declared here on engine/CScriptBase.h, as its landed rows (ctor, RegisterMain / Main / Init,
//   ??_G) and engine/CExpression_StealScript.h model it: CScriptBase + Game +0x40, sizeof 0x44. (Ego_r gives CGlobal_WatchForHeroDeathScript no member of
//   its own, i.e. Game is CLevelScriptNoMasterBase's; that base form is held: its inline ctor COMDAT fails a VC7.1 link with the
//   landed out-of-line row 0x00CDD2F0, RULINGS_NEEDED.) Ctor ??0CGlobal_WatchForHeroDeathScript@NScript@@QAE@AAVCGameScriptInterfaceBase@@@Z (FableWin), defined out of
//   line here as in its compiland (Option S, R48-1: the landed ctor row and ??_G row define it the same way), inlined by /O2 (/Ob2) as retail; slots 1-3 the landed RegisterMain / Main / Init rows (Ego_r + FableWin ?..@CGlobal_WatchForHeroDeathScript@NScript@@UAEXXZ); no
//   user destructor (slot 0 the implicit scalar deleting destructor, ~CScriptBase inlined as retail's ??_G).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptBase.h"
class CGameScriptInterfaceBase;
class CScriptDataBase;
namespace NScript {
class CGlobal_WatchForHeroDeathScript : public CScriptBase {
public:
    CGlobal_WatchForHeroDeathScript(CGameScriptInterfaceBase& game);
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase*, CGameScriptInterfaceBase&);
    virtual void RegisterMain();                                         // slot 1  0x00EE8EB0
    virtual void Main();                                                 // slot 2  0x00EE8F50
    virtual void Init();                                                 // slot 3  0x00EE8EA0
    CGameScriptInterfaceBase* Game;                                      // +0x40
};
CGlobal_WatchForHeroDeathScript::CGlobal_WatchForHeroDeathScript(CGameScriptInterfaceBase& game) : Game(&game)
{
}
CScriptBase* FABLE_FASTCALL CGlobal_WatchForHeroDeathScript::Alloc(CScriptDataBase*, CGameScriptInterfaceBase& game)
{
    return new CGlobal_WatchForHeroDeathScript(game);
}
}
FABLE_STATIC_ASSERT(sizeof(NScript::CGlobal_WatchForHeroDeathScript) == 0x44);