#ifndef FABLE_ENGINE_NSPEECHGAINMANAGER_CDIALOGUELAYERDEF_H
#define FABLE_ENGINE_NSPEECHGAINMANAGER_CDIALOGUELAYERDEF_H
// NSpeechGainManager::CDialogueLayerDef : CSubDefClassBase (RTTI of Fable.exe, class table 0x0123543C): one gain layer of CGlobalDef::DialogueLayers. Members and
// functions from the class records of Ego_r.pdb and FableWin.pdb; sizeof 0x40 (GetSizeofClass 0x00466426).
// Needs FABLE_RETAIL_DEF_CLASS_BASE (engine/CSubDefClassBase.h).
#include "rebuild_abi.h"
#include "engine/CSubDefClassBase.h"
class CPersistContext;
namespace NSpeechGainManager {
class CDialogueLayerDef : public CSubDefClassBase {
public:
    virtual void Transfer(CPersistContext&);                  // slot 18 0x0046651B
    virtual void Copy(const CDefClassBase*);                  // slot 19 0x0046656A
    virtual unsigned long GetSizeofClass();                   // slot 20 0x00466426
    float ResponseTimeSecsAttack;                             // +0x28
    float ResponseTimeSecsRelease;                            // +0x2c
    float GainLevelHigh;                                      // +0x30
    float GainLevelMid;                                       // +0x34
    float GainLevelLow;                                       // +0x38
    float FocusShiftDistanceThreshold;                        // +0x3c
};
FABLE_STATIC_ASSERT(sizeof(CDialogueLayerDef) == 0x40);
}
#endif
