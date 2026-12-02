// Descriptive libpk receiver. SetAsPaused uses +0x18. UpdateSourcePositions reads +0x04 and +0x19.
#ifndef FABLE_LIBPK_CSOUNDWORLD_H
#define FABLE_LIBPK_CSOUNDWORLD_H
#include "engine/CodaEnvironment.h"
#include "engine/CodaSourceTypes.h"
#define FABLE_RETAIL_LISTENER_SPACE_SOURCE_PASS23
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#include "libpk/CSoundEventManager.h"
#include "libpk/CSoundEventGroup.h"
#include "libpk/PKCProtectionInstance.h"
#include "engine/C3DVector.h"
#include "engine/CMatrix3x4.h"

class CSoundWorld {
public:
    long Unmodelled00;
    CSoundEventManager* PManager;                                        // +0x04
    unsigned char Unmodelled08[0x10];
    bool Paused;                                                         // +0x18
    bool SourcePositionsEnabled;                                         // +0x19
    void SetAsPaused(bool paused);
    void Update();
    void UpdateSourcePositions();                                        // 0x00C1C460
};

extern PKCCriticalSection g_soundLock;                                   // 0x0143BAFC
C3DVector __fastcall SwapYZ(const C3DVector& pos);                       // 0x00C1BFB0 (landed)
void FABLE_FASTCALL InvertMatrix3x4(CMatrix3x4* out, const CMatrix3x4& m);   // 0x00C1D1C0 (landed)
extern "C" void __stdcall CODA_3DSourceSetPosition(CHANDLE source, const CVECTOR* position);   // 0x00C33FD0
extern "C" void __stdcall CODA_Commit();                        // 0x00C33690 (landed)
#endif
