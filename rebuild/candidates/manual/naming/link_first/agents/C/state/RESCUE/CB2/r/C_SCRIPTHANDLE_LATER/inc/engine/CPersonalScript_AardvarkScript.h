#ifndef FABLE_ENGINE_CPERSONALSCRIPT_AARDVARKSCRIPT_H
#define FABLE_ENGINE_CPERSONALSCRIPT_AARDVARKSCRIPT_H
// NScript::CPersonalScript_AardvarkScript, the script "PersonalScript_Aardvark". Layout: Ego_r.pdb (96 bytes) less the 0x14 by which retail's
// CScriptBase is smaller = 0x4C, the size the landed Alloc 0x00EFC8D0 asks for; its one member is ScriptVar. Class table 0x012F6CA8.
// Methods: Ego_r.pdb and FableWin.pdb.
#ifdef FABLE_RETAIL_NSCRIPT   // the retail NScript model only; no #error branch (VC7.1 under Wine spins on #error)
#include "rebuild_abi.h"
#include "engine/CLevelScriptBase.h"
class CScriptDataBase;
class CGameScriptInterfaceBase;
class CPersistContext;
namespace NScript {
class CQ_SunnyvaleMasterData;
class CPersonalScript_AardvarkScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    CPersonalScript_AardvarkScript(CScriptDataBase*, CGameScriptInterfaceBase&);                      // 0x00EFC4C0
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game);   // 0x00EFC8D0
    virtual void RegisterMain();                            // slot 1  0x00EFC7E0
    virtual void Main();                                    // slot 2  0x00EFC500
    virtual void Init();                                    // slot 3  0x00EFC4F0
    virtual void OnPersist(CPersistContext&);               // slot 4  0x00EFC8A0
    long ScriptVar;                                         // +0x48
};
}
FABLE_STATIC_ASSERT(sizeof(NScript::CPersonalScript_AardvarkScript) == 0x4C);
#endif // FABLE_RETAIL_NSCRIPT
#endif // FABLE_ENGINE_CPERSONALSCRIPT_AARDVARKSCRIPT_H
