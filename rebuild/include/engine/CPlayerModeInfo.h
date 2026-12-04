#ifndef FABLE_ENGINE_CPLAYERMODEINFO_H
#define FABLE_ENGINE_CPLAYERMODEINFO_H
#include "rebuild_abi.h"
#include "engine/EPlayerMode.h"
class CPlayer;
class CProcessedInput;
// Both original PDBs: class32, two public16-byte general member-function pointers.
// It precedes CPlayer's complete definition, retaining the original unresolved inheritance representation.
class CPlayerModeInfo {
public:
    void (CPlayer::*InitFunc)(EPlayerMode,CProcessedInput*);
#if defined(FABLE_PORTABLE) && defined(__GNUC__) && !defined(_MSC_VER) && defined(__i386__)
    // MSVC stores this general member-function pointer in 16 bytes.
    unsigned char InitFuncStorage[16 - sizeof(InitFunc)];
#endif
    void (CPlayer::*UninitFunc)(EPlayerMode,CProcessedInput*);
#if defined(FABLE_PORTABLE) && defined(__GNUC__) && !defined(_MSC_VER) && defined(__i386__)
    unsigned char UninitFuncStorage[16 - sizeof(UninitFunc)];
#endif
};
FABLE_STATIC_ASSERT(sizeof(CPlayerModeInfo)==32);
#endif
