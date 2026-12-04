#ifndef FABLE_ENGINE_CTCFIREHEARTMINIGAME_H
#define FABLE_ENGINE_CTCFIREHEARTMINIGAME_H
#include "engine/CTCBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CDefPointer.h"
#include "stlport/fable_containers.h"
class CEnginePrimitiveHandle;
class CFireheartMinigameDef;
class CTCFireheartMinigame : public CTCBase {
public:
    CThing* Markers[4][4];                      // +0x0C
    bool InSession;                             // +0x4C
    bool ForceQuit;                             // +0x4D
    CThing* CurrentMarker;                      // +0x50
    bool Initialised;                           // +0x54
    bool BlocksActive[4][4];                    // +0x55
    long XPos;                                  // +0x68
    long YPos;                                  // +0x6C
    bool Moving;                                // +0x70
    CTCBase* PTCOldPhysics;                     // +0x74
    CScriptGameResourceObjectScriptedThingBase ScriptData;   // +0x78
    bool QuitWithDelay;                         // +0x88
    std::vector<CEnginePrimitiveHandle> Handles;
    CDefPointer<const CFireheartMinigameDef> PDef;
    void SetHeroPos(long x, long y, bool instantly);
};
FABLE_STATIC_ASSERT(sizeof(CTCFireheartMinigame) == 0x9C);
#endif
