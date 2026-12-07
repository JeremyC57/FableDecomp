// NScript::CV_MazeResearchScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- the script-info factory: a new
//   CV_MazeResearchScript(data, game) (operator new(0x64) 0x00BFEA1A, null-checked, the out-of-line constructor 0x00EA76E0)
// Leaf: ?Alloc@CV_MazeResearchScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EA8690, 37 bytes, static __fastcall (data in ecx, the interface in edx).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CV_MazeResearchScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
//   (bound, witness 0x00CD52D0 RegisterScripts). Ctor ??0CV_MazeResearchScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
//   (FableWin, one PDB; the landed row's self after run rS2). Model: no class header: the class declared here (BRIEF_COMMON header-less form) on the shared CLevelScriptBase.h.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
// Layout: Ego_r.pdb CV_MazeResearchScript (struct_layouts_egor.tsv, 124 bytes) at retail offsets = PDB - 0x14 (retail CLevelScriptBase is
// 0x48), then -4 after the 12-byte STLport map: SwordTaken +0x48, BookRead +0x49, Sword (CScriptThing, 0xc) +0x4c, cs_flags
// map<CCharString,bool> +0x58, sizeof 0x64 (Alloc 0x00EA8690 news 0x64). Base: CLevelScriptBase<CQ_SunnyvaleMasterData>, as every
// CV_* script header (the ctor stores the interface +0x40 and the data +0x44).
#include "rebuild_abi.h"
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CLevelScriptBase.h"
class CScriptDataBase;
class CGameScriptInterfaceBase;
namespace NScript {
class CQ_SunnyvaleMasterData;
class CV_MazeResearchScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    CV_MazeResearchScript(CScriptDataBase* data, CGameScriptInterfaceBase& game);              // 0x00EA76E0
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game);   // 0x00EA8690
    bool SwordTaken;                                                     // +0x48
    bool BookRead;                                                       // +0x49
    CScriptThing Sword;                                                  // +0x4c
    std::map<CCharString,bool> cs_flags;                                 // +0x58
};
}
FABLE_STATIC_ASSERT(sizeof(NScript::CV_MazeResearchScript) == 0x64);

CScriptBase* FABLE_FASTCALL NScript::CV_MazeResearchScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game)
{
    return new CV_MazeResearchScript(data, game);
}