// CSalMutex::`scalar deleting destructor'(unsigned int flags) -- delete the critical section at +4, then free the object when asked to
// Leaf: ??_GCSalMutex@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5D5B0, 41 bytes; slot 0 of the vtable 0x012B8FC8, its only reference. ~CSalMutex (0x00C5D570) is expanded.
// Name: GameCODA SDK 2.10 CODAApi.lib Release/SalMutex.obj ??_GCSalMutex@@UAEPAXI@Z (SDK name, in no PDB set).
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALOUTPUTKS_INLINE_MEMBERS
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#include "engine/CSalOutputKS.h"

void* MakeOne_00c5d5b0()                                 // forces the vtable (and so the scalar deleting destructor) into the object; not part of the retail body
{
    return new CSalMutex;
}
