// Leaf: ?SetListenerPosition@CAudioResources@@QAEXABVC3DVector@@00@Z
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1C280, 171 bytes (`ret 0Ch`). Descriptive name (no PDB covers this library):
// Callees: PKCProtectionInstance::PKCProtectionInstance / ~PKCProtectionInstance @ 0x00C0FFC0 / 0x00C0FFE0 over the lock @ 0x0143BAFC,
//   C3DVector::SwapYZ @ 0x00C1C070 (hidden-pointer POD result), the library's `__stdcall` SetListenerPosition
//   @ 0x00C338C0 (handle, &position) and SetListenerOrientation @ 0x00C33920 (handle, &front, &top).
// Shape: the converted vectors are declared first and ASSIGNED: each SwapYZ builds into one shared result temporary
//   (+0x30) that is copied into the named POD local (three dword moves); initialising the locals directly builds
//   straight into them (111 bytes). No EH frame (this TU is built without /EHsc).
// CAudioResources::SetListenerPosition(const C3DVector& position, const C3DVector& front, const C3DVector& top) -- under the audio lock, converts the three vectors to the axes of the audio library (Y and Z exchanged) and hands them to the listener.
// Descriptive name (libpk has no PDB); the class is that of the object at +0x7BC of CSoundEventManager. Callers 0x00C10E50 and 0x00C10F40.
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_C3DVECTOR_SWAPYZ
#define FABLE_RETAIL_CAUDIORESOURCES_LISTENER_ONE
#define FABLE_RETAIL_CODA_LISTENER_API_ONE
namespace LHA { class CCaptureOutput; }
#include "engine/C3DVector.h"
#include "engine/CodaPositionApi.h"
#include "libpk/CAudioResources.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundLock;       // 0x0143BAFC

void CAudioResources::SetListenerPosition(const C3DVector& position, const C3DVector& front, const C3DVector& top)
{
    PKCProtectionInstance lock(&g_soundLock);
    C3DVector pos, fwd, up;
    pos = position.SwapYZ();
    fwd = front.SwapYZ();
    up = top.SwapYZ();
    CODA_ListenerSetPosition(m_pVoice, reinterpret_cast<const CVECTOR*>(&pos));
    CODA_ListenerSetOrientation(m_pVoice, reinterpret_cast<const CVECTOR*>(&fwd), reinterpret_cast<const CVECTOR*>(&up));
}
