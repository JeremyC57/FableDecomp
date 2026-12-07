// NScript::CQ_HeroSoulsMotherScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- the script-info factory: a new
//   CQ_HeroSoulsMotherScript(data, game) (operator new(0x6c) 0x00BFEA1A, null-checked, the out-of-line constructor 0x00D83400)
// Leaf: ?Alloc@CQ_HeroSoulsMotherScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D84AF0, 37 bytes, static __fastcall (data in ecx, the interface in edx).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CQ_HeroSoulsMotherScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
//   (bound, witness 0x00CD52D0 RegisterScripts). Ctor ??0CQ_HeroSoulsMotherScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
//   (Ego_r + FableWin; the landed row's self after run rS2). Model: no class header: the class declared here (BRIEF_COMMON header-less form) on the shared CLevelScriptBase.h.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
// Layout: Ego_r.pdb CQ_HeroSoulsMotherScript (struct_layouts_egor.tsv, 132 bytes) at retail offsets = PDB - 0x14 (retail CLevelScriptBase is
// 0x48), then -4 after the 12-byte STLport map: PlayedMotherCS +0x48, csargs map<CCharString,CCharString> +0x4c, ScreamersAlive +0x58,
// BarToFill +0x5c, BarID +0x60, QuestStartScreened +0x64, GotSuperScreamer +0x65, NewSuperScreamerTimer +0x68, sizeof 0x6c (Alloc 0x00D84AF0
// news 0x6c; the ctor 0x00D83400 initialises the map +0x4c and the timer +0x68). Base: CLevelScriptBase<CQ_SunnyvaleMasterData>, as every
// CQ_HeroSouls* sibling header (the ctor stores the interface +0x40 and the data +0x44).
#include "rebuild_abi.h"
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CTimer.h"
#include "engine/CLevelScriptBase.h"
class CScriptDataBase;
class CGameScriptInterfaceBase;
namespace NScript {
class CQ_SunnyvaleMasterData;
class CQ_HeroSoulsMotherScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    CQ_HeroSoulsMotherScript(CScriptDataBase* data, CGameScriptInterfaceBase& game);              // 0x00D83400
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game);   // 0x00D84AF0
    bool PlayedMotherCS;                                                 // +0x48
    std::map<CCharString,CCharString> csargs;                            // +0x4c
    long ScreamersAlive;                                                 // +0x58
    float BarToFill;                                                     // +0x5c
    long BarID;                                                          // +0x60
    bool QuestStartScreened;                                             // +0x64
    bool GotSuperScreamer;                                               // +0x65
    CTimer NewSuperScreamerTimer;                                        // +0x68
};
}
FABLE_STATIC_ASSERT(sizeof(NScript::CQ_HeroSoulsMotherScript) == 0x6c);

CScriptBase* FABLE_FASTCALL NScript::CQ_HeroSoulsMotherScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game)
{
    return new CQ_HeroSoulsMotherScript(data, game);
}