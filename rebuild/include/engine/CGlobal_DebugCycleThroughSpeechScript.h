#ifndef FABLE_ENGINE_CGLOBAL_DEBUGCYCLETHROUGHSPEECHSCRIPT_H
#define FABLE_ENGINE_CGLOBAL_DEBUGCYCLETHROUGHSPEECHSCRIPT_H
#include "engine/CLevelScriptNoMasterBase.h"
namespace NScript {
class CGlobal_DebugCycleThroughSpeechScript : public CLevelScriptNoMasterBase {
public:
#ifdef FABLE_RETAIL_SPEECH_ORIGINAL_CTOR_PASS31
    explicit CGlobal_DebugCycleThroughSpeechScript(CGameScriptInterfaceBase& game);
#endif
    virtual void RegisterMain();
    virtual void Init();
    virtual void Main();
};
}
#endif
