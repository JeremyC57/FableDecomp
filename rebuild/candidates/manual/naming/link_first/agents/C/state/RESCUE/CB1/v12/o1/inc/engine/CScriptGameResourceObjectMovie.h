#ifndef FABLE_ENGINE_CSCRIPTGAMERESOURCEOBJECTMOVIE_H
#define FABLE_ENGINE_CSCRIPTGAMERESOURCEOBJECTMOVIE_H
// CScriptGameResourceObjectMovie: what a script holds while its movie sequence runs; its destructor ends the sequence.
// Base from the RTTI of Fable.exe (CScriptGameResourceObjectMovieBase : CScriptGameResourceObjectBase : CBaseObject : CBaseClass), members and access from
// Ego_r.pdb and FableWin.pdb, size 0x18 in all three. Class table 0x01260F00 (2 slots): 0 the deleting destructor 0x006E7C90, 1 CBaseObject::Validate.
// The includer defines FABLE_RETAIL_BASE_OBJECT first (engine/CScriptGameResourceObjectMovieBase.h asks for it).
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
class CGameScriptInterface;

class CScriptGameResourceObjectMovie : public CScriptGameResourceObjectMovieBase {
public:
    CScriptGameResourceObjectMovie(CGameScriptInterface& script_interface, bool set_conversation_input_process);   // 0x006E7630
    virtual ~CScriptGameResourceObjectMovie();                           // 0x006E7550
private:
    CGameScriptInterface& ScriptInterface;                               // +0x10
    bool SetConversationInputProcess;                                    // +0x14
};
FABLE_STATIC_ASSERT(sizeof(CScriptGameResourceObjectMovie) == 0x18);
#endif // FABLE_ENGINE_CSCRIPTGAMERESOURCEOBJECTMOVIE_H
