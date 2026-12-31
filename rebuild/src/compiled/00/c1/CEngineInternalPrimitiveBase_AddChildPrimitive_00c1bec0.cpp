// Leaf: ?SetCaptureOutputCallback@CAudioResources@@QAEHPAVCCaptureOutput@LHA@@@Z
//   GameCODA 2.10 SDK searched (library bytes, strings, classes): no name.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// Constant-return member: returns -1. __fastcall this=ecx.
// CAudioResources::SetCaptureOutputCallback(LHA::CCaptureOutput* callback) -- this build has no capture: the answer is -1.
// Name (descriptive; libpk has no PDB): after its caller, CSoundEventManager::SetCaptureOutputCallback 0x00C10C10, which hands its argument on and returns the answer.
#define FABLE_RETAIL_CAUDIORESOURCES_LISTENER_ONE
namespace LHA { class CCaptureOutput; }
class C3DVector;
#include "libpk/CAudioResources.h"

int CAudioResources::SetCaptureOutputCallback(LHA::CCaptureOutput* callback)
{
    return -1;
}
