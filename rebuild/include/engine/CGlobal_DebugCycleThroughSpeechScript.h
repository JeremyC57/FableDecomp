#ifndef FABLE_ENGINE_CGLOBAL_DEBUGCYCLETHROUGHSPEECHSCRIPT_H
#define FABLE_ENGINE_CGLOBAL_DEBUGCYCLETHROUGHSPEECHSCRIPT_H
#include "engine/CLevelScriptNoMasterBase.h"
#ifdef FABLE_RETAIL_CGLOBAL_DEBUGCYCLETHROUGHSPEECHSCRIPT_ALLOC
class CScriptDataBase;
#endif
namespace NScript {
class CGlobal_DebugCycleThroughSpeechScript : public CLevelScriptNoMasterBase {
public:
#ifdef FABLE_RETAIL_SPEECH_ORIGINAL_CTOR_PASS31
    explicit CGlobal_DebugCycleThroughSpeechScript(CGameScriptInterfaceBase& game);
#endif
#ifdef FABLE_RETAIL_CGLOBAL_DEBUGCYCLETHROUGHSPEECHSCRIPT_ALLOC
    // Add-only opt-in (agent BEH57, 2026-12-07, row 0x00EE9450 Alloc): the constructor in the class, as retail inlines it in Alloc
    // (needs FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE), and the factory. Ego_r + FableWin
    // ?Alloc@CGlobal_DebugCycleThroughSpeechScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z;
    // ctor ??0CGlobal_DebugCycleThroughSpeechScript@NScript@@QAE@AAVCGameScriptInterfaceBase@@@Z (FableWin; out-of-line copy 0x00EE90F0).
    CGlobal_DebugCycleThroughSpeechScript(CGameScriptInterfaceBase& game) : CLevelScriptNoMasterBase(game) {}
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase*, CGameScriptInterfaceBase&);
#endif
    virtual void RegisterMain();
    virtual void Init();
    virtual void Main();
};
}
#endif
